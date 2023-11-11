#pragma once

#include "utils/base.h"

typedef struct
{
	BITS(4,  FastROMSpeed); /* At most SlowOneCycle -> 8. */
	BITS(4,  MemSpeed);     /* At most SlowOneCycle -> 8. */
	BITS(5,  MemSpeedX2);   /* At most SlowOneCycle * 2 -> 16 */
	BIT(     BranchSkip);   /* old */
	BIT(     InDMA);
	BIT(     InHDMA);
	BIT(     InDMAorHDMA);
	BIT(     InWRAMDMAorHDMA);
	BIT(     SRAMModified);
	BIT(     SSMPSync);
	uint8_t  HDMARanInDMA;
	uint8_t  WhichEvent;
	uint16_t VCounter;
	int32_t  Cycles;
	int32_t  PrevCycles;
	int32_t  IRQPending;
	int32_t  CurrentDMAorHDMAChannel;
	int32_t  NextEvent;
} SCPUExtra;

#define NAME CPU
#include "65c816/defs.i"
#undef NAME

/* exec.c */
extern void (*CPUMainLoop)(void);

void HEventProcessingLoop(void);
void CPUSetMainLoop      (void);
void CPUSync             (void);
void SetIRQSource        (uint8_t source);
void ClearIRQSource      (uint8_t source);

static inline void CPUAddCycles(int32_t cycles)
{
	CPUExtra.Cycles += cycles;
}

static inline void CPUResetWait(void)
{
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
}
