/*******************************************************************************
  Snes9x - Portable Super Nintendo Entertainment System (TM) emulator.
 
  (c) Copyright 1996 - 2002 Gary Henderson (gary.henderson@ntlworld.com) and
                            Jerremy Koot (jkoot@snes9x.com)

  (c) Copyright 2001 - 2004 John Weidman (jweidman@slip.net)

  (c) Copyright 2002 - 2004 Brad Jorsch (anomie@users.sourceforge.net),
                            funkyass (funkyass@spam.shaw.ca),
                            Joel Yliluoma (http://iki.fi/bisqwit/)
                            Kris Bleakley (codeviolation@hotmail.com),
                            Matthew Kendora,
                            Nach (n-a-c-h@users.sourceforge.net),
                            Peter Bortas (peter@bortas.org) and
                            zones (kasumitokoduck@yahoo.com)

  C4 x86 assembler and some C emulation code
  (c) Copyright 2000 - 2003 zsKnight (zsknight@zsnes.com),
                            _Demo_ (_demo_@zsnes.com), and Nach

  C4 C++ code
  (c) Copyright 2003 Brad Jorsch

  DSP-1 emulator code
  (c) Copyright 1998 - 2004 Ivar (ivar@snes9x.com), _Demo_, Gary Henderson,
                            John Weidman, neviksti (neviksti@hotmail.com),
                            Kris Bleakley, Andreas Naive

  DSP-2 emulator code
  (c) Copyright 2003 Kris Bleakley, John Weidman, neviksti, Matthew Kendora, and
                     Lord Nightmare (lord_nightmare@users.sourceforge.net

  OBC1 emulator code
  (c) Copyright 2001 - 2004 zsKnight, pagefault (pagefault@zsnes.com) and
                            Kris Bleakley
  Ported from x86 assembler to C by sanmaiwashi

  SPC7110 and RTC C++ emulator code
  (c) Copyright 2002 Matthew Kendora with research by
                     zsKnight, John Weidman, and Dark Force

  S-DD1 C emulator code
  (c) Copyright 2003 Brad Jorsch with research by
                     Andreas Naive and John Weidman
 
  S-RTC C emulator code
  (c) Copyright 2001 John Weidman
  
  ST010 C++ emulator code
  (c) Copyright 2003 Feather, Kris Bleakley, John Weidman and Matthew Kendora

  Super FX x86 assembler emulator code 
  (c) Copyright 1998 - 2003 zsKnight, _Demo_, and pagefault 

  Super FX C emulator code 
  (c) Copyright 1997 - 1999 Ivar, Gary Henderson and John Weidman


  SH assembler code partly based on x86 assembler code
  (c) Copyright 2002 - 2004 Marcus Comstedt (marcus@mc.pp.se) 

 
  Specific ports contains the works of other authors. See headers in
  individual files.
 
  Snes9x homepage: http://www.snes9x.com
 
  Permission to use, copy, modify and distribute Snes9x in both binary and
  source form, for non-commercial purposes, is hereby granted without fee,
  providing that this license information and copyright notice appear with
  all copies and any derived work.
 
  This software is provided 'as-is', without any express or implied
  warranty. In no event shall the authors be held liable for any damages
  arising from the use of this software.
 
  Snes9x is freeware for PERSONAL USE only. Commercial users should
  seek permission of the copyright holders first. Commercial use includes
  charging money for Snes9x or software derived from Snes9x.
 
  The copyright holders request that bug fixes and improvements to the code
  should be forwarded to them so everyone can benefit from the modifications
  in future versions.
 
  Super NES and Super Nintendo Entertainment System are trademarks of
  Nintendo Co., Limited and its subsidiary companies.
*******************************************************************************/

#include "snes9x.h"
#include "memmap.h"
#include "ppu.h"
#include "dsp.h"
#include "cpuexec.h"
#include "debug.h"
#include "apu_orig.h"
#include "dma.h"
#include "fxemu.h"
#include "sa1.h"
#include "cheats.h"
#include "srtc.h"
#include "sdd1.h"
#include "spc7110.h"
#include "obc1.h"
#include "bsx.h"


void S9xResetCPU ()
{
    Registers.PB = 0;
    Registers.PCw = S9xGetWord (0xFFFC);
    Registers.D.W = 0;
    Registers.DB = 0;
    Registers.SH = 1;
    Registers.SL = 0xFF;
    Registers.XH = 0;
    Registers.YH = 0;
    Registers.P.W = 0;

    ICPU.ShiftedPB = 0;
    ICPU.ShiftedDB = 0;
    SetFlags (MemoryFlag | IndexFlag | IRQ | Emulation);
    ClearFlags (Decimal);

    S9xUnpackStatus();

    CPU.Flags = CPU.Flags & (DEBUG_MODE_FLAG | TRACE_FLAG);
    CPU.BranchSkip = FALSE;
    CPU.NMIActive = FALSE;
    CPU.IRQActive = FALSE;
    CPU.IRQPending = 0;
    CPU.WaitingForInterrupt = FALSE;

    CPU.InDMA = FALSE;
    CPU.InHDMA = FALSE;
    CPU.InDMAorHDMA = FALSE;
    CPU.InWRAMDMAorHDMA = FALSE;
    CPU.HDMARanInDMA = 0;
    CPU.CurrentDMAorHDMAChannel = -1;

    CPU.PCBase = NULL;
    CPU.PBPCAtOpcodeStart = 0xffffffff;
    CPU.WaitAddress = 0xffffffff;
    CPU.WaitCounter = 1;

    CPU.V_Counter = 0;

    CPU.Cycles = 182; // Or 188. This is the cycle count just after the jump to the Reset Vector.
    CPU.PrevCycles = -1;

    if(!Settings.OldTiming)
      {
	CPU.WhichEvent = HC_RENDER_EVENT;
	CPU.NextEvent  = Timings.RenderPos;
      }
    else
      {
	CPU.WhichEvent = HC_HBLANK_START_EVENT;
	CPU.NextEvent = Timings.HBlankStart;
      }

    EXT.NMICycleCount = MAX_CYCLES;

    CPU.MemSpeed = SLOW_ONE_CYCLE;
    CPU.MemSpeedx2 = SLOW_ONE_CYCLE * 2;
    CPU.FastROMSpeed = SLOW_ONE_CYCLE;

	ICPU.S9xOpcodes = S9xOpcodesE1;
	ICPU.S9xOpLengths = S9xOpLengthsM1X1;

    ICPU.CPUExecuting = TRUE;

    S9xSetPCBase (Registers.PCw);

    CPU.AutoSaveTimer = 0;
    CPU.SRAMModified = FALSE;
    // CPU.NMITriggerPoint = 4; // Set when ROM image loaded
    CPU.BRKTriggered = FALSE;
    //CPU.TriedInterleavedMode2 = FALSE; // Reset when ROM image loaded


	Timings.InterlaceField = FALSE;
	Timings.H_Max = Timings.H_Max_Master;
	Timings.V_Max = Timings.V_Max_Master;
	Timings.NMITriggerPos = 0xffff;
	if (Model->_5A22 == 2)
		Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2;
	else
		Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v1;

}

void S9xReset (void)
{
  bool8 full = TRUE;

    if (Settings.SuperFX)
        S9xResetSuperFX ();

    if(full)
      ZeroMemory (Memory.FillRAM, 0x8000);

    memset (Memory.VRAM, 0x00, 0x10000);

    if(full)
      memset (Memory.RAM, Settings.RAMInitialValue, 0x20000);
    //memset (Memory.RAM, 0x55, 0x20000);

	if (Settings.SPC7110)
	  S9xResetSPC7110();

    S9xResetCPU ();
    S9xResetPPU ();
    if (Settings.SDD1)
        S9xResetSDD1 ();

	S9xResetDMA ();
    S9xResetAPU ();
    S9xResetDSP ();
    S9xSA1Init ();
    if (Settings.C4)
        S9xInitC4 ();
    if(Settings.OBC1)
      S9xResetOBC1();
    if(Settings.XBAND)
      ResetXBAND(full);
    if(Settings.BS)
      S9xResetBSX(full);
    if (Settings.SRTC)
      S9xResetSRTC();

    S9xInitCheatData ();

//    Settings.Paused = FALSE;
}


void S9xSoftReset (void)
{
  bool8 full = FALSE;

    if (Settings.SuperFX)
        S9xResetSuperFX ();

    if(full)
      ZeroMemory (Memory.FillRAM, 0x8000);

    memset (Memory.VRAM, 0x00, 0x10000);

    if(full)
      memset (Memory.RAM, Settings.RAMInitialValue, 0x20000);
    //memset (Memory.RAM, 0x55, 0x20000);


	if (Settings.SPC7110)
	  S9xResetSPC7110();

    S9xResetCPU ();
    S9xSoftResetPPU();
    if (Settings.SDD1)
        S9xResetSDD1 ();

	S9xResetDMA ();
    S9xResetAPU ();
    S9xResetDSP ();
    S9xSA1Init ();
    if (Settings.C4)
      S9xInitC4 ();
    if(Settings.OBC1)
      S9xResetOBC1();
    if(Settings.XBAND)
      ResetXBAND(full);
    if(Settings.BS)
      S9xResetBSX(full);
    if (Settings.SRTC)
      S9xResetSRTC();

    S9xInitCheatData ();

//    Settings.Paused = FALSE;
}

void S9xSetHCycles (int32 H_MaxTimingHack, int32 HDMATimingHack, bool8 OldTiming)
{
  Timings.H_Max_Master = SNES_CYCLES_PER_SCANLINE + H_MaxTimingHack - 250;

#if 1
  if(Settings.StopEmulation)
    Timings.H_Max = Timings.H_Max_Master;
#else
  if(!Settings.StopEmulation)
    {
      if (CPU.V_Counter == 240 && !IPPU.Interlace && Timings.InterlaceField)
	Timings.H_Max = Timings.H_Max_Master - ONE_DOT_CYCLE;
      else
	Timings.H_Max = Timings.H_Max_Master;
    }
  else
    Timings.H_Max = Timings.H_Max_Master;
#endif

  Settings.OldTiming = OldTiming;

  if(!OldTiming)
    {
      Timings.HDMAStart   = SNES_HDMA_START_HC + HDMATimingHack - 100;
      Timings.HBlankStart = SNES_HBLANK_START_HC + Timings.HDMAStart - SNES_HDMA_START_HC;
    }
  else
    {
      Timings.HDMAStart   = HBLANK_START + HDMATimingHack - 100;
      Timings.HBlankStart = Timings.HDMAStart;
    }

  S9xSetAPUTimerCounter();
}

