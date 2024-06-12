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
#include "bsx.h"

#include "new/cx4.h"
#include "new/obc1.h"
#include "new/sa1.h"
#include "new/seta.h"

void Reset(bool full)
{
	if (full)
		memset(Memory->FillRAM, 0, 0x8000);

	memset(Memory->VRAM, 0x00, VRAM_SIZE);

	if (full)
		memset(Memory->RAM, Settings.RAMInitialValue, RAM_SIZE);

	CPUReset(full);
	ResetPPU(full);
	ResetDMA();
	ResetAPU();

	if ((Settings.Chip & BS) == BS)
		ResetBSX();
	else if ((Settings.Chip & DSP) == DSP)
		ResetDSP();
	else if (Settings.Chip == GSU)
		FXReset();
	else if (Settings.Chip == SA_1)
		SA1Init();
	else if (Settings.Chip == S_DD1)
		ResetSDD1();
	else if ((Settings.Chip & SPC7110) == SPC7110)
		ResetSPC7110();
	else if (Settings.Chip == CX_4)
		Cx4Reset();
	else if (Settings.Chip == OBC_1)
		OBC1Reset();
	else if (Settings.Chip == S_RTC)
		ResetSRTC();
	else if (Settings.Chip == ST_010)
		ST010Reset();
	else if (Settings.Chip == ST_011)
		ST011Reset();

	InitCheatData();
}

void SetHCycles(void)
{
	Timings.HDMAStart = SNES_HDMA_START_HC;
	Timings.HBlankStart = SNES_HBLANK_START_HC + Timings.HDMAStart - SNES_HDMA_START_HC;
	SetAPUTimerCounter();
}
