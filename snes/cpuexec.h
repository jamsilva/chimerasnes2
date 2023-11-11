#ifndef CHISNES_CPUEXEC_H_
#define CHISNES_CPUEXEC_H_

#include "ppu.h"

typedef struct
{
	void (*Opcode)();
} SOpcodes;

typedef struct
{
	uint8_t    Carry;
	uint8_t    Zero;
	uint8_t    Negative;
	uint8_t    Overflow;
	bool8      Executing;
	uint8_t    OpenBus;
	uint32_t   ShiftedDB;
	uint32_t   ShiftedPB;
	uint32_t   Frame;
	uint32_t   FrameAdvanceCount;
	SRegisters Registers;
	uint8_t*   OpLengths;
	SOpcodes*  Opcodes;
} SICPU;

extern SICPU ICPU;

extern SOpcodes OpcodesE1[256];
extern SOpcodes OpcodesM1X1[256];
extern SOpcodes OpcodesM1X0[256];
extern SOpcodes OpcodesM0X1[256];
extern SOpcodes OpcodesM0X0[256];
extern SOpcodes OpcodesSlow[256];
extern uint8_t  OpLengthsM1X1[256];
extern uint8_t  OpLengthsM1X0[256];
extern uint8_t  OpLengthsM0X1[256];
extern uint8_t  OpLengthsM0X0[256];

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

static inline void SetVIRQ(long V_Counter)
{
	if (PPU.VTimerEnabled && !PPU.HTimerEnabled && V_Counter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

#endif
