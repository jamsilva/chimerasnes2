#ifndef CHISNES_SA1_H_
#define CHISNES_SA1_H_

#include "port.h"
#include "cpuexec.h"
#include "basedefs.h"

typedef struct
{
	uint8_t  DB;
	uint8_t  _SSA1Registers_PAD1;
	pair     A;
	pair     D;
	pair     P;
	pair     S;
	pair     X;
	pair     Y;
	PC_t     PC;
} SSA1Registers;

typedef struct
{
	BIT(     Waiting);
	BIT(     CumulativeOverflow);
	BITS(3,  InCharDMA);
	BITS(3,  VirtualBitmapFormat);
	SOpcode* Opcodes;
	uint8_t*           OpLengths;
	uint8_t            Carry;
	uint8_t            Zero;
	uint8_t            Negative;
	uint8_t            Overflow;
	bool            Executing;
	uint32_t           ShiftedPB;
	uint32_t           ShiftedDB;
	uint8_t       OpenBus;

	uint32_t Flags;
	uint8_t* PCBase;
	bool  IRQActive;
	bool  WaitingForInterrupt;
	uint32_t WaitAddress;
	uint32_t WaitCounter;
	uint32_t PBPCAtOpcodeStart;
	uint8_t* WaitByteAddress1;
	uint8_t* WaitByteAddress2;

	uint8_t* Map[MEMMAP_NUM_BLOCKS];
	uint8_t* WriteMap[MEMMAP_NUM_BLOCKS];
	uint8_t* BWRAM;

	int16_t Op1;
	int16_t Op2;
	int32_t ArithmeticOp;
	int64_t Sum;
	SSA1Registers Registers;
	uint8_t variable_bit_pos;
} SSA1;

#define SA1CheckCarry()     (SA1.Carry)
#define SA1SetCarry()       (SA1.Carry = 1)
#define SA1ClearCarry()     (SA1.Carry = 0)
#define SA1CheckZero()      (SA1.Zero == 0)
#define SA1SetZero()        (SA1.Zero  = 0)
#define SA1ClearZero()      (SA1.Zero  = 1)
#define SA1CheckIRQ()       (SA1.Registers.PL &   IRQ)
#define SA1SetIRQ()         (SA1.Registers.PL |=  IRQ)
#define SA1ClearIRQ()       (SA1.Registers.PL &= ~IRQ)
#define SA1CheckDecimal()   (SA1.Registers.PL &   DECIMAL)
#define SA1SetDecimal()     (SA1.Registers.PL |=  DECIMAL)
#define SA1ClearDecimal()   (SA1.Registers.PL &= ~DECIMAL)
#define SA1CheckIndex()     (SA1.Registers.PL &   INDEX_FLAG)
#define SA1SetIndex()       (SA1.Registers.PL |=  INDEX_FLAG)
#define SA1ClearIndex()     (SA1.Registers.PL &= ~INDEX_FLAG)
#define SA1CheckMemory()    (SA1.Registers.PL &   MEMORY_FLAG)
#define SA1SetMemory()      (SA1.Registers.PL |=  MEMORY_FLAG)
#define SA1ClearMemory()    (SA1.Registers.PL &= ~MEMORY_FLAG)
#define SA1CheckOverflow()  (SA1.Overflow)
#define SA1SetOverflow()    (SA1.Overflow = 1)
#define SA1ClearOverflow()  (SA1.Overflow = 0)
#define SA1CheckNegative()  (SA1.Negative & 0x80)
#define SA1SetNegative()    (SA1.Negative = 0x80)
#define SA1ClearNegative()  (SA1.Negative = 0)
#define SA1SetFlags(f)      (SA1.Registers.P.W |=  (f))
#define SA1ClearFlags(f)    (SA1.Registers.P.W &= ~(f))
#define SA1CheckEmulation() (SA1.Registers.P.W & EMULATION)

extern SSA1    SA1;
extern SOpcode SA1OpcodesE1[256];
extern SOpcode SA1OpcodesM1X1[256];
extern SOpcode SA1OpcodesM1X0[256];
extern SOpcode SA1OpcodesM0X1[256];
extern SOpcode SA1OpcodesM0X0[256];
extern uint8_t OpLengthsM1X1[256];
extern uint8_t OpLengthsM1X0[256];
extern uint8_t OpLengthsM0X1[256];
extern uint8_t OpLengthsM0X0[256];

uint8_t  SA1GetByte(uint32_t address);
void     SA1SetByte(uint8_t byte, uint32_t address);
uint16_t SA1GetWord(uint32_t address, wrap_t w);
void     SA1SetWord(uint16_t Word, uint32_t address, wrap_t w, writeorder_t o);
void     SA1SetPCBase(uint32_t address);
uint8_t  SA1Get(uint16_t address);
void     SA1Set(uint8_t byte, uint16_t address);
void     SA1Init();
void     SA1MainLoop();
void     SA1PostLoadState();

#define DMA_IRQ_SOURCE   (1 << 5)
#define TIMER_IRQ_SOURCE (1 << 6)
#define SNES_IRQ_SOURCE  (1 << 7)

static inline void SA1UnpackStatus()
{
	SA1.Zero     = !(SA1.Registers.PL & ZERO);
	SA1.Negative =  (SA1.Registers.PL & NEGATIVE);
	SA1.Carry    =  (SA1.Registers.PL & CARRY);
	SA1.Overflow =  (SA1.Registers.PL & OVERFLOW) >> 6;
}

static inline void SA1PackStatus()
{
	SA1.Registers.PL &= ~(ZERO | NEGATIVE | CARRY | OVERFLOW);
	SA1.Registers.PL |= SA1.Carry | ((!SA1.Zero) << 1) | (SA1.Negative & 0x80) | (SA1.Overflow << 6);
}

static inline void SA1FixCycles()
{
	if (SA1CheckEmulation())
	{
		SA1.Opcodes   = SA1OpcodesE1;
		SA1.OpLengths = OpLengthsM1X1;
	}
	else if (SA1CheckMemory())
	{
		if (SA1CheckIndex())
		{
			SA1.Opcodes   = SA1OpcodesM1X1;
			SA1.OpLengths = OpLengthsM1X1;
		}
		else
		{
			SA1.Opcodes   = SA1OpcodesM1X0;
			SA1.OpLengths = OpLengthsM1X0;
		}
	}
	else
	{
		if (SA1CheckIndex())
		{
			SA1.Opcodes   = SA1OpcodesM0X1;
			SA1.OpLengths = OpLengthsM0X1;
		}
		else
		{
			SA1.Opcodes   = SA1OpcodesM0X0;
			SA1.OpLengths = OpLengthsM0X0;
		}
	}
}

#endif
