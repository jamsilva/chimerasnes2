#include "new/input.h"

enum
{
	GUN_TURBO_BASE = 6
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

static const uint8_t SuperScopeLUT[] =
{BIT_AT(7), /* Fire */
 BIT_AT(6), /* Cursor */
 BIT_AT(5), /* Turbo */
 BIT_AT(4), /* Pause */
 BIT_AT(4), /* Pause */
 BIT_AT(1)  /* Offscreen */};

static const uint8_t JustifierLUT[] =
{BIT_AT(7), /* Trigger */
 0,
 0,
 BIT_AT(5), /* Start */
 BIT_AT(5), /* Start */
 0};

static const uint8_t MACSRifleLUT[] =
{BIT_AT(0), /* Trigger */
 0,
 0,
 0,
 0,
 0};

static uint8_t DetectControlConfig(void)
{
	switch (DeviceTypes[0])
	{
		case DEV_MULTITAP:
			return DeviceTypes[1] == DEV_MULTITAP ? MULTI8 : MULTI5;
		case DEV_MOUSE:
			return DeviceTypes[1] == DEV_MOUSE    ? MICE   : MOUSE_PORT1;
		case DEV_SUPERSCOPE:
			return SUPERSCOPE;
		case DEV_JUSTIFIER:
			return JUSTIFIERS;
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
			return JUSTIFIERS;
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

static void ReadJoypad(uint8_t port, bool hasBitmaskSupport)
{
	uint32_t retroBits = 0;
	uint8_t i, nth = FindNthPortOfType(port, DEV_JOYPAD, DEV_MULTITAP);

	if (nth > 7)
		return;

	ControlState.turboLast[port] &= ControlState.turboMask[port];

	if (hasBitmaskSupport)
	{
		retroBits = ReadInput(nth, DEV_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_MASK);
	}
	else
	{
		for (i = RETRO_DEVICE_ID_JOYPAD_B; i <= RETRO_DEVICE_ID_JOYPAD_R; i++)
			SET_VALUE_OF_BITS(retroBits, ReadInput(nth, DEV_JOYPAD, 0, i), BIT_AT(i));
	}

	for (i = RETRO_DEVICE_ID_JOYPAD_B; i <= RETRO_DEVICE_ID_JOYPAD_R; i++)
	{
		uint16_t lutVal = JoypadLUT[i - RETRO_DEVICE_ID_JOYPAD_B];

		if (!(retroBits & BIT_AT(i)))
			ControlState.turboLast[port] &= ~lutVal;
		else if (!(ControlState.turboMask[port] & lutVal) || !ControlState.turboCounter)
			ControlState.turboLast[port] ^=  lutVal;

		SET_VALUE_OF_BITS(ControlState.joypadButtons[nth], ControlState.turboLast[port] & lutVal, lutVal);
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
		SET_VALUE_OF_BITS(ControlState.miscButtons[port], ReadInput(nth, DEV_MOUSE, 0, i), MouseLUT[i - RETRO_DEVICE_ID_MOUSE_LEFT]);
}

static void ReadGun(uint8_t port, uint32_t deviceType, const uint8_t* lut)
{
	uint8_t i, nth = FindNthPortOfType(port, deviceType, deviceType);
	ControlState.x[port] = Clamp8s(ReadInput(nth, deviceType, 0, RETRO_DEVICE_ID_LIGHTGUN_SCREEN_X));
	ControlState.y[port] = Clamp8s(ReadInput(nth, deviceType, 0, RETRO_DEVICE_ID_LIGHTGUN_SCREEN_Y));

	if (nth > 7)
		return;

	ControlState.turboLast[GUN_TURBO_BASE + port] &= ControlState.turboMask[GUN_TURBO_BASE + port];

	for (i = RETRO_DEVICE_ID_LIGHTGUN_TRIGGER; i <= RETRO_DEVICE_ID_LIGHTGUN_SELECT; i++)
	{
		uint16_t lutVal = lut[i - RETRO_DEVICE_ID_LIGHTGUN_TRIGGER] >> port;

		if (!ReadInput(nth, deviceType, 0, i))
			ControlState.turboLast[GUN_TURBO_BASE + port] &= ~lutVal;
		else if (!(ControlState.turboMask[GUN_TURBO_BASE + port] & lutVal) || !ControlState.turboCounter)
			ControlState.turboLast[GUN_TURBO_BASE + port] ^=  lutVal;

		SET_VALUE_OF_BITS(ControlState.miscButtons[0], ControlState.turboLast[GUN_TURBO_BASE + port] & lutVal, lutVal);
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

	if (port > 2)
		return;

	PendingControlConfig = DetectControlConfig();
}

void ProcessInput(bool hasBitmaskSupport)
{
	uint8_t i;
	bool turboWasPressed, turboIsPressed;

	if (!ReadInput)
		return;

	ControlState.turboMax = 1;

	switch (ControlConfig)
	{
		case JOYPAD:
			ReadJoypad(0, hasBitmaskSupport);
			break;
		case JOYPADS:
			for (i = 0; i < 2; i++)
				ReadJoypad(i, hasBitmaskSupport);

			break;
		case MULTI5:
			for (i = 0; i < 5; i++)
				ReadJoypad(i, hasBitmaskSupport);

			break;
		case MULTI8:
			for (i = 0; i < 8; i++)
				ReadJoypad(i, hasBitmaskSupport);

			break;
		case MOUSE_PORT1:
		case MOUSE_PORT2:
			ReadJoypad(0, hasBitmaskSupport);
			ReadMouse(0);
			break;
		case MICE:
			for (i = 0; i < 2; i++)
				ReadMouse(i);

			break;
		case JUSTIFIERS:
			ReadJoypad(0, hasBitmaskSupport);

			for (i = 0; i < 2; i++)
				ReadGun(i, DEV_JUSTIFIER, JustifierLUT);

			break;
		case SUPERSCOPE:
			ReadJoypad(0, hasBitmaskSupport);
			turboWasPressed = !!(ControlState.miscButtons[0] & SuperScopeLUT[2]);
			ReadGun(0, DEV_SUPERSCOPE, SuperScopeLUT);
			turboIsPressed  = !!(ControlState.miscButtons[0] & SuperScopeLUT[2]);

			if (!turboWasPressed && turboIsPressed)
				ControlState.turboMask[GUN_TURBO_BASE] ^= SuperScopeLUT[0];

			break;
		case MACSRIFLE:
			ReadJoypad(0, hasBitmaskSupport);
			ReadGun(0, DEV_MACSRIFLE,  MACSRifleLUT);
			break;
	}

	ControlState.turboCounter = (ControlState.turboCounter + 1) % (ControlState.turboMax + 1);
}
