#ifndef CHISNES_CPUEXEC_H_
#define CHISNES_CPUEXEC_H_

#include "ppu.h"

typedef void (*SOpcode)();

typedef struct
{
	uint8_t    Carry;
	uint8_t    Zero;
	uint8_t    Negative;
	uint8_t    Overflow;
	bool8      Executing;
	uint32_t   ShiftedDB;
	uint32_t   ShiftedPB;
	uint32_t   Frame;
	uint32_t   FrameAdvanceCount;
	SRegisters Registers;
	uint8_t*   OpLengths;
	SOpcode*   Opcodes;
} SICPU;

extern SICPU ICPU;

extern SOpcode OpcodesE1[256];
extern SOpcode OpcodesM1X1[256];
extern SOpcode OpcodesM1X0[256];
extern SOpcode OpcodesM0X1[256];
extern SOpcode OpcodesM0X0[256];
extern SOpcode OpcodesSlow[256];
extern uint8_t OpLengthsM1X1[256];
extern uint8_t OpLengthsM1X0[256];
extern uint8_t OpLengthsM0X1[256];
extern uint8_t OpLengthsM0X0[256];

void MainLoop();
void Reset();
void SoftReset();
void SetHCycles(int32_t HMaxTimingHack, int32_t HDMATimingHack, bool8 OldTiming); // uosnes
void DoHEventProcessing();
void ClearIRQSource(uint32_t);
void SetIRQSource(uint32_t);
void CPUSync();

static inline void UnpackStatus()
{
	ICPU.Zero     = !(ICPU.Registers.PL & ZERO);
	ICPU.Negative =  (ICPU.Registers.PL & NEGATIVE);
	ICPU.Carry    =  (ICPU.Registers.PL & CARRY);
	ICPU.Overflow =  (ICPU.Registers.PL & OVERFLOW) >> 6;
}

static inline void PackStatus()
{
	ICPU.Registers.PL &= ~(ZERO | NEGATIVE | CARRY | OVERFLOW);
	ICPU.Registers.PL |= ICPU.Carry | (!ICPU.Zero << 1) | (ICPU.Negative & 0x80) | (ICPU.Overflow << 6);
}

static inline void FixCycles()
{
	if (CheckEmulation())
	{
		ICPU.Opcodes   = OpcodesE1;
		ICPU.OpLengths = OpLengthsM1X1;
	}
	else if (CheckMem())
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

static inline void SetVIRQ(long VCounter)
{
	if (PPU.VTimerEnabled && !PPU.HTimerEnabled && VCounter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

#endif
