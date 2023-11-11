#pragma once

#define NAMED(x) CONCAT(NAME, x)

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
	CARRY     = BIT_AT(0),
	ZERO      = BIT_AT(1),
	IRQ       = BIT_AT(2),
	DECIMAL   = BIT_AT(3),
	INDEX     = BIT_AT(4),
	MEMORY    = BIT_AT(5),
	OVERFLOW  = BIT_AT(6),
	NEGATIVE  = BIT_AT(7),
	EMULATION = BIT_AT(8)
};

typedef enum
{
	SCAN_KEYS_FLAG = BIT_AT(0), /* CPU */
	NMI_FLAG       = BIT_AT(1), /* CPU */
	IRQ_FLAG       = BIT_AT(2), /* CPU */
	HALTED_FLAG    = BIT_AT(3)  /* APU */
} Flag;

typedef enum
{
	PPU_IRQ_SOURCE       = BIT_AT(0),
	GSU_IRQ_SOURCE       = BIT_AT(1),
	SA1_DMA_IRQ_SOURCE   = BIT_AT(2),
	SA1_TIMER_IRQ_SOURCE = BIT_AT(3),
	SA1_IRQ_SOURCE       = BIT_AT(4),
	SNES_IRQ_SOURCE      = SA1_IRQ_SOURCE
} IRQSource;

typedef enum
{
	WRAP_NONE,
	WRAP_BANK,
	WRAP_PAGE
} wrap_t;

typedef enum
{
	WRITE_01,
	WRITE_10
} writeorder_t;

typedef union
{
	struct
	{
	#ifdef LSB_FIRST
		uint8_t l, h;
	#else
		uint8_t h, l;
	#endif
	} B;

	uint16_t W;
} pair;

typedef union
{
	struct
	{
	#ifdef LSB_FIRST
		uint8_t xPCl, xPCh, xPB, z;
	#else
		uint8_t z, xPB, xPCh, xPCl;
	#endif
	} B;

	struct
	{
	#ifdef LSB_FIRST
		uint16_t xPC, d;
	#else
		uint16_t d, xPC;
	#endif
	} W;

	uint32_t xPBPC;
} PC_t;

typedef struct
{
	uint8_t  DB;
	pair     A;
	pair     D;
	pair     P;
	pair     S;
	pair     X;
	pair     Y;
	PC_t     PC;
} SRegisters;

typedef void (*SOpcode)();

typedef struct
{
	BIT(       Carry);
	BIT(       Overflow);
	BIT(       Zero);
	BIT(       Executing);
	BITS(4,    Flags);               /* See enum Flag */
	BITS(5,    IRQActive);           /* See enum IRQSource */
	BIT(       WaitingForInterrupt);
	uint8_t    Negative;
	uint8_t    OpenBus;
	uint32_t   ShiftedDB;
	uint32_t   ShiftedPB;
	uint32_t   PBPCAtOpcodeStart;
	uint32_t   WaitAddress;
	uint32_t   WaitCounter;
	SRegisters Registers;
	uint8_t*   OpLengths;
	uint8_t*   PCBase;
	SOpcode*   Opcodes;
} SCPU;

extern uint8_t OpLengthsM1X1[256];
extern uint8_t OpLengthsM1X0[256];
extern uint8_t OpLengthsM0X1[256];
extern uint8_t OpLengthsM0X0[256];
