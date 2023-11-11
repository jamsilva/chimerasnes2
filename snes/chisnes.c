#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "uosnes.h"
#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#include "cheats.h"
#include "new/config.h"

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

void LoadSettings()
{
	memset(&Settings, 0, sizeof(Settings));

	/* CPU options */
	Settings.SoundSkipMethod  = 0;
	Settings.Paused           = false;

	/* Joystick options */
	Settings.JoystickEnabled = true;
	Settings.JoystickConnected = 0;
	Settings.JoystickConnected |= BIT_AT(0);
	Settings.JoystickConnected |= BIT_AT(1);

	/* ROM timing options (see also H_Max above) */
	Settings.PAL           = false;
	Settings.FrameTimePAL  = 20;
	Settings.FrameTimeNTSC = 16;
	Settings.FrameTime     = Settings.FrameTimeNTSC;

	Settings.SRAMInitialValue = 0xAA;
	Settings.RAMInitialValue  = 0x55;

	/* Sound options */
	Settings.SoundPlaybackRate   = SoundRates[DefaultOptions.SoundRate];
	Settings.SoundBufferSize     = 3;
	Settings.SoundMixInterval    = 30;
	Settings.DisableMasterVolume = false;
	Settings.Mute                = false;

	/* Others */
	Settings.ApplyCheats      = false;
	Settings.HDMATimingHack   = 100;
	Settings.HMaxTimingHack  = 250;
	Settings.ControllerOption = SNES_JOYPAD;
}
