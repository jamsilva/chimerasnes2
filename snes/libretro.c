#include "utils/base.h"
#include "new/input.h"
#include "new/libretro.h"
#include "new/config.h"

#include "apu.h"
#include "memmap.h"
#include "ppu.h"
#include "gfx.h"
#include "cpuexec.h"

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
{
	JOYPAD_BUTTON_LIST   (0),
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
	{0, 0, 0, 0, NULL}
};

retro_audio_sample_t  AddSample       = NULL;
retro_environment_t   EnvironmentCall = NULL;
retro_input_state_t   ReadInput       = NULL;
retro_input_poll_t    CheckInput      = NULL;
retro_video_refresh_t RefreshScreen   = NULL;

void retro_set_audio_sample      (retro_audio_sample_t cb)       { AddSample       = cb; }
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { (void)            cb; }
void retro_set_environment       (retro_environment_t cb)        { EnvironmentCall = cb; }
void retro_set_input_poll        (retro_input_poll_t cb)         { CheckInput      = cb; }
void retro_set_input_state       (retro_input_state_t cb)        { ReadInput       = cb; }
void retro_set_video_refresh     (retro_video_refresh_t cb)      { RefreshScreen   = cb; }

static inline double refresh_rate()
{
	return Settings.PAL ?
		(PAL_MASTER_CLOCK  / (double) (SNES_CYCLES_PER_SCANLINE * SNES_MAX_PAL_VCOUNTER)) :
		(NTSC_MASTER_CLOCK / (double) (SNES_CYCLES_PER_SCANLINE * SNES_MAX_NTSC_VCOUNTER));
}

void retro_set_controller_port_device(unsigned port, unsigned type)
{
	SetDevice((uint8_t) port, (uint32_t) type);
}

void retro_get_system_info(struct retro_system_info* info)
{
	info->block_extract    = false;
	info->library_name     = "ChimeraSNES";
	info->library_version  = "2";
	info->need_fullpath    = false;
	info->valid_extensions = "bs|bsx|dx2|sfc|smc|swc|fig|gd3|gd7|st";
}

void set_core_options() {}

void AutoSaveSRAM(void) {}

bool retro_load_game(const struct retro_game_info* game)
{
	char info_buf[256];
	struct retro_message msg;

	if (!LoadROM(game->data, game->size, info_buf))
		return false;

	msg.frames = refresh_rate() * 2;
	msg.msg    = info_buf;
	EnvironmentCall(RETRO_ENVIRONMENT_SET_MESSAGE, (void*) &msg);
	return true;
}

void retro_run(void)
{
	CheckInput();
	ProcessInput();
	CPUMainLoop();
}

void SyncSpeed()
{
	IPPU.RenderThisFrame = true;
}

void retro_init(void)
{
	set_core_options();
	EnvironmentCall(RETRO_ENVIRONMENT_SET_CONTROLLER_INFO,   controller_info);
	EnvironmentCall(RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS, input_description);
	LoadSettings();
	Settings.APUEnabled    = true;
	Settings.ApplyCheats   = false;


	const uint32_t safety = 32;
	GFX.Screen     = (uint8_t*) malloc(safety +  EXT_PITCH       * EXT_HEIGHT) + safety;
	GFX.SubScreen  = (uint8_t*) malloc(safety +  EXT_PITCH       * EXT_HEIGHT) + safety;
	GFX.ZBuffer    = (uint8_t*) malloc(safety + (EXT_PITCH >> 1) * EXT_HEIGHT) + safety;
	GFX.SubZBuffer = (uint8_t*) malloc(safety + (EXT_PITCH >> 1) * EXT_HEIGHT) + safety;
	GFX.Pitch      = EXT_PITCH;

	enum retro_pixel_format rgb565 = RETRO_PIXEL_FORMAT_RGB565;
	EnvironmentCall(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &rgb565);

	if (!InitMemory() || !InitAPU())
		;

	if (!GraphicsInit())
		;

	InitSound(4, true, 0);
}

unsigned retro_api_version(void)
{
	return RETRO_API_VERSION;
}







void* retro_get_memory_data(unsigned type)
{
	return NULL;
}

size_t retro_get_memory_size(unsigned type)
{
	return 0;
}

void retro_get_system_av_info(struct retro_system_av_info* info)
{
	info->geometry.base_width   = SNES_WIDTH;
	info->geometry.base_height  = PPU.ScreenHeight;
	info->geometry.max_width    = MAX_SNES_WIDTH;
	info->geometry.max_height   = MAX_SNES_HEIGHT;
	info->geometry.aspect_ratio = SNES_WIDTH / PPU.ScreenHeight;
	info->timing.sample_rate    = 32040.0;
	info->timing.fps            = refresh_rate();
}

void retro_deinit(void)
{
}

void retro_reset(void)
{
	Reset(false);
}

size_t retro_serialize_size(void)
{
	return 0;
}

bool retro_serialize(void* data, size_t size)
{
	return false;
}

bool retro_unserialize(const void* data, size_t size)
{
	return false;
}

void retro_cheat_reset(void)
{
}

void retro_cheat_set(unsigned index, bool enabled, const char* code)
{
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
