#ifndef CHISNES_CPUEXEC_H_
#define CHISNES_CPUEXEC_H_

#include "ppu.h"

extern SOpcode CPUOpcodesE1[256];
extern SOpcode CPUOpcodesM1X1[256];
extern SOpcode CPUOpcodesM1X0[256];
extern SOpcode CPUOpcodesM0X1[256];
extern SOpcode CPUOpcodesM0X0[256];
extern SOpcode CPUOpcodesSlow[256];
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

static inline void CPUUnpackStatus()
{
	CPU.Zero     = !(CPU.Registers.PL & ZERO);
	CPU.Negative =  (CPU.Registers.PL & NEGATIVE);
	CPU.Carry    =  (CPU.Registers.PL & CARRY);
	CPU.Overflow =  (CPU.Registers.PL & OVERFLOW) >> 6;
}

static inline void CPUPackStatus()
{
	CPU.Registers.PL &= ~(ZERO | NEGATIVE | CARRY | OVERFLOW);
	CPU.Registers.PL |= CPU.Carry | (!CPU.Zero << 1) | (CPU.Negative & 0x80) | (CPU.Overflow << 6);
}

static inline void CPUFixCycles()
{
	if (CPUCheckEmulation())
	{
		CPU.Opcodes = CPUOpcodesE1;
		CPU.OpLengths = OpLengthsM1X1;
	}
	else if (CPUCheckMemory())
	{
		if (CPUCheckIndex())
		{
			CPU.Opcodes = CPUOpcodesM1X1;
			CPU.OpLengths = OpLengthsM1X1;
		}
		else
		{
			CPU.Opcodes = CPUOpcodesM1X0;
			CPU.OpLengths = OpLengthsM1X0;
		}
	}
	else
	{
		if (CPUCheckIndex())
		{
			CPU.Opcodes = CPUOpcodesM0X1;
			CPU.OpLengths = OpLengthsM0X1;
		}
		else
		{
			CPU.Opcodes = CPUOpcodesM0X0;
			CPU.OpLengths = OpLengthsM0X0;
		}
	}
}

static inline void SetVIRQ(long VCounter)
{
	if (PPU.VTimerEnabled && !PPU.HTimerEnabled && VCounter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

#endif
