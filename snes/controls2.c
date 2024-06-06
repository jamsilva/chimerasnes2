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
	kWinCMapJustifier2Pointer = k_HD | k_PT | k_LG | k_C2,
};

void SetupDefaultKeymap(void)
{
	MapButton(kWinCMapPad1PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad1PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad1PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad1PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad1PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad1PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad1PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad1PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad1PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad1PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad1PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad1PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 0, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapPad2PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad2PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad2PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad2PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad2PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad2PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad2PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad2PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad2PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad2PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad2PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad2PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 1, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapPad3PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad3PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad3PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad3PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad3PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad3PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad3PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad3PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad3PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad3PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad3PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad3PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 2, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapPad4PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad4PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad4PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad4PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad4PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad4PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad4PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad4PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad4PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad4PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad4PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad4PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 3, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapPad5PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad5PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad5PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad5PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad5PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad5PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad5PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad5PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad5PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad5PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad5PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad5PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 4, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapPad6PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad6PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad6PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad6PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad6PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad6PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad6PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad6PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad6PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad6PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad6PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad6PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 5, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapPad7PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad7PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad7PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad7PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad7PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad7PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad7PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad7PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad7PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad7PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad7PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad7PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 6, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapPad8PX,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_X_MASK}},      true);
	MapButton(kWinCMapPad8PA,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_A_MASK}},      true);
	MapButton(kWinCMapPad8PB,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_B_MASK}},      true);
	MapButton(kWinCMapPad8PY,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_Y_MASK}},      true);
	MapButton(kWinCMapPad8PL,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_TL_MASK}},     true);
	MapButton(kWinCMapPad8PR,      (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_TR_MASK}},     true);
	MapButton(kWinCMapPad8PSelect, (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_SELECT_MASK}}, true);
	MapButton(kWinCMapPad8PStart,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_START_MASK}},  true);
	MapButton(kWinCMapPad8PUp,     (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_UP_MASK}},     true);
	MapButton(kWinCMapPad8PDown,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_DOWN_MASK}},   true);
	MapButton(kWinCMapPad8PLeft,   (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_LEFT_MASK}},   true);
	MapButton(kWinCMapPad8PRight,  (command_t) {.type = BUTTON_JOYPAD, .joypad = {.idx = 7, .buttons = SNES_RIGHT_MASK}},  true);

	MapButton(kWinCMapMouse1PL, (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 0, .left  = true}}, true);
	MapButton(kWinCMapMouse1PR, (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 0, .right = true}}, true);
	MapButton(kWinCMapMouse2PL, (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 1, .left  = true}}, true);
	MapButton(kWinCMapMouse2PR, (command_t) {.type = BUTTON_MOUSE, .mouse = {.idx = 1, .right = true}}, true);

	MapButton(kWinCMapScopeOffscreen, (command_t) {.type = BUTTON_SUPERSCOPE, .scope.aim_offscreen = true}, true);
	MapButton(kWinCMapScopeFire,      (command_t) {.type = BUTTON_SUPERSCOPE, .scope.fire          = true}, true);
	MapButton(kWinCMapScopeCursor,    (command_t) {.type = BUTTON_SUPERSCOPE, .scope.cursor        = true}, true);
	MapButton(kWinCMapScopeTurbo,     (command_t) {.type = BUTTON_SUPERSCOPE, .scope.turbo         = true}, true);
	MapButton(kWinCMapScopePause,     (command_t) {.type = BUTTON_SUPERSCOPE, .scope.pause         = true}, true);

	MapButton(kWinCMapLGun1Offscreen, (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 0, .aim_offscreen  = true}}, true);
	MapButton(kWinCMapLGun1Trigger,   (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 0, .trigger        = true}}, true);
	MapButton(kWinCMapLGun1Start,     (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 0, .start          = true}}, true);

	MapButton(kWinCMapLGun2Offscreen, (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 1, .aim_offscreen  = true}}, true);
	MapButton(kWinCMapLGun2Trigger,   (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 1, .trigger        = true}}, true);
	MapButton(kWinCMapLGun2Start,     (command_t) {.type = BUTTON_JUSTIFIER, .justifier = {.idx = 1, .start          = true}}, true);

	MapPointer(kWinCMapMouse1Pointer,     (command_t) {.type = POINTER, .pointer.aim_mouse0     = true}, true);
	MapPointer(kWinCMapMouse2Pointer,     (command_t) {.type = POINTER, .pointer.aim_mouse1     = true}, true);
	MapPointer(kWinCMapSuperscopePointer, (command_t) {.type = POINTER, .pointer.aim_scope      = true}, true);
	MapPointer(kWinCMapJustifier1Pointer, (command_t) {.type = POINTER, .pointer.aim_justifier0 = true}, true);
	MapPointer(kWinCMapJustifier2Pointer, (command_t) {.type = POINTER, .pointer.aim_justifier1 = true}, true);
}

static void ControlPadFlagsToReportButtons(int32_t n, uint32_t p)
{
	uint32_t base = k_HD | k_BT | k_JP | (0x100 << n);
	ReportButton(base + 0,  !!(p & 0x0040));
	ReportButton(base + 1,  !!(p & 0x0080));
	ReportButton(base + 2,  !!(p & 0x8000));
	ReportButton(base + 3,  !!(p & 0x4000));
	ReportButton(base + 4,  !!(p & 0x0020));
	ReportButton(base + 5,  !!(p & 0x0010));
	ReportButton(base + 6,  !!(p & 0x2000));
	ReportButton(base + 7,  !!(p & 0x1000));
	ReportButton(base + 8,  !!(p & 0x0800));
	ReportButton(base + 9,  !!(p & 0x0400));
	ReportButton(base + 10, !!(p & 0x0200));
	ReportButton(base + 11, !!(p & 0x0100));
}

void ProcessInput(void)
{
	for (int32_t i = 0; i < 8; i++)
		ControlPadFlagsToReportButtons(i, ReadJoypad(i));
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
		default:
		case SNES_JOYPAD:
			SetController(0, CTL_JOYPAD, 0, 0, 0, 0);
			SetController(1, CTL_JOYPAD, 1, 0, 0, 0);
			break;
	}
}
