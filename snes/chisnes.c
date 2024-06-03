#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#include "cheats.h"
#include "new/config.h"

void Usage()
{
	_Exit(1);
}

char* ParseArgs(char** argv, int32_t argc)
{
	char* rom_filename = NULL;

	for (int32_t i = 1; i < argc; i++)
	{
		if (*argv[i] == '-')
		{
			if (strcasecmp(argv[i], "-nocheat") == 0)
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
					uint32_t    address;
					uint8_t     byte;
					const char* error = GameGenieToRaw(argv[++i], &address, &byte);

					if (!error)
						AddCheat(true, false, address, byte);
				}
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-ar") == 0 || strcasecmp(argv[i], "-actionreplay") == 0)
			{
				if (i + 1 < argc)
				{
					uint32_t    address;
					uint8_t     byte;
					const char* error = ProActionReplayToRaw(argv[++i], &address, &byte);

					if (!error)
						AddCheat(true, false, address, byte);
				}
				else
					Usage();
			}
			else if (strcasecmp(argv[i], "-gf") == 0 || strcasecmp(argv[i], "-goldfinger") == 0)
			{
				if (i + 1 < argc)
				{
					uint32_t    address;
					uint8_t     bytes[3];
					bool        sram;
					uint8_t     num_bytes;
					const char* error = GoldFingerToRaw(argv[++i], &address, &sram, &num_bytes, bytes);

					if (!error)
						for (int32_t c = 0; c < num_bytes; c++)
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
	uint32_t    address;
	uint8_t     byte;
	uint8_t     bytes[3];
	bool        sram;
	uint8_t     num_bytes;
	const char* error;
	char*       p;
	_splitpath(rom_filename, drive, dir, name, ext);
	_makepath(fname, drive, dir, name, "pat");
	f = fopen(fname, "r");

	if (!f)
		return;

	while (fgets(buf, 80, f))
	{
		p = strrchr(buf, '\n');

		if (p)
			*p = '\0';

		error = GameGenieToRaw(buf, &address, &byte);

		if (error)
			error = ProActionReplayToRaw(buf, &address, &byte);

		if (!error)
		{
			AddCheat(true, false, address, byte);
			return;
		}

		error = GoldFingerToRaw(buf, &address, &sram, &num_bytes, bytes);

		if (!error)
			for (int32_t c = 0; c < num_bytes; c++)
				AddCheat(true, false, address + c, bytes[c]);
	}

	fclose(f);
}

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

	Settings.SRAMInitialValue = 0xAA;
	Settings.RAMInitialValue  = 0x55;

	/* Sound options */
	Settings.Mute = false;

	/* Others */
	Settings.ApplyCheats      = false;
	Settings.ControllerOption = SNES_JOYPAD;
}
