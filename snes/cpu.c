#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "dsp.h"
#include "cpuexec.h"
#include "apu.h"
#include "dma.h"
#include "fxemu.h"
#include "sa1.h"
#include "cheats.h"
#include "srtc.h"
#include "sdd1.h"
#include "spc7110.h"
#include "obc1.h"
#include "bsx.h"
#include "cx4.h"

void ResetCPU()
{
	CPU.Registers.PBPC = CPUGetWord(0xfffc, WRAP_NONE);
	CPU.Registers.D.W = 0;
	CPU.Registers.DB = 0;
	CPU.Registers.SH = 1;
	CPU.Registers.SL = 0xff;
	CPU.Registers.XH = 0;
	CPU.Registers.YH = 0;
	CPU.Registers.P.W = 0;
	CPU.ShiftedPB = 0;
	CPU.ShiftedDB = 0;
	CPUSetFlags(MEMORY | INDEX | IRQ | EMULATION);
	CPUClearFlags(DECIMAL);
	CPUUnpackStatus();
	CPU.Flags = 0;
	CPUExtra.BranchSkip = false;
	CPU.IRQActive = false;
	CPUExtra.IRQPending = 0;
	CPU.WaitingForInterrupt = false;
	CPUExtra.InDMA = false;
	CPUExtra.InHDMA = false;
	CPUExtra.InDMAorHDMA = false;
	CPUExtra.InWRAMDMAorHDMA = false;
	CPUExtra.HDMARanInDMA = 0;
	CPUExtra.CurrentDMAorHDMAChannel = -1;
	CPU.PCBase = NULL;
	CPU.PBPCAtOpcodeStart = 0xffffffff;
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
	CPUExtra.VCounter = 0;
	CPUExtra.Cycles = 182; /* This is the cycle count just after the jump to the Reset Vector. */
	CPUExtra.PrevCycles = -1;
	CPUExtra.WhichEvent = HC_RENDER_EVENT;
	CPUExtra.NextEvent = Timings.RenderPos;
	CPUExtra.MemSpeed = SLOW_ONE_CYCLE;
	CPUExtra.MemSpeedX2 = SLOW_ONE_CYCLE * 2;
	CPUExtra.FastROMSpeed = SLOW_ONE_CYCLE;
	CPU.Opcodes = CPUOpcodesE1;
	CPU.OpLengths = OpLengthsM1X1;
	CPU.Executing = true;
	CPUSetPCBase(CPU.Registers.PCw);
	CPUExtra.SRAMModified  = false;
	Timings.InterlaceField = false;
	Timings.HMax = Timings.HMaxMaster;
	Timings.VMax = Timings.VMaxMaster;
	Timings.NMITriggerPos = 0xffff;
	Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC;
}

void Reset()
{
	bool8 full = true;

	if (full)
		memset(Memory->FillRAM, 0, 0x8000);

	memset(Memory->VRAM, 0x00, 0x10000);

	if (full)
		memset(Memory->RAM, Settings.RAMInitialValue, 0x20000);

	ResetCPU();
	ResetPPU();
	ResetDMA();
	ResetAPU();

	if ((Settings.Chip & BS) == BS)
		ResetBSX(full);
	else if ((Settings.Chip & DSP) == DSP)
		ResetDSP();
	else if (Settings.Chip == GSU)
		FxReset(&SuperFX);
	else if (Settings.Chip == SA_1)
		SA1Init();
	else if (Settings.Chip == S_DD1)
		ResetSDD1();
	else if ((Settings.Chip & SPC7110) == SPC7110)
		ResetSPC7110();
	else if (Settings.Chip == CX_4)
		InitCX4();
	else if (Settings.Chip == OBC_1)
		ResetOBC1();
	else if (Settings.Chip == S_RTC)
		ResetSRTC();

	InitCheatData();
}

void SoftReset()
{
	bool8 full = false;

	if (full)
		memset(Memory->FillRAM, 0, 0x8000);

	memset(Memory->VRAM, 0x00, 0x10000);

	if (full)
		memset(Memory->RAM, Settings.RAMInitialValue, 0x20000);

	ResetCPU();
	SoftResetPPU();
	ResetDMA();
	ResetAPU();

	if ((Settings.Chip & BS) == BS)
		ResetBSX(full);
	else if ((Settings.Chip & DSP) == DSP)
		ResetDSP();
	else if (Settings.Chip == GSU)
		FxReset(&SuperFX);
	else if (Settings.Chip == SA_1)
		SA1Init();
	else if (Settings.Chip == S_DD1)
		ResetSDD1();
	else if ((Settings.Chip & SPC7110) == SPC7110)
		ResetSPC7110();
	else if (Settings.Chip == CX_4)
		InitCX4();
	else if (Settings.Chip == OBC_1)
		ResetOBC1();
	else if (Settings.Chip == S_RTC)
		ResetSRTC();

	InitCheatData();
}

void SetHCycles(int32_t HMaxTimingHack, int32_t HDMATimingHack, bool8 OldTiming)
{
	Timings.HDMAStart = SNES_HDMA_START_HC + HDMATimingHack - 100;
	Timings.HBlankStart = SNES_HBLANK_START_HC + Timings.HDMAStart - SNES_HDMA_START_HC;
	SetAPUTimerCounter();
}
