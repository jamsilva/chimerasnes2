#include "utils/base.h"
#include "new/input.h"

retro_environment_t   EnvironmentCall = NULL;
retro_input_state_t   ReadInput       = NULL;
retro_video_refresh_t RefreshScreen   = NULL;

static const struct retro_controller_description controller_description[] =
{
	{ "Gamepad",    DEV_JOYPAD },
	{ "Multitap",   DEV_MULTITAP },
	{ "Mouse",      DEV_MOUSE },
	{ "Justifier",  DEV_JUSTIFIER },
	{ "SuperScope", DEV_SUPERSCOPE },
	{ "MACS Rifle", DEV_MACSRIFLE }
};

static const struct retro_controller_info controller_info[] = {
	{ controller_description, 6 },
	{ controller_description, 4 },
	{ controller_description, 1 },
	{ controller_description, 1 },
	{ controller_description, 1 },
	{ controller_description, 1 },
	{ controller_description, 1 },
	{ controller_description, 1 },
	{ 0,                      0 }
};

void retro_set_input_state(retro_input_state_t cb)
{
	ReadInput = cb;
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

void retro_set_core_options() {}

void retro_set_environment(retro_environment_t cb)
{
	EnvironmentCall = cb;
	retro_set_core_options();
	EnvironmentCall(RETRO_ENVIRONMENT_SET_CONTROLLER_INFO, (void*) controller_info);
}

void retro_set_video_refresh(retro_video_refresh_t cb)
{
	RefreshScreen = cb;
}
