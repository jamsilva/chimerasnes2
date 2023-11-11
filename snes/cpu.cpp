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

void S9xResetCPU()
{
	Registers.PB  = 0;
	Registers.PCw = S9xGetWord(0xFFFC);
	Registers.D.W = 0;
	Registers.DB  = 0;
	Registers.SH  = 1;
	Registers.SL  = 0xFF;
	Registers.XH  = 0;
	Registers.YH  = 0;
	Registers.P.W = 0;

	ICPU.ShiftedPB = 0;
	ICPU.ShiftedDB = 0;
	SetFlags(MemoryFlag | IndexFlag | IRQ | Emulation);
	ClearFlags(Decimal);

	S9xUnpackStatus();

	CPU.Flags               = 0;
	CPU.BranchSkip          = FALSE;
	CPU.IRQActive           = FALSE;
	CPU.IRQPending          = 0;
	CPU.WaitingForInterrupt = FALSE;

	CPU.InDMA                   = FALSE;
	CPU.InHDMA                  = FALSE;
	CPU.InDMAorHDMA             = FALSE;
	CPU.InWRAMDMAorHDMA         = FALSE;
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

	ICPU.S9xOpcodes   = S9xOpcodesE1;
	ICPU.S9xOpLengths = S9xOpLengthsM1X1;

	ICPU.CPUExecuting = TRUE;

	S9xSetPCBase(Registers.PCw);

	CPU.SRAMModified  = FALSE;

	Timings.InterlaceField = FALSE;
	Timings.H_Max          = Timings.H_Max_Master;
	Timings.V_Max          = Timings.V_Max_Master;
	Timings.NMITriggerPos  = 0xffff;

	if (Model->_5A22 == 2)
		Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2;
	else
		Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v1;
}

void S9xReset(void)
{
	bool8 full = TRUE;

	if (full)
		memset(Memory.FillRAM, 0, 0x8000);

	memset(Memory.VRAM, 0x00, 0x10000);

	if (full)
		memset(Memory.RAM, Settings.RAMInitialValue, 0x20000);

	S9xResetCPU();
	S9xResetPPU();
	S9xResetDMA();
	S9xResetAPU();

	if ((Settings.Chip & DSP) == DSP)
		S9xResetDSP();
	else if (Settings.Chip == SA_1)
		S9xSA1Init();
	else if ((Settings.Chip & GSU) == GSU)
		S9xResetSuperFX();
	else if ((Settings.Chip & SPC7110) == SPC7110)
		S9xResetSPC7110();
	else if (Settings.Chip == S_DD1)
		S9xResetSDD1();
	else if (Settings.Chip == CX_4)
		S9xInitC4();
	else if (Settings.Chip == OBC_1)
		S9xResetOBC1();
	else if (Settings.Chip == XBAND)
		ResetXBAND(full);
	else if ((Settings.Chip & BS) == BS)
		S9xResetBSX(full);
	else if (Settings.Chip == S_RTC)
		S9xResetSRTC();

	S9xInitCheatData();
}

void S9xSoftReset(void)
{
	bool8 full = FALSE;

	if (full)
		memset(Memory.FillRAM, 0, 0x8000);

	memset(Memory.VRAM, 0x00, 0x10000);

	if (full)
		memset(Memory.RAM, Settings.RAMInitialValue, 0x20000);

	S9xResetCPU();
	S9xSoftResetPPU();
	S9xResetDMA();
	S9xResetAPU();

	if ((Settings.Chip & DSP) == DSP)
		S9xResetDSP();
	else if (Settings.Chip == SA_1)
		S9xSA1Init();
	else if ((Settings.Chip & GSU) == GSU)
		S9xResetSuperFX();
	else if ((Settings.Chip & SPC7110) == SPC7110)
		S9xResetSPC7110();
	else if (Settings.Chip == S_DD1)
		S9xResetSDD1();
	else if (Settings.Chip == CX_4)
		S9xInitC4();
	else if (Settings.Chip == OBC_1)
		S9xResetOBC1();
	else if (Settings.Chip == XBAND)
		ResetXBAND(full);
	else if ((Settings.Chip & BS) == BS)
		S9xResetBSX(full);
	else if (Settings.Chip == S_RTC)
		S9xResetSRTC();

	S9xInitCheatData();
}

void S9xSetHCycles(int32 H_MaxTimingHack, int32 HDMATimingHack, bool8 OldTiming)
{
	Timings.HDMAStart   = SNES_HDMA_START_HC + HDMATimingHack - 100;
	Timings.HBlankStart = SNES_HBLANK_START_HC + Timings.HDMAStart - SNES_HDMA_START_HC;
	S9xSetAPUTimerCounter();
}
