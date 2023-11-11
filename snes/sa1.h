#ifndef CHISNES_SA1_H_
#define CHISNES_SA1_H_

#include "port.h"
#include "cpuexec.h"

typedef struct
{
	uint8_t DB;
	pair  P;
	pair  A;
	pair  D;
	pair  S;
	pair  X;
	pair  Y;
	PC_t  PC;
} SSA1Registers;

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

	uint32_t Flags;
	uint8_t* PC; // old
	uint8_t* PCBase;
	bool8  IRQActive;
	bool8  NMIActive; // old
	bool8  Waiting;
	bool8  WaitingForInterrupt;
	uint32_t WaitAddress;
	uint32_t WaitCounter;
	uint32_t PBPCAtOpcodeStart;
	uint8_t* WaitByteAddress1;
	uint8_t* WaitByteAddress2;

	uint8_t* Map[MEMMAP_NUM_BLOCKS];
	uint8_t* WriteMap[MEMMAP_NUM_BLOCKS];
	uint8_t* BWRAM;

	bool8 overflow;
	bool8 in_char_dma;
	int16_t op1;
	int16_t op2;
	int32_t arithmetic_op;
	int64_t sum;
	uint8_t VirtualBitmapFormat;
	uint8_t variable_bit_pos;
} SSA1;

#define SA1CheckCarry()     (SA1.Carry)
#define SA1CheckZero()      (SA1.Zero == 0)
#define SA1CheckIRQ()       (SA1Registers.PL & IRQ)
#define SA1CheckDecimal()   (SA1Registers.PL & DECIMAL)
#define SA1CheckIndex()     (SA1Registers.PL & INDEX_FLAG)
#define SA1CheckMemory()    (SA1Registers.PL & MEMORY_FLAG)
#define SA1CheckOverflow()  (SA1.Overflow)
#define SA1CheckNegative()  (SA1.Negative & 0x80)
#define SA1CheckEmulation() (SA1Registers.P.W & EMULATION)

#define SA1SetFlags(f)   (SA1Registers.P.W |= (f))
#define SA1ClearFlags(f) (SA1Registers.P.W &= ~(f))
#define SA1CheckFlag(f)  (SA1Registers.PL & (f))

extern SSA1Registers SA1Registers;
extern SSA1          SA1;
extern uint8_t                SA1OpenBus;
extern SOpcodes SA1OpcodesE1[256];
extern SOpcodes SA1OpcodesM1X1[256];
extern SOpcodes SA1OpcodesM1X0[256];
extern SOpcodes SA1OpcodesM0X1[256];
extern SOpcodes SA1OpcodesM0X0[256];
extern uint8_t           OpLengthsM1X1[256];
extern uint8_t           OpLengthsM1X0[256];
extern uint8_t           OpLengthsM0X1[256];
extern uint8_t           OpLengthsM0X0[256];

uint8_t  SA1GetByte(uint32_t);
void   SA1SetByte(uint8_t, uint32_t);
uint16_t SA1GetWord(uint32_t, s9xwrap_t w);
void   SA1SetWord(uint16_t, uint32_t, s9xwrap_t w, s9xwriteorder_t o);
void   SA1SetPCBase(uint32_t);
uint8_t  GetSA1(uint32_t);
void   SetSA1(uint8_t, uint32_t);
void   SA1Init();
void   SA1MainLoop();
void   SA1ExecuteDuringSleep();
void   SA1PostLoadState();

#define SNES_IRQ_SOURCE  (1 << 7)
#define TIMER_IRQ_SOURCE (1 << 6)
#define DMA_IRQ_SOURCE   (1 << 5)

static inline void SA1UnpackStatus()
{
	SA1.Zero     = (SA1Registers.PL & ZERO) == 0;
	SA1.Negative = (SA1Registers.PL & NEGATIVE);
	SA1.Carry    = (SA1Registers.PL & CARRY);
	SA1.Overflow = (SA1Registers.PL & OVERFLOW) >> 6;
}

static inline void SA1PackStatus()
{
	SA1Registers.PL &= ~(ZERO | NEGATIVE | CARRY | OVERFLOW);
	SA1Registers.PL |= SA1.Carry | ((SA1.Zero == 0) << 1) | (SA1.Negative & 0x80) | (SA1.Overflow << 6);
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
