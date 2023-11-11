#include <map>
#include <set>
#include <vector>
#include <string>
#include <algorithm>

static char buf[256];

static std::string& operator+=(std::string& s, int i)
{
	snprintf(buf, sizeof(buf), "%d", i);
	s.append(buf);
	return (s);
}

static std::string& operator+=(std::string& s, double d)
{
	snprintf(buf, sizeof(buf), "%g", d);
	s.append(buf);
	return (s);
}

extern "C"
{
#include <assert.h>

#include "chisnes.h"
#include "memmap.h"
#include "apu.h" //uosnes
#include "controls.h"
#include "display.h"
#include "ppu.h"

/* WORKAROUND; FIXME */
typedef struct
{
	void (*Opcode)();
} SOpcodes;

typedef struct
{
	uint8_t    Carry;
	uint8_t    Zero;
	uint8_t    Negative;
	uint8_t    Overflow;
	bool8      Executing;
	uint8_t    OpenBus;
	uint32_t   ShiftedDB;
	uint32_t   ShiftedPB;
	uint32_t   Frame;
	uint32_t   FrameAdvanceCount;
	SRegisters Registers;
	uint8_t*   OpLengths;
	SOpcodes*  Opcodes;
} SICPU;

extern SICPU ICPU;

#define NONE           (-2)
#define MP5            (-1)
#define JOYPAD0        0
#define JOYPAD1        1
#define JOYPAD2        2
#define JOYPAD3        3
#define JOYPAD4        4
#define JOYPAD5        5
#define JOYPAD6        6
#define JOYPAD7        7
#define MOUSE0         8
#define MOUSE1         9
#define SUPERSCOPE     10
#define ONE_JUSTIFIER  11
#define TWO_JUSTIFIERS 12
#define NUMCTLS        13 // This must be LAST

#define POLL_ALL NUMCTLS

#define SUPERSCOPE_FIRE      0x80
#define SUPERSCOPE_CURSOR    0x40
#define SUPERSCOPE_TURBO     0x20
#define SUPERSCOPE_PAUSE     0x10
#define SUPERSCOPE_OFFSCREEN 0x02

#define JUSTIFIER_TRIGGER 0x80
#define JUSTIFIER_START   0x20
#define JUSTIFIER_SELECT  0x08

#define MAP_UNKNOWN (-1)
#define MAP_NONE    0
#define MAP_BUTTON  1
#define MAP_AXIS    2
#define MAP_POINTER 3

#define FLAG_IOBIT0   (Memory.FillRAM[0x4213] & 0x40)
#define FLAG_IOBIT1   (Memory.FillRAM[0x4213] & 0x80)
#define FLAG_IOBIT(n) ((n) ? (FLAG_IOBIT1) : (FLAG_IOBIT0))

bool8 pad_read = 0, pad_read_last = 0;
uint8_t read_idx[2 /* ports */][2 /* per port */];

struct exemulti
{
	int32_t         pos;
	bool8         data1;
	command_t* script;
};

struct crosshair
{
	uint8_t set;
	uint8_t img;
	uint8_t fg, bg;
};

static struct
{
	int16_t x, y;
	int16_t V_adj;
	bool8 V_var;
	int16_t H_adj;
	bool8 H_var;
	bool8 mapped;
} pseudopointer[8];

static struct
{
	uint16_t buttons;
	uint16_t turbos;
	uint16_t toggleturbo;
	uint16_t togglestick;
	uint8_t  turbo_ct;
} joypad[8];

static struct
{
	uint8_t            delta_x, delta_y;
	int16_t            old_x, old_y;
	int16_t            cur_x, cur_y;
	uint8_t            buttons;
	uint32_t           ID;
	struct crosshair crosshair;
} mouse[2];

static struct
{
	int16_t            x, y;
	uint8_t            phys_buttons;
	uint8_t            next_buttons;
	uint8_t            read_buttons;
	uint32_t           ID;
	struct crosshair crosshair;
} superscope;

static struct
{
	int16_t            x[2], y[2];
	uint8_t            buttons;
	bool8            offscreen[2];
	uint32_t           ID[2];
	struct crosshair crosshair[2];
} justifier;

static struct
{
	int8_t pads[4];
} mp5[2];

static std::set<struct exemulti*>     exemultis;
static std::set<uint32_t>               pollmap[NUMCTLS + 1];
static std::map<uint32_t, command_t> keymap;
static std::vector<command_t*>     multis;
static uint8_t                     turbo_time;
static uint8_t                     pseudobuttons[256];
static bool8                     FLAG_LATCH        = false;
static int32_t                     curcontrollers[2] = { NONE, NONE };
static int32_t                     newcontrollers[2] = { JOYPAD0, NONE };

static const char* color_names[32] = { "Trans", "Black", "25Grey", "50Grey", "75Grey", "White", "Red", "Orange", "Yellow", "Green", "Cyan", "Sky", "Blue", "Violet", "MagicPink", "Purple", NULL, "tBlack", "t25Grey", "t50Grey", "t75Grey", "tWhite", "tRed", "tOrange", "tYellow", "tGreen", "tCyan", "tSky", "tBlue", "tViolet", "tMagicPink", "tPurple" };

static const char* speed_names[4] = { "Var", "Slow", "Med", "Fast" };

static const int ptrspeeds[4] = { 1, 1, 4, 8 };

// Note: these should be in asciibetical order!
#define THE_COMMANDS S(BeginRecordingMovie), S(ClipWindows), S(DecEmuTurbo), S(DecFrameRate), S(DecFrameTime), S(DecTurboSpeed), S(EmuTurbo), S(EndRecordingMovie), S(ExitEmu), S(IncEmuTurbo), S(IncFrameRate), S(IncFrameTime), S(IncTurboSpeed), S(LoadMovie), S(LoadOopsFile), S(Pause), S(QuickLoad000), S(QuickLoad001), S(QuickLoad002), S(QuickLoad003), S(QuickLoad004), S(QuickLoad005), S(QuickLoad006), S(QuickLoad007), S(QuickLoad008), S(QuickLoad009), S(QuickLoad010), S(QuickSave000), S(QuickSave001), S(QuickSave002), S(QuickSave003), S(QuickSave004), S(QuickSave005), S(QuickSave006), S(QuickSave007), S(QuickSave008), S(QuickSave009), S(QuickSave010), S(SaveSPC), S(Screenshot), S(SeekToFrame), S(SoundChannel0), S(SoundChannel1), S(SoundChannel2), S(SoundChannel3), S(SoundChannel4), S(SoundChannel5), S(SoundChannel6), S(SoundChannel7), S(SoundChannelsOn), S(SwapJoypads), S(ToggleBG0), S(ToggleBG1), S(ToggleBG2), S(ToggleBG3), S(ToggleEmuTurbo), S(ToggleHDMA), S(ToggleSprites), S(ToggleTransparency)

#define S(x) x

enum command_numbers
{
	THE_COMMANDS,
	LAST_COMMAND
};

#undef S
#define S(x) #x

static const char* command_names[LAST_COMMAND + 1] = { THE_COMMANDS, NULL };

#undef S
#undef THE_COMMANDS

static void        DisplayStateChange(const char*, bool8);
static void        DoGunLatch(int, int);
static int         maptype(int);
static bool        strless(const char*, const char*);
static int         findstr(const char*, const char**, int);
static int         get_threshold(const char**);
static const char* maptypename(int);
static int32_t       ApplyMulti(command_t*, int32_t, int16_t);
static void        do_polling(int);
static void        UpdatePolledMouse(int);

static void DisplayStateChange(const char* str, bool8 on)
{
}

static void DoGunLatch(int x, int y)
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

static int maptype(int t)
{
	switch (t)
	{
	case NoMapping:
		return (MAP_NONE);

	case ButtonJoypad:
	case ButtonMouse:
	case ButtonSuperscope:
	case ButtonJustifier:
	case ButtonCommand:
	case ButtonPseudopointer:
	case ButtonPort:
	case ButtonMulti:
		return (MAP_BUTTON);

	case AxisJoypad:
	case AxisPseudopointer:
	case AxisPseudobuttons:
	case AxisPort:
		return (MAP_AXIS);

	case Pointer:
	case PointerPort:
		return (MAP_POINTER);

	default:
		return (MAP_UNKNOWN);
	}
}

void ControlsReset(void)
{
	ControlsSoftReset();
	mouse[0].buttons &= ~0x30;
	mouse[1].buttons &= ~0x30;
	justifier.buttons &= ~JUSTIFIER_SELECT;
}

void ControlsSoftReset(void)
{
	for (std::set<struct exemulti*>::iterator it = exemultis.begin(); it != exemultis.end(); it++)
		delete *it;
	exemultis.clear();

	for (int i = 0; i < 2; i++)
		for (int j = 0; j < 2; j++)
			read_idx[i][j] = 0;

	FLAG_LATCH = false;
}

void UnmapAllControls(void)
{
	ControlsReset();

	keymap.clear();

	for (int i = 0; i < (int) multis.size(); i++)
		free(multis[i]);
	multis.clear();

	for (int i = 0; i < NUMCTLS + 1; i++)
		pollmap[i].clear();

	for (int i = 0; i < 8; i++)
	{
		pseudopointer[i].x      = 0;
		pseudopointer[i].y      = 0;
		pseudopointer[i].H_adj  = 0;
		pseudopointer[i].V_adj  = 0;
		pseudopointer[i].H_var  = 0;
		pseudopointer[i].V_var  = 0;
		pseudopointer[i].mapped = false;

		joypad[i].buttons  = 0;
		joypad[i].turbos   = 0;
		joypad[i].turbo_ct = 0;
	}

	for (int i = 0; i < 2; i++)
	{
		mouse[i].old_x = mouse[i].old_y = 0;
		mouse[i].cur_x = mouse[i].cur_y = 0;
		mouse[i].buttons                = 1;
		mouse[i].ID                     = InvalidControlID;

		if (!(mouse[i].crosshair.set & 1))
			mouse[i].crosshair.img = 0; // no image for mouse because its only logical position is game-specific, not known by the emulator
		if (!(mouse[i].crosshair.set & 2))
			mouse[i].crosshair.fg = 5;
		if (!(mouse[i].crosshair.set & 4))
			mouse[i].crosshair.bg = 1;

		justifier.x[i] = justifier.y[i] = 0;
		justifier.offscreen[i]          = 0;
		justifier.ID[i]                 = InvalidControlID;

		if (!(justifier.crosshair[i].set & 1))
			justifier.crosshair[i].img = 4;
		if (!(justifier.crosshair[i].set & 2))
			justifier.crosshair[i].fg = i ? 14 : 12;
		if (!(justifier.crosshair[i].set & 4))
			justifier.crosshair[i].bg = 1;
	}

	justifier.buttons = 0;

	superscope.x = superscope.y = 0;
	superscope.phys_buttons     = 0;
	superscope.next_buttons     = 0;
	superscope.read_buttons     = 0;
	superscope.ID               = InvalidControlID;

	if (!(superscope.crosshair.set & 1))
		superscope.crosshair.img = 2;
	if (!(superscope.crosshair.set & 2))
		superscope.crosshair.fg = 5;
	if (!(superscope.crosshair.set & 4))
		superscope.crosshair.bg = 1;

	memset(pseudobuttons, 0, sizeof(pseudobuttons));

	turbo_time = 1;
}

void SetController(int port, controllers controller, int8_t id1, int8_t id2, int8_t id3, int8_t id4)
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
		fprintf(stderr, "Unknown controller type %d\n", controller);
		break;
	}

	newcontrollers[port] = NONE;
}

bool VerifyControllers(void)
{
	bool ret = false;
	int  port, i, used[NUMCTLS];

	for (i = 0; i < NUMCTLS; used[i++] = 0)
		;

	for (port = 0; port < 2; port++)
	{
		switch (i = newcontrollers[port])
		{
		case MOUSE0:
		case MOUSE1:
			if (used[i]++ > 0)
			{
				newcontrollers[port] = NONE;
				ret                  = true;
				break;
			}

			break;

		case SUPERSCOPE:
			if (used[i]++ > 0)
			{
				newcontrollers[port] = NONE;
				ret                  = true;
				break;
			}

			break;

		case ONE_JUSTIFIER:
		case TWO_JUSTIFIERS:
			if (used[ONE_JUSTIFIER]++ > 0)
			{
				newcontrollers[port] = NONE;
				ret                  = true;
				break;
			}

			break;

		case MP5:
			for (i = 0; i < 4; i++)
			{
				if (mp5[port].pads[i] != NONE)
				{
					if (used[mp5[port].pads[i] - JOYPAD0]++ > 0)
					{
						mp5[port].pads[i] = NONE;
						ret               = true;
						break;
					}
				}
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
			if (used[i - JOYPAD0]++ > 0)
			{
				newcontrollers[port] = NONE;
				ret                  = true;
				break;
			}

			break;

		default:
			break;
		}
	}

	return (ret);
}

void GetController(int port, controllers* controller, int8_t* id1, int8_t* id2, int8_t* id3, int8_t* id4)
{
	int i;

	*controller = CTL_NONE;
	*id1 = *id2 = *id3 = *id4 = -1;

	if (port < 0 || port > 1)
		return;

	switch (i = newcontrollers[port])
	{
	case MP5:
		*controller = CTL_MP5;
		*id1        = (mp5[port].pads[0] == NONE) ? -1 : mp5[port].pads[0] - JOYPAD0;
		*id2        = (mp5[port].pads[1] == NONE) ? -1 : mp5[port].pads[1] - JOYPAD0;
		*id3        = (mp5[port].pads[2] == NONE) ? -1 : mp5[port].pads[2] - JOYPAD0;
		*id4        = (mp5[port].pads[3] == NONE) ? -1 : mp5[port].pads[3] - JOYPAD0;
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
		*id1        = i - JOYPAD0;
		return;

	case MOUSE0:
	case MOUSE1:
		*controller = CTL_MOUSE;
		*id1        = i - MOUSE0;
		return;

	case SUPERSCOPE:
		*controller = CTL_SUPERSCOPE;
		*id1        = 1;
		return;

	case ONE_JUSTIFIER:
	case TWO_JUSTIFIERS:
		*controller = CTL_JUSTIFIER;
		*id1        = i - ONE_JUSTIFIER;
		return;
	}
}

char* GetCommandName(command_t command)
{
	std::string s;
	char   c;

	switch (command.type)
	{
	case ButtonJoypad:
		if (command.button.joypad.buttons == 0)
			return (strdup("None"));
		if (command.button.joypad.buttons & 0x000f)
			return (strdup("None"));

		s = "Joypad";
		s += command.button.joypad.idx + 1;

		c = ' ';
		if (command.button.joypad.toggle)
		{
			if (c)
				s += c;
			s += "Toggle";
			c = 0;
		}
		if (command.button.joypad.sticky)
		{
			if (c)
				s += c;
			s += "Sticky";
			c = 0;
		}
		if (command.button.joypad.turbo)
		{
			if (c)
				s += c;
			s += "Turbo";
			c = 0;
		}

		c = ' ';
		if (command.button.joypad.buttons & SNES_UP_MASK)
		{
			s += c;
			s += "Up";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_DOWN_MASK)
		{
			s += c;
			s += "Down";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_LEFT_MASK)
		{
			s += c;
			s += "Left";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_RIGHT_MASK)
		{
			s += c;
			s += "Right";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_A_MASK)
		{
			s += c;
			s += "A";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_B_MASK)
		{
			s += c;
			s += "B";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_X_MASK)
		{
			s += c;
			s += "X";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_Y_MASK)
		{
			s += c;
			s += "Y";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_TL_MASK)
		{
			s += c;
			s += "L";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_TR_MASK)
		{
			s += c;
			s += "R";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_START_MASK)
		{
			s += c;
			s += "Start";
			c = '+';
		}
		if (command.button.joypad.buttons & SNES_SELECT_MASK)
		{
			s += c;
			s += "Select";
			c = '+';
		}

		break;

	case ButtonMouse:
		if (!command.button.mouse.left && !command.button.mouse.right)
			return (strdup("None"));

		s = "Mouse";
		s += command.button.mouse.idx + 1;
		s += " ";

		if (command.button.mouse.left)
			s += "L";
		if (command.button.mouse.right)
			s += "R";

		break;

	case ButtonSuperscope:
		if (!command.button.scope.fire && !command.button.scope.cursor && !command.button.scope.turbo && !command.button.scope.pause && !command.button.scope.aim_offscreen)
			return (strdup("None"));

		s = "Superscope";

		if (command.button.scope.aim_offscreen)
			s += " AimOffscreen";

		c = ' ';
		if (command.button.scope.fire)
		{
			s += c;
			s += "Fire";
			c = '+';
		}
		if (command.button.scope.cursor)
		{
			s += c;
			s += "Cursor";
			c = '+';
		}
		if (command.button.scope.turbo)
		{
			s += c;
			s += "ToggleTurbo";
			c = '+';
		}
		if (command.button.scope.pause)
		{
			s += c;
			s += "Pause";
			c = '+';
		}

		break;

	case ButtonJustifier:
		if (!command.button.justifier.trigger && !command.button.justifier.start && !command.button.justifier.aim_offscreen)
			return (strdup("None"));

		s = "Justifier";
		s += command.button.justifier.idx + 1;

		if (command.button.justifier.aim_offscreen)
			s += " AimOffscreen";

		c = ' ';
		if (command.button.justifier.trigger)
		{
			s += c;
			s += "Trigger";
			c = '+';
		}
		if (command.button.justifier.start)
		{
			s += c;
			s += "Start";
			c = '+';
		}

		break;

	case ButtonCommand:
		if (command.button.command >= LAST_COMMAND)
			return (strdup("None"));

		return (strdup(command_names[command.button.command]));

	case Pointer:
		if (!command.pointer.aim_mouse0 && !command.pointer.aim_mouse1 && !command.pointer.aim_scope && !command.pointer.aim_justifier0 && !command.pointer.aim_justifier1)
			return (strdup("None"));

		s = "Pointer";

		c = ' ';
		if (command.pointer.aim_mouse0)
		{
			s += c;
			s += "Mouse1";
			c = '+';
		}
		if (command.pointer.aim_mouse1)
		{
			s += c;
			s += "Mouse2";
			c = '+';
		}
		if (command.pointer.aim_scope)
		{
			s += c;
			s += "Superscope";
			c = '+';
		}
		if (command.pointer.aim_justifier0)
		{
			s += c;
			s += "Justifier1";
			c = '+';
		}
		if (command.pointer.aim_justifier1)
		{
			s += c;
			s += "Justifier2";
			c = '+';
		}

		break;

	case ButtonPseudopointer:
		if (!command.button.pointer.UD && !command.button.pointer.LR)
			return (strdup("None"));
		if (command.button.pointer.UD == -2 || command.button.pointer.LR == -2)
			return (strdup("None"));

		s = "ButtonToPointer ";
		s += command.button.pointer.idx + 1;

		if (command.button.pointer.UD)
			s += (command.button.pointer.UD == 1) ? 'd' : 'u';
		if (command.button.pointer.LR)
			s += (command.button.pointer.LR == 1) ? 'r' : 'l';

		s += " ";
		s += speed_names[command.button.pointer.speed_type];

		break;

	case AxisJoypad:
		s = "Joypad";
		s += command.axis.joypad.idx + 1;
		s += " Axis ";

		switch (command.axis.joypad.axis)
		{
		case 0:
			s += (command.axis.joypad.invert ? "Right/Left" : "Left/Right");
			break;
		case 1:
			s += (command.axis.joypad.invert ? "Down/Up" : "Up/Down");
			break;
		case 2:
			s += (command.axis.joypad.invert ? "A/Y" : "Y/A");
			break;
		case 3:
			s += (command.axis.joypad.invert ? "B/X" : "X/B");
			break;
		case 4:
			s += (command.axis.joypad.invert ? "R/L" : "L/R");
			break;
		default:
			return (strdup("None"));
		}

		s += " T=";
		s += int((command.axis.joypad.threshold + 1) * 1000 / 256) / 10.0;
		s += "%";

		break;

	case AxisPseudopointer:
		s = "AxisToPointer ";
		s += command.axis.pointer.idx + 1;
		s += command.axis.pointer.HV ? 'v' : 'h';
		s += " ";

		if (command.axis.pointer.invert)
			s += "-";

		s += speed_names[command.axis.pointer.speed_type];

		break;

	case AxisPseudobuttons:
		s = "AxisToButtons ";
		s += command.axis.button.negbutton;
		s += "/";
		s += command.axis.button.posbutton;
		s += " T=";
		s += int((command.axis.button.threshold + 1) * 1000 / 256) / 10.0;
		s += "%";

		break;

	case ButtonPort:
	case AxisPort:
	case PointerPort:
		return (strdup("BUG: Port should have handled this instead of calling GetCommandName()"));

	case NoMapping:
		return (strdup("None"));

	case ButtonMulti:
	{
		if (command.button.multi_idx >= (int) multis.size())
			return (strdup("None"));

		s = "{";
		if (multis[command.button.multi_idx]->multi_press)
			s = "+{";

		bool sep = false;

		for (command_t* m = multis[command.button.multi_idx]; m->multi_press != 3; m++)
		{
			if (m->type == NoMapping)
			{
				s += ";";
				sep = false;
			}
			else
			{
				if (sep)
					s += ",";
				if (m->multi_press == 1)
					s += "+";
				if (m->multi_press == 2)
					s += "-";

				s += GetCommandName(*m);
				sep = true;
			}
		}

		s += "}";

		break;
	}

	default:
		return (strdup("BUG: Unknown command type"));
	}

	return (strdup(s.c_str()));
}

static bool strless(const char* a, const char* b)
{
	return (strcmp(a, b) < 0);
}

static int findstr(const char* needle, const char** haystack, int numstr)
{
	const char** r;

	r = std::lower_bound(haystack, haystack + numstr, needle, strless);
	if (r >= haystack + numstr || strcmp(needle, *r))
		return (-1);

	return (r - haystack);
}

static int get_threshold(const char** ss)
{
	const char* s = *ss;
	int         i;

	if (s[0] != 'T' || s[1] != '=')
		return (-1);

	s += 2;
	i = 0;

	if (s[0] == '0')
	{
		if (s[1] != '.')
			return (-1);

		s++;
	}
	else
	{
		do
		{
			if (*s < '0' || *s > '9')
				return (-1);

			i = i * 10 + 10 * (*s - '0');
			if (i > 1000)
				return (-1);

			s++;
		} while (*s != '.' && *s != '%');
	}

	if (*s == '.')
	{
		if (s[1] < '0' || s[1] > '9' || s[2] != '%')
			return (-1);

		i += s[1] - '0';
	}

	if (i > 1000)
		return (-1);

	*ss = s;

	return (i);
}

command_t GetCommandT(const char* name)
{
	command_t cmd;
	int          i, j;
	const char*  s;

	memset(&cmd, 0, sizeof(cmd));
	cmd.type         = BadMapping;
	cmd.multi_press  = 0;
	cmd.button_norpt = 0;

	if (!strcmp(name, "None"))
		cmd.type = NoMapping;
	else if (!strncmp(name, "Joypad", 6))
	{
		if (name[6] < '1' || name[6] > '8' || name[7] != ' ')
			return (cmd);

		if (!strncmp(name + 8, "Axis ", 5))
		{
			cmd.axis.joypad.idx = name[6] - '1';
			s                   = name + 13;

			if (!strncmp(s, "Left/Right ", 11))
			{
				j = 0;
				i = 0;
				s += 11;
			}
			else if (!strncmp(s, "Right/Left ", 11))
			{
				j = 0;
				i = 1;
				s += 11;
			}
			else if (!strncmp(s, "Up/Down ", 8))
			{
				j = 1;
				i = 0;
				s += 8;
			}
			else if (!strncmp(s, "Down/Up ", 8))
			{
				j = 1;
				i = 1;
				s += 8;
			}
			else if (!strncmp(s, "Y/A ", 4))
			{
				j = 2;
				i = 0;
				s += 4;
			}
			else if (!strncmp(s, "A/Y ", 4))
			{
				j = 2;
				i = 1;
				s += 4;
			}
			else if (!strncmp(s, "X/B ", 4))
			{
				j = 3;
				i = 0;
				s += 4;
			}
			else if (!strncmp(s, "B/X ", 4))
			{
				j = 3;
				i = 1;
				s += 4;
			}
			else if (!strncmp(s, "L/R ", 4))
			{
				j = 4;
				i = 0;
				s += 4;
			}
			else if (!strncmp(s, "R/L ", 4))
			{
				j = 4;
				i = 1;
				s += 4;
			}
			else
				return (cmd);

			cmd.axis.joypad.axis   = j;
			cmd.axis.joypad.invert = i;
			i                      = get_threshold(&s);
			if (i < 0)
				return (cmd);
			cmd.axis.joypad.threshold = (i - 1) * 256 / 1000;

			cmd.type = AxisJoypad;
		}
		else
		{
			cmd.button.joypad.idx = name[6] - '1';
			s                     = name + 8;
			i                     = 0;

			if ((cmd.button.joypad.toggle = strncmp(s, "Toggle", 6) ? 0 : 1))
				s += i = 6;
			if ((cmd.button.joypad.sticky = strncmp(s, "Sticky", 6) ? 0 : 1))
				s += i = 6;
			if ((cmd.button.joypad.turbo = strncmp(s, "Turbo", 5) ? 0 : 1))
				s += i = 5;

			if (cmd.button.joypad.toggle && !(cmd.button.joypad.sticky || cmd.button.joypad.turbo))
				return (cmd);

			if (i)
			{
				if (*s != ' ')
					return (cmd);
				s++;
			}

			i = 0;

			if (!strncmp(s, "Up", 2))
			{
				i |= SNES_UP_MASK;
				s += 2;
				if (*s == '+')
					s++;
			}
			if (!strncmp(s, "Down", 4))
			{
				i |= SNES_DOWN_MASK;
				s += 4;
				if (*s == '+')
					s++;
			}
			if (!strncmp(s, "Left", 4))
			{
				i |= SNES_LEFT_MASK;
				s += 4;
				if (*s == '+')
					s++;
			}
			if (!strncmp(s, "Right", 5))
			{
				i |= SNES_RIGHT_MASK;
				s += 5;
				if (*s == '+')
					s++;
			}

			if (*s == 'A')
			{
				i |= SNES_A_MASK;
				s++;
				if (*s == '+')
					s++;
			}
			if (*s == 'B')
			{
				i |= SNES_B_MASK;
				s++;
				if (*s == '+')
					s++;
			}
			if (*s == 'X')
			{
				i |= SNES_X_MASK;
				s++;
				if (*s == '+')
					s++;
			}
			if (*s == 'Y')
			{
				i |= SNES_Y_MASK;
				s++;
				if (*s == '+')
					s++;
			}
			if (*s == 'L')
			{
				i |= SNES_TL_MASK;
				s++;
				if (*s == '+')
					s++;
			}
			if (*s == 'R')
			{
				i |= SNES_TR_MASK;
				s++;
				if (*s == '+')
					s++;
			}

			if (!strncmp(s, "Start", 5))
			{
				i |= SNES_START_MASK;
				s += 5;
				if (*s == '+')
					s++;
			}
			if (!strncmp(s, "Select", 6))
			{
				i |= SNES_SELECT_MASK;
				s += 6;
			}

			if (i == 0 || *s != 0 || *(s - 1) == '+')
				return (cmd);

			cmd.button.joypad.buttons = i;

			cmd.type = ButtonJoypad;
		}
	}
	else if (!strncmp(name, "Mouse", 5))
	{
		if (name[5] < '1' || name[5] > '2' || name[6] != ' ')
			return (cmd);

		cmd.button.mouse.idx = name[5] - '1';
		s                    = name + 7;
		i                    = 0;

		if ((cmd.button.mouse.left = (*s == 'L')))
			s += i = 1;
		if ((cmd.button.mouse.right = (*s == 'R')))
			s += i = 1;

		if (i == 0 || *s != 0)
			return (cmd);

		cmd.type = ButtonMouse;
	}
	else if (!strncmp(name, "Superscope ", 11))
	{
		s = name + 11;
		i = 0;

		if ((cmd.button.scope.aim_offscreen = strncmp(s, "AimOffscreen", 12) ? 0 : 1))
		{
			s += i = 12;
			if (*s == ' ')
				s++;
			else if (*s != 0)
				return (cmd);
		}
		if ((cmd.button.scope.fire = strncmp(s, "Fire", 4) ? 0 : 1))
		{
			s += i = 4;
			if (*s == '+')
				s++;
		}
		if ((cmd.button.scope.cursor = strncmp(s, "Cursor", 6) ? 0 : 1))
		{
			s += i = 6;
			if (*s == '+')
				s++;
		}
		if ((cmd.button.scope.turbo = strncmp(s, "ToggleTurbo", 11) ? 0 : 1))
		{
			s += i = 11;
			if (*s == '+')
				s++;
		}
		if ((cmd.button.scope.pause = strncmp(s, "Pause", 5) ? 0 : 1))
		{
			s += i = 5;
		}

		if (i == 0 || *s != 0 || *(s - 1) == '+')
			return (cmd);

		cmd.type = ButtonSuperscope;
	}
	else if (!strncmp(name, "Justifier", 9))
	{
		if (name[9] < '1' || name[9] > '2' || name[10] != ' ')
			return (cmd);

		cmd.button.justifier.idx = name[9] - '1';
		s                        = name + 11;
		i                        = 0;

		if ((cmd.button.justifier.aim_offscreen = strncmp(s, "AimOffscreen", 12) ? 0 : 1))
		{
			s += i = 12;
			if (*s == ' ')
				s++;
			else if (*s != 0)
				return (cmd);
		}
		if ((cmd.button.justifier.trigger = strncmp(s, "Trigger", 7) ? 0 : 1))
		{
			s += i = 7;
			if (*s == '+')
				s++;
		}
		if ((cmd.button.justifier.start = strncmp(s, "Start", 5) ? 0 : 1))
		{
			s += i = 5;
		}

		if (i == 0 || *s != 0 || *(s - 1) == '+')
			return (cmd);

		cmd.type = ButtonJustifier;
	}
	else if (!strncmp(name, "Pointer ", 8))
	{
		s = name + 8;
		i = 0;

		if ((cmd.pointer.aim_mouse0 = strncmp(s, "Mouse1", 6) ? 0 : 1))
		{
			s += i = 6;
			if (*s == '+')
				s++;
		}
		if ((cmd.pointer.aim_mouse1 = strncmp(s, "Mouse2", 6) ? 0 : 1))
		{
			s += i = 6;
			if (*s == '+')
				s++;
		}
		if ((cmd.pointer.aim_scope = strncmp(s, "Superscope", 10) ? 0 : 1))
		{
			s += i = 10;
			if (*s == '+')
				s++;
		}
		if ((cmd.pointer.aim_justifier0 = strncmp(s, "Justifier1", 10) ? 0 : 1))
		{
			s += i = 10;
			if (*s == '+')
				s++;
		}
		if ((cmd.pointer.aim_justifier1 = strncmp(s, "Justifier2", 10) ? 0 : 1))
		{
			s += i = 10;
		}

		if (i == 0 || *s != 0 || *(s - 1) == '+')
			return (cmd);

		cmd.type = Pointer;
	}
	else if (!strncmp(name, "ButtonToPointer ", 16))
	{
		if (name[16] < '1' || name[16] > '8')
			return (cmd);

		cmd.button.pointer.idx = name[16] - '1';
		s                      = name + 17;
		i                      = 0;

		if ((cmd.button.pointer.UD = (*s == 'u' ? -1 : (*s == 'd' ? 1 : 0))))
			s += i = 1;
		if ((cmd.button.pointer.LR = (*s == 'l' ? -1 : (*s == 'r' ? 1 : 0))))
			s += i = 1;

		if (i == 0 || *(s++) != ' ')
			return (cmd);

		for (i = 0; i < 4; i++)
			if (!strcmp(s, speed_names[i]))
				break;
		if (i > 3)
			return (cmd);

		cmd.button.pointer.speed_type = i;

		cmd.type = ButtonPseudopointer;
	}
	else if (!strncmp(name, "AxisToPointer ", 14))
	{
		if (name[14] < '1' || name[14] > '8')
			return (cmd);

		cmd.axis.pointer.idx = name[14] - '1';
		s                    = name + 15;
		i                    = 0;

		if (*s == 'h')
			cmd.axis.pointer.HV = 0;
		else if (*s == 'v')
			cmd.axis.pointer.HV = 1;
		else
			return (cmd);

		if (s[1] != ' ')
			return (cmd);

		s += 2;
		if ((cmd.axis.pointer.invert = *s == '-'))
			s++;

		for (i = 0; i < 4; i++)
			if (!strcmp(s, speed_names[i]))
				break;
		if (i > 3)
			return (cmd);

		cmd.axis.pointer.speed_type = i;

		cmd.type = AxisPseudopointer;
	}
	else if (!strncmp(name, "AxisToButtons ", 14))
	{
		s = name + 14;

		if (s[0] == '0')
		{
			if (s[1] != '/')
				return (cmd);

			cmd.axis.button.negbutton = 0;
			s += 2;
		}
		else
		{
			i = 0;
			do
			{
				if (*s < '0' || *s > '9')
					return (cmd);

				i = i * 10 + *s - '0';
				if (i > 255)
					return (cmd);
			} while (*++s != '/');

			cmd.axis.button.negbutton = i;
			s++;
		}

		if (s[0] == '0')
		{
			if (s[1] != ' ')
				return (cmd);

			cmd.axis.button.posbutton = 0;
			s += 2;
		}
		else
		{
			i = 0;
			do
			{
				if (*s < '0' || *s > '9')
					return (cmd);

				i = i * 10 + *s - '0';
				if (i > 255)
					return (cmd);
			} while (*++s != ' ');

			cmd.axis.button.posbutton = i;
			s++;
		}

		i = get_threshold(&s);
		if (i < 0)
			return (cmd);
		cmd.axis.button.threshold = (i - 1) * 256 / 1000;

		cmd.type = AxisPseudobuttons;
	}
	else if (!strncmp(name, "MULTI#", 6))
	{
		i = strtol(name + 6, (char**) &s, 10);
		if (s != NULL && *s != '\0')
			return (cmd);
		if (i >= (int) multis.size())
			return (cmd);

		cmd.button.multi_idx = i;
		cmd.type             = ButtonMulti;
	}
	else if (((name[0] == '+' && name[1] == '{') || name[0] == '{') && name[strlen(name) - 1] == '}')
	{
		if (multis.size() > 2147483640)
		{
			fprintf(stderr, "Too many multis!");
			return (cmd);
		}

		std::string x;
		int    n;

		j = 2;
		for (i = (name[0] == '+') ? 2 : 1; name[i] != '\0'; i++)
		{
			if (name[i] == ',' || name[i] == ';')
			{
				if (name[i] == ';')
					j++;
				if (++j > 2147483640)
				{
					fprintf(stderr, "Multi too long!");
					return (cmd);
				}
			}

			if (name[i] == '{')
				return (cmd);
		}

		command_t* c = (command_t*) calloc(j, sizeof(command_t));
		if (c == NULL)
		{
			perror("malloc error while parsing multi");
			return (cmd);
		}

		n = 0;
		i = (name[0] == '+') ? 2 : 1;

		do
		{
			if (name[i] == ';')
			{
				c[n].type         = NoMapping;
				c[n].multi_press  = 0;
				c[n].button_norpt = 0;

				j = i;
			}
			else if (name[i] == ',')
			{
				free(c);
				return (cmd);
			}
			else
			{
				uint8_t press = 0;

				if (name[0] == '+')
				{
					if (name[i] == '+')
						press = 1;
					else if (name[i] == '-')
						press = 2;
					else
					{
						free(c);
						return (cmd);
					}

					i++;
				}

				for (j = i; name[j] != ';' && name[j] != ',' && name[j] != '}'; j++)
					;

				x.assign(name + i, j - i);
				c[n]             = GetCommandT(x.c_str());
				c[n].multi_press = press;

				if (maptype(c[n].type) != MAP_BUTTON)
				{
					free(c);
					return (cmd);
				}

				if (name[j] == ';')
					j--;
			}

			i = j + 1;
			n++;
		} while (name[i] != '\0');

		c[n].type        = NoMapping;
		c[n].multi_press = 3;

		multis.push_back(c);

		cmd.button.multi_idx = multis.size() - 1;
		cmd.type             = ButtonMulti;
	}
	else
	{
		i = findstr(name, command_names, LAST_COMMAND);
		if (i < 0)
			return (cmd);

		cmd.type           = ButtonCommand;
		cmd.button.command = i;
	}

	return (cmd);
}

const char** GetAllSnesCommands(void)
{
	return (command_names);
}

command_t GetMapping(uint32_t id)
{
	if (keymap.count(id) == 0)
	{
		command_t cmd;
		cmd.type = NoMapping;
		return (cmd);
	}
	else
		return (keymap[id]);
}

static const char* maptypename(int t)
{
	switch (t)
	{
	case MAP_NONE:
		return ("unmapped");
	case MAP_BUTTON:
		return ("button");
	case MAP_AXIS:
		return ("axis");
	case MAP_POINTER:
		return ("pointer");
	default:
		return ("unknown");
	}
}

void UnmapID(uint32_t id)
{
	for (int i = 0; i < NUMCTLS + 1; i++)
		pollmap[i].erase(id);

	if (mouse[0].ID == id)
		mouse[0].ID = InvalidControlID;
	if (mouse[1].ID == id)
		mouse[1].ID = InvalidControlID;
	if (superscope.ID == id)
		superscope.ID = InvalidControlID;
	if (justifier.ID[0] == id)
		justifier.ID[0] = InvalidControlID;
	if (justifier.ID[1] == id)
		justifier.ID[1] = InvalidControlID;

	if (id >= PseudoPointerBase)
		pseudopointer[id - PseudoPointerBase].mapped = false;

	keymap.erase(id);
}

bool MapButton(uint32_t id, command_t mapping, bool poll)
{
	int t;

	if (id == InvalidControlID)
	{
		fprintf(stderr, "Cannot map InvalidControlID\n");
		return (false);
	}

	t = maptype(mapping.type);

	if (t == MAP_NONE)
	{
		UnmapID(id);
		return (true);
	}

	if (t != MAP_BUTTON)
		return (false);

	t = maptype(GetMapping(id).type);

	if (t != MAP_NONE && t != MAP_BUTTON)
		fprintf(stderr, "WARNING: Remapping ID 0x%08x from %s to button\n", id, maptypename(t));

	if (id >= PseudoPointerBase)
	{
		fprintf(stderr, "ERROR: Refusing to map pseudo-pointer #%d as a button\n", id - PseudoPointerBase);
		return (false);
	}

	t = -1;

	if (poll)
	{
		if (id >= PseudoButtonBase)
			fprintf(stderr, "INFO: Ignoring attempt to set pseudo-button #%d to polling\n", id - PseudoButtonBase);
		else
		{
			switch (mapping.type)
			{
			case ButtonJoypad:
				t = JOYPAD0 + mapping.button.joypad.idx;
				break;

			case ButtonMouse:
				t = MOUSE0 + mapping.button.mouse.idx;
				break;

			case ButtonSuperscope:
				t = SUPERSCOPE;
				break;

			case ButtonJustifier:
				t = ONE_JUSTIFIER + mapping.button.justifier.idx;
				break;

			case ButtonCommand:
			case ButtonPseudopointer:
			case ButtonPort:
			case ButtonMulti:
				t = POLL_ALL;
				break;
			}
		}
	}

	UnmapID(id);

	keymap[id] = mapping;

	if (t >= 0)
		pollmap[t].insert(id);

	return (true);
}

void ReportButton(uint32_t id, bool pressed)
{
	if (keymap.count(id) == 0)
		return;

	if (keymap[id].type == NoMapping)
		return;

	if (maptype(keymap[id].type) != MAP_BUTTON)
	{
		fprintf(stderr, "ERROR: ReportButton called on %s ID 0x%08x\n", maptypename(maptype(keymap[id].type)), id);
		return;
	}

	if (keymap[id].type == ButtonCommand)    // skips the "already-pressed check" unless it's a command, as a hack to work around the following problem:
		if (keymap[id].button_norpt == pressed) // FIXME: this makes the controls "stick" after loading a savestate while recording a movie and holding any button
			return;

	keymap[id].button_norpt = pressed;

	ApplyCommand(keymap[id], pressed, 0);
}

bool MapPointer(uint32_t id, command_t mapping, bool poll)
{
	int t;

	if (id == InvalidControlID)
	{
		fprintf(stderr, "Cannot map InvalidControlID\n");
		return (false);
	}

	t = maptype(mapping.type);

	if (t == MAP_NONE)
	{
		UnmapID(id);
		return (true);
	}

	if (t != MAP_POINTER)
		return (false);

	t = maptype(GetMapping(id).type);

	if (t != MAP_NONE && t != MAP_POINTER)
		fprintf(stderr, "WARNING: Remapping ID 0x%08x from %s to pointer\n", id, maptypename(t));

	if (id < PseudoPointerBase && id >= PseudoButtonBase)
	{
		fprintf(stderr, "ERROR: Refusing to map pseudo-button #%d as a pointer\n", id - PseudoButtonBase);
		return (false);
	}

	if (mapping.type == Pointer)
	{
		if (mapping.pointer.aim_mouse0 && mouse[0].ID != InvalidControlID && mouse[0].ID != id)
		{
			fprintf(stderr, "ERROR: Rejecting attempt to control Mouse1 with two pointers\n");
			return (false);
		}

		if (mapping.pointer.aim_mouse1 && mouse[1].ID != InvalidControlID && mouse[1].ID != id)
		{
			fprintf(stderr, "ERROR: Rejecting attempt to control Mouse2 with two pointers\n");
			return (false);
		}

		if (mapping.pointer.aim_scope && superscope.ID != InvalidControlID && superscope.ID != id)
		{
			fprintf(stderr, "ERROR: Rejecting attempt to control SuperScope with two pointers\n");
			return (false);
		}

		if (mapping.pointer.aim_justifier0 && justifier.ID[0] != InvalidControlID && justifier.ID[0] != id)
		{
			fprintf(stderr, "ERROR: Rejecting attempt to control Justifier1 with two pointers\n");
			return (false);
		}

		if (mapping.pointer.aim_justifier1 && justifier.ID[1] != InvalidControlID && justifier.ID[1] != id)
		{
			fprintf(stderr, "ERROR: Rejecting attempt to control Justifier2 with two pointers\n");
			return (false);
		}
	}

	UnmapID(id);

	if (poll)
	{
		if (id >= PseudoPointerBase)
			fprintf(stderr, "INFO: Ignoring attempt to set pseudo-pointer #%d to polling\n", id - PseudoPointerBase);
		else
		{
			switch (mapping.type)
			{
			case Pointer:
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
				break;

			case PointerPort:
				pollmap[POLL_ALL].insert(id);
				break;
			}
		}
	}

	if (id >= PseudoPointerBase)
		pseudopointer[id - PseudoPointerBase].mapped = true;

	keymap[id] = mapping;

	if (mapping.pointer.aim_mouse0)
		mouse[0].ID = id;
	if (mapping.pointer.aim_mouse1)
		mouse[1].ID = id;
	if (mapping.pointer.aim_scope)
		superscope.ID = id;
	if (mapping.pointer.aim_justifier0)
		justifier.ID[0] = id;
	if (mapping.pointer.aim_justifier1)
		justifier.ID[1] = id;

	return (true);
}

void ReportPointer(uint32_t id, int16_t x, int16_t y)
{
	if (keymap.count(id) == 0)
		return;

	if (keymap[id].type == NoMapping)
		return;

	if (maptype(keymap[id].type) != MAP_POINTER)
	{
		fprintf(stderr, "ERROR: ReportPointer called on %s ID 0x%08x\n", maptypename(maptype(keymap[id].type)), id);
		return;
	}

	ApplyCommand(keymap[id], x, y);
}

bool MapAxis(uint32_t id, command_t mapping, bool poll)
{
	int t;

	if (id == InvalidControlID)
	{
		fprintf(stderr, "Cannot map InvalidControlID\n");
		return (false);
	}

	t = maptype(mapping.type);

	if (t == MAP_NONE)
	{
		UnmapID(id);
		return (true);
	}

	if (t != MAP_AXIS)
		return (false);

	t = maptype(GetMapping(id).type);

	if (t != MAP_NONE && t != MAP_AXIS)
		fprintf(stderr, "WARNING: Remapping ID 0x%08x from %s to axis\n", id, maptypename(t));

	if (id >= PseudoPointerBase)
	{
		fprintf(stderr, "ERROR: Refusing to map pseudo-pointer #%d as an axis\n", id - PseudoPointerBase);
		return (false);
	}

	t = -1;

	if (poll)
	{
		switch (mapping.type)
		{
		case AxisJoypad:
			t = JOYPAD0 + mapping.axis.joypad.idx;
			break;

		case AxisPseudopointer:
		case AxisPseudobuttons:
		case AxisPort:
			t = POLL_ALL;
			break;
		}
	}

	UnmapID(id);

	keymap[id] = mapping;

	if (t >= 0)
		pollmap[t].insert(id);

	return (true);
}

void ReportAxis(uint32_t id, int16_t value)
{
	if (keymap.count(id) == 0)
		return;

	if (keymap[id].type == NoMapping)
		return;

	if (maptype(keymap[id].type) != MAP_AXIS)
	{
		fprintf(stderr, "ERROR: ReportAxis called on %s ID 0x%08x\n", maptypename(maptype(keymap[id].type)), id);
		return;
	}

	ApplyCommand(keymap[id], value, 0);
}

static int32_t ApplyMulti(command_t* multi, int32_t pos, int16_t data1)
{
	while (1)
	{
		if (multi[pos].multi_press == 3)
			return (-1);

		if (multi[pos].type == NoMapping)
			break;

		if (multi[pos].multi_press)
			ApplyCommand(multi[pos], multi[pos].multi_press == 1, 0);
		else
			ApplyCommand(multi[pos], data1, 0);

		pos++;
	}

	return (pos + 1);
}

void ApplyCommand(command_t cmd, int16_t data1, int16_t data2)
{
	int i;

	switch (cmd.type)
	{
	case NoMapping:
		return;

	case ButtonJoypad:
		if (cmd.button.joypad.toggle)
		{
			if (!data1)
				return;

			uint16_t r = cmd.button.joypad.buttons;

			if (cmd.button.joypad.turbo)
				joypad[cmd.button.joypad.idx].toggleturbo ^= r;
			if (cmd.button.joypad.sticky)
				joypad[cmd.button.joypad.idx].togglestick ^= r;
		}
		else
		{
			uint16_t r, s, t, st;

			s = t = st = 0;
			r          = cmd.button.joypad.buttons;
			st         = r & joypad[cmd.button.joypad.idx].togglestick & joypad[cmd.button.joypad.idx].toggleturbo;
			r ^= st;
			t = r & joypad[cmd.button.joypad.idx].toggleturbo;
			r ^= t;
			s = r & joypad[cmd.button.joypad.idx].togglestick;
			r ^= s;

			if (cmd.button.joypad.turbo && cmd.button.joypad.sticky)
			{
				uint16_t x = r;
				r        = st;
				st       = x;
				x        = s;
				s        = t;
				t        = x;
			}
			else if (cmd.button.joypad.turbo)
			{
				uint16_t x = r;
				r        = t;
				t        = x;
				x        = s;
				s        = st;
				st       = x;
			}
			else if (cmd.button.joypad.sticky)
			{
				uint16_t x = r;
				r        = s;
				s        = x;
				x        = t;
				t        = st;
				st       = x;
			}

			if (data1)
			{
				if (cmd.button.joypad.buttons & (SNES_LEFT_MASK | SNES_RIGHT_MASK))
				{
					// if we're pressing left or right, then unpress and unturbo them both first
					// so we don't end up hittnig left AND right accidentally.
					// Note though that the user can still do it on purpose, if Settings.UpAndDown = true.
					// This is a feature, look up glitches in tLoZ:aLttP to find out why.
					joypad[cmd.button.joypad.idx].buttons &= ~(SNES_LEFT_MASK | SNES_RIGHT_MASK);
					joypad[cmd.button.joypad.idx].turbos &= ~(SNES_LEFT_MASK | SNES_RIGHT_MASK);
				}

				if (cmd.button.joypad.buttons & (SNES_UP_MASK | SNES_DOWN_MASK))
				{
					// and ditto for up/down
					joypad[cmd.button.joypad.idx].buttons &= ~(SNES_UP_MASK | SNES_DOWN_MASK);
					joypad[cmd.button.joypad.idx].turbos &= ~(SNES_UP_MASK | SNES_DOWN_MASK);
				}

				joypad[cmd.button.joypad.idx].buttons |= r;
				joypad[cmd.button.joypad.idx].turbos |= t;
				joypad[cmd.button.joypad.idx].buttons ^= s;
				joypad[cmd.button.joypad.idx].buttons &= ~(joypad[cmd.button.joypad.idx].turbos & st);
				joypad[cmd.button.joypad.idx].turbos ^= st;
			}
			else
			{
				joypad[cmd.button.joypad.idx].buttons &= ~r;
				joypad[cmd.button.joypad.idx].buttons &= ~(joypad[cmd.button.joypad.idx].turbos & t);
				joypad[cmd.button.joypad.idx].turbos &= ~t;
			}
		}

		return;

	case ButtonMouse:
		i = 0;
		if (cmd.button.mouse.left)
			i |= 0x40;
		if (cmd.button.mouse.right)
			i |= 0x80;

		if (data1)
			mouse[cmd.button.mouse.idx].buttons |= i;
		else
			mouse[cmd.button.mouse.idx].buttons &= ~i;

		return;

	case ButtonSuperscope:
		i = 0;
		if (cmd.button.scope.fire)
			i |= SUPERSCOPE_FIRE;
		if (cmd.button.scope.cursor)
			i |= SUPERSCOPE_CURSOR;
		if (cmd.button.scope.pause)
			i |= SUPERSCOPE_PAUSE;
		if (cmd.button.scope.aim_offscreen)
			i |= SUPERSCOPE_OFFSCREEN;

		if (data1)
		{
			superscope.phys_buttons |= i;

			if (cmd.button.scope.turbo)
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
		}
		else
		{
			superscope.phys_buttons &= ~i;
			superscope.next_buttons &= SUPERSCOPE_OFFSCREEN | ~i;
		}

		return;

	case ButtonJustifier:
		i = 0;
		if (cmd.button.justifier.trigger)
			i |= JUSTIFIER_TRIGGER;
		if (cmd.button.justifier.start)
			i |= JUSTIFIER_START;
		if (cmd.button.justifier.aim_offscreen)
			justifier.offscreen[cmd.button.justifier.idx] = data1 ? 1 : 0;
		i >>= cmd.button.justifier.idx;

		if (data1)
			justifier.buttons |= i;
		else
			justifier.buttons &= ~i;

		return;

	case ButtonCommand:
		if (((enum command_numbers) cmd.button.command) >= LAST_COMMAND)
		{
			fprintf(stderr, "Unknown command %04x\n", cmd.button.command);
			return;
		}

		if (data1)
		{
			switch ((enum command_numbers)(i = cmd.button.command))
			{
			case ExitEmu:
				Exit();
				break;

			case IncFrameTime: // Increase emulated frame time by 1ms
				Settings.FrameTime += 1000;
				sprintf(buf, "Emulated frame time: %dms", Settings.FrameTime / 1000);
				break;

			case DecFrameTime: // Decrease emulated frame time by 1ms
				if (Settings.FrameTime >= 1000)
					Settings.FrameTime -= 1000;
				sprintf(buf, "Emulated frame time: %dms", Settings.FrameTime / 1000);
				break;

			case IncTurboSpeed:
				if (turbo_time >= 120)
					break;
				turbo_time++;
				sprintf(buf, "Turbo speed: %d", turbo_time);
				break;

			case DecTurboSpeed:
				if (turbo_time <= 1)
					break;
				turbo_time--;
				sprintf(buf, "Turbo speed: %d", turbo_time);
				break;

			case Pause:
				Settings.Paused = !Settings.Paused;
				DisplayStateChange("Pause", Settings.Paused);
				break;

			case SoundChannel0:
			case SoundChannel1:
			case SoundChannel2:
			case SoundChannel3:
			case SoundChannel4:
			case SoundChannel5:
			case SoundChannel6:
			case SoundChannel7:
				ToggleSoundChannel(i - SoundChannel0);
				break;

			case SoundChannelsOn:
				ToggleSoundChannel(8);
				break;

			case SwapJoypads:
				if ((curcontrollers[0] != NONE && !(curcontrollers[0] >= JOYPAD0 && curcontrollers[0] <= JOYPAD7)))
				{
					break;
				}

				if ((curcontrollers[1] != NONE && !(curcontrollers[1] >= JOYPAD0 && curcontrollers[1] <= JOYPAD7)))
				{
					break;
				}

				newcontrollers[1] = curcontrollers[0];
				newcontrollers[0] = curcontrollers[1];
				break;

			case LAST_COMMAND:
				break;
			}
		}

		return;

	case Pointer:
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

	case ButtonPseudopointer:
		if (data1)
		{
			if (cmd.button.pointer.UD)
			{
				if (!pseudopointer[cmd.button.pointer.idx].V_adj)
					pseudopointer[cmd.button.pointer.idx].V_adj = cmd.button.pointer.UD * ptrspeeds[cmd.button.pointer.speed_type];
				pseudopointer[cmd.button.pointer.idx].V_var = (cmd.button.pointer.speed_type == 0);
			}

			if (cmd.button.pointer.LR)
			{
				if (!pseudopointer[cmd.button.pointer.idx].H_adj)
					pseudopointer[cmd.button.pointer.idx].H_adj = cmd.button.pointer.LR * ptrspeeds[cmd.button.pointer.speed_type];
				pseudopointer[cmd.button.pointer.idx].H_var = (cmd.button.pointer.speed_type == 0);
			}
		}
		else
		{
			if (cmd.button.pointer.UD)
			{
				pseudopointer[cmd.button.pointer.idx].V_adj = 0;
				pseudopointer[cmd.button.pointer.idx].V_var = false;
			}

			if (cmd.button.pointer.LR)
			{
				pseudopointer[cmd.button.pointer.idx].H_adj = 0;
				pseudopointer[cmd.button.pointer.idx].H_var = false;
			}
		}

		return;

	case AxisJoypad:
	{
		uint16_t pos, neg;

		switch (cmd.axis.joypad.axis)
		{
		case 0:
			neg = SNES_LEFT_MASK;
			pos = SNES_RIGHT_MASK;
			break;
		case 1:
			neg = SNES_UP_MASK;
			pos = SNES_DOWN_MASK;
			break;
		case 2:
			neg = SNES_Y_MASK;
			pos = SNES_A_MASK;
			break;
		case 3:
			neg = SNES_X_MASK;
			pos = SNES_B_MASK;
			break;
		case 4:
			neg = SNES_TL_MASK;
			pos = SNES_TR_MASK;
			break;
		default:
			return;
		}

		if (cmd.axis.joypad.invert)
			data1 = -data1;

		uint16_t p, r;

		p = r = 0;
		if (data1 > ((cmd.axis.joypad.threshold + 1) * 127))
			p |= pos;
		else
			r |= pos;

		if (data1 <= ((cmd.axis.joypad.threshold + 1) * -127))
			p |= neg;
		else
			r |= neg;

		joypad[cmd.axis.joypad.idx].buttons |= p;
		joypad[cmd.axis.joypad.idx].buttons &= ~r;
		joypad[cmd.axis.joypad.idx].turbos &= ~(p | r);

		return;
	}

	case AxisPseudopointer:
		if (data1 == 0)
		{
			if (cmd.axis.pointer.HV)
			{
				pseudopointer[cmd.axis.pointer.idx].V_adj = 0;
				pseudopointer[cmd.axis.pointer.idx].V_var = false;
			}
			else
			{
				pseudopointer[cmd.axis.pointer.idx].H_adj = 0;
				pseudopointer[cmd.axis.pointer.idx].H_var = false;
			}
		}
		else
		{
			if (cmd.axis.pointer.invert)
				data1 = -data1;

			if (cmd.axis.pointer.HV)
			{
				if (!pseudopointer[cmd.axis.pointer.idx].V_adj)
					pseudopointer[cmd.axis.pointer.idx].V_adj = (int16_t) ((int32_t) data1 * ptrspeeds[cmd.axis.pointer.speed_type] / 32767);
				pseudopointer[cmd.axis.pointer.idx].V_var = (cmd.axis.pointer.speed_type == 0);
			}
			else
			{
				if (!pseudopointer[cmd.axis.pointer.idx].H_adj)
					pseudopointer[cmd.axis.pointer.idx].H_adj = (int16_t) ((int32_t) data1 * ptrspeeds[cmd.axis.pointer.speed_type] / 32767);
				pseudopointer[cmd.axis.pointer.idx].H_var = (cmd.axis.pointer.speed_type == 0);
			}
		}

		return;

	case AxisPseudobuttons:
		if (data1 > ((cmd.axis.button.threshold + 1) * 127))
		{
			if (!pseudobuttons[cmd.axis.button.posbutton])
			{
				pseudobuttons[cmd.axis.button.posbutton] = 1;
				ReportButton(PseudoButtonBase + cmd.axis.button.posbutton, true);
			}
		}
		else
		{
			if (pseudobuttons[cmd.axis.button.posbutton])
			{
				pseudobuttons[cmd.axis.button.posbutton] = 0;
				ReportButton(PseudoButtonBase + cmd.axis.button.posbutton, false);
			}
		}

		if (data1 <= ((cmd.axis.button.threshold + 1) * -127))
		{
			if (!pseudobuttons[cmd.axis.button.negbutton])
			{
				pseudobuttons[cmd.axis.button.negbutton] = 1;
				ReportButton(PseudoButtonBase + cmd.axis.button.negbutton, true);
			}
		}
		else
		{
			if (pseudobuttons[cmd.axis.button.negbutton])
			{
				pseudobuttons[cmd.axis.button.negbutton] = 0;
				ReportButton(PseudoButtonBase + cmd.axis.button.negbutton, false);
			}
		}

		return;

	case ButtonPort:
	case AxisPort:
	case PointerPort:
		HandlePortCommand(cmd, data1, data2);
		return;

	case ButtonMulti:
		if (cmd.button.multi_idx >= (int) multis.size())
			return;

		if (multis[cmd.button.multi_idx]->multi_press && !data1)
			return;

		i = ApplyMulti(multis[cmd.button.multi_idx], 0, data1);
		if (i >= 0)
		{
			struct exemulti* e = new struct exemulti;
			e->pos             = i;
			e->data1           = data1 != 0;
			e->script          = multis[cmd.button.multi_idx];
			exemultis.insert(e);
		}

		return;

	default:
		fprintf(stderr, "WARNING: Unknown command type %d\n", cmd.type);
		return;
	}
}

static void do_polling(int mp)
{
	std::set<uint32_t>::iterator itr;

	if (pollmap[mp].empty())
		return;

	for (itr = pollmap[mp].begin(); itr != pollmap[mp].end(); itr++)
	{
		switch (maptype(keymap[*itr].type))
		{
		case MAP_BUTTON:
		{
			bool pressed;
			if (PollButton(*itr, &pressed))
				ReportButton(*itr, pressed);
			break;
		}

		case MAP_AXIS:
		{
			int16_t value;
			if (PollAxis(*itr, &value))
				ReportAxis(*itr, value);
			break;
		}

		case MAP_POINTER:
		{
			int16_t x, y;
			if (PollPointer(*itr, &x, &y))
				ReportPointer(*itr, x, y);
			break;
		}

		default:
			break;
		}
	}
}

static void UpdatePolledMouse(int i)
{
	int16_t j;

	j = mouse[i - MOUSE0].cur_x - mouse[i - MOUSE0].old_x;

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
		int i;

		for (int n = 0; n < 2; n++)
		{
			for (int j = 0; j < 2; j++)
				read_idx[n][j] = 0;

			switch (i = curcontrollers[n])
			{
			case MP5:
				for (int j = 0, k = mp5[n].pads[j]; j < 4; k = mp5[n].pads[++j])
				{
					if (k == NONE)
						continue;
					do_polling(k);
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
				do_polling(i);
				break;

			case MOUSE0:
			case MOUSE1:
				do_polling(i);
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

				do_polling(i);
				break;

			case TWO_JUSTIFIERS:
				do_polling(TWO_JUSTIFIERS);
				// fall through

			case ONE_JUSTIFIER:
				justifier.buttons ^= JUSTIFIER_SELECT;
				do_polling(ONE_JUSTIFIER);
				break;

			default:
				break;
			}
		}
	}

	FLAG_LATCH = latch;
}

uint8_t ReadJOYSERn(int n)
{
	int i, j, r;

	if (n > 1)
		n -= 0x4016;
	assert(n == 0 || n == 1);

	uint8_t bits = (ICPU.OpenBus & ~3) | ((n == 1) ? 0x1c : 0);

	if (FLAG_LATCH)
	{
		switch (i = curcontrollers[n])
		{
		case MP5:
			return (bits | 2);

		case JOYPAD0:
		case JOYPAD1:
		case JOYPAD2:
		case JOYPAD3:
		case JOYPAD4:
		case JOYPAD5:
		case JOYPAD6:
		case JOYPAD7:
			return (bits | ((joypad[i - JOYPAD0].buttons & 0x8000) ? 1 : 0));

		case MOUSE0:
		case MOUSE1:
			mouse[i - MOUSE0].buttons += 0x10;
			if ((mouse[i - MOUSE0].buttons & 0x30) == 0x30)
				mouse[i - MOUSE0].buttons &= 0xcf;
			return (bits);

		case SUPERSCOPE:
			return (bits | ((superscope.read_buttons & 0x80) ? 1 : 0));

		case ONE_JUSTIFIER:
		case TWO_JUSTIFIERS:
			return (bits);

		default:
			return (bits);
		}
	}
	else
	{
		switch (i = curcontrollers[n])
		{
		case MP5:
			r = read_idx[n][FLAG_IOBIT(n) ? 0 : 1]++;
			j = FLAG_IOBIT(n) ? 0 : 2;

			for (i = 0; i < 2; i++, j++)
			{
				if (mp5[n].pads[j] == NONE)
					continue;
				if (r >= 16)
					bits |= 1 << i;
				else
					bits |= ((joypad[mp5[n].pads[j] - JOYPAD0].buttons & (0x8000 >> r)) ? 1 : 0) << i;
			}

			return (bits);

		case JOYPAD0:
		case JOYPAD1:
		case JOYPAD2:
		case JOYPAD3:
		case JOYPAD4:
		case JOYPAD5:
		case JOYPAD6:
		case JOYPAD7:
			if (read_idx[n][0] >= 16)
			{
				read_idx[n][0]++;
				return (bits | 1);
			}
			else
				return (bits | ((joypad[i - JOYPAD0].buttons & (0x8000 >> read_idx[n][0]++)) ? 1 : 0));

		case MOUSE0:
		case MOUSE1:
			if (read_idx[n][0] < 8)
			{
				read_idx[n][0]++;
				return (bits);
			}
			else if (read_idx[n][0] < 16)
				return (bits | ((mouse[i - MOUSE0].buttons & (0x8000 >> read_idx[n][0]++)) ? 1 : 0));
			else if (read_idx[n][0] < 24)
				return (bits | ((mouse[i - MOUSE0].delta_y & (0x800000 >> read_idx[n][0]++)) ? 1 : 0));
			else if (read_idx[n][0] < 32)
				return (bits | ((mouse[i - MOUSE0].delta_x & (0x80000000 >> read_idx[n][0]++)) ? 1 : 0));
			else
			{
				read_idx[n][0]++;
				return (bits | 1);
			}

		case SUPERSCOPE:
			if (read_idx[n][0] < 8)
				return (bits | ((superscope.read_buttons & (0x80 >> read_idx[n][0]++)) ? 1 : 0));
			else
			{
				read_idx[n][0]++;
				return (bits | 1);
			}

		case ONE_JUSTIFIER:
			if (read_idx[n][0] < 24)
				return (bits | ((0xaa7000 >> read_idx[n][0]++) & 1));
			else if (read_idx[n][0] < 32)
				return (bits | ((justifier.buttons & (JUSTIFIER_TRIGGER | JUSTIFIER_START | JUSTIFIER_SELECT) & (0x80000000 >> read_idx[n][0]++)) ? 1 : 0));
			else
			{
				read_idx[n][0]++;
				return (bits | 1);
			}

		case TWO_JUSTIFIERS:
			if (read_idx[n][0] < 24)
				return (bits | ((0xaa7000 >> read_idx[n][0]++) & 1));
			else if (read_idx[n][0] < 32)
				return (bits | ((justifier.buttons & (0x80000000 >> read_idx[n][0]++)) ? 1 : 0));
			else
			{
				read_idx[n][0]++;
				return (bits | 1);
			}

		default:
			read_idx[n][0]++;
			return (bits);
		}
	}
}

void DoAutoJoypad(void)
{
	int i, j;

	SetJoypadLatch(1);
	SetJoypadLatch(0);

	for (int n = 0; n < 2; n++)
	{
		switch (i = curcontrollers[n])
		{
		case MP5:
			j = FLAG_IOBIT(n) ? 0 : 2;
			for (i = 0; i < 2; i++, j++)
			{
				if (mp5[n].pads[j] == NONE)
					WRITE_WORD(Memory.FillRAM + 0x4218 + n * 2 + i * 4, 0);
				else
					WRITE_WORD(Memory.FillRAM + 0x4218 + n * 2 + i * 4, joypad[mp5[n].pads[j] - JOYPAD0].buttons);
			}

			read_idx[n][FLAG_IOBIT(n) ? 0 : 1] = 16;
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
			WRITE_WORD(Memory.FillRAM + 0x4218 + n * 2, joypad[i - JOYPAD0].buttons);
			WRITE_WORD(Memory.FillRAM + 0x421c + n * 2, 0);
			break;

		case MOUSE0:
		case MOUSE1:
			read_idx[n][0] = 16;
			WRITE_WORD(Memory.FillRAM + 0x4218 + n * 2, mouse[i - MOUSE0].buttons);
			WRITE_WORD(Memory.FillRAM + 0x421c + n * 2, 0);
			break;

		case SUPERSCOPE:
			read_idx[n][0]                 = 16;
			Memory.FillRAM[0x4218 + n * 2] = 0xff;
			Memory.FillRAM[0x4219 + n * 2] = superscope.read_buttons;
			WRITE_WORD(Memory.FillRAM + 0x421c + n * 2, 0);
			break;

		case ONE_JUSTIFIER:
		case TWO_JUSTIFIERS:
			read_idx[n][0] = 16;
			WRITE_WORD(Memory.FillRAM + 0x4218 + n * 2, 0x000e);
			WRITE_WORD(Memory.FillRAM + 0x421c + n * 2, 0);
			break;

		default:
			WRITE_WORD(Memory.FillRAM + 0x4218 + n * 2, 0);
			WRITE_WORD(Memory.FillRAM + 0x421c + n * 2, 0);
			break;
		}
	}
}

void ControlEOF(void)
{
	struct crosshair* c;
	int               i, j;

	PPU.GunVLatch = 1000; // i.e., never latch
	PPU.GunHLatch = 0;

	for (int n = 0; n < 2; n++)
	{
		switch (i = curcontrollers[n])
		{
		case MP5:
			for (j = 0, i = mp5[n].pads[j]; j < 4; i = mp5[n].pads[++j])
			{
				if (i == NONE)
					continue;

				if (++joypad[i - JOYPAD0].turbo_ct >= turbo_time)
				{
					joypad[i - JOYPAD0].turbo_ct = 0;
					joypad[i - JOYPAD0].buttons ^= joypad[i - JOYPAD0].turbos;
				}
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
			if (++joypad[i - JOYPAD0].turbo_ct >= turbo_time)
			{
				joypad[i - JOYPAD0].turbo_ct = 0;
				joypad[i - JOYPAD0].buttons ^= joypad[i - JOYPAD0].turbos;
			}

			break;

		case MOUSE0:
		case MOUSE1:
			c = &mouse[i - MOUSE0].crosshair;
			break;

		case SUPERSCOPE:
			if (n == 1 && !(superscope.phys_buttons & SUPERSCOPE_OFFSCREEN))
			{
				if (superscope.next_buttons & (SUPERSCOPE_FIRE | SUPERSCOPE_CURSOR))
					DoGunLatch(superscope.x, superscope.y);

				c = &superscope.crosshair;
			}

			break;

		case TWO_JUSTIFIERS:
			if (n == 1 && !justifier.offscreen[1])
			{
				c = &justifier.crosshair[1];
			}

			i = (justifier.buttons & JUSTIFIER_SELECT) ? 1 : 0;
			goto do_justifier;

		case ONE_JUSTIFIER:
			i = (justifier.buttons & JUSTIFIER_SELECT) ? -1 : 0;

		do_justifier:
			if (n == 1)
			{
				if (i >= 0 && !justifier.offscreen[i])
					DoGunLatch(justifier.x[i], justifier.y[i]);

				if (!justifier.offscreen[0])
				{
					c = &justifier.crosshair[0];
				}
			}

			break;

		default:
			break;
		}
	}

	for (int n = 0; n < 8; n++)
	{
		if (!pseudopointer[n].mapped)
			continue;

		if (pseudopointer[n].H_adj)
		{
			pseudopointer[n].x += pseudopointer[n].H_adj;
			if (pseudopointer[n].x < 0)
				pseudopointer[n].x = 0;
			else if (pseudopointer[n].x > 255)
				pseudopointer[n].x = 255;

			if (pseudopointer[n].H_var)
			{
				if (pseudopointer[n].H_adj < 0)
				{
					if (pseudopointer[n].H_adj > -ptrspeeds[3])
						pseudopointer[n].H_adj--;
				}
				else
				{
					if (pseudopointer[n].H_adj < ptrspeeds[3])
						pseudopointer[n].H_adj++;
				}
			}
		}

		if (pseudopointer[n].V_adj)
		{
			pseudopointer[n].y += pseudopointer[n].V_adj;
			if (pseudopointer[n].y < 0)
				pseudopointer[n].y = 0;
			else if (pseudopointer[n].y > PPU.ScreenHeight - 1)
				pseudopointer[n].y = PPU.ScreenHeight - 1;

			if (pseudopointer[n].V_var)
			{
				if (pseudopointer[n].V_adj < 0)
				{
					if (pseudopointer[n].V_adj > -ptrspeeds[3])
						pseudopointer[n].V_adj--;
				}
				else
				{
					if (pseudopointer[n].V_adj < ptrspeeds[3])
						pseudopointer[n].V_adj++;
				}
			}
		}

		ReportPointer(PseudoPointerBase + n, pseudopointer[n].x, pseudopointer[n].y);
	}

	std::set<struct exemulti*>::iterator it, jt;

	for (it = exemultis.begin(); it != exemultis.end(); it++)
	{
		i = ApplyMulti((*it)->script, (*it)->pos, (*it)->data1);

		if (i >= 0)
			(*it)->pos = i;
		else
		{
			jt = it;
			it--;
			delete *jt;
			exemultis.erase(jt);
		}
	}

	do_polling(POLL_ALL);

	pad_read_last = pad_read;
	pad_read      = false;
}

void ControlPreSaveState(struct SControlSnapshot* s)
{
	memset(s, 0, sizeof(*s));
	s->ver = 3;

	for (int j = 0; j < 2; j++)
	{
		s->port1_read_idx[j] = read_idx[0][j];
		s->port2_read_idx[j] = read_idx[1][j];
	}

	for (int j = 0; j < 2; j++)
		s->mouse_speed[j] = (mouse[j].buttons & 0x30) >> 4;

	s->justifier_select = ((justifier.buttons & JUSTIFIER_SELECT) ? 1 : 0);

#define COPY(x)                                           \
	{                                                     \
		memcpy((char*) s->internal + i, &(x), sizeof(x)); \
		i += sizeof(x);                                   \
	}

	int i = 0;

	for (int j = 0; j < 8; j++)
		COPY(joypad[j].buttons);

	for (int j = 0; j < 2; j++)
	{
		COPY(mouse[j].delta_x);
		COPY(mouse[j].delta_y);
		COPY(mouse[j].old_x);
		COPY(mouse[j].old_y);
		COPY(mouse[j].cur_x);
		COPY(mouse[j].cur_y);
		COPY(mouse[j].buttons);
	}

	COPY(superscope.x);
	COPY(superscope.y);
	COPY(superscope.phys_buttons);
	COPY(superscope.next_buttons);
	COPY(superscope.read_buttons);

	for (int j = 0; j < 2; j++)
		COPY(justifier.x[j]);
	for (int j = 0; j < 2; j++)
		COPY(justifier.y[j]);
	COPY(justifier.buttons);
	for (int j = 0; j < 2; j++)
		COPY(justifier.offscreen[j]);

	for (int j = 0; j < 2; j++)
		for (int k = 0; k < 2; k++)
			COPY(mp5[j].pads[k]);

	assert(i == sizeof(s->internal));

#undef COPY

	s->pad_read      = pad_read;
	s->pad_read_last = pad_read_last;
}

void ControlPostLoadState(struct SControlSnapshot* s)
{
	if (curcontrollers[0] == MP5 && s->ver < 1)
	{
		// Crap. Old snes9x didn't support this.
		newcontrollers[0] = curcontrollers[0];
		curcontrollers[0] = mp5[0].pads[0];
	}

	for (int j = 0; j < 2; j++)
	{
		read_idx[0][j] = s->port1_read_idx[j];
		read_idx[1][j] = s->port2_read_idx[j];
	}

	for (int j = 0; j < 2; j++)
		mouse[j].buttons |= (s->mouse_speed[j] & 3) << 4;

	if (s->justifier_select & 1)
		justifier.buttons |= JUSTIFIER_SELECT;
	else
		justifier.buttons &= ~JUSTIFIER_SELECT;

	FLAG_LATCH = (Memory.FillRAM[0x4016] & 1) == 1;

	if (s->ver > 1)
	{
#define COPY(x)                                           \
	{                                                     \
		memcpy(&(x), (char*) s->internal + i, sizeof(x)); \
		i += sizeof(x);                                   \
	}

		int i = 0;

		for (int j = 0; j < 8; j++)
			COPY(joypad[j].buttons);

		for (int j = 0; j < 2; j++)
		{
			COPY(mouse[j].delta_x);
			COPY(mouse[j].delta_y);
			COPY(mouse[j].old_x);
			COPY(mouse[j].old_y);
			COPY(mouse[j].cur_x);
			COPY(mouse[j].cur_y);
			COPY(mouse[j].buttons);
		}

		COPY(superscope.x);
		COPY(superscope.y);
		COPY(superscope.phys_buttons);
		COPY(superscope.next_buttons);
		COPY(superscope.read_buttons);

		for (int j = 0; j < 2; j++)
			COPY(justifier.x[j]);
		for (int j = 0; j < 2; j++)
			COPY(justifier.y[j]);
		COPY(justifier.buttons);
		for (int j = 0; j < 2; j++)
			COPY(justifier.offscreen[j]);
		for (int j = 0; j < 2; j++)
			for (int k = 0; k < 2; k++)
				COPY(mp5[j].pads[k]);

		assert(i == sizeof(s->internal));

#undef COPY
	}

	if (s->ver > 2)
	{
		pad_read      = s->pad_read;
		pad_read_last = s->pad_read_last;
	}
}

uint16_t MovieGetJoypad(int i)
{
	if (i < 0 || i > 7)
		return (0);

	return (joypad[i].buttons);
}

void MovieSetJoypad(int i, uint16_t buttons)
{
	if (i < 0 || i > 7)
		return;

	joypad[i].buttons = buttons;
}

bool MovieGetMouse(int i, uint8_t out[5])
{
	if (i < 0 || i > 1 || (curcontrollers[i] != MOUSE0 && curcontrollers[i] != MOUSE1))
		return (false);

	int    n   = curcontrollers[i] - MOUSE0;
	uint8_t* ptr = out;

	WRITE_WORD(ptr, mouse[n].cur_x);
	ptr += 2;
	WRITE_WORD(ptr, mouse[n].cur_y);
	ptr += 2;
	*ptr = mouse[n].buttons;

	return (true);
}

void MovieSetMouse(int i, uint8_t in[5], bool inPolling)
{
	if (i < 0 || i > 1 || (curcontrollers[i] != MOUSE0 && curcontrollers[i] != MOUSE1))
		return;

	int    n   = curcontrollers[i] - MOUSE0;
	uint8_t* ptr = in;

	mouse[n].cur_x = READ_WORD(ptr);
	ptr += 2;
	mouse[n].cur_y = READ_WORD(ptr);
	ptr += 2;
	mouse[n].buttons = *ptr;

	if (inPolling)
		UpdatePolledMouse(curcontrollers[i]);
}

bool MovieGetScope(int i, uint8_t out[6])
{
	if (i < 0 || i > 1 || curcontrollers[i] != SUPERSCOPE)
		return (false);

	uint8_t* ptr = out;

	WRITE_WORD(ptr, superscope.x);
	ptr += 2;
	WRITE_WORD(ptr, superscope.y);
	ptr += 2;
	*ptr++ = superscope.phys_buttons;
	*ptr   = superscope.next_buttons;

	return (true);
}

void MovieSetScope(int i, uint8_t in[6])
{
	if (i < 0 || i > 1 || curcontrollers[i] != SUPERSCOPE)
		return;

	uint8_t* ptr = in;

	superscope.x = READ_WORD(ptr);
	ptr += 2;
	superscope.y = READ_WORD(ptr);
	ptr += 2;
	superscope.phys_buttons = *ptr++;
	superscope.next_buttons = *ptr;
}

bool MovieGetJustifier(int i, uint8_t out[11])
{
	if (i < 0 || i > 1 || (curcontrollers[i] != ONE_JUSTIFIER && curcontrollers[i] != TWO_JUSTIFIERS))
		return (false);

	uint8_t* ptr = out;

	WRITE_WORD(ptr, justifier.x[0]);
	ptr += 2;
	WRITE_WORD(ptr, justifier.x[1]);
	ptr += 2;
	WRITE_WORD(ptr, justifier.y[0]);
	ptr += 2;
	WRITE_WORD(ptr, justifier.y[1]);
	ptr += 2;
	*ptr++ = justifier.buttons;
	*ptr++ = justifier.offscreen[0];
	*ptr   = justifier.offscreen[1];

	return (true);
}

void MovieSetJustifier(int i, uint8_t in[11])
{
	if (i < 0 || i > 1 || (curcontrollers[i] != ONE_JUSTIFIER && curcontrollers[i] != TWO_JUSTIFIERS))
		return;

	uint8_t* ptr = in;

	justifier.x[0] = READ_WORD(ptr);
	ptr += 2;
	justifier.x[1] = READ_WORD(ptr);
	ptr += 2;
	justifier.y[0] = READ_WORD(ptr);
	ptr += 2;
	justifier.y[1] = READ_WORD(ptr);
	ptr += 2;
	justifier.buttons      = *ptr++;
	justifier.offscreen[0] = *ptr++;
	justifier.offscreen[1] = *ptr;
}
} // extern "C"
