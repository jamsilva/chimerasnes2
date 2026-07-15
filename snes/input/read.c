#include "new/input.h"

#include "new/config.h"

#include "chisnes.h"

enum
{
	GUN_TURBO_BASE = 6,
	INPUT_OFFSET   = 0x8000,
};

static uint32_t DeviceTypes[8] =
{DEV_JOYPAD, DEV_NONE, DEV_NONE, DEV_NONE,
 DEV_NONE,   DEV_NONE, DEV_NONE, DEV_NONE};

static const uint16_t JoypadLUT[] =
{BIT_AT(15), /* B */
 BIT_AT(14), /* Y */
 BIT_AT(13), /* Select */
 BIT_AT(12), /* Start */
 BIT_AT(11), /* Up */
 BIT_AT(10), /* Down */
 BIT_AT( 9), /* Left */
 BIT_AT( 8), /* Right */
 BIT_AT( 7), /* A */
 BIT_AT( 6), /* X */
 BIT_AT( 5), /* L */
 BIT_AT( 4)  /* R */};

static const uint8_t MouseLUT[] =
{BIT_AT(6), /* Left mouse button */
 BIT_AT(7)  /* Right mouse button */};

static int GunButtons[] =
{RETRO_DEVICE_ID_JOYPAD_B,      /* Fire/Trigger */
 RETRO_DEVICE_ID_JOYPAD_Y,      /* Cursor */
 RETRO_DEVICE_ID_JOYPAD_SELECT, /* Turbo toggle */
 RETRO_DEVICE_ID_JOYPAD_START,  /* Pause */
 RETRO_DEVICE_ID_JOYPAD_X       /* Offscreen */};

static const uint8_t SuperScopeLUT[] =
{BIT_AT(7),
 BIT_AT(6),
 BIT_AT(5),
 BIT_AT(4),
 BIT_AT(1)};

static const uint8_t JustifierLUT[] =
{BIT_AT(7),
 0,
 0,
 BIT_AT(5),
 0};

static const uint8_t MACSRifleLUT[] =
{BIT_AT(0),
 0,
 0,
 0,
 0};

static uint8_t DetectControlConfig(void)
{
	switch (DeviceTypes[0])
	{
		case DEV_MULTITAP:
			return DeviceTypes[1] == DEV_MULTITAP  ? MULTI8     : MULTI5;
		case DEV_MOUSE:
			return DeviceTypes[1] == DEV_MOUSE     ? MICE       : MOUSE_PORT1;
		case DEV_SUPERSCOPE:
			return SUPERSCOPE;
		case DEV_JUSTIFIER:
			return DeviceTypes[1] == DEV_JUSTIFIER ? JUSTIFIERS : JUSTIFIER;
		case DEV_MACSRIFLE:
			return MACSRIFLE;
		default:
			break;
	}

	switch (DeviceTypes[1])
	{
		case DEV_MULTITAP:
			return MULTI5;
		case DEV_MOUSE:
			return MOUSE_PORT2;
		case DEV_JUSTIFIER:
			return JUSTIFIER;
		case DEV_JOYPAD:
			return JOYPADS;
		case DEV_NONE:
			return JOYPAD;
		case DEV_SUPERSCOPE:
		case DEV_MACSRIFLE: /* these are unreachable */
			break;
	}

	return JOYPAD;
}

static uint8_t FindNthPortOfType(uint8_t port, uint32_t type1, uint32_t type2)
{
	uint8_t nth, left = port + 1;

	for (nth = 0; nth < 8; nth++)
	{
		if (DeviceTypes[nth] != type1 && DeviceTypes[nth] != type2)
			continue;

		if (--left == 0)
			break;
	}

	return nth;
}

static void ReadJoypad(uint8_t port)
{
	uint32_t retroBits = 0;
	uint8_t i, nth = FindNthPortOfType(port, DEV_JOYPAD, DEV_MULTITAP);

	if (nth > 7)
		return;

	ControlState.turboLast[port] &= ControlState.turboMask[port];

	if (Settings.JoypadSupportsBitmask)
	{
		retroBits = ReadInput(nth, DEV_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_MASK);
	}
	else
	{
		for (i = RETRO_DEVICE_ID_JOYPAD_B; i <= RETRO_DEVICE_ID_JOYPAD_R; i++)
			ASSIGN_BIT(retroBits, ReadInput(nth, DEV_JOYPAD, 0, i), BIT_AT(i));
	}

	for (i = RETRO_DEVICE_ID_JOYPAD_B; i <= RETRO_DEVICE_ID_JOYPAD_R; i++)
	{
		uint16_t lutVal = JoypadLUT[i - RETRO_DEVICE_ID_JOYPAD_B];

		if (!(retroBits & BIT_AT(i)))
			ControlState.turboLast[port] &= ~lutVal;
		else if (!(ControlState.turboMask[port] & lutVal) || !ControlState.turboCounter)
			ControlState.turboLast[port] ^=  lutVal;

		ASSIGN_BIT(ControlState.joypadButtons[nth], ControlState.turboLast[port] & lutVal, lutVal);
	}
}

static void ReadMouse(uint8_t port)
{
	uint8_t i, nth = FindNthPortOfType(port, DEV_MOUSE, DEV_MOUSE);
	int8_t x = Clamp8s(ReadInput(nth, DEV_MOUSE, 0, RETRO_DEVICE_ID_MOUSE_X));
	int8_t y = Clamp8s(ReadInput(nth, DEV_MOUSE, 0, RETRO_DEVICE_ID_MOUSE_Y));
	ControlState.x[port] = (x >= 0) ? x : (0x80 | -x); /* Convert to 1's complement */
	ControlState.y[port] = (y >= 0) ? y : (0x80 | -y); /* Convert to 1's complement */

	if (nth > 7)
		return;

	for (i = RETRO_DEVICE_ID_MOUSE_LEFT; i <= RETRO_DEVICE_ID_MOUSE_RIGHT; i++)
		ASSIGN_BIT(ControlState.miscButtons[port], ReadInput(nth, DEV_MOUSE, 0, i), MouseLUT[i - RETRO_DEVICE_ID_MOUSE_LEFT]);
}

static void ReadGun(uint8_t port, uint32_t deviceType, const uint8_t* lut)
{
	uint8_t i, nth = FindNthPortOfType(port, deviceType, deviceType);
	int32_t x_raw = ReadInput(nth, deviceType, 0, RETRO_DEVICE_ID_LIGHTGUN_SCREEN_X) + INPUT_OFFSET;
	int32_t y_raw = ReadInput(nth, deviceType, 0, RETRO_DEVICE_ID_LIGHTGUN_SCREEN_Y) + INPUT_OFFSET;
	/* The term inside Max32s is an optimized form of x_raw * SNES_WIDTH / (2 * INPUT_OFFSET) */
	ControlState.x[port] = (int16_t) Min32s(SNES_WIDTH  - 1, Max32s(0,  x_raw >> 8));
	/* The term inside Max32s is an optimized form of y_raw * SNES_HEIGHT / (2 * INPUT_OFFSET) */
	ControlState.y[port] = (int16_t) Min32s(SNES_HEIGHT - 1, Max32s(0, (y_raw << 3) - y_raw) >> 11);

	if (nth > 7)
		return;

	ControlState.turboLast[GUN_TURBO_BASE + port] &= ControlState.turboMask[GUN_TURBO_BASE + port];

	for (i = 0; i < sizeof(GunButtons) / sizeof(GunButtons[0]); i++)
	{
		uint16_t lutVal = lut[i] >> port;

		if (!ReadInput(nth, DEV_JOYPAD, 0, GunButtons[i]))
			ControlState.turboLast[GUN_TURBO_BASE + port] &= ~lutVal;
		else if (!(ControlState.turboMask[GUN_TURBO_BASE + port] & lutVal) || !ControlState.turboCounter)
			ControlState.turboLast[GUN_TURBO_BASE + port] ^=  lutVal;

		ASSIGN_BIT(ControlState.miscButtons[0], ControlState.turboLast[GUN_TURBO_BASE + port] & lutVal, lutVal);
	}
}

void SetDevice(uint8_t port, uint32_t type)
{
	if (port > 7)
		return;

	if (DeviceTypes[port] == type)
		return;

	DeviceTypes[port] = type;
	ControlState.turboMask[port] = 0;
	ControlState.turboLast[port] = 0;

	if (port > 2)
		return;

	PendingControlConfig = DetectControlConfig();
}

void ProcessInput(void)
{
	uint8_t i, j = 2;
	bool turboWasPressed, turboIsPressed;

	if (!ReadInput)
		return;

	ControlState.turboMax = 1;

	switch (ControlConfig)
	{
		case JOYPAD:
			j = 1;
			fallthrough();
		case JOYPADS:
			for (i = 0; i < j; i++)
				ReadJoypad(i);

			break;
		case MULTI5:
			for (i = 0; i < 5; i++)
				ReadJoypad(i);

			break;
		case MULTI8:
			for (i = 0; i < 8; i++)
				ReadJoypad(i);

			break;
		case MOUSE_PORT1:
		case MOUSE_PORT2:
			ReadJoypad(0);
			ReadMouse(0);
			break;
		case MICE:
			for (i = 0; i < 2; i++)
				ReadMouse(i);

			break;
		case JUSTIFIER:
			j = 1;
			fallthrough();
		case JUSTIFIERS:
			ReadJoypad(0);

			for (i = 0; i < j; i++)
				ReadGun(i, DEV_JUSTIFIER, JustifierLUT);

			break;
		case SUPERSCOPE:
			ReadJoypad(0);
			turboWasPressed = !!(ControlState.miscButtons[0] & SuperScopeLUT[2]);
			ReadGun(0, DEV_SUPERSCOPE, SuperScopeLUT);
			turboIsPressed  = !!(ControlState.miscButtons[0] & SuperScopeLUT[2]);

			if (!turboWasPressed && turboIsPressed)
				ControlState.turboMask[GUN_TURBO_BASE] ^= SuperScopeLUT[0];

			break;
		case MACSRIFLE:
			ReadJoypad(0);
			ReadGun(0, DEV_MACSRIFLE,  MACSRifleLUT);
			break;
	}

	ControlState.turboCounter = (ControlState.turboCounter + 1) % (ControlState.turboMax + 1);
}
