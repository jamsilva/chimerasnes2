#include <stdbool.h>

#include "chisnes.h"
#include "controls.h"
#include "controls2.h"
#include "new/config.h"

enum
{
	kWinCMapPad1PX = k_HD | k_BT | k_JP | k_C1,
	kWinCMapPad1PA,
	kWinCMapPad1PB,
	kWinCMapPad1PY,
	kWinCMapPad1PL,
	kWinCMapPad1PR,
	kWinCMapPad1PSelect,
	kWinCMapPad1PStart,
	kWinCMapPad1PUp,
	kWinCMapPad1PDown,
	kWinCMapPad1PLeft,
	kWinCMapPad1PRight,

	kWinCMapPad2PX = k_HD | k_BT | k_JP | k_C2,
	kWinCMapPad2PA,
	kWinCMapPad2PB,
	kWinCMapPad2PY,
	kWinCMapPad2PL,
	kWinCMapPad2PR,
	kWinCMapPad2PSelect,
	kWinCMapPad2PStart,
	kWinCMapPad2PUp,
	kWinCMapPad2PDown,
	kWinCMapPad2PLeft,
	kWinCMapPad2PRight,

	kWinCMapPad3PX = k_HD | k_BT | k_JP | k_C3,
	kWinCMapPad3PA,
	kWinCMapPad3PB,
	kWinCMapPad3PY,
	kWinCMapPad3PL,
	kWinCMapPad3PR,
	kWinCMapPad3PSelect,
	kWinCMapPad3PStart,
	kWinCMapPad3PUp,
	kWinCMapPad3PDown,
	kWinCMapPad3PLeft,
	kWinCMapPad3PRight,

	kWinCMapPad4PX = k_HD | k_BT | k_JP | k_C4,
	kWinCMapPad4PA,
	kWinCMapPad4PB,
	kWinCMapPad4PY,
	kWinCMapPad4PL,
	kWinCMapPad4PR,
	kWinCMapPad4PSelect,
	kWinCMapPad4PStart,
	kWinCMapPad4PUp,
	kWinCMapPad4PDown,
	kWinCMapPad4PLeft,
	kWinCMapPad4PRight,

	kWinCMapPad5PX = k_HD | k_BT | k_JP | k_C5,
	kWinCMapPad5PA,
	kWinCMapPad5PB,
	kWinCMapPad5PY,
	kWinCMapPad5PL,
	kWinCMapPad5PR,
	kWinCMapPad5PSelect,
	kWinCMapPad5PStart,
	kWinCMapPad5PUp,
	kWinCMapPad5PDown,
	kWinCMapPad5PLeft,
	kWinCMapPad5PRight,

	kWinCMapPad6PX = k_HD | k_BT | k_JP | k_C6,
	kWinCMapPad6PA,
	kWinCMapPad6PB,
	kWinCMapPad6PY,
	kWinCMapPad6PL,
	kWinCMapPad6PR,
	kWinCMapPad6PSelect,
	kWinCMapPad6PStart,
	kWinCMapPad6PUp,
	kWinCMapPad6PDown,
	kWinCMapPad6PLeft,
	kWinCMapPad6PRight,

	kWinCMapPad7PX = k_HD | k_BT | k_JP | k_C7,
	kWinCMapPad7PA,
	kWinCMapPad7PB,
	kWinCMapPad7PY,
	kWinCMapPad7PL,
	kWinCMapPad7PR,
	kWinCMapPad7PSelect,
	kWinCMapPad7PStart,
	kWinCMapPad7PUp,
	kWinCMapPad7PDown,
	kWinCMapPad7PLeft,
	kWinCMapPad7PRight,

	kWinCMapPad8PX = k_HD | k_BT | k_JP | k_C8,
	kWinCMapPad8PA,
	kWinCMapPad8PB,
	kWinCMapPad8PY,
	kWinCMapPad8PL,
	kWinCMapPad8PR,
	kWinCMapPad8PSelect,
	kWinCMapPad8PStart,
	kWinCMapPad8PUp,
	kWinCMapPad8PDown,
	kWinCMapPad8PLeft,
	kWinCMapPad8PRight,

	kWinCMapMouse1PL = k_HD | k_BT | k_MO | k_C1,
	kWinCMapMouse1PR,
	kWinCMapMouse2PL = k_HD | k_BT | k_MO | k_C2,
	kWinCMapMouse2PR,

	kWinCMapScopeOffscreen = k_HD | k_BT | k_SS | k_C1,
	kWinCMapScopeFire,
	kWinCMapScopeCursor,
	kWinCMapScopeTurbo,
	kWinCMapScopePause,

	kWinCMapLGun1Offscreen = k_HD | k_BT | k_LG | k_C1,
	kWinCMapLGun1Trigger,
	kWinCMapLGun1Start,
	kWinCMapLGun2Offscreen = k_HD | k_BT | k_LG | k_C2,
	kWinCMapLGun2Trigger,
	kWinCMapLGun2Start,

	kWinCMapMouse1Pointer     = k_HD | k_PT | k_MO | k_C1,
	kWinCMapMouse2Pointer     = k_HD | k_PT | k_MO | k_C2,
	kWinCMapSuperscopePointer = k_HD | k_PT | k_SS | k_C1,
	kWinCMapJustifier1Pointer = k_HD | k_PT | k_LG | k_C1,

	kWinCMapPseudoPtrBase = k_HD | k_PS | k_LG | k_C2 // for Justifier 2P
};

#define ASSIGN_BUTTONf(n, s) MapButton(n, cmd = GetCommandT(s), false)
#define ASSIGN_BUTTONt(n, s) MapButton(n, cmd = GetCommandT(s), true)
#define ASSIGN_POINTRf(n, s) MapPointer(n, cmd = GetCommandT(s), false)
#define ASSIGN_POINTRt(n, s) MapPointer(n, cmd = GetCommandT(s), true)

#define KeyIsPressed(km, k) (1 & (((uint8_t*) km)[(k) >> 3] >> ((k) &7)))

void SetupDefaultKeymap(void)
{
	command_t cmd;

	ASSIGN_BUTTONf(kWinCMapPad1PX, "Joypad1 X");
	ASSIGN_BUTTONf(kWinCMapPad1PA, "Joypad1 A");
	ASSIGN_BUTTONf(kWinCMapPad1PB, "Joypad1 B");
	ASSIGN_BUTTONf(kWinCMapPad1PY, "Joypad1 Y");
	ASSIGN_BUTTONf(kWinCMapPad1PL, "Joypad1 L");
	ASSIGN_BUTTONf(kWinCMapPad1PR, "Joypad1 R");
	ASSIGN_BUTTONf(kWinCMapPad1PSelect, "Joypad1 Select");
	ASSIGN_BUTTONf(kWinCMapPad1PStart, "Joypad1 Start");
	ASSIGN_BUTTONf(kWinCMapPad1PUp, "Joypad1 Up");
	ASSIGN_BUTTONf(kWinCMapPad1PDown, "Joypad1 Down");
	ASSIGN_BUTTONf(kWinCMapPad1PLeft, "Joypad1 Left");
	ASSIGN_BUTTONf(kWinCMapPad1PRight, "Joypad1 Right");

	ASSIGN_BUTTONf(kWinCMapPad2PX, "Joypad2 X");
	ASSIGN_BUTTONf(kWinCMapPad2PA, "Joypad2 A");
	ASSIGN_BUTTONf(kWinCMapPad2PB, "Joypad2 B");
	ASSIGN_BUTTONf(kWinCMapPad2PY, "Joypad2 Y");
	ASSIGN_BUTTONf(kWinCMapPad2PL, "Joypad2 L");
	ASSIGN_BUTTONf(kWinCMapPad2PR, "Joypad2 R");
	ASSIGN_BUTTONf(kWinCMapPad2PSelect, "Joypad2 Select");
	ASSIGN_BUTTONf(kWinCMapPad2PStart, "Joypad2 Start");
	ASSIGN_BUTTONf(kWinCMapPad2PUp, "Joypad2 Up");
	ASSIGN_BUTTONf(kWinCMapPad2PDown, "Joypad2 Down");
	ASSIGN_BUTTONf(kWinCMapPad2PLeft, "Joypad2 Left");
	ASSIGN_BUTTONf(kWinCMapPad2PRight, "Joypad2 Right");

	ASSIGN_BUTTONf(kWinCMapPad3PX, "Joypad3 X");
	ASSIGN_BUTTONf(kWinCMapPad3PA, "Joypad3 A");
	ASSIGN_BUTTONf(kWinCMapPad3PB, "Joypad3 B");
	ASSIGN_BUTTONf(kWinCMapPad3PY, "Joypad3 Y");
	ASSIGN_BUTTONf(kWinCMapPad3PL, "Joypad3 L");
	ASSIGN_BUTTONf(kWinCMapPad3PR, "Joypad3 R");
	ASSIGN_BUTTONf(kWinCMapPad3PSelect, "Joypad3 Select");
	ASSIGN_BUTTONf(kWinCMapPad3PStart, "Joypad3 Start");
	ASSIGN_BUTTONf(kWinCMapPad3PUp, "Joypad3 Up");
	ASSIGN_BUTTONf(kWinCMapPad3PDown, "Joypad3 Down");
	ASSIGN_BUTTONf(kWinCMapPad3PLeft, "Joypad3 Left");
	ASSIGN_BUTTONf(kWinCMapPad3PRight, "Joypad3 Right");

	ASSIGN_BUTTONf(kWinCMapPad4PX, "Joypad4 X");
	ASSIGN_BUTTONf(kWinCMapPad4PA, "Joypad4 A");
	ASSIGN_BUTTONf(kWinCMapPad4PB, "Joypad4 B");
	ASSIGN_BUTTONf(kWinCMapPad4PY, "Joypad4 Y");
	ASSIGN_BUTTONf(kWinCMapPad4PL, "Joypad4 L");
	ASSIGN_BUTTONf(kWinCMapPad4PR, "Joypad4 R");
	ASSIGN_BUTTONf(kWinCMapPad4PSelect, "Joypad4 Select");
	ASSIGN_BUTTONf(kWinCMapPad4PStart, "Joypad4 Start");
	ASSIGN_BUTTONf(kWinCMapPad4PUp, "Joypad4 Up");
	ASSIGN_BUTTONf(kWinCMapPad4PDown, "Joypad4 Down");
	ASSIGN_BUTTONf(kWinCMapPad4PLeft, "Joypad4 Left");
	ASSIGN_BUTTONf(kWinCMapPad4PRight, "Joypad4 Right");

	ASSIGN_BUTTONf(kWinCMapPad5PX, "Joypad5 X");
	ASSIGN_BUTTONf(kWinCMapPad5PA, "Joypad5 A");
	ASSIGN_BUTTONf(kWinCMapPad5PB, "Joypad5 B");
	ASSIGN_BUTTONf(kWinCMapPad5PY, "Joypad5 Y");
	ASSIGN_BUTTONf(kWinCMapPad5PL, "Joypad5 L");
	ASSIGN_BUTTONf(kWinCMapPad5PR, "Joypad5 R");
	ASSIGN_BUTTONf(kWinCMapPad5PSelect, "Joypad5 Select");
	ASSIGN_BUTTONf(kWinCMapPad5PStart, "Joypad5 Start");
	ASSIGN_BUTTONf(kWinCMapPad5PUp, "Joypad5 Up");
	ASSIGN_BUTTONf(kWinCMapPad5PDown, "Joypad5 Down");
	ASSIGN_BUTTONf(kWinCMapPad5PLeft, "Joypad5 Left");
	ASSIGN_BUTTONf(kWinCMapPad5PRight, "Joypad5 Right");

	ASSIGN_BUTTONf(kWinCMapPad6PX, "Joypad6 X");
	ASSIGN_BUTTONf(kWinCMapPad6PA, "Joypad6 A");
	ASSIGN_BUTTONf(kWinCMapPad6PB, "Joypad6 B");
	ASSIGN_BUTTONf(kWinCMapPad6PY, "Joypad6 Y");
	ASSIGN_BUTTONf(kWinCMapPad6PL, "Joypad6 L");
	ASSIGN_BUTTONf(kWinCMapPad6PR, "Joypad6 R");
	ASSIGN_BUTTONf(kWinCMapPad6PSelect, "Joypad6 Select");
	ASSIGN_BUTTONf(kWinCMapPad6PStart, "Joypad6 Start");
	ASSIGN_BUTTONf(kWinCMapPad6PUp, "Joypad6 Up");
	ASSIGN_BUTTONf(kWinCMapPad6PDown, "Joypad6 Down");
	ASSIGN_BUTTONf(kWinCMapPad6PLeft, "Joypad6 Left");
	ASSIGN_BUTTONf(kWinCMapPad6PRight, "Joypad6 Right");

	ASSIGN_BUTTONf(kWinCMapPad7PX, "Joypad7 X");
	ASSIGN_BUTTONf(kWinCMapPad7PA, "Joypad7 A");
	ASSIGN_BUTTONf(kWinCMapPad7PB, "Joypad7 B");
	ASSIGN_BUTTONf(kWinCMapPad7PY, "Joypad7 Y");
	ASSIGN_BUTTONf(kWinCMapPad7PL, "Joypad7 L");
	ASSIGN_BUTTONf(kWinCMapPad7PR, "Joypad7 R");
	ASSIGN_BUTTONf(kWinCMapPad7PSelect, "Joypad7 Select");
	ASSIGN_BUTTONf(kWinCMapPad7PStart, "Joypad7 Start");
	ASSIGN_BUTTONf(kWinCMapPad7PUp, "Joypad7 Up");
	ASSIGN_BUTTONf(kWinCMapPad7PDown, "Joypad7 Down");
	ASSIGN_BUTTONf(kWinCMapPad7PLeft, "Joypad7 Left");
	ASSIGN_BUTTONf(kWinCMapPad7PRight, "Joypad7 Right");

	ASSIGN_BUTTONf(kWinCMapPad8PX, "Joypad8 X");
	ASSIGN_BUTTONf(kWinCMapPad8PA, "Joypad8 A");
	ASSIGN_BUTTONf(kWinCMapPad8PB, "Joypad8 B");
	ASSIGN_BUTTONf(kWinCMapPad8PY, "Joypad8 Y");
	ASSIGN_BUTTONf(kWinCMapPad8PL, "Joypad8 L");
	ASSIGN_BUTTONf(kWinCMapPad8PR, "Joypad8 R");
	ASSIGN_BUTTONf(kWinCMapPad8PSelect, "Joypad8 Select");
	ASSIGN_BUTTONf(kWinCMapPad8PStart, "Joypad8 Start");
	ASSIGN_BUTTONf(kWinCMapPad8PUp, "Joypad8 Up");
	ASSIGN_BUTTONf(kWinCMapPad8PDown, "Joypad8 Down");
	ASSIGN_BUTTONf(kWinCMapPad8PLeft, "Joypad8 Left");
	ASSIGN_BUTTONf(kWinCMapPad8PRight, "Joypad8 Right");

	ASSIGN_BUTTONt(kWinCMapMouse1PL, "Mouse1 L");
	ASSIGN_BUTTONt(kWinCMapMouse1PR, "Mouse1 R");
	ASSIGN_BUTTONt(kWinCMapMouse2PL, "Mouse2 L");
	ASSIGN_BUTTONt(kWinCMapMouse2PR, "Mouse2 R");

	ASSIGN_BUTTONt(kWinCMapScopeOffscreen, "Superscope AimOffscreen");
	ASSIGN_BUTTONt(kWinCMapScopeFire, "Superscope Fire");
	ASSIGN_BUTTONt(kWinCMapScopeCursor, "Superscope Cursor");
	ASSIGN_BUTTONt(kWinCMapScopeTurbo, "Superscope ToggleTurbo");
	ASSIGN_BUTTONt(kWinCMapScopePause, "Superscope Pause");

	ASSIGN_BUTTONt(kWinCMapLGun1Offscreen, "Justifier1 AimOffscreen");
	ASSIGN_BUTTONt(kWinCMapLGun1Trigger, "Justifier1 Trigger");
	ASSIGN_BUTTONt(kWinCMapLGun1Start, "Justifier1 Start");
	ASSIGN_BUTTONt(kWinCMapLGun2Offscreen, "Justifier2 AimOffscreen");
	ASSIGN_BUTTONt(kWinCMapLGun2Trigger, "Justifier2 Trigger");
	ASSIGN_BUTTONt(kWinCMapLGun2Start, "Justifier2 Start");

	ASSIGN_POINTRt(kWinCMapMouse1Pointer, "Pointer Mouse1");
	ASSIGN_POINTRt(kWinCMapMouse2Pointer, "Pointer Mouse2");
	ASSIGN_POINTRt(kWinCMapSuperscopePointer, "Pointer Superscope");
	ASSIGN_POINTRt(kWinCMapJustifier1Pointer, "Pointer Justifier1");

	ASSIGN_POINTRf(PseudoPointerBase, "Pointer Justifier2");
	ASSIGN_BUTTONf(kWinCMapPseudoPtrBase + 0, "ButtonToPointer 1u Med");
	ASSIGN_BUTTONf(kWinCMapPseudoPtrBase + 1, "ButtonToPointer 1d Med");
	ASSIGN_BUTTONf(kWinCMapPseudoPtrBase + 2, "ButtonToPointer 1l Med");
	ASSIGN_BUTTONf(kWinCMapPseudoPtrBase + 3, "ButtonToPointer 1r Med");
}

static void ControlPadFlagsToReportButtons(int32_t n, uint32_t p)
{
	uint32_t base = k_HD | k_BT | k_JP | (0x100 << n);

	ReportButton(base + 0, (p & 0x0040) != 0);
	ReportButton(base + 1, (p & 0x0080) != 0);
	ReportButton(base + 2, (p & 0x8000) != 0);
	ReportButton(base + 3, (p & 0x4000) != 0);
	ReportButton(base + 4, (p & 0x0020) != 0);
	ReportButton(base + 5, (p & 0x0010) != 0);
	ReportButton(base + 6, (p & 0x2000) != 0);
	ReportButton(base + 7, (p & 0x1000) != 0);
	ReportButton(base + 8, (p & 0x0800) != 0);
	ReportButton(base + 9, (p & 0x0400) != 0);
	ReportButton(base + 10, (p & 0x0200) != 0);
	ReportButton(base + 11, (p & 0x0100) != 0);
}

static void ControlPadFlagsToPseudoPointer(uint32_t p)
{
	// prevent screwiness caused by trying to move the pointer left+right or up+down
	if ((p & 0x0c00) == 0x0c00)
		p &= ~0x0c00;

	if ((p & 0x0300) == 0x0300)
		p &= ~0x0300;

	// checks added to prevent a lack of right/down movement from breaking left/up movement
	if (!(p & 0x0400))
		ReportButton(kWinCMapPseudoPtrBase + 0, (p & 0x0800) != 0);
	if (!(p & 0x0800))
		ReportButton(kWinCMapPseudoPtrBase + 1, (p & 0x0400) != 0);
	if (!(p & 0x0100))
		ReportButton(kWinCMapPseudoPtrBase + 2, (p & 0x0200) != 0);
	if (!(p & 0x0200))
		ReportButton(kWinCMapPseudoPtrBase + 3, (p & 0x0100) != 0);
}

void ProcessInput(void)
{
	for (int32_t i = 0; i < 8; i++)
		ControlPadFlagsToReportButtons(i, ReadJoypad(i));

	if (Settings.ControllerOption == SNES_JUSTIFIER_2)
		ControlPadFlagsToPseudoPointer(ReadPseudoPointer());
}

void ChangeInputDevice(void)
{
	switch (Settings.ControllerOption)
	{
		case SNES_MOUSE:
			SetController(0, CTL_MOUSE, 0, 0, 0, 0);
			SetController(1, CTL_JOYPAD, 1, 0, 0, 0);
			break;
		case SNES_MOUSE_SWAPPED:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_MOUSE, 1, 0, 0, 0);
			break;
		case SNES_SUPERSCOPE:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_SUPERSCOPE, 0, 0, 0, 0);
			break;
		case SNES_MULTIPLAYER5:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_MP5, 1, 2, 3, 4);
			break;
		case SNES_MULTIPLAYER8:
			SetController(0, CTL_MP5, 0, 1, 2, 3);
			SetController(1, CTL_MP5, 4, 5, 6, 7);
			break;
		case SNES_JUSTIFIER:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_JUSTIFIER, 0, 0, 0, 0);
			break;
		case SNES_JUSTIFIER_2:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_JUSTIFIER, 1, 0, 0, 0);
			break;
		default:
		case SNES_JOYPAD:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_JOYPAD, 1, 0, 0, 0);
			break;
	}
}
