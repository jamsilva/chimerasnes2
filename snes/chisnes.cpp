#include <stdlib.h>
#include <stdio.h>

#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#include "cheats.h"

void S9xUsage()
{
	exit(1);
}

char* S9xParseArgs(char** argv, int argc)
{
	char* rom_filename = NULL;

	for (int i = 1; i < argc; i++)
	{
		if (*argv[i] == '-')
		{
			if (strcasecmp(argv[i], "--selftest") == 0)
			{
				// FIXME: Probable missuse of S9X_USAGE
				// FIXME: Actual tests. But at least this checks for coredumps.
				exit(0);
			}
			if (strcasecmp(argv[i], "-so") == 0 || strcasecmp(argv[i], "-sound") == 0)
			{
				Settings.NextAPUEnabled = TRUE;
			}
			else if (strcasecmp(argv[i], "-ns") == 0 || strcasecmp(argv[i], "-nosound") == 0)
			{
				Settings.NextAPUEnabled = FALSE;
			}
			else if (strcasecmp(argv[i], "-soundskip") == 0 || strcasecmp(argv[i], "-sk") == 0)
			{
				if (i + 1 < argc)
					Settings.SoundSkipMethod = atoi(argv[++i]);
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-ra") == 0 || strcasecmp(argv[i], "-ratio") == 0)
			{
				if ((i + 1) < argc)
				{
				}
				else
					S9xUsage();
			}
			else if (!strcasecmp(argv[i], "-hdmatiming"))
			{
				if (i + 1 < argc)
				{
					int p = atoi(argv[++i]);
					if (p >= 0 && p <= 350)
						Settings.HDMATimingHack = p;
				}
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-nocheat") == 0)
			{
				Settings.ApplyCheats = FALSE;
			}
			else if (strcasecmp(argv[i], "-cheat") == 0)
			{
				Settings.ApplyCheats = TRUE;
			}
			else if (strcasecmp(argv[i], "-aidoshm") == 0)
			{
				if (i + 1 < argc)
				{
					Settings.AIDOShmId = atoi(argv[++i]);
					fprintf(stderr, "uosnes running in AIDO mode. shmid: %d\n", Settings.AIDOShmId);
				}
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-gg") == 0 || strcasecmp(argv[i], "-gamegenie") == 0)
			{
				if (i + 1 < argc)
				{
					uint32      address;
					uint8       byte;
					const char* error;
					if ((error = S9xGameGenieToRaw(argv[++i], address, byte)) == NULL)
						S9xAddCheat(TRUE, FALSE, address, byte);
				}
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-ar") == 0 || strcasecmp(argv[i], "-actionreplay") == 0)
			{
				if (i + 1 < argc)
				{
					uint32      address;
					uint8       byte;
					const char* error;
					if ((error = S9xProActionReplayToRaw(argv[++i], address, byte)) == NULL)
						S9xAddCheat(TRUE, FALSE, address, byte);
				}
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-gf") == 0 || strcasecmp(argv[i], "-goldfinger") == 0)
			{
				if (i + 1 < argc)
				{
					uint32      address;
					uint8       bytes[3];
					bool8       sram;
					uint8       num_bytes;
					const char* error;
					if ((error = S9xGoldFingerToRaw(argv[++i], address, sram, num_bytes, bytes)) == NULL)
					{
						for (int c = 0; c < num_bytes; c++)
							S9xAddCheat(TRUE, FALSE, address + c, bytes[c]);
					}
				}
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-ft") == 0 || strcasecmp(argv[i], "-frametime") == 0)
			{
				if (i + 1 < argc)
				{
					double ft;
					if (sscanf(argv[++i], "%lf", &ft) == 1)
					{
						Settings.FrameTimePAL  = (int32) ft;
						Settings.FrameTimeNTSC = (int32) ft;
					}
				}
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-r") == 0 || strcasecmp(argv[i], "-soundquality") == 0 || strcasecmp(argv[i], "-sq") == 0)
			{
				if (i + 1 < argc)
					Settings.SoundPlaybackRate = atoi(argv[++i]) & 7;
				else
					S9xUsage();
			}
			else if (strcasecmp(argv[i], "-nomastervolume") == 0 || strcasecmp(argv[i], "-nmv") == 0)
			{
				Settings.DisableMasterVolume = TRUE;
			}
			else if (strcasecmp(argv[i], "-soundsync") == 0 || strcasecmp(argv[i], "-sy") == 0)
			{
				Settings.SoundSync                  = TRUE;
			}
			else if (strcasecmp(argv[i], "-soundsync2") == 0 || strcasecmp(argv[i], "-sy2") == 0)
			{
				Settings.SoundSync                  = 2;
			}
			else
				S9xParseArg(argv, i, argc);
		}
		else
			rom_filename = argv[i];
	}

	return (rom_filename);
}

void S9xParseCheatsFile(const char* rom_filename)
{
	FILE*       f;
	char        dir[_MAX_DIR];
	char        drive[_MAX_DRIVE];
	char        name[_MAX_FNAME];
	char        ext[_MAX_EXT];
	char        fname[_MAX_PATH];
	char        buf[80];
	uint32      address;
	uint8       byte;
	uint8       bytes[3];
	bool8       sram;
	uint8       num_bytes;
	const char* error;
	char*       p;

	_splitpath(rom_filename, drive, dir, name, ext);
	_makepath(fname, drive, dir, name, "pat");

	if ((f = fopen(fname, "r")) != NULL)
	{
		while (fgets(buf, 80, f) != NULL)
		{
			if ((p = strrchr(buf, '\n')) != NULL)
				*p = '\0';
			if (((error = S9xGameGenieToRaw(buf, address, byte)) == NULL) || ((error = S9xProActionReplayToRaw(buf, address, byte)) == NULL))
			{
				S9xAddCheat(TRUE, FALSE, address, byte);
			}
			else if ((error = S9xGoldFingerToRaw(buf, address, sram, num_bytes, bytes)) == NULL)
			{
				for (int c = 0; c < num_bytes; c++)
					S9xAddCheat(TRUE, FALSE, address + c, bytes[c]);
			}
		}
		fclose(f);
	}
}

void S9xLoadDefaultSettings()
{
	memset(&Settings, 0, sizeof(Settings));
	memset(&DefaultSettings, 0, sizeof(DefaultSettings));

	/* CPU options */
	DefaultSettings.SoundSkipMethod  = 0;
	DefaultSettings.Paused           = FALSE;

	/* Tracing options */
	DefaultSettings.TraceDMA              = FALSE;
	DefaultSettings.TraceHDMA             = FALSE;
	DefaultSettings.TraceVRAM             = FALSE;
	DefaultSettings.TraceUnknownRegisters = FALSE;
	DefaultSettings.TraceDSP              = FALSE;

	/* Joystick options */
	DefaultSettings.JoystickEnabled = TRUE;

	DefaultSettings.JoystickConnected[0] = TRUE;
	DefaultSettings.JoystickConnected[1] = TRUE;
	DefaultSettings.JoystickConnected[2] = FALSE;
	DefaultSettings.JoystickConnected[3] = FALSE;
	DefaultSettings.JoystickConnected[4] = FALSE;
	DefaultSettings.JoystickConnected[5] = FALSE;
	DefaultSettings.JoystickConnected[6] = FALSE;
	DefaultSettings.JoystickConnected[7] = FALSE;

	/* ROM timing options (see also H_Max above) */
	DefaultSettings.PAL           = FALSE;
	DefaultSettings.FrameTimePAL  = 20;
	DefaultSettings.FrameTimeNTSC = 16;
	DefaultSettings.FrameTime     = DefaultSettings.FrameTimeNTSC;

	DefaultSettings.APURAMInitialValueMaster = 0x00;
	DefaultSettings.APURAMInitialValue       = DefaultSettings.APURAMInitialValueMaster;
	DefaultSettings.APURAMInitialValues[0]   = 0x00;
	DefaultSettings.APURAMInitialValues[1]   = 0xFF;

	DefaultSettings.SRAMInitialValueMaster = 0xAA;
	DefaultSettings.SRAMInitialValue       = DefaultSettings.SRAMInitialValueMaster;
	DefaultSettings.SRAMInitialValues[0]   = 0xAA;
	DefaultSettings.SRAMInitialValues[1]   = 0x60;
	DefaultSettings.SRAMInitialValues[2]   = 0x00;
	DefaultSettings.SRAMInitialValues[3]   = 0xFF;

	DefaultSettings.RAMInitialValueMaster = 0x55;
	DefaultSettings.RAMInitialValue       = DefaultSettings.RAMInitialValueMaster;
	DefaultSettings.RAMInitialValues[0]   = 0x55;
	DefaultSettings.RAMInitialValues[1]   = 0x00;

	/* Sound options */
	DefaultSettings.SoundPlaybackRate = SoundRates[DefaultOptions.SoundRate];
	DefaultSettings.SoundBufferSize            = 3;
	DefaultSettings.SoundMixInterval           = 30;
	DefaultSettings.DisableMasterVolume        = FALSE;
	DefaultSettings.SoundSync                  = TRUE;
	DefaultSettings.Mute                       = FALSE;
	DefaultSettings.NextAPUEnabled             = TRUE;

	/* Others */
	DefaultSettings.ApplyCheats                  = FALSE;
	DefaultSettings.HDMATimingHack               = 100;
	DefaultSettings.H_MaxTimingHack              = 250;
	DefaultSettings.DisableGameSpecificHacks     = FALSE;
	DefaultSettings.ControllerOption             = SNES_JOYPAD;

	Settings = DefaultSettings;
}
