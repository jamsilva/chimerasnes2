#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "uosnes.h"
#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#include "cheats.h"

void Usage()
{
	exit(1);
}

char* ParseArgs(char** argv, int argc)
{
	char* rom_filename = NULL;

	for (int i = 1; i < argc; i++)
	{
		if (*argv[i] == '-')
		{
			if (strcasecmp(argv[i], "-soundskip") == 0 || strcasecmp(argv[i], "-sk") == 0)
			{
				if (i + 1 < argc)
					Settings.SoundSkipMethod = atoi(argv[++i]);
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-ra") == 0 || strcasecmp(argv[i], "-ratio") == 0)
			{
				if ((i + 1) < argc)
				{
				}
				else
					Usage();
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
					Usage();
			}
			else if (strcasecmp(argv[i], "-nocheat") == 0)
			{
				Settings.ApplyCheats = false;
			}
			else if (strcasecmp(argv[i], "-cheat") == 0)
			{
				Settings.ApplyCheats = true;
			}
			else if (strcasecmp(argv[i], "-gg") == 0 || strcasecmp(argv[i], "-gamegenie") == 0)
			{
				if (i + 1 < argc)
				{
					uint32_t      address;
					uint8_t       byte;
					const char* error;

					if ((error = GameGenieToRaw(argv[++i], &address, &byte)) == NULL)
						AddCheat(true, false, address, byte);
				}
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-ar") == 0 || strcasecmp(argv[i], "-actionreplay") == 0)
			{
				if (i + 1 < argc)
				{
					uint32_t      address;
					uint8_t       byte;
					const char* error;

					if ((error = ProActionReplayToRaw(argv[++i], &address, &byte)) == NULL)
						AddCheat(true, false, address, byte);
				}
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-gf") == 0 || strcasecmp(argv[i], "-goldfinger") == 0)
			{
				if (i + 1 < argc)
				{
					uint32_t      address;
					uint8_t       bytes[3];
					bool8       sram;
					uint8_t       num_bytes;
					const char* error;

					if ((error = GoldFingerToRaw(argv[++i], &address, &sram, &num_bytes, bytes)) == NULL)
						for (int c = 0; c < num_bytes; c++)
							AddCheat(true, false, address + c, bytes[c]);
				}
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-ft") == 0 || strcasecmp(argv[i], "-frametime") == 0)
			{
				if (i + 1 < argc)
				{
					double ft;

					if (sscanf(argv[++i], "%lf", &ft) == 1)
					{
						Settings.FrameTimePAL  = (int32_t) ft;
						Settings.FrameTimeNTSC = (int32_t) ft;
					}
				}
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-r") == 0 || strcasecmp(argv[i], "-soundquality") == 0 || strcasecmp(argv[i], "-sq") == 0)
			{
				if (i + 1 < argc)
					Settings.SoundPlaybackRate = atoi(argv[++i]) & 7;
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-nomastervolume") == 0 || strcasecmp(argv[i], "-nmv") == 0)
			{
				Settings.DisableMasterVolume = true;
			}
			else
				i = ParseArg(argv, i, argc);
		}
		else
			rom_filename = argv[i];
	}

	return rom_filename;
}

void ParseCheatsFile(const char* rom_filename)
{
	FILE*       f;
	char        dir[_MAX_DIR];
	char        drive[_MAX_DRIVE];
	char        name[_MAX_FNAME];
	char        ext[_MAX_EXT];
	char        fname[_MAX_PATH];
	char        buf[80];
	uint32_t      address;
	uint8_t       byte;
	uint8_t       bytes[3];
	bool8       sram;
	uint8_t       num_bytes;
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

			if (((error = GameGenieToRaw(buf, &address, &byte)) == NULL) || ((error = ProActionReplayToRaw(buf, &address, &byte)) == NULL))
				AddCheat(true, false, address, byte);
			else if ((error = GoldFingerToRaw(buf, &address, &sram, &num_bytes, bytes)) == NULL)
				for (int c = 0; c < num_bytes; c++)
					AddCheat(true, false, address + c, bytes[c]);
		}

		fclose(f);
	}
}

void LoadDefaultSettings()
{
	memset(&Settings, 0, sizeof(Settings));
	memset(&DefaultSettings, 0, sizeof(DefaultSettings));

	/* CPU options */
	DefaultSettings.SoundSkipMethod  = 0;
	DefaultSettings.Paused           = false;

	/* Joystick options */
	DefaultSettings.JoystickEnabled = true;

	DefaultSettings.JoystickConnected[0] = true;
	DefaultSettings.JoystickConnected[1] = true;
	DefaultSettings.JoystickConnected[2] = false;
	DefaultSettings.JoystickConnected[3] = false;
	DefaultSettings.JoystickConnected[4] = false;
	DefaultSettings.JoystickConnected[5] = false;
	DefaultSettings.JoystickConnected[6] = false;
	DefaultSettings.JoystickConnected[7] = false;

	/* ROM timing options (see also H_Max above) */
	DefaultSettings.PAL           = false;
	DefaultSettings.FrameTimePAL  = 20;
	DefaultSettings.FrameTimeNTSC = 16;
	DefaultSettings.FrameTime     = DefaultSettings.FrameTimeNTSC;

	DefaultSettings.SRAMInitialValue = 0xAA;
	DefaultSettings.RAMInitialValue  = 0x55;

	/* Sound options */
	DefaultSettings.SoundPlaybackRate   = SoundRates[DefaultOptions.SoundRate];
	DefaultSettings.SoundBufferSize     = 3;
	DefaultSettings.SoundMixInterval    = 30;
	DefaultSettings.DisableMasterVolume = false;
	DefaultSettings.Mute                = false;

	/* Others */
	DefaultSettings.ApplyCheats      = false;
	DefaultSettings.HDMATimingHack   = 100;
	DefaultSettings.H_MaxTimingHack  = 250;
	DefaultSettings.ControllerOption = SNES_JOYPAD;

	Settings = DefaultSettings;
}
