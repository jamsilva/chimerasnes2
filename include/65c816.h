#ifndef CHISNES_65C816_H_
#define CHISNES_65C816_H_

#include "port.h"

#define AL   A.B.l
#define AH   A.B.h
#define XL   X.B.l
#define XH   X.B.h
#define YL   Y.B.l
#define YH   Y.B.h
#define SL   S.B.l
#define SH   S.B.h
#define DL   D.B.l
#define DH   D.B.h
#define PL   P.B.l
#define PH   P.B.h
#define PBPC PC.xPBPC
#define PCw  PC.W.xPC
#define PCh  PC.B.xPCh
#define PCl  PC.B.xPCl
#define PB   PC.B.xPB

enum
{
	CARRY       = 1 << 0,
	ZERO        = 1 << 1,
	IRQ         = 1 << 2,
	DECIMAL     = 1 << 3,
	INDEX_FLAG  = 1 << 4,
	MEMORY_FLAG = 1 << 5,
	OVERFLOW    = 1 << 6,
	NEGATIVE    = 1 << 7,
	EMULATION   = 1 << 8
};

#define CPUCheckCarry()     (CPU.Carry)
#define CPUSetCarry()       (CPU.Carry = 1)
#define CPUClearCarry()     (CPU.Carry = 0)
#define CPUCheckZero()      (CPU.Zero == 0)
#define CPUSetZero()        (CPU.Zero  = 0)
#define CPUClearZero()      (CPU.Zero  = 1)
#define CPUCheckIRQ()       (CPU.Registers.PL &   IRQ)
#define CPUSetIRQ()         (CPU.Registers.PL |=  IRQ)
#define CPUClearIRQ()       (CPU.Registers.PL &= ~IRQ)
#define CPUCheckDecimal()   (CPU.Registers.PL &   DECIMAL)
#define CPUSetDecimal()     (CPU.Registers.PL |=  DECIMAL)
#define CPUClearDecimal()   (CPU.Registers.PL &= ~DECIMAL)
#define CPUCheckIndex()     (CPU.Registers.PL &   INDEX_FLAG)
#define CPUSetIndex()       (CPU.Registers.PL |=  INDEX_FLAG)
#define CPUClearIndex()     (CPU.Registers.PL &= ~INDEX_FLAG)
#define CPUCheckMemory()    (CPU.Registers.PL &   MEMORY_FLAG)
#define CPUSetMemory()      (CPU.Registers.PL |=  MEMORY_FLAG)
#define CPUClearMemory()    (CPU.Registers.PL &= ~MEMORY_FLAG)
#define CPUCheckOverflow()  (CPU.Overflow)
#define CPUSetOverflow()    (CPU.Overflow = 1)
#define CPUClearOverflow()  (CPU.Overflow = 0)
#define CPUCheckNegative()  (CPU.Negative & 0x80)
#define CPUSetNegative()    (CPU.Negative = 0x80)
#define CPUClearNegative()  (CPU.Negative = 0)
#define CPUSetFlags(f)      (CPU.Registers.P.W |=  (f))
#define CPUClearFlags(f)    (CPU.Registers.P.W &= ~(f))
#define CPUCheckEmulation() (CPU.Registers.P.W & EMULATION)

typedef union
{
	struct
	{
	#ifdef MSB_FIRST
		uint8_t h, l;
	#else
		uint8_t l, h;
	#endif
	} B;

	uint16_t W;
} pair;

typedef union
{
	struct
	{
	#ifdef MSB_FIRST
		uint8_t z, xPB, xPCh, xPCl;
	#else
		uint8_t xPCl, xPCh, xPB, z;
	#endif
	} B;

	struct
	{
	#ifdef MSB_FIRST
		uint16_t d, xPC;
	#else
		uint16_t xPC, d;
	#endif
	} W;

	uint32_t xPBPC;
} PC_t;

typedef struct
{
	uint8_t  DB;
	uint8_t  _SRegisters_PAD1;
	pair     A;
	pair     D;
	pair     P;
	pair     S;
	pair     X;
	pair     Y;
	PC_t     PC;
} SRegisters;
#endif
