#include "snes9x.h"
#include "memmap.h"
#include "spc700.h"
#include "apu.h"
#include "soundux.h"
#include "snesapu.h"

/* For note-triggered SPC dump support */
#include "snapshot.h"

int spc_is_dumping = 0;
uint8 spc_is_dumping_temp;
uint8 spc_dump_dsp[0x100];

uint8 APUROM [64] =
{
  0xCD,0xEF,0xBD,0xE8,0x00,0xC6,0x1D,0xD0,0xFC,0x8F,0xAA,0xF4,0x8F,0xBB,0xF5,0x78,
  0xCC,0xF4,0xD0,0xFB,0x2F,0x19,0xEB,0xF4,0xD0,0xFC,0x7E,0xF4,0xD0,0x0B,0xE4,0xF5,
  0xCB,0xF4,0xD7,0x00,0xFC,0xD0,0xF3,0xAB,0x01,0x10,0xEF,0x7E,0xF4,0x10,0xEB,0xBA,
  0xF6,0xDA,0x00,0xBA,0xF4,0xC4,0xF4,0xDD,0x5D,0xD0,0xDB,0x1F,0x00,0x00,0xC0,0xFF
};

bool8
S9xInitAPU ()
{
  IAPU.RAM = (uint8 *) malloc (0x10000);

  if (!IAPU.RAM || !InitAPUDSP ())
    {
      S9xDeinitAPU ();
      return (FALSE);
    }
  return (TRUE);
}

void
S9xDeinitAPU ()
{
  if (IAPU.RAM)
    {
      free ((char *) IAPU.RAM);
      IAPU.RAM = NULL;
    }
  DeinitAPUDSP ();
}

void
S9xResetAPU ()
{
  int i;

  Settings.APUEnabled = Settings.NextAPUEnabled;
  if (SNESGameFixes.APU_Disable)
    Settings.APUEnabled = FALSE;

  ZeroMemory (spc_dump_dsp, 0x100);

  //ZeroMemory(IAPU.RAM, 0x100);
  memset (IAPU.RAM, Settings.APURAMInitialValue, 0x10000);

  ZeroMemory (APU.OutPorts, 4);

  IAPU.TwoCycles = IAPU.OneCycle * 2;

  APU.Cycles = CPU.Cycles;
  APU.Cycles_err = 0;
  APU.t_ticks_err = 0;

  for(i = 0; i < 3; i++)
    {
      APU.t_ticks[i] = 0;
      APU.t_stage1_ticks[i] = 0;
      APU.t_current_line[i] = 0;
    }

  APU.t64kCycles = 0;
  APU.t64kCycles_err = 0;

  APURegisters.PC       = 0xffc0;
  APURegisters.YA.B.A   = 0x00;
  APURegisters.X        = 0x00;
  APURegisters.YA.B.Y   = 0x00;
  APURegisters.S        = 0xef;
  APURegisters.P        = 0x02;

  S9xAPUUnpackStatus ();

  IAPU.APUExecuting = Settings.APUEnabled;

  EXT.NextAPUTimerPos = APU.Cycles;
  EXT.APUTimerCounter_err = 0;

  S9xSetAPUTimerCounter ();

  EXT.t64Cnt = 0;

  EXT.NextAPUTimerPos +=
    ((EXT.APUTimerCounter_err += EXT.APUTimerCounter) >> FIXED_POINT_SHIFT);
  EXT.APUTimerCounter_err &= FIXED_POINT_REMAINDER;

  IAPU.RAM[0xf0] = 0x0A;//timers_enabled & ram_writable

  APU.ShowROM = TRUE;
  IAPU.RAM[0xf1] = 0x80;

  for (i = 0; i < 3; i++)
    {
      APU.TimerEnabled[i] = FALSE;
      APU.TimerValueWritten[i] = 0;
      APU.TimerTarget[i] = 0;
      APU.Timer[i] = 0;
    }

  //soundux.cpp SoundData
  S9xResetSound ();

  //SNESAPU
  ResetAPUDSP ();

  spc_is_dumping_temp = 0;

}

void S9xSetAPUCycle(int32 onecycle)
{
  IAPU.OneCycle = onecycle;
  IAPU.TwoCycles = onecycle * 2;
}

void
S9xSetAPUControl (uint8 byte)
{
  if ((byte & 1) != 0 && !APU.TimerEnabled[0])
    {
      APU.Timer[0] = 0;
      IAPU.RAM[0xfd] = 0;
      if ((APU.TimerTarget[0] = IAPU.RAM[0xfa]) == 0)
	APU.TimerTarget[0] = 0x100;
    }
  if ((byte & 2) != 0 && !APU.TimerEnabled[1])
    {
      APU.Timer[1] = 0;
      IAPU.RAM[0xfe] = 0;
      if ((APU.TimerTarget[1] = IAPU.RAM[0xfb]) == 0)
	APU.TimerTarget[1] = 0x100;
    }
  if ((byte & 4) != 0 && !APU.TimerEnabled[2])
    {
      APU.Timer[2] = 0;
      IAPU.RAM[0xff] = 0;
      if ((APU.TimerTarget[2] = IAPU.RAM[0xfc]) == 0)
	APU.TimerTarget[2] = 0x100;
    }
  APU.TimerEnabled[0] = byte & 1;
  APU.TimerEnabled[1] = (byte & 2) >> 1;
  APU.TimerEnabled[2] = (byte & 4) >> 2;

  if (byte & 0x10)
    {
      sapuport_w (0, 0x00);
      sapuport_w (1, 0x00);
    }

  if (byte & 0x20)
    {
      sapuport_w (2, 0x00);
      sapuport_w (3, 0x00);
    }

  if (byte & 0x80)
    APU.ShowROM = TRUE;
  else
    APU.ShowROM = FALSE;
}

void
S9xSetAPUTimerCounter ()
{
  EXT.APUTimerCounter =
    (long) ((((uint64)SNES_CYCLES_PER_SECOND << FIXED_POINT_SHIFT) * Timings.H_Max_Master)
	    / (SNES_CYCLES_PER_SCANLINE * RATE_64K));
  return;
}

uint8
S9xGetAPUDSP (uint8 reg)
{
  uint8 byte;

  switch (reg)
    {
    case APU_ENDX:
      byte = APU.DSP[reg];
      break;

    default:
      switch (reg & 0x0f)
	{
	case APU_OUTX:
	  byte = APU.DSP[reg];
	  break;

	case APU_ENVX:
	  if (Settings.SoundEnvelopeHeightReading)
	    byte = APU.DSP[reg] & 0x7f;
	  else
	    byte = 0x00;
	  break;

	default:
	  byte = APU.DSP[reg];
	  break;
	}
      break;
    }
  return byte;
}

void
S9xSetAPUDSP (uint8 byte, uint8 reg)
{
  APUDSPIn (reg, byte);
}

uint8
sapuport_r (int n)
{
  return IAPU.RAM[0xf4 + n];
}

void
sapuport_w (int n, uint8 val)
{
  IAPU.RAM[0xf4 + n] = val;
}

uint8
sport_r (int n)
{
  return APU.OutPorts[n];
}

void
sport_w (int n, uint8 val)
{
  APU.OutPorts[n] = val;
}

void S9xDumpSPCSnapshot (void)
{
  spc_is_dumping = 1;
}

