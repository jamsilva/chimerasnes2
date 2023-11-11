#ifndef CHISNES_65C816_H_
#define CHISNES_65C816_H_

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

#define CheckCarry()     (ICPU.Carry)
#define SetCarry()       (ICPU.Carry = 1)
#define ClearCarry()     (ICPU.Carry = 0)
#define CheckZero()      (ICPU.Zero == 0)
#define SetZero()        (ICPU.Zero = 0)
#define ClearZero()      (ICPU.Zero = 1)
#define CheckIRQ()       (Registers.PL &   IRQ)
#define SetIRQ()         (Registers.PL |=  IRQ)
#define ClearIRQ()       (Registers.PL &= ~IRQ)
#define CheckDecimal()   (Registers.PL &   DECIMAL)
#define SetDecimal()     (Registers.PL |=  DECIMAL)
#define ClearDecimal()   (Registers.PL &= ~DECIMAL)
#define CheckIndex()     (Registers.PL &   INDEX_FLAG)
#define SetIndex()       (Registers.PL |=  INDEX_FLAG)
#define ClearIndex()     (Registers.PL &= ~INDEX_FLAG)
#define SetMemory()      (Registers.PL |=  MEMORY_FLAG)
#define CheckMemory()    (Registers.PL &   MEMORY_FLAG)
#define ClearMemory()    (Registers.PL &= ~MEMORY_FLAG)
#define CheckOverflow()  (ICPU.Overflow)
#define SetOverflow()    (ICPU.Overflow = 1)
#define ClearOverflow()  (ICPU.Overflow = 0)
#define CheckNegative()  (ICPU.Negative & 0x80)
#define SetNegative()    (ICPU.Negative = 0x80)
#define ClearNegative()  (ICPU.Negative = 0)
#define SetFlags(f)      (Registers.P.W |=  (f))
#define ClearFlags(f)    (Registers.P.W &= ~(f))
#define CheckEmulation() (Registers.P.W & EMULATION)

#define CheckFlag(f)  (Registers.PL & (f))

typedef union
{
#ifdef LSB_FIRST
	struct
	{
		uint8_t l, h;
	} B;
#else
	struct
	{
		uint8_t h, l;
	} B;
#endif
	uint16_t W;
} pair;

typedef union
{
#ifdef LSB_FIRST
	struct
	{
		uint8_t xPCl, xPCh, xPB, z;
	} B;
	struct
	{
		uint16_t xPC, d;
	} W;
#else
	struct
	{
		uint8_t z, xPB, xPCh, xPCl;
	} B;
	struct
	{
		uint16_t d, xPC;
	} W;
#endif
	uint32_t xPBPC;
} PC_t;

typedef struct
{
	uint8_t DB;
	pair  A;
	pair  D;
	pair  P;
	pair  S;
	pair  X;
	pair  Y;
	PC_t  PC;
} SRegisters;

extern SRegisters Registers;

#endif
