#include "utils/state.h"

#include "new/apu.h"
#include "new/input.h"
#include "new/config.h"

#include "bsx.h"
#include "cheats.h"
#include "cpuexec.h"
#include "gfx.h"
#include "libretro.h"
#include "memmap.h"
#include "ppu.h"
#include "spc7110.h"
#include "srtc.h"

#ifndef GIT_VERSION
	#define GIT_VERSION ""
#endif

enum
{
#ifdef _WIN32
	SEPARATOR = '\\'
#else
	SEPARATOR = '/'
#endif
};

static struct retro_controller_description controller_description[] =
{{ "Gamepad",    DEV_JOYPAD     },
 { "Multitap",   DEV_MULTITAP   },
 { "Mouse",      DEV_MOUSE      },
 { "Justifier",  DEV_JUSTIFIER  },
 { "SuperScope", DEV_SUPERSCOPE },
 { "MACS Rifle", DEV_MACSRIFLE  }};

static struct retro_controller_info controller_info[] =
{{ controller_description, 6 },
 { controller_description, 4 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { controller_description, 1 },
 { 0,                      0 }};

#define INPUT(index, type, button, desc) \
	{index, DEV_##type, 0, RETRO_DEVICE_ID_##button, desc}

#define JOYPAD_BUTTON_LIST(index)                       \
	INPUT(index, JOYPAD, JOYPAD_UP,     "D-Pad Up"),    \
	INPUT(index, JOYPAD, JOYPAD_DOWN,   "D-Pad Down"),  \
	INPUT(index, JOYPAD, JOYPAD_LEFT,   "D-Pad Left"),  \
	INPUT(index, JOYPAD, JOYPAD_RIGHT,  "D-Pad Right"), \
	INPUT(index, JOYPAD, JOYPAD_A,      "A"),           \
	INPUT(index, JOYPAD, JOYPAD_B,      "B"),           \
	INPUT(index, JOYPAD, JOYPAD_X,      "X"),           \
	INPUT(index, JOYPAD, JOYPAD_Y,      "Y"),           \
	INPUT(index, JOYPAD, JOYPAD_L,      "L"),           \
	INPUT(index, JOYPAD, JOYPAD_R,      "R"),           \
	INPUT(index, JOYPAD, JOYPAD_SELECT, "Select"),      \
	INPUT(index, JOYPAD, JOYPAD_START,  "Start")

#define MOUSE_BUTTON_LIST(index)                                   \
	INPUT(index, MOUSE, MOUSE_X,     "Horizontal Mouse Movement"), \
	INPUT(index, MOUSE, MOUSE_Y,     "Vertical Mouse Movement"),   \
	INPUT(index, MOUSE, MOUSE_LEFT,  "Left Mouse Button"),         \
	INPUT(index, MOUSE, MOUSE_RIGHT, "Right Mouse Button")

#define JUSTIFIER_BUTTON_LIST(index)                    \
	INPUT(index, JUSTIFIER, LIGHTGUN_TRIGGER, "Fire"),  \
	INPUT(index, JUSTIFIER, LIGHTGUN_PAUSE,   "Start"), \
	INPUT(index, JUSTIFIER, LIGHTGUN_START,   "Start")

static struct retro_input_descriptor input_description[] =
{JOYPAD_BUTTON_LIST   (0),
 JOYPAD_BUTTON_LIST   (1),
 JOYPAD_BUTTON_LIST   (2),
 JOYPAD_BUTTON_LIST   (3),
 JOYPAD_BUTTON_LIST   (4),
 JOYPAD_BUTTON_LIST   (5),
 JOYPAD_BUTTON_LIST   (6),
 JOYPAD_BUTTON_LIST   (7),
 MOUSE_BUTTON_LIST    (0),
 MOUSE_BUTTON_LIST    (1),
 JUSTIFIER_BUTTON_LIST(0),
 JUSTIFIER_BUTTON_LIST(1),
 INPUT(0, MACSRIFLE,  LIGHTGUN_TRIGGER, "Fire"),
 INPUT(0, SUPERSCOPE, LIGHTGUN_TRIGGER, "Fire"),
 INPUT(0, SUPERSCOPE, LIGHTGUN_AUX_A,   "Cursor"),
 INPUT(0, SUPERSCOPE, LIGHTGUN_AUX_B,   "Turbo"),
 INPUT(0, SUPERSCOPE, LIGHTGUN_PAUSE,   "Pause"),
 INPUT(0, SUPERSCOPE, LIGHTGUN_START,   "Pause"),
 INPUT(0, SUPERSCOPE, LIGHTGUN_SELECT,  "Offscreen"),
 {0, 0, 0, 0, NULL}};

retro_audio_sample_batch_t AddSamples      = NULL;
retro_input_state_t        ReadInput       = NULL;
retro_video_refresh_t      RefreshScreen   = NULL;
static retro_input_poll_t  CheckInput      = NULL;
static retro_environment_t EnvironmentCall = NULL;

static char* ROMPathStorage  = NULL;
static char* ROMDir          = NULL;
static char* ROMFile         = NULL;

void retro_set_audio_sample      (retro_audio_sample_t cb)       { (void)            cb; }
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { AddSamples      = cb; }
void retro_set_environment       (retro_environment_t cb)        { EnvironmentCall = cb; }
void retro_set_input_poll        (retro_input_poll_t cb)         { CheckInput      = cb; }
void retro_set_input_state       (retro_input_state_t cb)        { ReadInput       = cb; }
void retro_set_video_refresh     (retro_video_refresh_t cb)      { RefreshScreen   = cb; }

static inline double refresh_rate(void)
{
	return Settings.PAL ? 50.006977968 : 60.09881389744051;
}

void retro_set_controller_port_device(unsigned port, unsigned type)
{
	SetDevice((uint8_t) port, (uint32_t) type);
}

void retro_get_system_info(struct retro_system_info* info)
{
	info->block_extract    =  false;
	info->library_name     = "ChimeraSNES2";
	info->library_version  =  GIT_VERSION;
	info->need_fullpath    =  false;
	info->valid_extensions = "bs|bsx|dx2|sfc|smc|swc|fig|gd3|gd7|st";
}

void set_core_options(void) {}

static void TrimAndSaveROMFile(const char* path)
{
	char* namePtr;
	ROMPathStorage = realloc(ROMPathStorage, strlen(path) + 1); /* Duplicate the path */
	strcpy(ROMPathStorage, path);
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
}

bool retro_load_game(const struct retro_game_info* game)
{
	char info_buf[256];
	struct retro_message msg;
	TrimAndSaveROMFile(game->path);

	if (!LoadROM(game->data, game->size, info_buf))
		return false;

	msg.frames = refresh_rate() * 2;
	msg.msg    = info_buf;
	printf("%s", info_buf);
	EnvironmentCall(RETRO_ENVIRONMENT_SET_MESSAGE, (void*) &msg);
	return true;
}

void retro_run(void)
{
	CheckInput();
	ProcessInput();
	CPUMainLoop();
	MixSamples();

	if ((Settings.Chip & BS) == BS)
		BSXSaveUserData();
}

void retro_init(void)
{
	enum retro_pixel_format rgb565 = RETRO_PIXEL_FORMAT_RGB565;
	set_core_options();
	EnvironmentCall(RETRO_ENVIRONMENT_SET_CONTROLLER_INFO,   controller_info);
	EnvironmentCall(RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS, input_description);
	EnvironmentCall(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT,      &rgb565);
	StateInit();
}

unsigned retro_api_version(void)
{
	return RETRO_API_VERSION;
}

void* retro_get_memory_data(unsigned type)
{
	switch(type)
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
	switch(type)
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

void retro_get_system_av_info(struct retro_system_av_info* info)
{
	info->geometry.base_width   = SNES_WIDTH;
	info->geometry.base_height  = SNES_HEIGHT;
	info->geometry.max_width    = MAX_SNES_WIDTH;
	info->geometry.max_height   = MAX_SNES_HEIGHT;
	info->geometry.aspect_ratio = SNES_WIDTH / PPU.ScreenHeight;
	info->timing.sample_rate    = 32040.0;
	info->timing.fps            = refresh_rate();
}

void retro_deinit(void)
{
	StateDeinit();
	free(ROMPathStorage);
	ROMPathStorage = NULL;
}

void retro_reset(void)
{
	Reset(false);
}

size_t retro_serialize_size(void)
{
	return StateSize();
}

bool retro_serialize(void* data, size_t size)
{
	StateSave((uint8_t*) data);
	return true;
}

bool retro_unserialize(const void* data, size_t size)
{
	return StateLoad((uint8_t*) data, size);
}

void retro_cheat_reset(void)
{
	RemoveCheats();
}

void retro_cheat_set(unsigned index, bool enabled, const char* code)
{
	SetCheat(code, (uint16_t) index, enabled);
}

bool retro_load_game_special(unsigned game_type, const struct retro_game_info* info, size_t num_info)
{
	return false;
}

void retro_unload_game(void)
{
}

unsigned retro_get_region(void)
{
	return Settings.PAL ? RETRO_REGION_PAL : RETRO_REGION_NTSC;
}

static FILE* OpenAllocatedPathFile(char* fullPath, const char* mode)
{
	FILE* f;

	if (!fullPath)
		return NULL;

	f = fopen(fullPath, mode);
	free(fullPath);
	return f;
}

static FILE* OpenRelativeFile(int type, const char* file, const char* mode)
{
	char* fullPath;
	const char* dir = NULL;

	if (!EnvironmentCall(type, &dir) || !dir)
		return NULL;

	fullPath = malloc(strlen(dir) + 1 + strlen(file) + 1);

	if (fullPath)
		sprintf(fullPath, "%s%c%s", dir, SEPARATOR, file);

	return OpenAllocatedPathFile(fullPath, mode);
}

FILE* OpenSaveFile(const char* file, const char* mode)
{
	return OpenRelativeFile(RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY,   file, mode);
}

FILE* OpenSystemFile(const char* file)
{
	return OpenRelativeFile(RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY, file, "rb");
}

FILE* OpenFileAtROMPath(const char* file)
{
	char* fullPath = malloc(strlen(ROMDir) + 1 + strlen(file) + 1);

	if (fullPath)
		sprintf(fullPath, "%s%c%s", ROMDir, SEPARATOR, file);

	return OpenAllocatedPathFile(fullPath, "rb");
}

FILE* OpenROMRelatedFile(const char* suffix)
{
	char* fullPath = malloc(strlen(ROMDir) + 1 + strlen(ROMFile) + strlen(suffix) + 1);

	if (fullPath)
		sprintf(fullPath, "%s%c%s%s", ROMDir, SEPARATOR, ROMFile, suffix);

	return OpenAllocatedPathFile(fullPath, "rb");
}
