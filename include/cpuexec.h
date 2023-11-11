#ifndef CHISNES_CPUEXEC_H_
#define CHISNES_CPUEXEC_H_

#include "new_cpu.h"
#include "ppu.h"

void CPUMainLoop();
void Reset();
void SoftReset();
void SetHCycles(int32_t HMaxTimingHack, int32_t HDMATimingHack, bool8 OldTiming); // uosnes
void DoHEventProcessing();
void ClearIRQSource(uint32_t);
void SetIRQSource(uint32_t);
void CPUSync();

static inline void SetVIRQ(long VCounter)
{
	if (PPU.VTimerEnabled && !PPU.HTimerEnabled && VCounter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

#endif
