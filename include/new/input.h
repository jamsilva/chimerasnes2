#pragma once

#include "utils/base.h"

#include "libretro.h"

enum
{
	JOYPAD,
	JOYPADS,
	MULTI5,
	MULTI8,
	MOUSE_PORT1,
	MOUSE_PORT2,
	MICE,
	SUPERSCOPE,
	JUSTIFIER,
	JUSTIFIERS,
	MACSRIFLE
};

enum
{
	DEV_NONE       = RETRO_DEVICE_NONE,
	DEV_JOYPAD     = RETRO_DEVICE_JOYPAD,
	DEV_MOUSE      = RETRO_DEVICE_MOUSE,
	DEV_MULTITAP   = RETRO_DEVICE_SUBCLASS(RETRO_DEVICE_JOYPAD,   0),
	DEV_SUPERSCOPE = RETRO_DEVICE_SUBCLASS(RETRO_DEVICE_LIGHTGUN, 0),
	DEV_JUSTIFIER  = RETRO_DEVICE_SUBCLASS(RETRO_DEVICE_LIGHTGUN, 1),
	DEV_MACSRIFLE  = RETRO_DEVICE_SUBCLASS(RETRO_DEVICE_LIGHTGUN, 2)
};

enum
{
	CROSSHAIR_TRANSPARENT,
	CROSSHAIR_BLACK,
	CROSSHAIR_DARK_GRAY,
	CROSSHAIR_GRAY,
	CROSSHAIR_LIGHT_GRAY,
	CROSSHAIR_WHITE,
	CROSSHAIR_RED,
	CROSSHAIR_ORANGE,
	CROSSHAIR_YELLOW,
	CROSSHAIR_GREEN,
	CROSSHAIR_CYAN,
	CROSSHAIR_SKY,
	CROSSHAIR_BLUE,
	CROSSHAIR_VIOLET,
	CROSSHAIR_MAGENTA,
	CROSSHAIR_PURPLE
};

typedef struct
{
	BITS(5, index);
	BITS(4, fgColor);
	BITS(4, bgColor);
} SCrosshairInfo;

typedef struct
{
	BIT(           latch);
	BITS(3,        turboCounter);
	BITS(3,        turboMax);
	uint8_t        miscButtons[2];
	uint8_t        readIndex[2][2];
	int16_t        x[2];
	int16_t        y[2];
	uint16_t       joypadButtons[8];
	uint16_t       turboMask[8];
	uint16_t       turboLast[8];
	SCrosshairInfo crosshairs[4];
} SControlState;

extern SControlState ControlState;
extern uint8_t ControlConfig;
extern uint8_t PendingControlConfig;
extern retro_input_state_t ReadInput;

/* input.c */
void SetDevice   (uint8_t port, uint32_t type);
void ProcessInput(void);

/* update.c */
void    SetJoypadLatch(bool latch);
void    ControlEOF    (void);
void    DoAutoJoypad  (void);
uint8_t ReadJOYSERn   (uint8_t n);
void    ControlsReset (bool full);

/* crosshairs.c */
void DrawCrosshair(SCrosshairInfo* crosshair, int16_t x, int16_t y);
