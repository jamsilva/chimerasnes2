#pragma once

#include "utils/base.h"

typedef struct
{
	BITS(4,  FastROMSpeed); /* At most SlowOneCycle -> 8. */
	BITS(4,  MemSpeed);     /* At most SlowOneCycle -> 8. */
	BITS(5,  MemSpeedX2);   /* At most SlowOneCycle * 2 -> 16 */
	BITS(2,  IRQPending);   /* At most 2 */
	BIT(     InDMA);
	BIT(     InHDMA);
	BIT(     InDMAorHDMA);
	BIT(     InWRAMDMAorHDMA);
	uint8_t  HDMARanInDMA;
	uint8_t  WhichEvent;
	uint16_t VCounter;
	int32_t  Cycles;
	int32_t  PrevCycles;
	int32_t  CurrentDMAorHDMAChannel;
	int32_t  NextEvent;
} SCPUExtra;

extern void (*CPUMainLoop)(void);

/* exec.c */
void CPUSetMainLoop      (void);
void CPUSetIRQSourceExtra(void);

/* state.c */
void   CPUReset   (bool full);
size_t CPUSaveSize(void);
void   CPUSave    (uint8_t** buffer);
void   CPULoad    (const uint8_t** buffer);

#define NAME CPU
#include "65c816/defs.i"
#undef NAME

static inline void CPUAddCycles(int32_t cycles)
{
	CPUExtra.Cycles += cycles;
}

static inline void CPUResetWait(void)
{
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
}
