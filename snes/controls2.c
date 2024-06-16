#include <stdbool.h>

#include "chisnes.h"
#include "controls.h"
#include "controls2.h"
#include "new/config.h"

void SetupDefaultKeymap(void)
{
	uint8_t i;

	for (i = 0; i < 8; ++i)
	{
		uint8_t base = SNES_JOYPAD_MULT * i;
		MapButton(base + SNES_X_INDEX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_X_MASK}});
		MapButton(base + SNES_A_INDEX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_A_MASK}});
		MapButton(base + SNES_B_INDEX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_B_MASK}});
		MapButton(base + SNES_Y_INDEX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_Y_MASK}});
		MapButton(base + SNES_TL_INDEX,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_TL_MASK}});
		MapButton(base + SNES_TR_INDEX,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_TR_MASK}});
		MapButton(base + SNES_SELECT_INDEX, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_SELECT_MASK}});
		MapButton(base + SNES_START_INDEX,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_START_MASK}});
		MapButton(base + SNES_UP_INDEX,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_UP_MASK}});
		MapButton(base + SNES_DOWN_INDEX,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_DOWN_MASK}});
		MapButton(base + SNES_LEFT_INDEX,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_LEFT_MASK}});
		MapButton(base + SNES_RIGHT_INDEX,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = i, .buttons = SNES_RIGHT_MASK}});
	}

	MapButton(SNES_MOUSE1_BASE + SNES_LEFT_MOUSE_BUTTON_INDEX,  (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 0, .left  = true}});
	MapButton(SNES_MOUSE1_BASE + SNES_RIGHT_MOUSE_BUTTON_INDEX, (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 0, .right = true}});
	MapButton(SNES_MOUSE2_BASE + SNES_LEFT_MOUSE_BUTTON_INDEX,  (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 1, .left  = true}});
	MapButton(SNES_MOUSE2_BASE + SNES_RIGHT_MOUSE_BUTTON_INDEX, (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 1, .right = true}});

	MapButton(SNES_SUPERSCOPE_BASE + SNES_SUPERSCOPE_OFFSCREEN, (command_t) {.type = BUTTON_SUPERSCOPE, .scope.aim_offscreen = true});
	MapButton(SNES_SUPERSCOPE_BASE + SNES_SUPERSCOPE_FIRE,      (command_t) {.type = BUTTON_SUPERSCOPE, .scope.fire          = true});
	MapButton(SNES_SUPERSCOPE_BASE + SNES_SUPERSCOPE_CURSOR,    (command_t) {.type = BUTTON_SUPERSCOPE, .scope.cursor        = true});
	MapButton(SNES_SUPERSCOPE_BASE + SNES_SUPERSCOPE_TURBO,     (command_t) {.type = BUTTON_SUPERSCOPE, .scope.turbo         = true});
	MapButton(SNES_SUPERSCOPE_BASE + SNES_SUPERSCOPE_PAUSE,     (command_t) {.type = BUTTON_SUPERSCOPE, .scope.pause         = true});

	MapButton(SNES_JUSTIFIER1_BASE + SNES_JUSTIFIER_OFFSCREEN, (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 0, .aim_offscreen  = true}});
	MapButton(SNES_JUSTIFIER1_BASE + SNES_JUSTIFIER_TRIGGER,   (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 0, .trigger        = true}});
	MapButton(SNES_JUSTIFIER1_BASE + SNES_JUSTIFIER_START,     (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 0, .start          = true}});

	MapButton(SNES_JUSTIFIER2_BASE + SNES_JUSTIFIER_OFFSCREEN, (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 1, .aim_offscreen  = true}});
	MapButton(SNES_JUSTIFIER2_BASE + SNES_JUSTIFIER_TRIGGER,   (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 1, .trigger        = true}});
	MapButton(SNES_JUSTIFIER2_BASE + SNES_JUSTIFIER_START,     (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 1, .start          = true}});

	MapButton(SNES_MACSRIFLE_BASE + SNES_MACSRIFLE_TRIGGER, (command_t) {.type = BUTTON_MACSRIFLE, .macsrifle = {.trigger = true}});

	MapPointer(SNES_POINTER_BASE + SNES_POINTER_MOUSE1,     (command_t) {.type = POINTER, .pointer.aim_mouse0     = true});
	MapPointer(SNES_POINTER_BASE + SNES_POINTER_MOUSE2,     (command_t) {.type = POINTER, .pointer.aim_mouse1     = true});
	MapPointer(SNES_POINTER_BASE + SNES_POINTER_SUPERSCOPE, (command_t) {.type = POINTER, .pointer.aim_scope      = true});
	MapPointer(SNES_POINTER_BASE + SNES_POINTER_JUSTIFIER1, (command_t) {.type = POINTER, .pointer.aim_justifier0 = true});
	MapPointer(SNES_POINTER_BASE + SNES_POINTER_JUSTIFIER2, (command_t) {.type = POINTER, .pointer.aim_justifier1 = true});
	MapPointer(SNES_POINTER_BASE + SNES_POINTER_MACSRIFLE,  (command_t) {.type = POINTER, .pointer.aim_macsrifle  = true});
}

void ProcessInput(void)
{
	uint8_t i;

	for (i = 0; i < 8; i++)
	{
		uint8_t base = SNES_JOYPAD_MULT * i;
		uint16_t read = ReadJoypad(i);
		ReportButton(base + SNES_TR_INDEX,     !!(read & SNES_TR_MASK));
		ReportButton(base + SNES_TL_INDEX,     !!(read & SNES_TL_MASK));
		ReportButton(base + SNES_X_INDEX,      !!(read & SNES_X_MASK));
		ReportButton(base + SNES_A_INDEX,      !!(read & SNES_A_MASK));
		ReportButton(base + SNES_RIGHT_INDEX,  !!(read & SNES_RIGHT_MASK));
		ReportButton(base + SNES_LEFT_INDEX,   !!(read & SNES_LEFT_MASK));
		ReportButton(base + SNES_DOWN_INDEX,   !!(read & SNES_DOWN_MASK));
		ReportButton(base + SNES_UP_INDEX,     !!(read & SNES_UP_MASK));
		ReportButton(base + SNES_START_INDEX,  !!(read & SNES_START_MASK));
		ReportButton(base + SNES_SELECT_INDEX, !!(read & SNES_SELECT_MASK));
		ReportButton(base + SNES_Y_INDEX,      !!(read & SNES_Y_MASK));
		ReportButton(base + SNES_B_INDEX,      !!(read & SNES_B_MASK));
	}

	/* TODO other controllers */
}

void ChangeInputDevice(void)
{
	switch (Settings.ControllerOption)
	{
		case SNES_MOUSE:
			SetController(0, CTL_MOUSE,  0, 0, 0, 0);
			SetController(1, CTL_JOYPAD, 1, 0, 0, 0);
			break;
		case SNES_MOUSE_SWAPPED:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_MOUSE,  1, 0, 0, 0);
			break;
		case SNES_SUPERSCOPE:
			SetController(0, CTL_JOYPAD,     0, 0, 0, 0);
			SetController(1, CTL_SUPERSCOPE, 0, 0, 0, 0);
			break;
		case SNES_MULTIPLAYER5:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_MP5,    1, 2, 3, 4);
			break;
		case SNES_MULTIPLAYER8:
			SetController(0, CTL_MP5, 0, 1, 2, 3);
			SetController(1, CTL_MP5, 4, 5, 6, 7);
			break;
		case SNES_JUSTIFIER:
			SetController(0, CTL_JOYPAD,    0, 0, 0, 0);
			SetController(1, CTL_JUSTIFIER, 0, 0, 0, 0);
			break;
		case SNES_JUSTIFIER_2:
			SetController(0, CTL_JOYPAD,    0, 0, 0, 0);
			SetController(1, CTL_JUSTIFIER, 1, 0, 0, 0);
			break;
		case SNES_MACSRIFLE:
			SetController(0, CTL_JOYPAD,    0, 0, 0, 0);
			SetController(1, CTL_MACSRIFLE, 0, 0, 0, 0);
			break;
		case SNES_JOYPAD:
		default:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_JOYPAD, 1, 0, 0, 0);
			break;
	}
}
