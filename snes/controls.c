#include "utils/base.h"

#include "chisnes.h"
#include "memmap.h"
#include "apu.h" //uosnes
#include "controls.h"
#include "controls2.h"
#include "display.h"
#include "ppu.h"
#include "new/config.h"
#include "cpuexec.h"

enum
{
	NONE,
	MP5,
	JOYPAD0,
	JOYPAD1,
	JOYPAD2,
	JOYPAD3,
	JOYPAD4,
	JOYPAD5,
	JOYPAD6,
	JOYPAD7,
	MOUSE0,
	MOUSE1,
	SUPERSCOPE,
	ONE_JUSTIFIER,
	TWO_JUSTIFIERS,
	MACSRIFLE
};

enum
{
	SUPERSCOPE_FIRE      = 0x80,
	SUPERSCOPE_CURSOR    = 0x40,
	SUPERSCOPE_TURBO     = 0x20,
	SUPERSCOPE_PAUSE     = 0x10,
	SUPERSCOPE_OFFSCREEN = 0x02,

	JUSTIFIER_TRIGGER = 0x80,
	JUSTIFIER_START   = 0x20,
	JUSTIFIER_SELECT  = 0x08,

	MACSRIFLE_TRIGGER = 0x01
};

static inline uint8_t FlagIOBit(uint8_t n)
{
	return Memory->FillRAM[0x4213] & (n ? 0x80 : 0x40);
}

bool pad_read = false;
bool pad_read_last = false;
uint8_t read_idx[2 /* ports */][2 /* per port */];

static struct
{
	uint8_t  turbo_ct;
	uint16_t buttons;
	uint16_t turbos;
	uint16_t toggleturbo;
	uint16_t togglestick;
} joypad[8];

static struct
{
	uint8_t buttons;
	uint8_t delta_x;
	uint8_t delta_y;
	int16_t old_x;
	int16_t old_y;
	int16_t cur_x;
	int16_t cur_y;
} mouse[2];

static struct
{
	uint8_t phys_buttons;
	uint8_t next_buttons;
	uint8_t read_buttons;
	int16_t x;
	int16_t y;
} superscope;

static struct
{
	bool    offscreen[2];
	uint8_t buttons;
	int16_t x[2];
	int16_t y[2];
} justifier;

static struct
{
	uint8_t buttons;
	int16_t x;
	int16_t y;
} macsrifle;

static struct
{
	int8_t pads[4];
} mp5[2];

static command_t keymap[SNES_CONTROLS_SIZE];
static uint8_t   turbo_time;
static bool      FLAG_LATCH        = false;
static int8_t    curcontrollers[2] = { NONE,    NONE };
static int8_t    newcontrollers[2] = { JOYPAD0, NONE };

static void DoGunLatch(int32_t x, int32_t y)
{
	x += 40;

	if (x > 295)
		x = 295;
	else if (x < 40)
		x = 40;

	if (y > PPU.ScreenHeight - 1)
		y = PPU.ScreenHeight - 1;
	else if (y < 0)
		y = 0;

	PPU.GunVLatch = (uint16_t) (y + 1);
	PPU.GunHLatch = (uint16_t)  x;
}

static void DoMACSRifleLatch(int32_t x, int32_t y)
{
	PPU.GunVLatch = (uint16_t) (y + 42);
	PPU.GunHLatch = (uint16_t) (x + 76);
}

void ControlsReset(bool full)
{
	memset(read_idx, 0, sizeof(read_idx));
	FLAG_LATCH = false;

	if (!full)
		return;

	mouse[0].buttons  &= ~0x30;
	mouse[1].buttons  &= ~0x30;
	justifier.buttons &= ~JUSTIFIER_SELECT;
	macsrifle.buttons  =  0;
}

void UnmapAllControls(void)
{
	int8_t i;
	ControlsReset(true);
	memset(keymap,      0, sizeof(keymap));
	memset(joypad,      0, sizeof(joypad));
	memset(mouse,       0, sizeof(mouse));
	memset(&superscope, 0, sizeof(superscope));
	memset(&justifier,  0, sizeof(justifier));
	memset(&macsrifle,  0, sizeof(macsrifle));
	memset(mp5,         0, sizeof(mp5));

	for (i = 0; i < 2; i++)
		mouse[i].buttons = 1;

	turbo_time = 1;
}

void SetController(uint8_t port, int8_t controller, int8_t id1, int8_t id2, int8_t id3, int8_t id4)
{
	switch (controller)
	{
		case CTL_MP5:
			newcontrollers[port] = MP5;
			mp5[port].pads[0] = (id1 < 0) ? NONE : JOYPAD0 + id1;
			mp5[port].pads[1] = (id2 < 0) ? NONE : JOYPAD0 + id2;
			mp5[port].pads[2] = (id3 < 0) ? NONE : JOYPAD0 + id3;
			mp5[port].pads[3] = (id4 < 0) ? NONE : JOYPAD0 + id4;
			return;
		case CTL_JOYPAD:
			newcontrollers[port] = JOYPAD0 + id1;
			return;
		case CTL_MOUSE:
			newcontrollers[port] = MOUSE0 + id1;
			return;
		case CTL_SUPERSCOPE:
			newcontrollers[port] = SUPERSCOPE;
			return;
		case CTL_JUSTIFIER:
			newcontrollers[port] = ONE_JUSTIFIER + id1;
			return;
		case CTL_MACSRIFLE:
			newcontrollers[port] = MACSRIFLE;
			return;
		default:
			newcontrollers[port] = NONE;
			return;
	}
}

void GetController(uint8_t port, int8_t* controller, int8_t* id1, int8_t* id2, int8_t* id3, int8_t* id4)
{
	int8_t i = newcontrollers[port];
	*controller = CTL_NONE;
	*id1 = *id2 = *id3 = *id4 = -1;

	switch (i)
	{
		case MP5:
			*controller = CTL_MP5;
			*id1 = (mp5[port].pads[0] == NONE) ? -1 : mp5[port].pads[0] - JOYPAD0;
			*id2 = (mp5[port].pads[1] == NONE) ? -1 : mp5[port].pads[1] - JOYPAD0;
			*id3 = (mp5[port].pads[2] == NONE) ? -1 : mp5[port].pads[2] - JOYPAD0;
			*id4 = (mp5[port].pads[3] == NONE) ? -1 : mp5[port].pads[3] - JOYPAD0;
			return;
		case JOYPAD0:
		case JOYPAD1:
		case JOYPAD2:
		case JOYPAD3:
		case JOYPAD4:
		case JOYPAD5:
		case JOYPAD6:
		case JOYPAD7:
			*controller = CTL_JOYPAD;
			*id1 = i - JOYPAD0;
			return;
		case MOUSE0:
		case MOUSE1:
			*controller = CTL_MOUSE;
			*id1 = i - MOUSE0;
			return;
		case SUPERSCOPE:
			*controller = CTL_SUPERSCOPE;
			*id1 = 1;
			return;
		case ONE_JUSTIFIER:
		case TWO_JUSTIFIERS:
			*controller = CTL_JUSTIFIER;
			*id1 = i - ONE_JUSTIFIER;
			return;
		case MACSRIFLE:
			*controller = CTL_MACSRIFLE;
			*id1 = 1;
			return;
	}
}

bool MapButton(uint32_t id, command_t mapping)
{
	if (mapping.type == POINTER)
		return false;

	keymap[id] = mapping;
	return true;
}

void ReportButton(uint32_t id, bool pressed)
{
	if (keymap[id].type == NO_MAPPING || keymap[id].type == POINTER)
		return;

	ApplyCommand(keymap[id], pressed, 0);
}

bool MapPointer(uint32_t id, command_t mapping)
{
	if (mapping.type != NO_MAPPING && mapping.type != POINTER)
		return false;

	keymap[id] = mapping;
	return true;
}

void ReportPointer(uint32_t id, int16_t x, int16_t y)
{
	if (keymap[id].type != POINTER)
		return;

	ApplyCommand(keymap[id], x, y);
}

void ApplyCommand(command_t cmd, int16_t data1, int16_t data2)
{
	int8_t i = 0;
	uint16_t r, s, t, st;

	switch (cmd.type)
	{
		case BUTTON_JOYPAD:
			if (cmd.joypad.toggle)
			{
				if (!data1)
					return;

				uint16_t r = cmd.joypad.buttons;

				if (cmd.joypad.turbo)
					joypad[cmd.joypad.idx].toggleturbo ^= r;

				if (cmd.joypad.sticky)
					joypad[cmd.joypad.idx].togglestick ^= r;

				return;
			}

			s = t = st = 0;
			r = cmd.joypad.buttons;
			st = r & joypad[cmd.joypad.idx].togglestick & joypad[cmd.joypad.idx].toggleturbo;
			r ^= st;
			t = r & joypad[cmd.joypad.idx].toggleturbo;
			r ^= t;
			s = r & joypad[cmd.joypad.idx].togglestick;
			r ^= s;

			if (cmd.joypad.turbo && cmd.joypad.sticky)
			{
				uint16_t x = r;
				r = st;
				st = x;
				x = s;
				s = t;
				t = x;
			}
			else if (cmd.joypad.turbo)
			{
				uint16_t x = r;
				r = t;
				t = x;
				x = s;
				s = st;
				st = x;
			}
			else if (cmd.joypad.sticky)
			{
				uint16_t x = r;
				r = s;
				s = x;
				x = t;
				t = st;
				st = x;
			}

			if (data1)
			{
				if (cmd.joypad.buttons & (SNES_LEFT_MASK | SNES_RIGHT_MASK))
				{
					// if we're pressing left or right, then unpress and unturbo them both first
					// so we don't end up hitting left AND right accidentally.
					// Note though that the user can still do it on purpose, if Settings.UpAndDown = true.
					// This is a feature, look up glitches in tLoZ:aLttP to find out why.
					joypad[cmd.joypad.idx].buttons &= ~(SNES_LEFT_MASK | SNES_RIGHT_MASK);
					joypad[cmd.joypad.idx].turbos &= ~(SNES_LEFT_MASK | SNES_RIGHT_MASK);
				}

				if (cmd.joypad.buttons & (SNES_UP_MASK | SNES_DOWN_MASK))
				{
					// and ditto for up/down
					joypad[cmd.joypad.idx].buttons &= ~(SNES_UP_MASK | SNES_DOWN_MASK);
					joypad[cmd.joypad.idx].turbos  &= ~(SNES_UP_MASK | SNES_DOWN_MASK);
				}

				joypad[cmd.joypad.idx].buttons |= r;
				joypad[cmd.joypad.idx].turbos |= t;
				joypad[cmd.joypad.idx].buttons ^= s;
				joypad[cmd.joypad.idx].buttons &= ~(joypad[cmd.joypad.idx].turbos & st);
				joypad[cmd.joypad.idx].turbos ^= st;
			}
			else
			{
				joypad[cmd.joypad.idx].buttons &= ~r;
				joypad[cmd.joypad.idx].buttons &= ~(joypad[cmd.joypad.idx].turbos & t);
				joypad[cmd.joypad.idx].turbos  &= ~t;
			}

			return;
		case BUTTON_MOUSE:
			if (cmd.mouse.left)
				i |= 0x40;

			if (cmd.mouse.right)
				i |= 0x80;

			SET_VALUE_OF_BITS(mouse[cmd.mouse.idx].buttons, data1, i);
			return;
		case BUTTON_SUPERSCOPE:
			if (cmd.scope.fire)
				i |= SUPERSCOPE_FIRE;

			if (cmd.scope.cursor)
				i |= SUPERSCOPE_CURSOR;

			if (cmd.scope.pause)
				i |= SUPERSCOPE_PAUSE;

			if (cmd.scope.aim_offscreen)
				i |= SUPERSCOPE_OFFSCREEN;

			if (!data1)
			{
				superscope.phys_buttons &= ~i;
				superscope.next_buttons &= SUPERSCOPE_OFFSCREEN | ~i;
				return;
			}

			superscope.phys_buttons |= i;

			if (cmd.scope.turbo)
			{
				superscope.phys_buttons ^= SUPERSCOPE_TURBO;

				if (superscope.phys_buttons & SUPERSCOPE_TURBO)
					superscope.next_buttons |= superscope.phys_buttons & (SUPERSCOPE_FIRE | SUPERSCOPE_CURSOR);
				else
					superscope.next_buttons &= ~(SUPERSCOPE_FIRE | SUPERSCOPE_CURSOR);
			}

			superscope.next_buttons |= i & (SUPERSCOPE_FIRE | SUPERSCOPE_CURSOR | SUPERSCOPE_PAUSE);

			if ((superscope.next_buttons & (SUPERSCOPE_FIRE | SUPERSCOPE_CURSOR)) && curcontrollers[1] == SUPERSCOPE && !(superscope.phys_buttons & SUPERSCOPE_OFFSCREEN))
				DoGunLatch(superscope.x, superscope.y);

			return;
		case BUTTON_JUSTIFIER:
			if (cmd.justifier.trigger)
				i |= JUSTIFIER_TRIGGER;

			if (cmd.justifier.start)
				i |= JUSTIFIER_START;

			if (cmd.justifier.aim_offscreen)
				justifier.offscreen[cmd.justifier.idx] = data1 ? 1 : 0;

			i >>= cmd.justifier.idx;
			SET_VALUE_OF_BITS(justifier.buttons, data1, i);
			return;
		case BUTTON_MACSRIFLE:
			if (cmd.macsrifle.trigger)
				i |= MACSRIFLE_TRIGGER;

			SET_VALUE_OF_BITS(macsrifle.buttons, data1, i);
			return;
		case POINTER:
			if (cmd.pointer.aim_mouse0)
			{
				mouse[0].cur_x = data1;
				mouse[0].cur_y = data2;
			}

			if (cmd.pointer.aim_mouse1)
			{
				mouse[1].cur_x = data1;
				mouse[1].cur_y = data2;
			}

			if (cmd.pointer.aim_scope)
			{
				superscope.x = data1;
				superscope.y = data2;
			}

			if (cmd.pointer.aim_justifier0)
			{
				justifier.x[0] = data1;
				justifier.y[0] = data2;
			}

			if (cmd.pointer.aim_justifier1)
			{
				justifier.x[1] = data1;
				justifier.y[1] = data2;
			}

			if (cmd.pointer.aim_macsrifle)
			{
				macsrifle.x = data1;
				macsrifle.y = data2;
			}

			return;
		default:
			return;
	}
}

static void UpdatePolledMouse(int32_t i)
{
	int16_t j = mouse[i - MOUSE0].cur_x - mouse[i - MOUSE0].old_x;

	if (j < -127)
	{
		mouse[i - MOUSE0].delta_x = 0xff;
		mouse[i - MOUSE0].old_x -= 127;
	}
	else if (j < 0)
	{
		mouse[i - MOUSE0].delta_x = 0x80 | -j;
		mouse[i - MOUSE0].old_x   = mouse[i - MOUSE0].cur_x;
	}
	else if (j > 127)
	{
		mouse[i - MOUSE0].delta_x = 0x7f;
		mouse[i - MOUSE0].old_x += 127;
	}
	else
	{
		mouse[i - MOUSE0].delta_x = (uint8_t) j;
		mouse[i - MOUSE0].old_x   = mouse[i - MOUSE0].cur_x;
	}

	j = mouse[i - MOUSE0].cur_y - mouse[i - MOUSE0].old_y;

	if (j < -127)
	{
		mouse[i - MOUSE0].delta_y = 0xff;
		mouse[i - MOUSE0].old_y -= 127;
	}
	else if (j < 0)
	{
		mouse[i - MOUSE0].delta_y = 0x80 | -j;
		mouse[i - MOUSE0].old_y   = mouse[i - MOUSE0].cur_y;
	}
	else if (j > 127)
	{
		mouse[i - MOUSE0].delta_y = 0x7f;
		mouse[i - MOUSE0].old_y += 127;
	}
	else
	{
		mouse[i - MOUSE0].delta_y = (uint8_t) j;
		mouse[i - MOUSE0].old_y   = mouse[i - MOUSE0].cur_y;
	}
}

void SetJoypadLatch(bool latch)
{
	if (!latch && FLAG_LATCH)
	{
		// 1 written, 'plug in' new controllers now
		curcontrollers[0] = newcontrollers[0];
		curcontrollers[1] = newcontrollers[1];
	}

	if (latch && !FLAG_LATCH)
	{
		int8_t i, j, n;

		for (n = 0; n < 2; n++)
		{
			for (j = 0; j < 2; j++)
				read_idx[n][j] = 0;

			i = curcontrollers[n];

			switch (i)
			{
				case MOUSE0:
				case MOUSE1:
					UpdatePolledMouse(i);
					break;
				case SUPERSCOPE:
					if (superscope.next_buttons & SUPERSCOPE_FIRE)
					{
						superscope.next_buttons &= ~SUPERSCOPE_TURBO;
						superscope.next_buttons |= superscope.phys_buttons & SUPERSCOPE_TURBO;
					}

					if (superscope.next_buttons & (SUPERSCOPE_FIRE | SUPERSCOPE_CURSOR))
					{
						superscope.next_buttons &= ~SUPERSCOPE_OFFSCREEN;
						superscope.next_buttons |= superscope.phys_buttons & SUPERSCOPE_OFFSCREEN;
					}

					superscope.read_buttons = superscope.next_buttons;
					superscope.next_buttons &= ~SUPERSCOPE_PAUSE;

					if (!(superscope.phys_buttons & SUPERSCOPE_TURBO))
						superscope.next_buttons &= ~(SUPERSCOPE_CURSOR | SUPERSCOPE_FIRE);

					break;
				case ONE_JUSTIFIER:
				case TWO_JUSTIFIERS:
					justifier.buttons ^= JUSTIFIER_SELECT;
					break;
				default:
					break;
			}
		}
	}

	FLAG_LATCH = latch;
}

/* prevent read_idx from overflowing (only latching resets it)
 * otherwise $4016/7 reads will start returning input data again. */
static inline uint8_t IncreaseReadIdx(int32_t n, uint8_t i)
{
	uint8_t oldval = read_idx[n][i];

	if (oldval < 255)
		read_idx[n][i]++;

	return oldval;
}

uint8_t ReadJOYSERn(int32_t n)
{
	uint8_t bits = (CPU.OpenBus & ~3) | ((n == 1) ? 0x1c : 0);
	int8_t i, j, r;
	i = curcontrollers[n];

	if (FLAG_LATCH)
	{
		switch (i)
		{
			case MP5:
				return bits | 2;
			case JOYPAD0:
			case JOYPAD1:
			case JOYPAD2:
			case JOYPAD3:
			case JOYPAD4:
			case JOYPAD5:
			case JOYPAD6:
			case JOYPAD7:
				return bits | !!(joypad[i - JOYPAD0].buttons & 0x8000);
			case MOUSE0:
			case MOUSE1:
				mouse[i - MOUSE0].buttons += 0x10;

				if ((mouse[i - MOUSE0].buttons & 0x30) == 0x30)
					mouse[i - MOUSE0].buttons &= 0xcf;

				return bits;
			case SUPERSCOPE:
				return bits | !!(superscope.read_buttons & 0x80);
			case ONE_JUSTIFIER:
			case TWO_JUSTIFIERS:
				return bits;
			case MACSRIFLE:
				return bits | !!(macsrifle.buttons & 0x01);
			default:
				return bits;
		}
	}

	switch (i)
	{
		case MP5:
			r = IncreaseReadIdx(n, FlagIOBit(n) ? 0 : 1);
			j = FlagIOBit(n) ? 0 : 2;

			for (i = 0; i < 2; i++, j++)
			{
				if (mp5[n].pads[j] == NONE)
					continue;

				if (r >= 16)
					bits |= 1 << i;
				else
					bits |= ((joypad[mp5[n].pads[j] - JOYPAD0].buttons & (0x8000 >> r)) ? 1 : 0) << i;
			}

			return bits;
		case JOYPAD0:
		case JOYPAD1:
		case JOYPAD2:
		case JOYPAD3:
		case JOYPAD4:
		case JOYPAD5:
		case JOYPAD6:
		case JOYPAD7:
			if (read_idx[n][0] < 16)
				return bits | !!(joypad[i - JOYPAD0].buttons & (0x8000 >> IncreaseReadIdx(n, 0)));

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case MOUSE0:
		case MOUSE1:
			if (read_idx[n][0] < 8)
			{
				IncreaseReadIdx(n, 0);
				return bits;
			}

			if (read_idx[n][0] < 16)
				return bits | !!(mouse[i - MOUSE0].buttons & (0x00008000 >> IncreaseReadIdx(n, 0)));
			else if (read_idx[n][0] < 24)
				return bits | !!(mouse[i - MOUSE0].delta_y & (0x00800000 >> IncreaseReadIdx(n, 0)));
			else if (read_idx[n][0] < 32)
				return bits | !!(mouse[i - MOUSE0].delta_x & (0x80000000 >> IncreaseReadIdx(n, 0)));

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case SUPERSCOPE:
			if (read_idx[n][0] < 8)
				return bits | !!(superscope.read_buttons & (0x80 >> IncreaseReadIdx(n, 0)));

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case ONE_JUSTIFIER:
			if (read_idx[n][0] < 24)
				return bits | !!((0xaa7000 >> IncreaseReadIdx(n, 0)) & 1);
			else if (read_idx[n][0] < 32)
				return bits | !!(justifier.buttons & (JUSTIFIER_TRIGGER | JUSTIFIER_START | JUSTIFIER_SELECT) & (0x80000000 >> IncreaseReadIdx(n, 0)));

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case TWO_JUSTIFIERS:
			if (read_idx[n][0] < 24)
				return bits | !!((0xaa7000 >> IncreaseReadIdx(n, 0)) & 1);
			else if (read_idx[n][0] < 32)
				return bits | !!(justifier.buttons & (0x80000000 >> IncreaseReadIdx(n, 0)));

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case MACSRIFLE:
			return bits | !!(macsrifle.buttons & 0x01);
		default:
			IncreaseReadIdx(n, 0);
			return bits;
	}
}

void DoAutoJoypad(void)
{
	int8_t i, j, n;
	SetJoypadLatch(1);
	SetJoypadLatch(0);

	for (n = 0; n < 2; n++)
	{
		i = curcontrollers[n];

		switch (i)
		{
			case MP5:
				j = FlagIOBit(n) ? 0 : 2;

				for (i = 0; i < 2; i++, j++)
				{
					if (mp5[n].pads[j] == NONE)
						Write16u(Memory->FillRAM + 0x4218 + n * 2 + i * 4, 0);
					else
						Write16u(Memory->FillRAM + 0x4218 + n * 2 + i * 4, joypad[mp5[n].pads[j] - JOYPAD0].buttons);
				}

				read_idx[n][FlagIOBit(n) ? 0 : 1] = 16;
				break;
			case JOYPAD0:
			case JOYPAD1:
			case JOYPAD2:
			case JOYPAD3:
			case JOYPAD4:
			case JOYPAD5:
			case JOYPAD6:
			case JOYPAD7:
				read_idx[n][0] = 16;
				Write16u(Memory->FillRAM + 0x4218 + n * 2, joypad[i - JOYPAD0].buttons);
				Write16u(Memory->FillRAM + 0x421c + n * 2, 0);
				break;
			case MOUSE0:
			case MOUSE1:
				read_idx[n][0] = 16;
				Write16u(Memory->FillRAM + 0x4218 + n * 2, mouse[i - MOUSE0].buttons);
				Write16u(Memory->FillRAM + 0x421c + n * 2, 0);
				break;
			case SUPERSCOPE:
				read_idx[n][0] = 16;
				Memory->FillRAM[0x4218 + n * 2] = 0xff;
				Memory->FillRAM[0x4219 + n * 2] = superscope.read_buttons;
				Write16u(Memory->FillRAM + 0x421c + n * 2, 0);
				break;
			case ONE_JUSTIFIER:
			case TWO_JUSTIFIERS:
				read_idx[n][0] = 16;
				Write16u(Memory->FillRAM + 0x4218 + n * 2, 0x000e);
				Write16u(Memory->FillRAM + 0x421c + n * 2, 0);
				break;
			case MACSRIFLE:
				read_idx[n][0] = 16;
				Memory->FillRAM[0x4218 + n * 2] = 0xff;
				Memory->FillRAM[0x4219 + n * 2] = macsrifle.buttons;
				Write16u(Memory->FillRAM + 0x421c + n * 2, 0);
				break;
			default:
				Write16u(Memory->FillRAM + 0x4218 + n * 2, 0);
				Write16u(Memory->FillRAM + 0x421c + n * 2, 0);
				break;
		}
	}
}

void ControlEOF(void)
{
	int8_t i, j, n;
	PPU.GunVLatch = 1000; // i.e., never latch
	PPU.GunHLatch = 0;

	for (n = 0; n < 2; n++)
	{
		i = curcontrollers[n];

		switch (i)
		{
			case MP5:
				for (j = 0; j < 4; j++)
				{
					i = mp5[n].pads[j];

					if (i == NONE)
						continue;

					if (++joypad[i - JOYPAD0].turbo_ct < turbo_time)
						continue;

					joypad[i - JOYPAD0].turbo_ct = 0;
					joypad[i - JOYPAD0].buttons ^= joypad[i - JOYPAD0].turbos;
				}

				break;
			case JOYPAD0:
			case JOYPAD1:
			case JOYPAD2:
			case JOYPAD3:
			case JOYPAD4:
			case JOYPAD5:
			case JOYPAD6:
			case JOYPAD7:
				if (++joypad[i - JOYPAD0].turbo_ct < turbo_time)
					break;

				joypad[i - JOYPAD0].turbo_ct = 0;
				joypad[i - JOYPAD0].buttons ^= joypad[i - JOYPAD0].turbos;
				break;
			case SUPERSCOPE:
				if (n == 1 && !(superscope.phys_buttons & SUPERSCOPE_OFFSCREEN))
					if (superscope.next_buttons & (SUPERSCOPE_FIRE | SUPERSCOPE_CURSOR))
						DoGunLatch(superscope.x, superscope.y);

				break;
			case ONE_JUSTIFIER:
				if (justifier.buttons & JUSTIFIER_SELECT)
					break;

				/* fall through */
			case TWO_JUSTIFIERS:
				i = (justifier.buttons & JUSTIFIER_SELECT) ? 1 : 0;

				if (n == 1 && !justifier.offscreen[i])
					DoGunLatch(justifier.x[i], justifier.y[i]);

				break;
			case MACSRIFLE:
				if (n == 1)
					DoMACSRifleLatch(macsrifle.x, macsrifle.y);

				break;
			default:
				break;
		}
	}

	pad_read_last = pad_read;
	pad_read = false;
}
