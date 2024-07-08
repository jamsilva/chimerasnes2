#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "chisnes.h"
#include "memmap.h"
#include "cheats.h"
#include "new/config.h"

void LoadSettings(void)
{
	memset(&Settings, 0, sizeof(Settings));

	/* CPU options */
	Settings.Paused = false;

	/* ROM timing options (see also H_Max above) */
	Settings.PAL           = false;
	Settings.FrameTimePAL  = 20000;
	Settings.FrameTimeNTSC = 16667;

	Settings.SRAMInitialValue = 0x60;
	Settings.RAMInitialValue  = 0x55;

	/* Sound options */
	Settings.APUEnabled = true;
	Settings.Mute       = false;

	/* Others */
	Settings.ApplyCheats = false;
}
