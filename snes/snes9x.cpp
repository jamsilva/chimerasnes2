#include <stdlib.h>
#include <stdio.h>

#include "snes9x.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#include "cheats.h"

void S9xUsage ()
{
    exit (1);
}

char *S9xParseArgs (char **argv, int argc)
{
    char *rom_filename = NULL;

    for (int i = 1; i < argc; i++)
    {
	if (*argv[i] == '-')
	{
            if (strcasecmp (argv [i], "--selftest") == 0)
	    {
              // FIXME: Probable missuse of S9X_USAGE
              // FIXME: Actual tests. But at least this checks for coredumps.
              exit(0);
	    }
	    if (strcasecmp (argv [i], "-so") == 0 ||
		strcasecmp (argv [i], "-sound") == 0)
	    {
		Settings.NextAPUEnabled = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-ns") == 0 ||
		     strcasecmp (argv [i], "-nosound") == 0)
	    {
		Settings.NextAPUEnabled = FALSE;
	    }
	    else if (strcasecmp (argv [i], "-soundskip") == 0 ||
		     strcasecmp (argv [i], "-sk") == 0)
	    {
		if (i + 1 < argc)
		    Settings.SoundSkipMethod = atoi (argv [++i]);
		else
		    S9xUsage ();
	    }
	    else if (strcasecmp (argv [i], "-ra") == 0 ||
		     strcasecmp (argv [i], "-ratio") == 0)
	    {
		if ((i + 1) < argc)
		{
		}
		else
		    S9xUsage ();
	    }
	    else if (!strcasecmp(argv[i], "-hdmatiming"))
	      {
		if (i + 1 < argc)
		  {
		    int	p = atoi(argv[++i]);
		    if (p >= 0 && p <= 350)
		      Settings.HDMATimingHack = p;
		  }
		else
		  S9xUsage();
	      }
	    else if (strcasecmp (argv [i], "-nh") == 0 ||
		     strcasecmp (argv [i], "-nohdma") == 0)
	    {
		Settings.DisableHDMA = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-ha") == 0 ||
		     strcasecmp (argv [i], "-hdma") == 0)
	    {
		Settings.DisableHDMA = FALSE;
	    }
	    else if (strcasecmp (argv [i], "-n") == 0 ||
		     strcasecmp (argv [i], "-nospeedhacks") == 0)
	    {
		Settings.ShutdownMaster = FALSE;
	    }
	    else if (strcasecmp (argv [i], "-sh") == 0 ||
		     strcasecmp (argv [i], "-speedhacks") == 0)
	    {
		Settings.ShutdownMaster = TRUE;
	    }
	    else if (!strcasecmp(argv[i], "-invalidvramaccess"))
	      {
		Settings.BlockInvalidVRAMAccessMaster = FALSE;
	      }
	    else if (strcasecmp (argv [i], "-p") == 0 ||
		     strcasecmp (argv [i], "-pal") == 0)
	    {
		Settings.ForcePAL = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-n") == 0 ||
		     strcasecmp (argv [i], "-ntsc") == 0)
	    {
		Settings.ForceNTSC = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-f") == 0 ||
		     strcasecmp (argv [i], "-frameskip") == 0)
	    {
		if (i + 1 < argc)
		    Settings.SkipFrames = atoi (argv [++i]) + 1;
		else
		    S9xUsage ();
	    }
	    else if (strcasecmp (argv [i], "-fh") == 0 ||
		     strcasecmp (argv [i], "-hr") == 0 ||
		     strcasecmp (argv [i], "-hirom") == 0)
		Settings.ForceHiROM = TRUE;
	    else if (strcasecmp (argv [i], "-fl") == 0 ||
		     strcasecmp (argv [i], "-lr") == 0 ||
		     strcasecmp (argv [i], "-lorom") == 0)
		Settings.ForceLoROM = TRUE;
	    else if (strcasecmp (argv [i], "-hd") == 0 ||
		     strcasecmp (argv [i], "-header") == 0 ||
		     strcasecmp (argv [i], "-he") == 0)
	    {
		Settings.ForceHeader = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-nhd") == 0 ||
		     strcasecmp (argv [i], "-noheader") == 0)
	    {
		Settings.ForceNoHeader = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-nobs") == 0)
	    {
		Settings.ForceNoBS = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-bs") == 0)
	    {
		Settings.ForceBS = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-L") == 0 ||
		     strcasecmp (argv [i], "-layering") == 0)
		Settings.BGLayering = TRUE;
	    else if (strcasecmp (argv [i], "-nl") == 0 ||
		     strcasecmp (argv [i], "-nolayering") == 0)
		Settings.BGLayering = FALSE;
	    else if (strcasecmp (argv [i], "-O") == 0 ||
		     strcasecmp (argv [i], "-tileredraw") == 0)
	    {
	    }
	    else if (strcasecmp (argv [i], "-no") == 0 ||
		     strcasecmp (argv [i], "-lineredraw") == 0)
	    {
	    }
	    else if (strcasecmp (argv [i], "-tr") == 0 ||
		     strcasecmp (argv [i], "-transparency") == 0)
	    {
		Settings.ForceTransparency = TRUE;
		Settings.ForceNoTransparency = FALSE;
	    }
	    else if (strcasecmp (argv [i], "-nt") == 0 ||
		     strcasecmp (argv [i], "-notransparency") == 0)
	    {
		Settings.ForceNoTransparency = TRUE;
		Settings.ForceTransparency = FALSE;
	    }
	    else if (strcasecmp (argv [i], "-hi") == 0 ||
		     strcasecmp (argv [i], "-hires") == 0)
	    {
		Settings.SupportHiRes = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-16") == 0 ||
		     strcasecmp (argv [i], "-sixteen") == 0)
	    {
		Settings.SixteenBit = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-displayframerate") == 0 ||
		     strcasecmp (argv [i], "-dfr") == 0)
	    {
		Settings.DisplayFrameRate = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-i") == 0 ||
		     strcasecmp (argv [i], "-interleaved") == 0)
		Settings.ForceInterleaved = TRUE;
	    else if (strcasecmp (argv [i], "-i2") == 0 ||
		     strcasecmp (argv [i], "-interleaved2") == 0)
		Settings.ForceInterleaved2=TRUE;
	    else if (strcasecmp (argv [i], "-gd24") == 0 ||
		     strcasecmp (argv [i], "-interleavedgd24") == 0)
		Settings.ForceInterleaveGD24 = TRUE;
	    else if (strcasecmp (argv [i], "-ni") == 0 ||
		     strcasecmp (argv [i], "-nointerleave") == 0)
		Settings.ForceNotInterleaved = TRUE;
	    else if (strcasecmp (argv [i], "-noirq") == 0)
		Settings.DisableIRQ = TRUE;
	    else if (strcasecmp (argv [i], "-nw") == 0 ||
		     strcasecmp (argv [i], "-nowindows") == 0)
	    {
		Settings.DisableGraphicWindows = TRUE;
	    }
		else if (strcasecmp (argv [i], "-nopatch") == 0)
		{
			Settings.NoPatch=TRUE;
		}
		else if (strcasecmp (argv [i], "-nocheat") == 0)
		{
			Settings.ApplyCheats=FALSE;
		}
		else if (strcasecmp (argv [i], "-cheat") == 0)
		{
			Settings.ApplyCheats=TRUE;
		}
	    else if (strcasecmp (argv [i], "-windows") == 0)
	    {
		Settings.DisableGraphicWindows = FALSE;
	    }
            else if (strcasecmp (argv [i], "-aidoshm") == 0)
            {
                if (i + 1 < argc)
                {
                    Settings.AIDOShmId = atoi (argv [++i]);
                    fprintf(stderr, "uosnes running in AIDO mode. shmid: %d\n",
                            Settings.AIDOShmId);
                } else
                    S9xUsage ();
            }
	    else if (strcasecmp (argv [i], "-im7") == 0)
	    {
		Settings.Mode7Interpolate = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-gg") == 0 ||
		     strcasecmp (argv [i], "-gamegenie") == 0)
	    {
		if (i + 1 < argc)
		{
		    uint32 address;
		    uint8 byte;
		    const char *error;
		    if ((error = S9xGameGenieToRaw (argv [++i], address, byte)) == NULL)
			S9xAddCheat (TRUE, FALSE, address, byte);
		}
		else
		    S9xUsage ();
	    }
	    else if (strcasecmp (argv [i], "-ar") == 0 ||
		     strcasecmp (argv [i], "-actionreplay") == 0)
	    {
		if (i + 1 < argc)
		{
		    uint32 address;
		    uint8 byte;
		    const char *error;
		    if ((error = S9xProActionReplayToRaw (argv [++i], address, byte)) == NULL)
			S9xAddCheat (TRUE, FALSE, address, byte);
		}
		else
		    S9xUsage ();
	    }
	    else if (strcasecmp (argv [i], "-gf") == 0 ||
		     strcasecmp (argv [i], "-goldfinger") == 0)
	    {
		if (i + 1 < argc)
		{
		    uint32 address;
		    uint8 bytes [3];
		    bool8 sram;
		    uint8 num_bytes;
		    const char *error;
		    if ((error = S9xGoldFingerToRaw (argv [++i], address, sram,
						     num_bytes, bytes)) == NULL)
		    {
			for (int c = 0; c < num_bytes; c++)
			    S9xAddCheat (TRUE, FALSE, address + c, bytes [c]);
		    }
		}
		else
		    S9xUsage ();
	    }
	    else if (strcasecmp (argv[i], "-ft") == 0 ||
		     strcasecmp (argv [i], "-frametime") == 0)
	    {
		if (i + 1 < argc)
		{
		    double ft;
		    if (sscanf (argv [++i], "%lf", &ft) == 1)
		    {
			Settings.FrameTimePAL = (int32) ft;
			Settings.FrameTimeNTSC = (int32) ft;
		    }
		}
		else
		    S9xUsage ();
	    }
	    else if (strcasecmp (argv [i], "-e") == 0 ||
		     strcasecmp (argv [i], "-echo") == 0)
		Settings.DisableSoundEcho = FALSE;
	    else if (strcasecmp (argv [i], "-ne") == 0 ||
		     strcasecmp (argv [i], "-noecho") == 0)
		Settings.DisableSoundEcho = TRUE;
	    else if (strcasecmp (argv [i], "-r") == 0 ||
		     strcasecmp (argv [i], "-soundquality") == 0 ||
		     strcasecmp (argv [i], "-sq") == 0)
	    {
		if (i + 1 < argc)
		    Settings.SoundPlaybackRate = atoi (argv [++i]) & 7;
		else
		    S9xUsage ();
	    }
	    else if (strcasecmp (argv [i], "-stereo") == 0 ||
		     strcasecmp (argv [i], "-st") == 0)
	    {
		Options.SoundChn = 2;
		Settings.Stereo = TRUE;
		Settings.APUEnabled = TRUE;
		Settings.NextAPUEnabled = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-mono") == 0)
	    {
		Options.SoundChn = 1;
		Settings.Stereo = FALSE;
		Settings.NextAPUEnabled = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-envx") == 0 ||
		     strcasecmp (argv [i], "-ex") == 0)
	    {
		Settings.SoundEnvelopeHeightReading = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-nosamplecaching") == 0 ||
		     strcasecmp (argv [i], "-nsc") == 0 ||
		     strcasecmp (argv [i], "-nc") == 0)
	    {
		Settings.DisableSampleCaching = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-nomastervolume") == 0 ||
		     strcasecmp (argv [i], "-nmv") == 0)
	    {
		Settings.DisableMasterVolume = TRUE;
	    }
	    else if (strcasecmp (argv [i], "-soundsync") == 0 ||
		     strcasecmp (argv [i], "-sy") == 0)
	    {
		Settings.SoundSync = TRUE;
		Settings.SoundEnvelopeHeightReading = TRUE;
		Settings.InterpolatedSound = INT_GAUSS;
	    }
	    else if (strcasecmp (argv [i], "-soundsync2") == 0 ||
		     strcasecmp (argv [i], "-sy2") == 0)
	    {
		Settings.SoundSync = 2;
		Settings.SoundEnvelopeHeightReading = TRUE;
		Settings.InterpolatedSound = INT_GAUSS;
	    }
	    else if (strcasecmp (argv [i], "-interpolatedsound") == 0 ||
		     strcasecmp (argv [i], "-is") == 0)
	    {
		Settings.InterpolatedSound = INT_GAUSS;
	    }
	    else if (strcasecmp (argv [i], "-alt") == 0 ||
		     strcasecmp (argv [i], "-altsampledecode") == 0)
	    {
		Settings.AltSampleDecode = 1;
	    }
	    else if (strcasecmp (argv [i], "-fix") == 0)
	    {
		Settings.FixFrequency = 1;
	    }
	    else if (strcasecmp (argv [i], "-nosuperfx") == 0 ||
		     strcasecmp (argv [i], "-nosfx") == 0)
		Settings.ForceNoSuperFX = TRUE;
	    else if (strcasecmp (argv [i], "-superfx") == 0 ||
		     strcasecmp (argv [i], "-sfx") == 0)
		Settings.ForceSuperFX = TRUE;
	    else if (strcasecmp (argv [i], "-dsp1") == 0)
		Settings.ForceDSP1 = TRUE;
	    else if (strcasecmp (argv [i], "-nodsp1") == 0)
		Settings.ForceNoDSP1 = TRUE;
	    else
		S9xParseArg (argv, i, argc);
	}
	else
	    rom_filename = argv [i];
    }

    return (rom_filename);
}

void S9xParseCheatsFile (const char *rom_filename)
{
    FILE *f;
    char dir [_MAX_DIR];
    char drive [_MAX_DRIVE];
    char name [_MAX_FNAME];
    char ext [_MAX_EXT];
    char fname [_MAX_PATH];
    char buf [80];
    uint32 address;
    uint8 byte;
    uint8 bytes [3];
    bool8 sram;
    uint8 num_bytes;
    const char *error;
    char *p;

    _splitpath (rom_filename, drive, dir, name, ext);
    _makepath (fname, drive, dir, name, "pat");

    if ((f = fopen(fname, "r")) != NULL)
    {
        while(fgets(buf, 80, f) != NULL)
        {
	    if ((p = strrchr (buf, '\n')) != NULL)
		*p = '\0';
	    if (((error = S9xGameGenieToRaw (buf, address, byte)) == NULL) ||
		((error = S9xProActionReplayToRaw (buf, address, byte)) == NULL))
	    {
		S9xAddCheat (TRUE, FALSE, address, byte);
	    }
	    else
	    if ((error = S9xGoldFingerToRaw (buf, address, sram,
					     num_bytes, bytes)) == NULL)
	    {
		for (int c = 0; c < num_bytes; c++)
		    S9xAddCheat (TRUE, FALSE, address + c, bytes [c]);
	    }
        }
        fclose(f);
    }
}

void S9xLoadDefaultSettings ()
{
  memset(&Settings, 0, sizeof(Settings));
  memset(&DefaultSettings, 0, sizeof(DefaultSettings));

  /* CPU options */
  DefaultSettings.SoundSkipMethod = 0;
  DefaultSettings.DisableIRQ = FALSE;
  DefaultSettings.smp_master_clock = SMP_MASTER_CLOCK;
  DefaultSettings.APUOneCycle = SMP_ONE_CYCLE;
  DefaultSettings.Paused = FALSE;

  /* Tracing options */
  DefaultSettings.TraceDMA = FALSE;
  DefaultSettings.TraceHDMA = FALSE;
  DefaultSettings.TraceVRAM = FALSE;
  DefaultSettings.TraceUnknownRegisters = FALSE;
  DefaultSettings.TraceDSP = FALSE;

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
  DefaultSettings.ForcePAL = FALSE;
  DefaultSettings.ForceNTSC = FALSE;
  DefaultSettings.PAL = FALSE;
  DefaultSettings.FrameTimePAL = 20;
  DefaultSettings.FrameTimeNTSC = 16;
  DefaultSettings.FrameTime = DefaultSettings.FrameTimeNTSC;
  DefaultSettings.SkipFrames = AUTO_FRAMERATE;

  /* ROM image options */
  DefaultSettings.ForceLoROM = FALSE;
  DefaultSettings.ForceHiROM = FALSE;
  DefaultSettings.ForceHeader = FALSE;
  DefaultSettings.ForceNoHeader = FALSE;
  DefaultSettings.ForceInterleaved = FALSE;
  DefaultSettings.ForceInterleaved2 = FALSE;
  DefaultSettings.ForceNotInterleaved = FALSE;

  /* Peripherial options */
  DefaultSettings.ForceSuperFX = FALSE;
  DefaultSettings.ForceNoSuperFX = FALSE;
  DefaultSettings.ForceDSP1 = FALSE;
  DefaultSettings.ForceNoDSP1 = FALSE;
  DefaultSettings.ForceSA1 = FALSE;
  DefaultSettings.ForceNoSA1 = FALSE;
  DefaultSettings.ForceC4 = FALSE;
  DefaultSettings.ForceNoC4 = FALSE;
  DefaultSettings.ForceSDD1 = FALSE;
  DefaultSettings.ForceNoSDD1 = FALSE;
  DefaultSettings.ForceBS = FALSE;
  DefaultSettings.ForceNoBS = FALSE;
  DefaultSettings.SRTC = FALSE;
  DefaultSettings.ShutdownMaster = TRUE;

  DefaultSettings.APURAMInitialValueMaster = 0x00;
  DefaultSettings.APURAMInitialValue = DefaultSettings.APURAMInitialValueMaster;
  DefaultSettings.APURAMInitialValues[0] = 0x00;
  DefaultSettings.APURAMInitialValues[1] = 0xFF;

  DefaultSettings.SRAMInitialValueMaster = 0xAA;
  DefaultSettings.SRAMInitialValue = DefaultSettings.SRAMInitialValueMaster;
  DefaultSettings.SRAMInitialValues[0] = 0xAA;
  DefaultSettings.SRAMInitialValues[1] = 0x60;
  DefaultSettings.SRAMInitialValues[2] = 0x00;
  DefaultSettings.SRAMInitialValues[3] = 0xFF;

  DefaultSettings.RAMInitialValueMaster = 0x55;
  DefaultSettings.RAMInitialValue = DefaultSettings.RAMInitialValueMaster;
  DefaultSettings.RAMInitialValues[0] = 0x55;
  DefaultSettings.RAMInitialValues[1] = 0x00;

  /* Sound options */
  DefaultSettings.SoundPlaybackRate = SoundRates[DefaultOptions.SoundRate];
  DefaultSettings.SixteenBitSound = DefaultOptions.SoundBit == 16;
  DefaultSettings.Stereo = DefaultOptions.SoundChn == 2;
  DefaultSettings.TraceSoundDSP = FALSE;
  DefaultSettings.ReverseStereo = FALSE;
  //Settings.SoundBufferSize = _bytecount;
  DefaultSettings.SoundBufferSize = 3;
  DefaultSettings.SoundMixInterval = 30;
  DefaultSettings.SoundEnvelopeHeightReading = TRUE;
  DefaultSettings.DisableSoundEcho = FALSE;
  DefaultSettings.DisableSampleCaching = FALSE;
  DefaultSettings.DisableMasterVolume = FALSE;
  DefaultSettings.SoundSync = TRUE;
  DefaultSettings.InterpolatedSound = INT_CUBIC;
  DefaultSettings.LowPassFilter = FALSE;
  DefaultSettings.SimpleFilter = FALSE;
  DefaultSettings.ThreadSound = FALSE;
  DefaultSettings.Mute = FALSE;
  DefaultSettings.NextAPUEnabled = TRUE;
  DefaultSettings.AltSampleDecode = 5;
  DefaultSettings.FixFrequency = 1;

  /* Graphics options */
  DefaultSettings.SixteenBit = TRUE;
  DefaultSettings.Transparency = TRUE;
  DefaultSettings.SupportHiRes = FALSE;
  DefaultSettings.Mode7Interpolate = FALSE;
  DefaultSettings.GFXengine2 = TRUE;

  /* SNES graphics options */
  DefaultSettings.BGLayering = FALSE;
  DefaultSettings.DisableGraphicWindows = FALSE;
  DefaultSettings.ForceTransparency = TRUE;
  DefaultSettings.ForceNoTransparency = FALSE;
  DefaultSettings.DisableHDMA = FALSE;
  DefaultSettings.DisplayFrameRate = FALSE;

  /* Others */
  DefaultSettings.NetPlay = FALSE;
  DefaultSettings.ServerName [0] = 0;
  DefaultSettings.AutoSaveDelay = 0;
  DefaultSettings.ApplyCheats = FALSE;
  DefaultSettings.TurboMode = FALSE;
  DefaultSettings.SoundConstantTempo = FALSE;
  DefaultSettings.TurboSkipFrames = 15;
  DefaultSettings.AutoMaxSkipFrames = 10;
  DefaultSettings.DisableIRQCycleCount = FALSE;
  DefaultSettings.SPCPlaying = FALSE;
  DefaultSettings.HDMATimingHack = 100;
  DefaultSettings.H_MaxTimingHack = 250;
  DefaultSettings.OldTimingMaster = FALSE;
  DefaultSettings.DisableGameSpecificHacks = FALSE;
  DefaultSettings.BlockInvalidVRAMAccessMaster = TRUE;
  DefaultSettings.InitialInfoStringTimeout = 120;
  DefaultSettings.AutoDisplayMessages = TRUE;
  DefaultSettings.ControllerOption = SNES_JOYPAD;

  Settings = DefaultSettings;
}
