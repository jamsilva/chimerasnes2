#ifndef CHISNES_CONTROLS_H_
#define CHISNES_CONTROLS_H_

#include "utils/base.h"
#include "port.h"

#define NoMapping        0
#define ButtonJoypad     1
#define ButtonMouse      2
#define ButtonSuperscope 3
#define ButtonJustifier  4
#define ButtonCommand    5
#define ButtonMulti      6
#define AxisJoypad       7
#define Pointer          8

#define ButtonPseudopointer 254
#define AxisPseudopointer   253
#define AxisPseudobuttons   252

// These are automatically kicked out to the HandlePortCommand function.
// If your port wants to define port-specific commands or whatever, use these values for the command_t type field.

#define ButtonPort  251
#define AxisPort    250
#define PointerPort 249

#define BadMapping    255
#define InvalidControlID ((uint32_t) -1)

// ButtonPseudopointer and AxisPseudopointer will report pointer motion using IDs PseudoPointerBase through PseudoPointerBase+7.
// AxisPseudopointer command types. AxisPseudobuttons will report buttons with IDs PseudoButtonBase to PseudoButtonBase+255.

#define PseudoPointerBase (InvalidControlID - 8)
#define PseudoButtonBase  (PseudoPointerBase - 256)

typedef struct
{
	uint8_t type;
	uint8_t multi_press : 2;
	uint8_t button_norpt : 1;

	union
	{
		union
		{
			struct
			{
				uint8_t  idx : 3;    // Pad number 0-7
				uint8_t  toggle : 1; // If set, toggle turbo/sticky for the button
				uint8_t  turbo : 1;  // If set, be a 'turbo' button
				uint8_t  sticky : 1; // If set, toggle button state (on/turbo or off) when pressed and do nothing on release
				uint16_t buttons;    // Which buttons to actuate. Use SNES_*_MASK constants from chisnes.h
			} joypad;

			struct
			{
				uint8_t idx : 1;  // Mouse number 0-1
				uint8_t left : 1; // buttons
				uint8_t right : 1;
			} mouse;

			struct
			{
				uint8_t fire : 1;
				uint8_t cursor : 1;
				uint8_t turbo : 1;
				uint8_t pause : 1;
				uint8_t aim_offscreen : 1; // Pretend we're pointing the gun offscreen (ignore the pointer)
			} scope;

			struct
			{
				uint8_t idx : 3;        // Pseudo-pointer number 0-7
				uint8_t speed_type : 2; // 0=variable, 1=slow, 2=med, 3=fast
				int8_t  UD : 2;         // -1=up, 1=down, 0=no vertical motion
				int8_t  LR : 2;         // -1=left, 1=right, 0=no horizontal motion
			} pointer;

			struct
			{
				uint8_t idx : 1;     // Justifier number 0-1
				uint8_t trigger : 1; // buttons
				uint8_t start : 1;
				uint8_t aim_offscreen : 1; // Pretend we're pointing the gun offscreen (ignore the pointer)
			} justifier;

			int32_t  multi_idx;
			uint16_t command;
		} button;

		union
		{
			struct
			{
				uint8_t idx : 3;    // Pad number 0-7
				uint8_t invert : 1; // 1 = positive is Left/Up/Y/X/L
				uint8_t axis : 3;   // 0=Left/Right, 1=Up/Down, 2=Y/A, 3=X/B, 4=L/R
				uint8_t threshold;  // (threshold+1)/256% deflection is a button press
			} joypad;

			struct
			{
				uint8_t idx : 3;        // Pseudo-pointer number 0-7
				uint8_t speed_type : 2; // 0=variable, 1=slow, 2=med, 3=fast
				uint8_t invert : 1;     // 1 = invert axis, so positive is up/left
				uint8_t HV : 1;         // 0=horizontal, 1=vertical
			} pointer;

			struct
			{
				uint8_t threshold; // (threshold+1)/256% deflection is a button press
				uint8_t negbutton; // Button ID for negative deflection
				uint8_t posbutton; // Button ID for positive deflection
			} button;
		} axis;

		struct // Which SNES-pointers to control with this pointer
		{
			uint16_t aim_mouse0 : 1;
			uint16_t aim_mouse1 : 1;
			uint16_t aim_scope : 1;
			uint16_t aim_justifier0 : 1;
			uint16_t aim_justifier1 : 1;
		} pointer;

		uint8_t port[4];
	};
} command_t;

// Starting out...

void UnmapAllControls(void);

// Setting which controllers are plugged in.

typedef enum
{
	CTL_NONE,   // all ids ignored
	CTL_JOYPAD, // use id1 to specify 0-7
	CTL_MOUSE,  // use id1 to specify 0-1
	CTL_SUPERSCOPE,
	CTL_JUSTIFIER, // use id1: 0=one justifier, 1=two justifiers
	CTL_MP5        // use id1-id4 to specify pad 0-7 (or -1)
} controllers;

void SetController(int port, controllers controller, int8_t id1, int8_t id2, int8_t id3, int8_t id4); // port=0-1
void GetController(int port, controllers* controller, int8_t* id1, int8_t* id2, int8_t* id3, int8_t* id4);

// Call this when you're done with SetController, or if you change any of the controller Settings.*Master flags.
// Returns true if something was disabled.

bool VerifyControllers(void);

// Functions for translation command_t's into strings, and vice versa.
// free() the returned string after you're done with it.

char*        GetCommandName(command_t command);
command_t GetCommandT(const char* name);

// Returns an array of strings naming all the snes9x commands.
// Note that this is only the strings for ButtonCommand!
// The idea is that this would be used for a pull-down list in a config GUI. DO NOT free() the returned value.

const char** GetAllSnesCommands(void);

// Generic mapping functions

command_t GetMapping(uint32_t id);
void         UnmapID(uint32_t id);

// Button mapping functions.
// If a button is mapped with poll = true, then PollButton will be called whenever snes9x feels a need for that mapping.
// Otherwise, snes9x will assume you will call ReportButton() whenever the button state changes.
// MapButton() will fail and return FALSE if mapping.type isn't an Button* type.

bool MapButton(uint32_t id, command_t mapping, bool poll);
void ReportButton(uint32_t id, bool pressed);

// Pointer mapping functions.
// If a pointer is mapped with poll = true, then PollPointer will be called whenever snes9x feels a need for that mapping.
// Otherwise, snes9x will assume you will call ReportPointer() whenever the pointer position changes.
// MapPointer() will fail and return FALSE if mapping.type isn't an Pointer* type.

// Note that position [0,0] is considered the upper-left corner of the 'screen',
// and either [255,223] or [255,239] is the lower-right.
// Note that the SNES mouse doesn't aim at a particular point,
// so the SNES's idea of where the mouse pointer is will probably differ from your OS's idea.

bool MapPointer(uint32_t id, command_t mapping, bool poll);
void ReportPointer(uint32_t id, int16_t x, int16_t y);

// Axis mapping functions.
// If an axis is mapped with poll = true, then PollAxis will be called whenever snes9x feels a need for that mapping.
// Otherwise, snes9x will assume you will call ReportAxis() whenever the axis deflection changes.
// MapAxis() will fail and return FALSE if mapping.type isn't an Axis* type.

// Note that value is linear -32767 through 32767 with 0 being no deflection.
// If your axis reports differently you should transform the value before passing it to ReportAxis().

bool MapAxis(uint32_t id, command_t mapping, bool poll);
void ReportAxis(uint32_t id, int16_t value);

// Do whatever the command_t says to do.
// If cmd.type is a button type, data1 should be true (non-0) or false (0) to indicate whether the 'button' is pressed or released.
// If cmd.type is an axis, data1 holds the deflection value.
// If cmd.type is a pointer, data1 and data2 are the positions of the pointer.

void ApplyCommand(command_t cmd, int16_t data1, int16_t data2);

//////////
// These functions are called by snes9x into your port, so each port should implement them.

// If something was mapped with poll = true, these functions will be called when snes9x needs the button/axis/pointer state.
// Fill in the reference options as appropriate.

bool PollButton(uint32_t id, bool* pressed);
bool PollPointer(uint32_t id, int16_t* x, int16_t* y);
bool PollAxis(uint32_t id, int16_t* value);

// These are called when snes9x tries to apply a command with a *Port type.
// data1 and data2 are filled in like ApplyCommand.

void HandlePortCommand(command_t cmd, int16_t data1, int16_t data2);

// Called before already-read SNES joypad data is being used by the game if your port defines SNES_JOY_READ_CALLBACKS.

#ifdef SNES_JOY_READ_CALLBACKS
void OnSNESPadRead(void);
#endif

// These are for your use.

command_t GetPortCommandT(const char* name);
char*     GetPortCommandName(command_t command);
void      SetupDefaultKeymap(void);
bool8     MapInput(const char* name, command_t* cmd);

//////////
// These functions are called from snes9x into this subsystem. No need to use them from a port.

// Use when resetting snes9x.

void ControlsReset(void);
void ControlsSoftReset(void);

// Use when writing to $4016.

void SetJoypadLatch(bool latch);

// Use when reading $4016/7 (JOYSER0 and JOYSER1).

uint8_t ReadJOYSERn(int n);

// End-Of-Frame processing. Sets gun latch variables and tries to draw crosshairs

void ControlEOF(void);

// Functions and a structure for snapshot.

struct SControlSnapshot
{
	uint8_t ver;
	uint8_t port1_read_idx[2];
	uint8_t dummy1[4]; // for future expansion
	uint8_t port2_read_idx[2];
	uint8_t dummy2[4];
	uint8_t mouse_speed[2];
	uint8_t justifier_select;
	uint8_t dummy3[8];
	bool8 pad_read, pad_read_last;
	uint8_t internal[60]; // yes, we need to save this!
};

void ControlPreSaveState(struct SControlSnapshot* s);
void ControlPostLoadState(struct SControlSnapshot* s);

#endif
