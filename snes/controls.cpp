#include "utils/base.h"

#include <map>
#include <set>

extern "C"
{
#include <assert.h>

#include "chisnes.h"
#include "memmap.h"
#include "apu.h" //uosnes
#include "controls.h"
#include "display.h"
#include "ppu.h"
#include "new/config.h"
#include "cpuexec.h"

enum
{
	NONE = -2,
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
	NUMCTLS
};

enum
{
	SUPERSCOPE_FIRE      = 0x80,
	SUPERSCOPE_CURSOR    = 0x40,
	SUPERSCOPE_TURBO     = 0x20,
	SUPERSCOPE_PAUSE     = 0x10,
	SUPERSCOPE_OFFSCREEN = 0x02
};

enum
{
	JUSTIFIER_TRIGGER = 0x80,
	JUSTIFIER_START   = 0x20,
	JUSTIFIER_SELECT  = 0x08
};

enum
{
	MAP_UNKNOWN = -1,
	MAP_NOTHING,
	MAP_BUTTON,
	MAP_POINTER
};

static inline uint8_t FlagIOBit(uint8_t n)
{
	return Memory->FillRAM[0x4213] & (n ? 0x80 : 0x40);
}

bool pad_read = 0, pad_read_last = 0;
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
	uint8_t  buttons;
	uint8_t  delta_x;
	uint8_t  delta_y;
	int16_t  old_x;
	int16_t  old_y;
	int16_t  cur_x;
	int16_t  cur_y;
	uint32_t id;
} mouse[2];

static struct
{
	uint8_t  phys_buttons;
	uint8_t  next_buttons;
	uint8_t  read_buttons;
	int16_t  x;
	int16_t  y;
	uint32_t id;
} superscope;

static struct
{
	bool     offscreen[2];
	uint8_t  buttons;
	int16_t  x[2];
	int16_t  y[2];
	uint32_t id[2];
} justifier;

static struct
{
	int8_t pads[4];
} mp5[2];

static std::set<uint32_t>            pollmap[NUMCTLS + 1];
static std::map<uint32_t, command_t> keymap;
static uint8_t                       turbo_time;
static bool                          FLAG_LATCH        = false;
static int32_t                       curcontrollers[2] = { NONE, NONE };
static int32_t                       newcontrollers[2] = { JOYPAD0, NONE };

static const int32_t ptrspeeds[4] = { 1, 1, 4, 8 };

static void    DoGunLatch(int32_t, int32_t);
static int32_t maptype(int32_t);
static void    UpdatePolledMouse(int32_t);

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
	PPU.GunHLatch = (uint16_t) x;
}

static int32_t maptype(int32_t t)
{
	switch (t)
	{
		case NO_MAPPING:
			return MAP_NOTHING;
		case BUTTON_JOYPAD:
		case BUTTON_MOUSE:
		case BUTTON_SUPERSCOPE:
		case BUTTON_JUSTIFIER:
			return MAP_BUTTON;
		case POINTER:
			return MAP_POINTER;
		default:
			return MAP_UNKNOWN;
	}
}

void ControlsReset(bool full)
{
	for (int32_t i = 0; i < 2; i++)
		for (int32_t j = 0; j < 2; j++)
			read_idx[i][j] = 0;

	FLAG_LATCH = false;

	if (!full)
		return;

	mouse[0].buttons &= ~0x30;
	mouse[1].buttons &= ~0x30;
	justifier.buttons &= ~JUSTIFIER_SELECT;
}

void UnmapAllControls(void)
{
	ControlsReset(true);
	keymap.clear();

	for (int32_t i = 0; i < NUMCTLS + 1; i++)
		pollmap[i].clear();

	for (int32_t i = 0; i < 8; i++)
	{
		joypad[i].buttons  = 0;
		joypad[i].turbos   = 0;
		joypad[i].turbo_ct = 0;
	}

	for (int32_t i = 0; i < 2; i++)
	{
		mouse[i].old_x = 0;
		mouse[i].old_y = 0;
		mouse[i].cur_x = 0;
		mouse[i].cur_y = 0;
		mouse[i].buttons = 1;
		mouse[i].id = INVALID_CONTROL_ID;
		justifier.x[i] = 0;
		justifier.y[i] = 0;
		justifier.offscreen[i] = 0;
		justifier.id[i] = INVALID_CONTROL_ID;
	}

	justifier.buttons = 0;
	superscope.x = superscope.y = 0;
	superscope.phys_buttons = 0;
	superscope.next_buttons = 0;
	superscope.read_buttons = 0;
	superscope.id = INVALID_CONTROL_ID;
	turbo_time = 1;
}

void SetController(int32_t port, controllers controller, int8_t id1, int8_t id2, int8_t id3, int8_t id4)
{
	if (port < 0 || port > 1)
		return;

	switch (controller)
	{
		case CTL_NONE:
			break;
		case CTL_JOYPAD:
			if (id1 < 0 || id1 > 7)
				break;

			newcontrollers[port] = JOYPAD0 + id1;
			return;
		case CTL_MOUSE:
			if (id1 < 0 || id1 > 1)
				break;

			newcontrollers[port] = MOUSE0 + id1;
			return;
		case CTL_SUPERSCOPE:
			newcontrollers[port] = SUPERSCOPE;
			return;
		case CTL_JUSTIFIER:
			if (id1 < 0 || id1 > 1)
				break;

			newcontrollers[port] = ONE_JUSTIFIER + id1;
			return;
		case CTL_MP5:
			if (id1 < -1 || id1 > 7)
				break;

			if (id2 < -1 || id2 > 7)
				break;

			if (id3 < -1 || id3 > 7)
				break;

			if (id4 < -1 || id4 > 7)
				break;

			newcontrollers[port] = MP5;
			mp5[port].pads[0]    = (id1 < 0) ? NONE : JOYPAD0 + id1;
			mp5[port].pads[1]    = (id2 < 0) ? NONE : JOYPAD0 + id2;
			mp5[port].pads[2]    = (id3 < 0) ? NONE : JOYPAD0 + id3;
			mp5[port].pads[3]    = (id4 < 0) ? NONE : JOYPAD0 + id4;
			return;
		default:
			break;
	}

	newcontrollers[port] = NONE;
}

void GetController(int32_t port, controllers* controller, int8_t* id1, int8_t* id2, int8_t* id3, int8_t* id4)
{
	int32_t i;
	*controller = CTL_NONE;
	*id1 = *id2 = *id3 = *id4 = -1;

	if (port < 0 || port > 1)
		return;

	switch (i = newcontrollers[port])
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
	}
}

command_t GetMapping(uint32_t id)
{
	if (keymap.count(id) == 0)
	{
		command_t cmd;
		cmd.type = NO_MAPPING;
		return cmd;
	}
	else
		return keymap[id];
}

void UnmapID(uint32_t id)
{
	for (int32_t i = 0; i < NUMCTLS + 1; i++)
		pollmap[i].erase(id);

	if (mouse[0].id == id)
		mouse[0].id = INVALID_CONTROL_ID;

	if (mouse[1].id == id)
		mouse[1].id = INVALID_CONTROL_ID;

	if (superscope.id == id)
		superscope.id = INVALID_CONTROL_ID;

	if (justifier.id[0] == id)
		justifier.id[0] = INVALID_CONTROL_ID;

	if (justifier.id[1] == id)
		justifier.id[1] = INVALID_CONTROL_ID;

	keymap.erase(id);
}

bool MapButton(uint32_t id, command_t mapping, bool poll)
{
	int32_t t;

	if (id == INVALID_CONTROL_ID)
		return false;

	t = maptype(mapping.type);

	if (t == MAP_NOTHING)
	{
		UnmapID(id);
		return true;
	}

	if (t != MAP_BUTTON)
		return false;

	t = -1;

	if (poll)
	{
		switch (mapping.type)
		{
			case BUTTON_JOYPAD:
				t = JOYPAD0 + mapping.joypad.idx;
				break;
			case BUTTON_MOUSE:
				t = MOUSE0 + mapping.mouse.idx;
				break;
			case BUTTON_SUPERSCOPE:
				t = SUPERSCOPE;
				break;
			case BUTTON_JUSTIFIER:
				t = ONE_JUSTIFIER + mapping.justifier.idx;
				break;
		}
	}

	UnmapID(id);
	keymap[id] = mapping;

	if (t >= 0)
		pollmap[t].insert(id);

	return true;
}

void ReportButton(uint32_t id, bool pressed)
{
	if (keymap.count(id) == 0)
		return;

	if (keymap[id].type == NO_MAPPING)
		return;

	if (maptype(keymap[id].type) != MAP_BUTTON)
		return;

	ApplyCommand(keymap[id], pressed, 0);
}

bool MapPointer(uint32_t id, command_t mapping, bool poll)
{
	int32_t t;

	if (id == INVALID_CONTROL_ID)
		return false;

	t = maptype(mapping.type);

	if (t == MAP_NOTHING)
	{
		UnmapID(id);
		return true;
	}

	if (t != MAP_POINTER)
		return false;

	t = maptype(GetMapping(id).type);

	if (mapping.pointer.aim_mouse0 && mouse[0].id != INVALID_CONTROL_ID && mouse[0].id != id)
		return false;

	if (mapping.pointer.aim_mouse1 && mouse[1].id != INVALID_CONTROL_ID && mouse[1].id != id)
		return false;

	if (mapping.pointer.aim_scope && superscope.id != INVALID_CONTROL_ID && superscope.id != id)
		return false;

	if (mapping.pointer.aim_justifier0 && justifier.id[0] != INVALID_CONTROL_ID && justifier.id[0] != id)
		return false;

	if (mapping.pointer.aim_justifier1 && justifier.id[1] != INVALID_CONTROL_ID && justifier.id[1] != id)
		return false;

	UnmapID(id);

	if (poll)
	{
		if (mapping.pointer.aim_mouse0)
			pollmap[MOUSE0].insert(id);

		if (mapping.pointer.aim_mouse1)
			pollmap[MOUSE1].insert(id);

		if (mapping.pointer.aim_scope)
			pollmap[SUPERSCOPE].insert(id);

		if (mapping.pointer.aim_justifier0)
			pollmap[ONE_JUSTIFIER].insert(id);

		if (mapping.pointer.aim_justifier1)
			pollmap[TWO_JUSTIFIERS].insert(id);
	}

	keymap[id] = mapping;

	if (mapping.pointer.aim_mouse0)
		mouse[0].id = id;

	if (mapping.pointer.aim_mouse1)
		mouse[1].id = id;

	if (mapping.pointer.aim_scope)
		superscope.id = id;

	if (mapping.pointer.aim_justifier0)
		justifier.id[0] = id;

	if (mapping.pointer.aim_justifier1)
		justifier.id[1] = id;

	return true;
}

void ReportPointer(uint32_t id, int16_t x, int16_t y)
{
	if (keymap.count(id) == 0)
		return;

	if (keymap[id].type == NO_MAPPING)
		return;

	if (maptype(keymap[id].type) != MAP_POINTER)
		return;

	ApplyCommand(keymap[id], x, y);
}

void ApplyCommand(command_t cmd, int16_t data1, int16_t data2)
{
	int32_t i;
	uint16_t r, s, t, st;

	switch (cmd.type)
	{
		case NO_MAPPING:
			return;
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
					// so we don't end up hittnig left AND right accidentally.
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
			i = 0;

			if (cmd.mouse.left)
				i |= 0x40;

			if (cmd.mouse.right)
				i |= 0x80;

			if (data1)
				mouse[cmd.mouse.idx].buttons |= i;
			else
				mouse[cmd.mouse.idx].buttons &= ~i;

			return;
		case BUTTON_SUPERSCOPE:
			i = 0;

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
			i = 0;

			if (cmd.justifier.trigger)
				i |= JUSTIFIER_TRIGGER;

			if (cmd.justifier.start)
				i |= JUSTIFIER_START;

			if (cmd.justifier.aim_offscreen)
				justifier.offscreen[cmd.justifier.idx] = data1 ? 1 : 0;

			i >>= cmd.justifier.idx;

			if (data1)
				justifier.buttons |= i;
			else
				justifier.buttons &= ~i;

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
		int32_t i;

		for (int32_t n = 0; n < 2; n++)
		{
			for (int32_t j = 0; j < 2; j++)
				read_idx[n][j] = 0;

			switch (i = curcontrollers[n])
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
				case TWO_JUSTIFIERS:
					// fall through
				case ONE_JUSTIFIER:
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
	int32_t i, j, r;

	if (n > 1)
		n -= 0x4016;

	uint8_t bits = (CPU.OpenBus & ~3) | ((n == 1) ? 0x1c : 0);

	if (FLAG_LATCH)
	{
		i = curcontrollers[n];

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
				return bits | ((joypad[i - JOYPAD0].buttons & 0x8000) ? 1 : 0);
			case MOUSE0:
			case MOUSE1:
				mouse[i - MOUSE0].buttons += 0x10;

				if ((mouse[i - MOUSE0].buttons & 0x30) == 0x30)
					mouse[i - MOUSE0].buttons &= 0xcf;

				return bits;
			case SUPERSCOPE:
				return bits | ((superscope.read_buttons & 0x80) ? 1 : 0);
			case ONE_JUSTIFIER:
			case TWO_JUSTIFIERS:
				return bits;
			default:
				return bits;
		}
	}

	i = curcontrollers[n];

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
				return bits | ((joypad[i - JOYPAD0].buttons & (0x8000 >> IncreaseReadIdx(n, 0))) ? 1 : 0);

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
				return (bits | ((mouse[i - MOUSE0].buttons & (0x8000 >> IncreaseReadIdx(n, 0))) ? 1 : 0));
			else if (read_idx[n][0] < 24)
				return (bits | ((mouse[i - MOUSE0].delta_y & (0x800000 >> IncreaseReadIdx(n, 0))) ? 1 : 0));
			else if (read_idx[n][0] < 32)
				return (bits | ((mouse[i - MOUSE0].delta_x & (0x80000000 >> IncreaseReadIdx(n, 0))) ? 1 : 0));

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case SUPERSCOPE:
			if (read_idx[n][0] < 8)
				return bits | ((superscope.read_buttons & (0x80 >> IncreaseReadIdx(n, 0))) ? 1 : 0);

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case ONE_JUSTIFIER:
			if (read_idx[n][0] < 24)
				return bits | ((0xaa7000 >> IncreaseReadIdx(n, 0)) & 1);
			else if (read_idx[n][0] < 32)
				return bits | ((justifier.buttons & (JUSTIFIER_TRIGGER | JUSTIFIER_START | JUSTIFIER_SELECT) & (0x80000000 >> IncreaseReadIdx(n, 0))) ? 1 : 0);

			IncreaseReadIdx(n, 0);
			return bits | 1;
		case TWO_JUSTIFIERS:
			if (read_idx[n][0] < 24)
				return bits | ((0xaa7000 >> IncreaseReadIdx(n, 0)) & 1);
			else if (read_idx[n][0] < 32)
				return bits | ((justifier.buttons & (0x80000000 >> IncreaseReadIdx(n, 0))) ? 1 : 0);

			IncreaseReadIdx(n, 0);
			return bits | 1;
		default:
			IncreaseReadIdx(n, 0);
			return bits;
	}
}

void DoAutoJoypad(void)
{
	int32_t i, j;
	SetJoypadLatch(1);
	SetJoypadLatch(0);

	for (int32_t n = 0; n < 2; n++)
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
			default:
				Write16u(Memory->FillRAM + 0x4218 + n * 2, 0);
				Write16u(Memory->FillRAM + 0x421c + n * 2, 0);
				break;
		}
	}
}

void ControlEOF(void)
{
	int32_t i, j;
	PPU.GunVLatch = 1000; // i.e., never latch
	PPU.GunHLatch = 0;

	for (int32_t n = 0; n < 2; n++)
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
			case TWO_JUSTIFIERS:
				i = (justifier.buttons & JUSTIFIER_SELECT) ? 1 : 0;
				goto do_justifier;
			case ONE_JUSTIFIER:
				i = (justifier.buttons & JUSTIFIER_SELECT) ? -1 : 0;
				/* fall through */
			do_justifier:
				if (n == 1 && i >= 0 && !justifier.offscreen[i])
					DoGunLatch(justifier.x[i], justifier.y[i]);

				break;
			default:
				break;
		}
	}

	pad_read_last = pad_read;
	pad_read = false;
}
} // extern "C"
