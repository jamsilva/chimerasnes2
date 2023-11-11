#ifndef CHISNES_CPUEXEC_H_
#define CHISNES_CPUEXEC_H_

#include "ppu.h"

typedef struct
{
	void (*Opcode)();
} SOpcodes;

typedef struct
{
	SOpcodes* Opcodes;
	uint8_t*           OpLengths;
	uint8_t            Carry;
	uint8_t            Zero;
	uint8_t            Negative;
	uint8_t            Overflow;
	bool8            Executing;
	uint32_t           ShiftedPB;
	uint32_t           ShiftedDB;
	uint32_t           Frame;
	uint32_t           FrameAdvanceCount;
} SICPU;

extern SICPU ICPU;

extern SOpcodes OpcodesE1[256];
extern SOpcodes OpcodesM1X1[256];
extern SOpcodes OpcodesM1X0[256];
extern SOpcodes OpcodesM0X1[256];
extern SOpcodes OpcodesM0X0[256];
extern SOpcodes OpcodesSlow[256];
extern uint8_t           OpLengthsM1X1[256];
extern uint8_t           OpLengthsM1X0[256];
extern uint8_t           OpLengthsM0X1[256];
extern uint8_t           OpLengthsM0X0[256];

void MainLoop();
void Reset();
void SoftReset();
void SetHCycles(int32_t H_MaxTimingHack, int32_t HDMATimingHack, bool8 OldTiming); // uosnes
void DoHEventProcessing();
void ClearIRQSource(uint32_t);
void SetIRQSource(uint32_t);
void scpu_sync();

static inline void UnpackStatus()
{
	ICPU.Zero     = (Registers.PL & ZERO) == 0;
	ICPU.Negative = (Registers.PL & NEGATIVE);
	ICPU.Carry    = (Registers.PL & CARRY);
	ICPU.Overflow = (Registers.PL & OVERFLOW) >> 6;
}

static inline void PackStatus()
{
	Registers.PL &= ~(ZERO | NEGATIVE | CARRY | OVERFLOW);
	Registers.PL |= ICPU.Carry | ((ICPU.Zero == 0) << 1) | (ICPU.Negative & 0x80) | (ICPU.Overflow << 6);
}

static inline void FixCycles()
{
	if (CheckEmulation())
	{
		ICPU.Opcodes   = OpcodesE1;
		ICPU.OpLengths = OpLengthsM1X1;
	}
	else if (CheckMemory())
	{
		if (CheckIndex())
		{
			ICPU.Opcodes   = OpcodesM1X1;
			ICPU.OpLengths = OpLengthsM1X1;
		}
		else
		{
			ICPU.Opcodes   = OpcodesM1X0;
			ICPU.OpLengths = OpLengthsM1X0;
		}
	}
	else
	{
		if (CheckIndex())
		{
			ICPU.Opcodes   = OpcodesM0X1;
			ICPU.OpLengths = OpLengthsM0X1;
		}
		else
		{
			ICPU.Opcodes   = OpcodesM0X0;
			ICPU.OpLengths = OpLengthsM0X0;
		}
	}
}

static inline void SetVIRQ(long V_Counter)
{
	if (PPU.VTimerEnabled && !PPU.HTimerEnabled && V_Counter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

#endif
