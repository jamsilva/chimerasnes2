#ifndef CHISNES_CPUEXEC_H_
#define CHISNES_CPUEXEC_H_

#include "new/cpu.h"
#include "ppu.h"

void Reset();
void SoftReset();
void SetHCycles(int32_t HMaxTimingHack, int32_t HDMATimingHack); // uosnes

#endif
