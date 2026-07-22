#pragma once

#include "utils/base.h"

typedef struct
{
	BITS(4,  FastROMSpeed); /* At most SLOW_ONE_CYCLE -> 8 */
	BITS(4,  MemSpeed);     /* At most SLOW_ONE_CYCLE -> 8 */
	BITS(5,  MemSpeedX2);   /* At most SLOW_ONE_CYCLE << 1 -> 16 */
	BITS(2,  IRQPending);   /* At most 3 */
	BIT(     InDMA);
	BIT(     InHDMA);
	BIT(     InDMAorHDMA);
	BIT(     InWRAMDMAorHDMA);
	uint8_t  HDMARanInDMA;
	uint8_t  WhichEvent;
	uint16_t VCounter;
	int32_t  Cycles;
	int32_t  PrevCycles;    /* HC at start of current instruction */
	int32_t  CurrentDMAorHDMAChannel;
	int32_t  NextEvent;
} SCPUExtra;

/* exec.c */
void CPUMainLoop         (void);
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
	CPU.WaitAddress = 0;
}
