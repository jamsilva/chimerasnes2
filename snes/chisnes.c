#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#include "cheats.h"
#include "new/config.h"

void LoadSettings()
{
	memset(&Settings, 0, sizeof(Settings));

	/* CPU options */
	Settings.Paused = false;

	/* Joystick options */
	Settings.JoystickEnabled = true;
	Settings.JoystickConnected  = BIT_AT(0);
	Settings.JoystickConnected |= BIT_AT(1);

	/* ROM timing options (see also H_Max above) */
	Settings.PAL           = false;
	Settings.FrameTimePAL  = 20;
	Settings.FrameTimeNTSC = 16;

	Settings.SRAMInitialValue = 0x60;
	Settings.RAMInitialValue  = 0x55;

	/* Sound options */
	Settings.Mute = false;

	/* Others */
	Settings.ApplyCheats      = false;
	Settings.ControllerOption = SNES_JOYPAD;
}
