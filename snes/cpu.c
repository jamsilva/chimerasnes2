#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "dsp.h"
#include "cpuexec.h"
#include "apu.h"
#include "dma.h"
#include "fxemu.h"
#include "cheats.h"
#include "srtc.h"
#include "sdd1.h"
#include "spc7110.h"
#include "obc1.h"
#include "bsx.h"
#include "cx4.h"

#include "new/sa1.h"

void Reset()
{
	bool8 full = true;

	if (full)
		memset(Memory->FillRAM, 0, 0x8000);

	memset(Memory->VRAM, 0x00, 0x10000);

	if (full)
		memset(Memory->RAM, Settings.RAMInitialValue, 0x20000);

	CPUReset();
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

	CPUReset();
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
