#include "libretro.h"
#include "libretro_options.h"

#include "utils/buffer.h"
#include "utils/state.h"

#include "new/apu.h"
#include "new/config.h"
#include "new/file.h"
#include "new/input.h"
#include "new/msu1.h"

#include "bsx.h"
#include "cheats.h"
#include "cpuexec.h"
#include "fxinst.h"
#include "gfx.h"
#include "memmap.h"
#include "ppu.h"
#include "spc7110.h"
#include "srtc.h"

#ifdef GIT_VERSION
	#define VERSION __DATE__ " (" GIT_VERSION ")"
#else
	#define VERSION __DATE__
#endif

enum
{
	SNES_SAMPLE_RATE = 32040
};

static const struct retro_controller_description controller_description[] =
{{ "Gamepad",    DEV_JOYPAD     },
 { "Multitap",   DEV_MULTITAP   },
 { "Mouse",      DEV_MOUSE      },
 { "Justifier",  DEV_JUSTIFIER  },
 { "SuperScope", DEV_SUPERSCOPE },
 { "MACS Rifle", DEV_MACSRIFLE  }};

static const struct retro_controller_info controller_info[] =
{{ controller_description, 6 },
 { controller_description, 4 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { 0,                      0 }};

retro_environment_t               EnvironmentCall = NULL;
retro_input_state_t               ReadInput       = NULL;

static retro_input_poll_t         CheckInput      = NULL;
static retro_video_refresh_t      RefreshScreen   = NULL;
static retro_audio_sample_batch_t SubmitSamples   = NULL;
static char*                      ROMPathStorage  = NULL;
static char*                      ROMDir          = NULL;
static char*                      ROMFile         = NULL;
static char*                      SaveDir         = NULL;
static char*                      AssetDir        = NULL;
static char*                      SystemDir       = NULL;
static uint8_t                    FrameskipType   = FRAMESKIP_DISABLED;
static uint8_t                    FrameskipThresh = 33;
static bool                       AudioBuffActive = false;
static uint8_t                    AudioBuffOcc    = 0;
static bool                       AudioBuffUnder  = false;
static unsigned                   AudioLatency    = 0;
static bool                       UpdateLatency   = false;
static bool                       MuteAudio       = false;
static double                     RefreshRate;

void retro_set_environment       (retro_environment_t cb)        { EnvironmentCall = cb; }
void retro_set_input_state       (retro_input_state_t cb)        { ReadInput       = cb; }
void retro_set_input_poll        (retro_input_poll_t cb)         { CheckInput      = cb; }
void retro_set_video_refresh     (retro_video_refresh_t cb)      { RefreshScreen   = cb; }
void retro_set_audio_sample      (retro_audio_sample_t cb)       { (void)            cb; }
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { SubmitSamples   = cb; }

static bool StrReallocCpy(char** p, const char* s)
{
	char* t;
	size_t len;

	if (!s)
	{
		free(*p);
		*p = NULL;
		return true;
	}

	len = strlen(s) + 1;
	t = realloc(*p, len);

	if (!t)
	{
		free(*p);
		*p = NULL;
		return false;
	}

	*p = t;
	memcpy(t, s, len);
	return true;
}

static bool TrimAndSaveROMFile(const char* path)
{
	char* namePtr;

	if (!StrReallocCpy(&ROMPathStorage, path))
		return false;

	namePtr = strrchr(ROMPathStorage, '#');

	if (namePtr) /* End the pre-zip string */
		*namePtr++ = '\0';
	else /* Not a zip, split the real path */
		namePtr = ROMPathStorage;

	ROMFile = strrchr(namePtr, '/'); /* Try Unix paths */

	if (!ROMFile)
		ROMFile = strrchr(namePtr, '\\'); /* Then Windows paths */

	if (ROMFile) /* Path to file */
		ROMFile++;
	else /* Just the file name itself */
		ROMFile = namePtr;

	namePtr = strrchr(ROMFile, '.'); /* Find the extension... */

	if (namePtr) /* ... and trim it */
		*namePtr = '\0';

	namePtr = strrchr(ROMPathStorage, '/'); /* Try Unix paths */

	if (!namePtr)
		namePtr = strrchr(ROMPathStorage, '\\'); /* Then Windows paths */

	if (namePtr)
	{
		*namePtr = '\0'; /* Remove the file name from the path */
		ROMDir = ROMPathStorage;
	}
	else
		ROMDir = "."; /* Local directory */

	return true;
}

void SetFrameskipConfig(uint8_t type, uint8_t threshold)
{
	FrameskipType   = type;
	FrameskipThresh = threshold;
}

static void AudioStatus(bool active, unsigned occupancy, bool underrun_likely)
{
	AudioBuffActive = active;
	AudioBuffOcc    = (uint8_t) occupancy;
	AudioBuffUnder  = underrun_likely;
}

void SetAudioBuffStatusCallback(void)
{
	if (FrameskipType != FRAMESKIP_DISABLED)
	{
		struct retro_audio_buffer_status_callback audioStatus = { AudioStatus };

		if (!EnvironmentCall(RETRO_ENVIRONMENT_SET_AUDIO_BUFFER_STATUS_CALLBACK, &audioStatus))
		{
			AudioBuffActive = false;
			AudioBuffOcc    = 0;
			AudioBuffUnder  = false;
			AudioLatency    = 0;
		}
		else
		{
			uint32_t frameTimeUsec = Settings.PAL ? 20000 : 16667;
			AudioLatency = ((6 * frameTimeUsec / 1000) + 0x1F) & ~0x1F;
		}
	}
	else
	{
		EnvironmentCall(RETRO_ENVIRONMENT_SET_AUDIO_BUFFER_STATUS_CALLBACK, NULL);
		AudioLatency = 0;
	}

	UpdateLatency = true;
}

unsigned retro_api_version(void) { return RETRO_API_VERSION; }

void retro_init(void)
{
	bool achievements = true;
	enum retro_pixel_format rgb565 = RETRO_PIXEL_FORMAT_RGB565;
	IPPU.RenderThisFrame = true;
	EnvironmentCall(RETRO_ENVIRONMENT_SET_SUPPORT_ACHIEVEMENTS,    &achievements);
	EnvironmentCall(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT,            &rgb565);
	EnvironmentCall(RETRO_ENVIRONMENT_SET_CONTROLLER_INFO, (void*)  controller_info);
	Settings.JoypadSupportsBitmask = !!EnvironmentCall(RETRO_ENVIRONMENT_GET_INPUT_BITMASKS, NULL);
	SetCoreOptions();
	StateInit();
}

void retro_deinit(void)
{
	StateDeinit();
	StrReallocCpy(&SaveDir,        NULL);
	StrReallocCpy(&AssetDir,       NULL);
	StrReallocCpy(&SystemDir,      NULL);
	StrReallocCpy(&ROMPathStorage, NULL);
	ROMDir          = NULL;
	ROMFile         = NULL;
	FrameskipType   = FRAMESKIP_DISABLED;
	FrameskipThresh = 33;
	AudioBuffActive = false;
	AudioBuffOcc    = 0;
	AudioBuffUnder  = false;
	AudioLatency    = 0;
	UpdateLatency   = false;
	MuteAudio       = false;
}

bool retro_load_game(const struct retro_game_info* game)
{
	static char info_buf[256];
	static struct retro_message msg;
	static char* t = NULL;

	if (!game || !game->path || !game->data || !game->size)
		return false;

	if (!EnvironmentCall(RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY,        &t) || !StrReallocCpy(&SaveDir,   t))
		return false;

	if (!EnvironmentCall(RETRO_ENVIRONMENT_GET_CORE_ASSETS_DIRECTORY, &t) || !StrReallocCpy(&AssetDir,  t))
		return false;

	if (!EnvironmentCall(RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY,      &t) || !StrReallocCpy(&SystemDir, t))
		return false;

	if (!TrimAndSaveROMFile(game->path))
		return false;

	if (!LoadROM(game->data, game->size, info_buf))
		return false;

	RefreshRate = Settings.PAL ? 50.006977968 : 60.09881389744051;
	UpdateCoreOptions(true);
	SetAudioBuffStatusCallback();
	msg.frames = ((uint32_t) RefreshRate) << 1;
	msg.msg = info_buf;
	fputs(info_buf, stdout);
	EnvironmentCall(RETRO_ENVIRONMENT_SET_MESSAGE, (void*) &msg);
	return true;
}

bool retro_load_game_special(unsigned game_type, const struct retro_game_info* info, size_t num_info)
{
	(void) game_type;
	(void) info;
	(void) num_info;
	return false;
}

void retro_unload_game(void) {}

void retro_run(void)
{
	int avEnable = 0;
	bool updated = false;

	if (EnvironmentCall(RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE, &updated) && updated)
		UpdateCoreOptions(false);

	if (EnvironmentCall(RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE, &avEnable))
	{
		IPPU.RenderThisFrame = !!(avEnable & RETRO_AV_ENABLE_VIDEO);
		MuteAudio            = !(avEnable & RETRO_AV_ENABLE_AUDIO);
	}
	else
	{
		IPPU.RenderThisFrame = true;
		MuteAudio            = false;
	}

	if (FrameskipType != FRAMESKIP_DISABLED && AudioBuffActive && IPPU.RenderThisFrame)
	{
		bool skip = (FrameskipType == FRAMESKIP_AUTO)
			? AudioBuffUnder
			: (AudioBuffOcc < FrameskipThresh);

		if (skip)
			IPPU.RenderThisFrame = false;
	}

	if (UpdateLatency)
	{
		EnvironmentCall(RETRO_ENVIRONMENT_SET_MINIMUM_AUDIO_LATENCY, &AudioLatency);
		UpdateLatency = false;
	}

	CheckInput();
	ProcessInput();
	CPUMainLoop();

	if (Settings.MSU)
		MSU1MixSamples(APUSampleBuffer(), APUSampleCount());

	if (!MuteAudio)
		SubmitSamples(APUSampleBuffer(), APUSampleCount() >> 1);

	APUFlushSampleBuffer();
	RefreshScreen(IPPU.RenderThisFrame ? GFX.Screen : NULL, IPPU.RenderedScreenWidth, IPPU.RenderedScreenHeight, GFX.Pitch);

	if ((Settings.Chip & BS) == BS)
		BSXSaveUserData();
}

void     retro_reset     (void) { Reset(false); }
unsigned retro_get_region(void) { return Settings.PAL ? RETRO_REGION_PAL : RETRO_REGION_NTSC; }

void retro_get_system_info(struct retro_system_info* info)
{
	info->block_extract    =  false;
	info->library_name     = "ChimeraSNES2";
	info->library_version  =  VERSION;
	info->need_fullpath    =  false;
	info->valid_extensions = "bs|bsx|dx2|sfc|smc|swc|fig|gd3|gd7|st";
}

void retro_get_system_av_info(struct retro_system_av_info* info)
{
	info->geometry.base_width   = SNES_WIDTH;
	info->geometry.base_height  = SNES_HEIGHT;
	info->geometry.max_width    = MAX_SNES_WIDTH;
	info->geometry.max_height   = MAX_SNES_HEIGHT;
	info->geometry.aspect_ratio = 8.f/7.f;
	info->timing.sample_rate    = SNES_SAMPLE_RATE;
	info->timing.fps            = RefreshRate;
}

void* retro_get_memory_data(unsigned type)
{
	switch (type)
	{
		case RETRO_MEMORY_SAVE_RAM:
			return Memory->SRAM;
		case RETRO_MEMORY_RTC:
			if (Settings.Chip == S_RTC)
				return RTCData.reg;
			else if (Settings.Chip == SPC7110RTC)
				return &rtc_f9;
			else
				return NULL;
		case RETRO_MEMORY_SYSTEM_RAM:
			return Memory->RAM;
		case RETRO_MEMORY_VIDEO_RAM:
			return Memory->VRAM;
		default:
			return NULL;
	}
}

size_t retro_get_memory_size(unsigned type)
{
	switch (type)
	{
		case RETRO_MEMORY_SAVE_RAM:
			return GetSRAMSize();
		case RETRO_MEMORY_RTC:
			if (Settings.Chip == S_RTC)
				return sizeof(RTCData.reg);
			else if (Settings.Chip == SPC7110RTC)
				return sizeof(rtc_f9);
			else
				return 0;
		case RETRO_MEMORY_SYSTEM_RAM:
			return RAM_SIZE;
		case RETRO_MEMORY_VIDEO_RAM:
			return VRAM_SIZE;
		default:
			return 0;
	}
}

void   retro_set_controller_port_device(unsigned port, unsigned type) { SetDevice((uint8_t) port, (uint32_t) type); }
size_t retro_serialize_size            (void)                         { return StateSize(); }

bool retro_serialize(void* data, size_t size)
{
	if (size < StateSize())
		return false;

	StateSave((uint8_t*) data);
	return true;
}

bool retro_unserialize(const void* data, size_t size)                  { return StateLoad((const uint8_t*) data, size); }
void retro_cheat_set  (unsigned index, bool enabled, const char* code) { SetCheat(code, (uint16_t) index, enabled); }
void retro_cheat_reset(void)                                           { RemoveCheats(); }

#include "winfopen.i"

static FILE* OpenRelativeFile(const char* dir, const char* file, const char* suffix, const char* mode)
{
	if (!dir)
		return NULL;

	size_t dirLen = strlen(dir);
	size_t fileLen = strlen(file);
	size_t suffixLen = strlen(suffix);
	char* fullPath = malloc(dirLen + 1 + fileLen + suffixLen + 1);

	if (!fullPath)
		return NULL;

	char* p = fullPath;
	p += PrintStrExactPlusNul(p, dir, dirLen);
	*p++ = '/';
	p += PrintStrExactPlusNul(p, file, fileLen);
	p += PrintStrExactPlusNul(p, suffix, suffixLen);
	FILE* f = fopen(fullPath, mode);
	free(fullPath);
	return f;
}

FILE* OpenSaveFile      (const char* file, const char* mode) { return OpenRelativeFile(SaveDir,   file,    "",     mode); }
FILE* OpenAssetFile     (const char* file)                   { return OpenRelativeFile(AssetDir,  file,    "",     "rb"); }
FILE* OpenSystemFile    (const char* file)                   { return OpenRelativeFile(SystemDir, file,    "",     "rb"); }
FILE* OpenFileAtROMPath (const char* file)                   { return OpenRelativeFile(ROMDir,    file,    "",     "rb"); }
FILE* OpenROMRelatedFile(const char* suffix)                 { return OpenRelativeFile(ROMDir,    ROMFile, suffix, "rb"); }
