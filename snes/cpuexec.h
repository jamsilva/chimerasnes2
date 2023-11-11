#ifndef CHISNES_CPUEXEC_H_
#define CHISNES_CPUEXEC_H_

#include "ppu.h"

struct SOpcodes
{
	void (*S9xOpcode)(void);
};

struct SICPU
{
	struct SOpcodes* S9xOpcodes;
	uint8*           S9xOpLengths;
	uint8            _Carry;
	uint8            _Zero;
	uint8            _Negative;
	uint8            _Overflow;
	bool8            CPUExecuting;
	uint32           ShiftedPB;
	uint32           ShiftedDB;
	uint32           Frame;
	uint32           FrameAdvanceCount;
};

extern struct SICPU ICPU;

extern struct SOpcodes S9xOpcodesE1[256];
extern struct SOpcodes S9xOpcodesM1X1[256];
extern struct SOpcodes S9xOpcodesM1X0[256];
extern struct SOpcodes S9xOpcodesM0X1[256];
extern struct SOpcodes S9xOpcodesM0X0[256];
extern struct SOpcodes S9xOpcodesSlow[256];
extern uint8           S9xOpLengthsM1X1[256];
extern uint8           S9xOpLengthsM1X0[256];
extern uint8           S9xOpLengthsM0X1[256];
extern uint8           S9xOpLengthsM0X0[256];

void S9xMainLoop(void);
void S9xReset(void);
void S9xSoftReset(void);
void S9xSetHCycles(int32 H_MaxTimingHack, int32 HDMATimingHack, bool8 OldTiming); // uosnes
void S9xDoHEventProcessing(void);
void S9xClearIRQ(uint32);
void S9xSetIRQ(uint32);
void scpu_sync();

static inline void S9xUnpackStatus(void)
{
	ICPU._Zero     = (Registers.PL & Zero) == 0;
	ICPU._Negative = (Registers.PL & Negative);
	ICPU._Carry    = (Registers.PL & Carry);
	ICPU._Overflow = (Registers.PL & Overflow) >> 6;
}

static inline void S9xPackStatus(void)
{
	Registers.PL &= ~(Zero | Negative | Carry | Overflow);
	Registers.PL |= ICPU._Carry | ((ICPU._Zero == 0) << 1) | (ICPU._Negative & 0x80) | (ICPU._Overflow << 6);
}

static inline void S9xFixCycles(void)
{
	if (CheckEmulation())
	{
		ICPU.S9xOpcodes   = S9xOpcodesE1;
		ICPU.S9xOpLengths = S9xOpLengthsM1X1;
	}
	else if (CheckMemory())
	{
		if (CheckIndex())
		{
			ICPU.S9xOpcodes   = S9xOpcodesM1X1;
			ICPU.S9xOpLengths = S9xOpLengthsM1X1;
		}
		else
		{
			ICPU.S9xOpcodes   = S9xOpcodesM1X0;
			ICPU.S9xOpLengths = S9xOpLengthsM1X0;
		}
	}
	else
	{
		if (CheckIndex())
		{
			ICPU.S9xOpcodes   = S9xOpcodesM0X1;
			ICPU.S9xOpLengths = S9xOpLengthsM0X1;
		}
		else
		{
			ICPU.S9xOpcodes   = S9xOpcodesM0X0;
			ICPU.S9xOpLengths = S9xOpLengthsM0X0;
		}
	}
}

static inline void S9xSetVIRQ(long V_Counter)
{
	if (PPU.VTimerEnabled && !PPU.HTimerEnabled && V_Counter == PPU.VTimerPosition)
		S9xSetIRQ(PPU_IRQ_SOURCE);
}

#endif
