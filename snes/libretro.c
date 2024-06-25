#include "utils/base.h"
#include "new/input.h"

retro_input_state_t ReadInput = NULL;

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
	if (port < 8)
		SetDevice((uint8_t) port, (uint32_t) type);
}
