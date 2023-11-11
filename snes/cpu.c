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
	Registers.PB  = 0;
	Registers.PCw = GetWord(0xfffc, WRAP_NONE);
	Registers.D.W = 0;
	Registers.DB  = 0;
	Registers.SH  = 1;
	Registers.SL  = 0xff;
	Registers.XH  = 0;
	Registers.YH  = 0;
	Registers.P.W = 0;

	ICPU.ShiftedPB = 0;
	ICPU.ShiftedDB = 0;
	SetFlags(MEMORY_FLAG | INDEX_FLAG | IRQ | EMULATION);
	ClearFlags(DECIMAL);

	UnpackStatus();

	CPU.Flags               = 0;
	CPU.BranchSkip          = false;
	CPU.IRQActive           = false;
	CPU.IRQPending          = 0;
	CPU.WaitingForInterrupt = false;

	CPU.InDMA                   = false;
	CPU.InHDMA                  = false;
	CPU.InDMAorHDMA             = false;
	CPU.InWRAMDMAorHDMA         = false;
	CPU.HDMARanInDMA            = 0;
	CPU.CurrentDMAorHDMAChannel = -1;

	CPU.PCBase            = NULL;
	CPU.PBPCAtOpcodeStart = 0xffffffff;
	CPU.WaitAddress       = 0xffffffff;
	CPU.WaitCounter       = 1;

	CPU.V_Counter = 0;

	CPU.Cycles     = 182; // Or 188. This is the cycle count just after the jump to the Reset Vector.
	CPU.PrevCycles = -1;

	CPU.WhichEvent = HC_RENDER_EVENT;
	CPU.NextEvent  = Timings.RenderPos;

	EXT.NMICycleCount = MAX_CYCLES;

	CPU.MemSpeed     = SLOW_ONE_CYCLE;
	CPU.MemSpeedx2   = SLOW_ONE_CYCLE * 2;
	CPU.FastROMSpeed = SLOW_ONE_CYCLE;

	ICPU.Opcodes   = OpcodesE1;
	ICPU.OpLengths = OpLengthsM1X1;

	ICPU.Executing = true;

	SetPCBase(Registers.PCw);

	CPU.SRAMModified  = false;

	Timings.InterlaceField = false;
	Timings.H_Max          = Timings.H_Max_Master;
	Timings.V_Max          = Timings.V_Max_Master;
	Timings.NMITriggerPos  = 0xffff;

	if (Model->_5A22 == 2)
		Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2;
	else
		Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v1;
}

void Reset()
{
	bool8 full = true;

	if (full)
		memset(Memory.FillRAM, 0, 0x8000);

	memset(Memory.VRAM, 0x00, 0x10000);

	if (full)
		memset(Memory.RAM, Settings.RAMInitialValue, 0x20000);

	ResetCPU();
	ResetPPU();
	ResetDMA();
	ResetAPU();

	if ((Settings.Chip & DSP) == DSP)
		ResetDSP();
	else if (Settings.Chip == SA_1)
		SA1Init();
	else if ((Settings.Chip & GSU) == GSU)
		FxReset(&SuperFX);
	else if ((Settings.Chip & SPC7110) == SPC7110)
		ResetSPC7110();
	else if (Settings.Chip == S_DD1)
		ResetSDD1();
	else if (Settings.Chip == CX_4)
		InitCX4();
	else if (Settings.Chip == OBC_1)
		ResetOBC1();
	else if ((Settings.Chip & BS) == BS)
		ResetBSX(full);
	else if (Settings.Chip == S_RTC)
		ResetSRTC();

	InitCheatData();
}

void SoftReset()
{
	bool8 full = false;

	if (full)
		memset(Memory.FillRAM, 0, 0x8000);

	memset(Memory.VRAM, 0x00, 0x10000);

	if (full)
		memset(Memory.RAM, Settings.RAMInitialValue, 0x20000);

	ResetCPU();
	SoftResetPPU();
	ResetDMA();
	ResetAPU();

	if ((Settings.Chip & DSP) == DSP)
		ResetDSP();
	else if (Settings.Chip == SA_1)
		SA1Init();
	else if ((Settings.Chip & GSU) == GSU)
		FxReset(&SuperFX);
	else if ((Settings.Chip & SPC7110) == SPC7110)
		ResetSPC7110();
	else if (Settings.Chip == S_DD1)
		ResetSDD1();
	else if (Settings.Chip == CX_4)
		InitCX4();
	else if (Settings.Chip == OBC_1)
		ResetOBC1();
	else if ((Settings.Chip & BS) == BS)
		ResetBSX(full);
	else if (Settings.Chip == S_RTC)
		ResetSRTC();

	InitCheatData();
}

void SetHCycles(int32_t H_MaxTimingHack, int32_t HDMATimingHack, bool8 OldTiming)
{
	Timings.HDMAStart   = SNES_HDMA_START_HC + HDMATimingHack - 100;
	Timings.HBlankStart = SNES_HBLANK_START_HC + Timings.HDMAStart - SNES_HDMA_START_HC;
	SetAPUTimerCounter();
}
