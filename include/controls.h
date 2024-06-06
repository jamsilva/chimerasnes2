#ifndef CHISNES_CONTROLS_H_
#define CHISNES_CONTROLS_H_

#include "utils/base.h"
#include "port.h"

enum
{
	INVALID_CONTROL_ID = (uint32_t) ~0
};

enum
{
	NO_MAPPING = 0,
	BUTTON_JOYPAD,
	BUTTON_MOUSE,
	BUTTON_SUPERSCOPE,
	BUTTON_JUSTIFIER,
	POINTER
};

typedef struct
{
	BITS(3, type);

	union
	{
		struct
		{
			BITS(3,  idx);    // Pad number 0-7
			BIT(     toggle); // If set, toggle turbo/sticky for the button
			BIT(     turbo);  // If set, be a 'turbo' button
			BIT(     sticky); // If set, toggle button state (on/turbo or off) when pressed and do nothing on release
			uint16_t buttons; // Which buttons to actuate. Use SNES_*_MASK constants from chisnes.h
		} joypad;

		struct
		{
			BIT(idx);  // Mouse number 0-1
			BIT(left); // buttons
			BIT(right);
		} mouse;

		struct
		{
			BIT(fire);
			BIT(cursor);
			BIT(turbo);
			BIT(pause);
			BIT(aim_offscreen); // Pretend we're pointing the gun offscreen (ignore the pointer)
		} scope;

		struct
		{
			BIT(idx);           // Justifier number 0-1
			BIT(trigger);       // buttons
			BIT(start);
			BIT(aim_offscreen); // Pretend we're pointing the gun offscreen (ignore the pointer)
		} justifier;

		struct // Which SNES-pointers to control with this pointer
		{
			BIT(aim_mouse0);
			BIT(aim_mouse1);
			BIT(aim_scope);
			BIT(aim_justifier0);
			BIT(aim_justifier1);
		} pointer;
	};
} command_t;

// Starting out...

void UnmapAllControls(void);

// Setting which controllers are plugged in.

typedef enum
{
	CTL_NONE,      // all ids ignored
	CTL_JOYPAD,    // use id1 to specify 0-7
	CTL_MOUSE,     // use id1 to specify 0-1
	CTL_SUPERSCOPE,
	CTL_JUSTIFIER, // use id1: 0=one justifier, 1=two justifiers
	CTL_MP5        // use id1-id4 to specify pad 0-7 (or -1)
} controllers;

void SetController(int32_t port, controllers controller, int8_t id1, int8_t id2, int8_t id3, int8_t id4); // port=0-1
void GetController(int32_t port, controllers* controller, int8_t* id1, int8_t* id2, int8_t* id3, int8_t* id4);

// Generic mapping functions

command_t GetMapping(uint32_t id);
void      UnmapID(uint32_t id);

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

// Do whatever the command_t says to do.
// If cmd.type is a button type, data1 should be true (non-0) or false (0) to indicate whether the 'button' is pressed or released.
// If cmd.type is an axis, data1 holds the deflection value.
// If cmd.type is a pointer, data1 and data2 are the positions of the pointer.

void ApplyCommand(command_t cmd, int16_t data1, int16_t data2);

// These are for your use.

void SetupDefaultKeymap(void);
bool MapInput(const char* name, command_t* cmd);

//////////
// These functions are called from snes9x into this subsystem. No need to use them from a port.

// Use when resetting snes9x.

void ControlsReset(bool full);

// Use when writing to $4016.

void SetJoypadLatch(bool latch);

// Use when reading $4016/7 (JOYSER0 and JOYSER1).

uint8_t ReadJOYSERn(int32_t n);

// End-Of-Frame processing. Sets gun latch variables and tries to draw crosshairs

void ControlEOF(void);

#endif
