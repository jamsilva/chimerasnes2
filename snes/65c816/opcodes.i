typedef enum
{
	NONE   = 0,
	READ   = BIT_AT(0),
	WRITE  = BIT_AT(1),
	MODIFY = WRITE     | READ,
	JUMP   = BIT_AT(2) | READ,
	JSR    = BIT_AT(3)
} AccessMode;

#include "65c816/shared.i"
#include "addressing.i"
#include "operations.i"

#define rOp8Body(addressing, wrap, function)                       \
{                                                                  \
	uint8_t val = NAME.OpenBus = NAMED(GetByte)(addressing(READ)); \
	NAMED(function##8)(val);                                       \
}

#define rOp16Body(addressing, wrap, function)              \
{                                                          \
	uint16_t val = NAMED(GetWord)(addressing(READ), wrap); \
	NAME.OpenBus = (uint8_t) (val >> 8);                   \
	NAMED(function##16)(val);                              \
}

#define rOp8(name, addressing, wrap, function) \
	static void NAMED(Op##name)(void) rOp8Body(addressing, wrap, function)

#define rOp16(name, addressing, wrap, function) \
	static void NAMED(Op##name)(void) rOp16Body(addressing, wrap, function)

#define rOpE1(name, addressing, wrap, function) \
	rOp8(name##E1, addressing, wrap, function)

#define rOpC(name, condition, addressing, wrap, function) \
	static void NAMED(Op##name)(void)                     \
	{                                                     \
		if (NAMED(Check##condition)())                    \
			rOp8Body(addressing, wrap, function)          \
		else                                              \
			rOp16Body(addressing, wrap, function)         \
	}

#define rOpM(name, addressing, wrap, function) \
	rOpC(name, Memory, addressing, wrap, function)

#define rOpX(name, addressing, wrap, function) \
	rOpC(name, Index, addressing, wrap, function)

#define wmOp8Body(addressing, wrap, function, mode) \
{                                                   \
	NAMED(function##8)(addressing(mode));           \
}

#define wmOp16Body(addressing, wrap, function, mode) \
{                                                    \
	NAMED(function##16)(addressing(mode), wrap);     \
}

#define wmOpC(name, condition, addressing, wrap, function, mode) \
	static void NAMED(Op##name)(void)                            \
	{                                                            \
		if (NAMED(Check##condition)())                           \
			wmOp8Body(addressing, wrap, function, mode)          \
		else                                                     \
			wmOp16Body(addressing, wrap, function, mode)         \
	}

#define wOp8(name, addressing, wrap, function) \
	static void NAMED(Op##name)(void) wmOp8Body(addressing, wrap, function, WRITE)

#define mOp8(name, addressing, wrap, function) \
	static void NAMED(Op##name)(void) wmOp8Body(addressing, wrap, function, MODIFY)

#define wOp16(name, addressing, wrap, function) \
	static void NAMED(Op##name)(void) wmOp16Body(addressing, wrap, function, WRITE)

#define mOp16(name, addressing, wrap, function) \
	static void NAMED(Op##name)(void) wmOp16Body(addressing, wrap, function, MODIFY)

#define wOpE1(name, addressing, wrap, function) \
	wOp8(name##E1, addressing, wrap, function)

#define mOpE1(name, addressing, wrap, function) \
	mOp8(name##E1, addressing, wrap, function)

#define wOpC(name, condition, addressing, wrap, function) \
	wmOpC(name, condition, addressing, wrap, function, WRITE)

#define mOpC(name, condition, addressing, wrap, function) \
	wmOpC(name, condition, addressing, wrap, function, MODIFY)

#define wOpM(name, addressing, wrap, function) \
	wOpC(name, Memory, addressing, wrap, function)

#define mOpM(name, addressing, wrap, function) \
	mOpC(name, Memory, addressing, wrap, function)

#define wOpX(name, addressing, wrap, function) \
	wOpC(name, Index, addressing, wrap, function)

#define bOps(name, condition)                                                                                \
	static void NAMED(Op##name##E1)  (void) { NAMED(bOpBody)(NAMED(Relative)    (JUMP), condition, true); }  \
	static void NAMED(Op##name##E0)  (void) { NAMED(bOpBody)(NAMED(Relative)    (JUMP), condition, false); } \
	static void NAMED(Op##name##Slow)(void) { NAMED(bOpBody)(NAMED(RelativeSlow)(JUMP), condition, NAMED(CheckEmulation)()); }

static inline void NAMED(bOpBody)(uint16_t newPCw, bool condition, bool emulation)
{
	pair newPC;
	newPC.W = newPCw;

	if (!condition)
		return;

	NAMED(AddCycles)(ONE_CYCLE);

	if (emulation && NAME.Registers.PCh != newPC.B.h)
		NAMED(AddCycles)(ONE_CYCLE);

	if ((NAME.Registers.PCw & ~MEMMAP_MASK) != (newPC.W & ~MEMMAP_MASK))
		NAMED(SetPCBase)(NAME.ShiftedPB | newPC.W);
	else
		NAME.Registers.PCw = newPC.W;

	NAMED(Shutdown)();
}

/* ADC */
static void NAMED(Op69M1)(void)
{
	NAMED(ADC8)(NAMED(Immediate8)(READ));
}

static void NAMED(Op69M0)(void)
{
	NAMED(ADC16)(NAMED(Immediate16)(READ));
}

static void NAMED(Op69Slow)(void)
{
	if (NAMED(CheckMemory)())
		NAMED(ADC8)(NAMED(Immediate8Slow)(READ));
	else
		NAMED(ADC16)(NAMED(Immediate16Slow)(READ));
}

rOp8 (65M1,     NAMED(Direct),                           WRAP_BANK, ADC)
rOp16(65M0,     NAMED(Direct),                           WRAP_BANK, ADC)
rOpM (65Slow,   NAMED(DirectSlow),                       WRAP_BANK, ADC)

rOpE1(75,       NAMED(DirectIndexedXE1),                 WRAP_BANK, ADC)
rOp8 (75E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ADC)
rOp16(75E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ADC)
rOpM (75Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, ADC)

rOpE1(72,       NAMED(DirectIndirectE1),                 WRAP_NONE, ADC)
rOp8 (72E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, ADC)
rOp16(72E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, ADC)
rOpM (72Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, ADC)

rOpE1(61,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, ADC)
rOp8 (61E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, ADC)
rOp16(61E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, ADC)
rOpM (61Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, ADC)

rOpE1(71,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, ADC)
rOp8 (71E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, ADC)
rOp16(71E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, ADC)
rOp8 (71E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, ADC)
rOp16(71E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, ADC)
rOpM (71Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, ADC)

rOp8 (67M1,     NAMED(DirectIndirectLong),               WRAP_NONE, ADC)
rOp16(67M0,     NAMED(DirectIndirectLong),               WRAP_NONE, ADC)
rOpM (67Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, ADC)

rOp8 (77M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, ADC)
rOp16(77M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, ADC)
rOpM (77Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, ADC)

rOp8 (6DM1,     NAMED(Absolute),                         WRAP_NONE, ADC)
rOp16(6DM0,     NAMED(Absolute),                         WRAP_NONE, ADC)
rOpM (6DSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, ADC)

rOp8 (7DM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ADC)
rOp16(7DM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ADC)
rOp8 (7DM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ADC)
rOp16(7DM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ADC)
rOpM (7DSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, ADC)

rOp8 (79M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, ADC)
rOp16(79M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, ADC)
rOp8 (79M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, ADC)
rOp16(79M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, ADC)
rOpM (79Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, ADC)

rOp8 (6FM1,     NAMED(AbsoluteLong),                     WRAP_NONE, ADC)
rOp16(6FM0,     NAMED(AbsoluteLong),                     WRAP_NONE, ADC)
rOpM (6FSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, ADC)

rOp8 (7FM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, ADC)
rOp16(7FM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, ADC)
rOpM (7FSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, ADC)

rOp8 (63M1,     NAMED(StackRelative),                    WRAP_NONE, ADC)
rOp16(63M0,     NAMED(StackRelative),                    WRAP_NONE, ADC)
rOpM (63Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, ADC)

rOp8 (73M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, ADC)
rOp16(73M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, ADC)
rOpM (73Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, ADC)

/* AND */
static void NAMED(Op29M1)(void)
{
	NAME.Registers.AL &= NAMED(Immediate8)(READ);
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op29M0)(void)
{
	NAME.Registers.A.W &= NAMED(Immediate16)(READ);
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op29Slow)(void)
{
	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL &= NAMED(Immediate8Slow)(READ);
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W &= NAMED(Immediate16Slow)(READ);
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (25M1,     NAMED(Direct),                           WRAP_BANK, AND)
rOp16(25M0,     NAMED(Direct),                           WRAP_BANK, AND)
rOpM (25Slow,   NAMED(DirectSlow),                       WRAP_BANK, AND)

rOpE1(35,       NAMED(DirectIndexedXE1),                 WRAP_BANK, AND)
rOp8 (35E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, AND)
rOp16(35E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, AND)
rOpM (35Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, AND)

rOpE1(32,       NAMED(DirectIndirectE1),                 WRAP_NONE, AND)
rOp8 (32E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, AND)
rOp16(32E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, AND)
rOpM (32Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, AND)

rOpE1(21,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, AND)
rOp8 (21E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, AND)
rOp16(21E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, AND)
rOpM (21Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, AND)

rOpE1(31,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, AND)
rOp8 (31E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, AND)
rOp16(31E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, AND)
rOp8 (31E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, AND)
rOp16(31E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, AND)
rOpM (31Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, AND)

rOp8 (27M1,     NAMED(DirectIndirectLong),               WRAP_NONE, AND)
rOp16(27M0,     NAMED(DirectIndirectLong),               WRAP_NONE, AND)
rOpM (27Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, AND)

rOp8 (37M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, AND)
rOp16(37M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, AND)
rOpM (37Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, AND)

rOp8 (2DM1,     NAMED(Absolute),                         WRAP_NONE, AND)
rOp16(2DM0,     NAMED(Absolute),                         WRAP_NONE, AND)
rOpM (2DSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, AND)

rOp8 (3DM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, AND)
rOp16(3DM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, AND)
rOp8 (3DM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, AND)
rOp16(3DM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, AND)
rOpM (3DSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, AND)

rOp8 (39M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, AND)
rOp16(39M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, AND)
rOp8 (39M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, AND)
rOp16(39M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, AND)
rOpM (39Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, AND)

rOp8 (2FM1,     NAMED(AbsoluteLong),                     WRAP_NONE, AND)
rOp16(2FM0,     NAMED(AbsoluteLong),                     WRAP_NONE, AND)
rOpM (2FSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, AND)

rOp8 (3FM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, AND)
rOp16(3FM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, AND)
rOpM (3FSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, AND)

rOp8 (23M1,     NAMED(StackRelative),                    WRAP_NONE, AND)
rOp16(23M0,     NAMED(StackRelative),                    WRAP_NONE, AND)
rOpM (23Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, AND)

rOp8 (33M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, AND)
rOp16(33M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, AND)
rOpM (33Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, AND)

/* ASL */
static void NAMED(Op0AM1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Carry = !!(NAME.Registers.AL & 0x80);
	NAME.Registers.AL <<= 1;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op0AM0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Carry = !!(NAME.Registers.AH & 0x80);
	NAME.Registers.A.W <<= 1;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op0ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckMemory)())
	{
		NAME.Carry = !!(NAME.Registers.AL & 0x80);
		NAME.Registers.AL <<= 1;
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Carry = !!(NAME.Registers.AH & 0x80);
		NAME.Registers.A.W <<= 1;
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (06M1,     NAMED(Direct),                           WRAP_BANK, ASL)
mOp16(06M0,     NAMED(Direct),                           WRAP_BANK, ASL)
mOpM (06Slow,   NAMED(DirectSlow),                       WRAP_BANK, ASL)

mOpE1(16,       NAMED(DirectIndexedXE1),                 WRAP_BANK, ASL)
mOp8 (16E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ASL)
mOp16(16E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ASL)
mOpM (16Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, ASL)

mOp8 (0EM1,     NAMED(Absolute),                         WRAP_NONE, ASL)
mOp16(0EM0,     NAMED(Absolute),                         WRAP_NONE, ASL)
mOpM (0ESlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, ASL)

mOp8 (1EM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ASL)
mOp16(1EM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ASL)
mOp8 (1EM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ASL)
mOp16(1EM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ASL)
mOpM (1ESlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, ASL)

/* BIT */
static void NAMED(Op89M1)(void)
{
	NAME.Zero = !!(NAME.Registers.AL & NAMED(Immediate8)(READ));
}

static void NAMED(Op89M0)(void)
{
	NAME.Zero = !!(NAME.Registers.A.W & NAMED(Immediate16)(READ));
}

static void NAMED(Op89Slow)(void)
{
	if (NAMED(CheckMemory)())
		NAME.Zero = !!(NAME.Registers.AL & NAMED(Immediate8Slow)(READ));
	else
		NAME.Zero = !!(NAME.Registers.A.W & NAMED(Immediate16Slow)(READ));
}

rOp8 (24M1,     NAMED(Direct),                           WRAP_BANK, BIT)
rOp16(24M0,     NAMED(Direct),                           WRAP_BANK, BIT)
rOpM (24Slow,   NAMED(DirectSlow),                       WRAP_BANK, BIT)

rOpE1(34,       NAMED(DirectIndexedXE1),                 WRAP_BANK, BIT)
rOp8 (34E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, BIT)
rOp16(34E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, BIT)
rOpM (34Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, BIT)

rOp8 (2CM1,     NAMED(Absolute),                         WRAP_NONE, BIT)
rOp16(2CM0,     NAMED(Absolute),                         WRAP_NONE, BIT)
rOpM (2CSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, BIT)

rOp8 (3CM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, BIT)
rOp16(3CM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, BIT)
rOp8 (3CM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, BIT)
rOp16(3CM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, BIT)
rOpM (3CSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, BIT)

/* CMP */
static void NAMED(OpC9M1)(void)
{
	int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) NAMED(Immediate8)(READ);
	NAME.Carry = (Int16 >= 0);
	NAMED(SetZN8)((uint8_t) Int16);
}

static void NAMED(OpC9M0)(void)
{
	int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) NAMED(Immediate16)(READ);
	NAME.Carry = (Int32 >= 0);
	NAMED(SetZN16)((uint16_t) Int32);
}

static void NAMED(OpC9Slow)(void)
{
	if (NAMED(CheckMemory)())
	{
		int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) NAMED(Immediate8Slow)(READ);
		NAME.Carry = (Int16 >= 0);
		NAMED(SetZN8)((uint8_t) Int16);
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) NAMED(Immediate16Slow)(READ);
		NAME.Carry = (Int32 >= 0);
		NAMED(SetZN16)((uint16_t) Int32);
	}
}

rOp8 (C5M1,     NAMED(Direct),                           WRAP_BANK, CMP)
rOp16(C5M0,     NAMED(Direct),                           WRAP_BANK, CMP)
rOpM (C5Slow,   NAMED(DirectSlow),                       WRAP_BANK, CMP)

rOpE1(D5,       NAMED(DirectIndexedXE1),                 WRAP_BANK, CMP)
rOp8 (D5E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, CMP)
rOp16(D5E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, CMP)
rOpM (D5Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, CMP)

rOpE1(D2,       NAMED(DirectIndirectE1),                 WRAP_NONE, CMP)
rOp8 (D2E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, CMP)
rOp16(D2E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, CMP)
rOpM (D2Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, CMP)

rOpE1(C1,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, CMP)
rOp8 (C1E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, CMP)
rOp16(C1E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, CMP)
rOpM (C1Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, CMP)

rOpE1(D1,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, CMP)
rOp8 (D1E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, CMP)
rOp16(D1E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, CMP)
rOp8 (D1E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, CMP)
rOp16(D1E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, CMP)
rOpM (D1Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, CMP)

rOp8 (C7M1,     NAMED(DirectIndirectLong),               WRAP_NONE, CMP)
rOp16(C7M0,     NAMED(DirectIndirectLong),               WRAP_NONE, CMP)
rOpM (C7Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, CMP)

rOp8 (D7M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, CMP)
rOp16(D7M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, CMP)
rOpM (D7Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, CMP)

rOp8 (CDM1,     NAMED(Absolute),                         WRAP_NONE, CMP)
rOp16(CDM0,     NAMED(Absolute),                         WRAP_NONE, CMP)
rOpM (CDSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, CMP)

rOp8 (DDM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, CMP)
rOp16(DDM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, CMP)
rOp8 (DDM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, CMP)
rOp16(DDM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, CMP)
rOpM (DDSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, CMP)

rOp8 (D9M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, CMP)
rOp16(D9M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, CMP)
rOp8 (D9M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, CMP)
rOp16(D9M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, CMP)
rOpM (D9Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, CMP)

rOp8 (CFM1,     NAMED(AbsoluteLong),                     WRAP_NONE, CMP)
rOp16(CFM0,     NAMED(AbsoluteLong),                     WRAP_NONE, CMP)
rOpM (CFSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, CMP)

rOp8 (DFM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, CMP)
rOp16(DFM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, CMP)
rOpM (DFSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, CMP)

rOp8 (C3M1,     NAMED(StackRelative),                    WRAP_NONE, CMP)
rOp16(C3M0,     NAMED(StackRelative),                    WRAP_NONE, CMP)
rOpM (C3Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, CMP)

rOp8 (D3M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, CMP)
rOp16(D3M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, CMP)
rOpM (D3Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, CMP)

/* CPX */
static void NAMED(OpE0X1)(void)
{
	int16_t Int16 = (int16_t) NAME.Registers.XL - (int16_t) NAMED(Immediate8)(READ);
	NAME.Carry = (Int16 >= 0);
	NAMED(SetZN8)((uint8_t) Int16);
}

static void NAMED(OpE0X0)(void)
{
	int32_t Int32 = (int32_t) NAME.Registers.X.W - (int32_t) NAMED(Immediate16)(READ);
	NAME.Carry = (Int32 >= 0);
	NAMED(SetZN16)((uint16_t) Int32);
}

static void NAMED(OpE0Slow)(void)
{
	if (NAMED(CheckIndex)())
	{
		int16_t Int16 = (int16_t) NAME.Registers.XL - (int16_t) NAMED(Immediate8Slow)(READ);
		NAME.Carry = (Int16 >= 0);
		NAMED(SetZN8)((uint8_t) Int16);
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.X.W - (int32_t) NAMED(Immediate16Slow)(READ);
		NAME.Carry = (Int32 >= 0);
		NAMED(SetZN16)((uint16_t) Int32);
	}
}

rOp8 (E4X1,     NAMED(Direct),                           WRAP_BANK, CPX)
rOp16(E4X0,     NAMED(Direct),                           WRAP_BANK, CPX)
rOpX (E4Slow,   NAMED(DirectSlow),                       WRAP_BANK, CPX)

rOp8 (ECX1,     NAMED(Absolute),                         WRAP_NONE, CPX)
rOp16(ECX0,     NAMED(Absolute),                         WRAP_NONE, CPX)
rOpX (ECSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, CPX)

/* CPY */
static void NAMED(OpC0X1)(void)
{
	int16_t Int16 = (int16_t) NAME.Registers.YL - (int16_t) NAMED(Immediate8)(READ);
	NAME.Carry = (Int16 >= 0);
	NAMED(SetZN8)((uint8_t) Int16);
}

static void NAMED(OpC0X0)(void)
{
	int32_t Int32 = (int32_t) NAME.Registers.Y.W - (int32_t) NAMED(Immediate16)(READ);
	NAME.Carry = (Int32 >= 0);
	NAMED(SetZN16)((uint16_t) Int32);
}

static void NAMED(OpC0Slow)(void)
{
	if (NAMED(CheckIndex)())
	{
		int16_t Int16 = (int16_t) NAME.Registers.YL - (int16_t) NAMED(Immediate8Slow)(READ);
		NAME.Carry = (Int16 >= 0);
		NAMED(SetZN8)((uint8_t) Int16);
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.Y.W - (int32_t) NAMED(Immediate16Slow)(READ);
		NAME.Carry = (Int32 >= 0);
		NAMED(SetZN16)((uint16_t) Int32);
	}
}

rOp8 (C4X1,     NAMED(Direct),                           WRAP_BANK, CPY)
rOp16(C4X0,     NAMED(Direct),                           WRAP_BANK, CPY)
rOpX (C4Slow,   NAMED(DirectSlow),                       WRAP_BANK, CPY)

rOp8 (CCX1,     NAMED(Absolute),                         WRAP_NONE, CPY)
rOp16(CCX0,     NAMED(Absolute),                         WRAP_NONE, CPY)
rOpX (CCSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, CPY)

/* DEC */
static void NAMED(Op3AM1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.AL--;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op3AM0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.A.W--;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op3ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();

	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL--;
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W--;
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (C6M1,     NAMED(Direct),                           WRAP_BANK, DEC)
mOp16(C6M0,     NAMED(Direct),                           WRAP_BANK, DEC)
mOpM (C6Slow,   NAMED(DirectSlow),                       WRAP_BANK, DEC)

mOpE1(D6,       NAMED(DirectIndexedXE1),                 WRAP_BANK, DEC)
mOp8 (D6E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, DEC)
mOp16(D6E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, DEC)
mOpM (D6Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, DEC)

mOp8 (CEM1,     NAMED(Absolute),                         WRAP_NONE, DEC)
mOp16(CEM0,     NAMED(Absolute),                         WRAP_NONE, DEC)
mOpM (CESlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, DEC)

mOp8 (DEM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, DEC)
mOp16(DEM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, DEC)
mOp8 (DEM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, DEC)
mOp16(DEM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, DEC)
mOpM (DESlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, DEC)

/* EOR */
static void NAMED(Op49M1)(void)
{
	NAME.Registers.AL ^= NAMED(Immediate8)(READ);
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op49M0)(void)
{
	NAME.Registers.A.W ^= NAMED(Immediate16)(READ);
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op49Slow)(void)
{
	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL ^= NAMED(Immediate8Slow)(READ);
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W ^= NAMED(Immediate16Slow)(READ);
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (45M1,     NAMED(Direct),                           WRAP_BANK, EOR)
rOp16(45M0,     NAMED(Direct),                           WRAP_BANK, EOR)
rOpM (45Slow,   NAMED(DirectSlow),                       WRAP_BANK, EOR)

rOpE1(55,       NAMED(DirectIndexedXE1),                 WRAP_BANK, EOR)
rOp8 (55E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, EOR)
rOp16(55E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, EOR)
rOpM (55Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, EOR)

rOpE1(52,       NAMED(DirectIndirectE1),                 WRAP_NONE, EOR)
rOp8 (52E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, EOR)
rOp16(52E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, EOR)
rOpM (52Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, EOR)

rOpE1(41,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, EOR)
rOp8 (41E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, EOR)
rOp16(41E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, EOR)
rOpM (41Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, EOR)

rOpE1(51,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, EOR)
rOp8 (51E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, EOR)
rOp16(51E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, EOR)
rOp8 (51E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, EOR)
rOp16(51E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, EOR)
rOpM (51Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, EOR)

rOp8 (47M1,     NAMED(DirectIndirectLong),               WRAP_NONE, EOR)
rOp16(47M0,     NAMED(DirectIndirectLong),               WRAP_NONE, EOR)
rOpM (47Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, EOR)

rOp8 (57M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, EOR)
rOp16(57M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, EOR)
rOpM (57Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, EOR)

rOp8 (4DM1,     NAMED(Absolute),                         WRAP_NONE, EOR)
rOp16(4DM0,     NAMED(Absolute),                         WRAP_NONE, EOR)
rOpM (4DSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, EOR)

rOp8 (5DM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, EOR)
rOp16(5DM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, EOR)
rOp8 (5DM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, EOR)
rOp16(5DM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, EOR)
rOpM (5DSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, EOR)

rOp8 (59M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, EOR)
rOp16(59M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, EOR)
rOp8 (59M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, EOR)
rOp16(59M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, EOR)
rOpM (59Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, EOR)

rOp8 (4FM1,     NAMED(AbsoluteLong),                     WRAP_NONE, EOR)
rOp16(4FM0,     NAMED(AbsoluteLong),                     WRAP_NONE, EOR)
rOpM (4FSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, EOR)

rOp8 (5FM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, EOR)
rOp16(5FM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, EOR)
rOpM (5FSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, EOR)

rOp8 (43M1,     NAMED(StackRelative),                    WRAP_NONE, EOR)
rOp16(43M0,     NAMED(StackRelative),                    WRAP_NONE, EOR)
rOpM (43Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, EOR)

rOp8 (53M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, EOR)
rOp16(53M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, EOR)
rOpM (53Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, EOR)

/* INC */
static void NAMED(Op1AM1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.AL++;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op1AM0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.A.W++;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op1ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();

	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL++;
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W++;
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (E6M1,     NAMED(Direct),                           WRAP_BANK, INC)
mOp16(E6M0,     NAMED(Direct),                           WRAP_BANK, INC)
mOpM (E6Slow,   NAMED(DirectSlow),                       WRAP_BANK, INC)

mOpE1(F6,       NAMED(DirectIndexedXE1),                 WRAP_BANK, INC)
mOp8 (F6E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, INC)
mOp16(F6E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, INC)
mOpM (F6Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, INC)

mOp8 (EEM1,     NAMED(Absolute),                         WRAP_NONE, INC)
mOp16(EEM0,     NAMED(Absolute),                         WRAP_NONE, INC)
mOpM (EESlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, INC)

mOp8 (FEM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, INC)
mOp16(FEM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, INC)
mOp8 (FEM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, INC)
mOp16(FEM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, INC)
mOpM (FESlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, INC)

/* LDA */
static void NAMED(OpA9M1)(void)
{
	NAME.Registers.AL = NAMED(Immediate8)(READ);
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(OpA9M0)(void)
{
	NAME.Registers.A.W = NAMED(Immediate16)(READ);
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(OpA9Slow)(void)
{
	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL = NAMED(Immediate8Slow)(READ);
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W = NAMED(Immediate16Slow)(READ);
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (A5M1,     NAMED(Direct),                           WRAP_BANK, LDA)
rOp16(A5M0,     NAMED(Direct),                           WRAP_BANK, LDA)
rOpM (A5Slow,   NAMED(DirectSlow),                       WRAP_BANK, LDA)

rOpE1(B5,       NAMED(DirectIndexedXE1),                 WRAP_BANK, LDA)
rOp8 (B5E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, LDA)
rOp16(B5E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, LDA)
rOpM (B5Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, LDA)

rOpE1(B2,       NAMED(DirectIndirectE1),                 WRAP_NONE, LDA)
rOp8 (B2E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, LDA)
rOp16(B2E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, LDA)
rOpM (B2Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, LDA)

rOpE1(A1,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, LDA)
rOp8 (A1E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, LDA)
rOp16(A1E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, LDA)
rOpM (A1Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, LDA)

rOpE1(B1,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, LDA)
rOp8 (B1E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, LDA)
rOp16(B1E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, LDA)
rOp8 (B1E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, LDA)
rOp16(B1E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, LDA)
rOpM (B1Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, LDA)

rOp8 (A7M1,     NAMED(DirectIndirectLong),               WRAP_NONE, LDA)
rOp16(A7M0,     NAMED(DirectIndirectLong),               WRAP_NONE, LDA)
rOpM (A7Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, LDA)

rOp8 (B7M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, LDA)
rOp16(B7M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, LDA)
rOpM (B7Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, LDA)

rOp8 (ADM1,     NAMED(Absolute),                         WRAP_NONE, LDA)
rOp16(ADM0,     NAMED(Absolute),                         WRAP_NONE, LDA)
rOpM (ADSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, LDA)

rOp8 (BDM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, LDA)
rOp16(BDM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, LDA)
rOp8 (BDM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, LDA)
rOp16(BDM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, LDA)
rOpM (BDSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, LDA)

rOp8 (B9M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, LDA)
rOp16(B9M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, LDA)
rOp8 (B9M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, LDA)
rOp16(B9M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, LDA)
rOpM (B9Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, LDA)

rOp8 (AFM1,     NAMED(AbsoluteLong),                     WRAP_NONE, LDA)
rOp16(AFM0,     NAMED(AbsoluteLong),                     WRAP_NONE, LDA)
rOpM (AFSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, LDA)

rOp8 (BFM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, LDA)
rOp16(BFM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, LDA)
rOpM (BFSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, LDA)

rOp8 (A3M1,     NAMED(StackRelative),                    WRAP_NONE, LDA)
rOp16(A3M0,     NAMED(StackRelative),                    WRAP_NONE, LDA)
rOpM (A3Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, LDA)

rOp8 (B3M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, LDA)
rOp16(B3M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, LDA)
rOpM (B3Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, LDA)

/* LDX */
static void NAMED(OpA2X1)(void)
{
	NAME.Registers.XL = NAMED(Immediate8)(READ);
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpA2X0)(void)
{
	NAME.Registers.X.W = NAMED(Immediate16)(READ);
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpA2Slow)(void)
{
	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL = NAMED(Immediate8Slow)(READ);
		NAMED(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = NAMED(Immediate16Slow)(READ);
		NAMED(SetZN16)(NAME.Registers.X.W);
	}
}

rOp8 (A6X1,     NAMED(Direct),                           WRAP_BANK, LDX)
rOp16(A6X0,     NAMED(Direct),                           WRAP_BANK, LDX)
rOpX (A6Slow,   NAMED(DirectSlow),                       WRAP_BANK, LDX)

rOpE1(B6,       NAMED(DirectIndexedYE1),                 WRAP_BANK, LDX)
rOp8 (B6E0X1,   NAMED(DirectIndexedYE0),                 WRAP_BANK, LDX)
rOp16(B6E0X0,   NAMED(DirectIndexedYE0),                 WRAP_BANK, LDX)
rOpX (B6Slow,   NAMED(DirectIndexedYSlow),               WRAP_BANK, LDX)

rOp8 (AEX1,     NAMED(Absolute),                         WRAP_BANK, LDX)
rOp16(AEX0,     NAMED(Absolute),                         WRAP_BANK, LDX)
rOpX (AESlow,   NAMED(AbsoluteSlow),                     WRAP_BANK, LDX)

rOp8 (BEX1,     NAMED(AbsoluteIndexedYX1),               WRAP_BANK, LDX)
rOp16(BEX0,     NAMED(AbsoluteIndexedYX0),               WRAP_BANK, LDX)
rOpX (BESlow,   NAMED(AbsoluteIndexedYSlow),             WRAP_BANK, LDX)

/* LDY */
static void NAMED(OpA0X1)(void)
{
	NAME.Registers.YL = NAMED(Immediate8)(READ);
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(OpA0X0)(void)
{
	NAME.Registers.Y.W = NAMED(Immediate16)(READ);
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(OpA0Slow)(void)
{
	if (NAMED(CheckIndex)())
	{
		NAME.Registers.YL = NAMED(Immediate8Slow)(READ);
		NAMED(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W = NAMED(Immediate16Slow)(READ);
		NAMED(SetZN16)(NAME.Registers.Y.W);
	}
}

rOp8 (A4X1,     NAMED(Direct),                           WRAP_BANK, LDY)
rOp16(A4X0,     NAMED(Direct),                           WRAP_BANK, LDY)
rOpX (A4Slow,   NAMED(DirectSlow),                       WRAP_BANK, LDY)

rOpE1(B4,       NAMED(DirectIndexedXE1),                 WRAP_BANK, LDY)
rOp8 (B4E0X1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, LDY)
rOp16(B4E0X0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, LDY)
rOpX (B4Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, LDY)

rOp8 (ACX1,     NAMED(Absolute),                         WRAP_BANK, LDY)
rOp16(ACX0,     NAMED(Absolute),                         WRAP_BANK, LDY)
rOpX (ACSlow,   NAMED(AbsoluteSlow),                     WRAP_BANK, LDY)

rOp8 (BCX1,     NAMED(AbsoluteIndexedXX1),               WRAP_BANK, LDY)
rOp16(BCX0,     NAMED(AbsoluteIndexedXX0),               WRAP_BANK, LDY)
rOpX (BCSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_BANK, LDY)

/* LSR */
static void NAMED(Op4AM1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Carry = !!(NAME.Registers.AL & 1);
	NAME.Registers.AL >>= 1;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op4AM0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Carry = !!(NAME.Registers.A.W & 1);
	NAME.Registers.A.W >>= 1;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op4ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckMemory)())
	{
		NAME.Carry = !!(NAME.Registers.AL & 1);
		NAME.Registers.AL >>= 1;
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Carry = !!(NAME.Registers.A.W & 1);
		NAME.Registers.A.W >>= 1;
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (46M1,     NAMED(Direct),                           WRAP_BANK, LSR)
mOp16(46M0,     NAMED(Direct),                           WRAP_BANK, LSR)
mOpM (46Slow,   NAMED(DirectSlow),                       WRAP_BANK, LSR)

mOpE1(56,       NAMED(DirectIndexedXE1),                 WRAP_BANK, LSR)
mOp8 (56E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, LSR)
mOp16(56E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, LSR)
mOpM (56Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, LSR)

mOp8 (4EM1,     NAMED(Absolute),                         WRAP_NONE, LSR)
mOp16(4EM0,     NAMED(Absolute),                         WRAP_NONE, LSR)
mOpM (4ESlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, LSR)

mOp8 (5EM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, LSR)
mOp16(5EM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, LSR)
mOp8 (5EM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, LSR)
mOp16(5EM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, LSR)
mOpM (5ESlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, LSR)

/* ORA */
static void NAMED(Op09M1)(void)
{
	NAME.Registers.AL |= NAMED(Immediate8)(READ);
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op09M0)(void)
{
	NAME.Registers.A.W |= NAMED(Immediate16)(READ);
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op09Slow)(void)
{
	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL |= NAMED(Immediate8Slow)(READ);
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W |= NAMED(Immediate16Slow)(READ);
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (05M1,     NAMED(Direct),                           WRAP_BANK, ORA)
rOp16(05M0,     NAMED(Direct),                           WRAP_BANK, ORA)
rOpM (05Slow,   NAMED(DirectSlow),                       WRAP_BANK, ORA)

rOpE1(15,       NAMED(DirectIndexedXE1),                 WRAP_BANK, ORA)
rOp8 (15E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ORA)
rOp16(15E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ORA)
rOpM (15Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, ORA)

rOpE1(12,       NAMED(DirectIndirectE1),                 WRAP_NONE, ORA)
rOp8 (12E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, ORA)
rOp16(12E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, ORA)
rOpM (12Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, ORA)

rOpE1(01,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, ORA)
rOp8 (01E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, ORA)
rOp16(01E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, ORA)
rOpM (01Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, ORA)

rOpE1(11,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, ORA)
rOp8 (11E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, ORA)
rOp16(11E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, ORA)
rOp8 (11E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, ORA)
rOp16(11E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, ORA)
rOpM (11Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, ORA)

rOp8 (07M1,     NAMED(DirectIndirectLong),               WRAP_NONE, ORA)
rOp16(07M0,     NAMED(DirectIndirectLong),               WRAP_NONE, ORA)
rOpM (07Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, ORA)

rOp8 (17M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, ORA)
rOp16(17M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, ORA)
rOpM (17Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, ORA)

rOp8 (0DM1,     NAMED(Absolute),                         WRAP_NONE, ORA)
rOp16(0DM0,     NAMED(Absolute),                         WRAP_NONE, ORA)
rOpM (0DSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, ORA)

rOp8 (1DM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ORA)
rOp16(1DM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ORA)
rOp8 (1DM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ORA)
rOp16(1DM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ORA)
rOpM (1DSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, ORA)

rOp8 (19M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, ORA)
rOp16(19M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, ORA)
rOp8 (19M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, ORA)
rOp16(19M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, ORA)
rOpM (19Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, ORA)

rOp8 (0FM1,     NAMED(AbsoluteLong),                     WRAP_NONE, ORA)
rOp16(0FM0,     NAMED(AbsoluteLong),                     WRAP_NONE, ORA)
rOpM (0FSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, ORA)

rOp8 (1FM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, ORA)
rOp16(1FM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, ORA)
rOpM (1FSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, ORA)

rOp8 (03M1,     NAMED(StackRelative),                    WRAP_NONE, ORA)
rOp16(03M0,     NAMED(StackRelative),                    WRAP_NONE, ORA)
rOpM (03Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, ORA)

rOp8 (13M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, ORA)
rOp16(13M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, ORA)
rOpM (13Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, ORA)

/* ROL */
static void NAMED(Op2AM1)(void)
{
	uint16_t w;
	NAMED(AddCycles)(ONE_CYCLE);
	w = (((uint16_t) NAME.Registers.AL) << 1) | NAMED(CheckCarry)();
	NAME.Carry = (w >= 0x100);
	NAME.Registers.AL = (uint8_t) w;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op2AM0)(void)
{
	uint32_t w;
	NAMED(AddCycles)(ONE_CYCLE);
	w = (((uint32_t) NAME.Registers.A.W) << 1) | NAMED(CheckCarry)();
	NAME.Carry = (w >= 0x10000);
	NAME.Registers.A.W = (uint16_t) w;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op2ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckMemory)())
	{
		uint16_t w = (((uint16_t) NAME.Registers.AL) << 1) | NAMED(CheckCarry)();
		NAME.Carry = (w >= 0x100);
		NAME.Registers.AL = (uint8_t) w;
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		uint32_t w = (((uint32_t) NAME.Registers.A.W) << 1) | NAMED(CheckCarry)();
		NAME.Carry = (w >= 0x10000);
		NAME.Registers.A.W = (uint16_t) w;
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (26M1,     NAMED(Direct),                           WRAP_BANK, ROL)
mOp16(26M0,     NAMED(Direct),                           WRAP_BANK, ROL)
mOpM (26Slow,   NAMED(DirectSlow),                       WRAP_BANK, ROL)

mOpE1(36,       NAMED(DirectIndexedXE1),                 WRAP_BANK, ROL)
mOp8 (36E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ROL)
mOp16(36E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ROL)
mOpM (36Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, ROL)

mOp8 (2EM1,     NAMED(Absolute),                         WRAP_NONE, ROL)
mOp16(2EM0,     NAMED(Absolute),                         WRAP_NONE, ROL)
mOpM (2ESlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, ROL)

mOp8 (3EM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ROL)
mOp16(3EM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ROL)
mOp8 (3EM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ROL)
mOp16(3EM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ROL)
mOpM (3ESlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, ROL)

/* ROR */
static void NAMED(Op6AM1)(void)
{
	uint16_t w;
	NAMED(AddCycles)(ONE_CYCLE);
	w = ((uint16_t) NAME.Registers.AL) | (((uint16_t) NAMED(CheckCarry)()) << 8);
	NAME.Carry = !!(w & 1);
	NAME.Registers.AL = (uint8_t) (w >> 1);
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op6AM0)(void)
{
	uint32_t w;
	NAMED(AddCycles)(ONE_CYCLE);
	w = ((uint32_t) NAME.Registers.A.W) | (((uint32_t) NAMED(CheckCarry)()) << 16);
	NAME.Carry = !!(w & 1);
	NAME.Registers.A.W = (uint16_t) (w >> 1);
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op6ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckMemory)())
	{
		uint16_t w = ((uint16_t) NAME.Registers.AL) | (((uint16_t) NAMED(CheckCarry)()) << 8);
		NAME.Carry = !!(w & 1);
		NAME.Registers.AL = (uint8_t) (w >> 1);
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		uint32_t w = ((uint32_t) NAME.Registers.A.W) | (((uint32_t) NAMED(CheckCarry)()) << 16);
		NAME.Carry = !!(w & 1);
		NAME.Registers.A.W = (uint16_t) (w >> 1);
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (66M1,     NAMED(Direct),                           WRAP_BANK, ROR)
mOp16(66M0,     NAMED(Direct),                           WRAP_BANK, ROR)
mOpM (66Slow,   NAMED(DirectSlow),                       WRAP_BANK, ROR)

mOpE1(76,       NAMED(DirectIndexedXE1),                 WRAP_BANK, ROR)
mOp8 (76E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ROR)
mOp16(76E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, ROR)
mOpM (76Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, ROR)

mOp8 (6EM1,     NAMED(Absolute),                         WRAP_NONE, ROR)
mOp16(6EM0,     NAMED(Absolute),                         WRAP_NONE, ROR)
mOpM (6ESlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, ROR)

mOp8 (7EM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ROR)
mOp16(7EM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, ROR)
mOp8 (7EM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ROR)
mOp16(7EM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, ROR)
mOpM (7ESlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, ROR)

/* SBC */
static void NAMED(OpE9M1)(void)
{
	NAMED(SBC8)(NAMED(Immediate8)(READ));
}

static void NAMED(OpE9M0)(void)
{
	NAMED(SBC16)(NAMED(Immediate16)(READ));
}

static void NAMED(OpE9Slow)(void)
{
	if (NAMED(CheckMemory)())
		NAMED(SBC8)(NAMED(Immediate8Slow)(READ));
	else
		NAMED(SBC16)(NAMED(Immediate16Slow)(READ));
}

rOp8 (E5M1,     NAMED(Direct),                           WRAP_BANK, SBC)
rOp16(E5M0,     NAMED(Direct),                           WRAP_BANK, SBC)
rOpM (E5Slow,   NAMED(DirectSlow),                       WRAP_BANK, SBC)

rOpE1(F5,       NAMED(DirectIndexedXE1),                 WRAP_BANK, SBC)
rOp8 (F5E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, SBC)
rOp16(F5E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, SBC)
rOpM (F5Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, SBC)

rOpE1(F2,       NAMED(DirectIndirectE1),                 WRAP_NONE, SBC)
rOp8 (F2E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, SBC)
rOp16(F2E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, SBC)
rOpM (F2Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, SBC)

rOpE1(E1,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, SBC)
rOp8 (E1E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, SBC)
rOp16(E1E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, SBC)
rOpM (E1Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, SBC)

rOpE1(F1,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, SBC)
rOp8 (F1E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, SBC)
rOp16(F1E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, SBC)
rOp8 (F1E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, SBC)
rOp16(F1E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, SBC)
rOpM (F1Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, SBC)

rOp8 (E7M1,     NAMED(DirectIndirectLong),               WRAP_NONE, SBC)
rOp16(E7M0,     NAMED(DirectIndirectLong),               WRAP_NONE, SBC)
rOpM (E7Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, SBC)

rOp8 (F7M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, SBC)
rOp16(F7M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, SBC)
rOpM (F7Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, SBC)

rOp8 (EDM1,     NAMED(Absolute),                         WRAP_NONE, SBC)
rOp16(EDM0,     NAMED(Absolute),                         WRAP_NONE, SBC)
rOpM (EDSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, SBC)

rOp8 (FDM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, SBC)
rOp16(FDM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, SBC)
rOp8 (FDM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, SBC)
rOp16(FDM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, SBC)
rOpM (FDSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, SBC)

rOp8 (F9M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, SBC)
rOp16(F9M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, SBC)
rOp8 (F9M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, SBC)
rOp16(F9M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, SBC)
rOpM (F9Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, SBC)

rOp8 (EFM1,     NAMED(AbsoluteLong),                     WRAP_NONE, SBC)
rOp16(EFM0,     NAMED(AbsoluteLong),                     WRAP_NONE, SBC)
rOpM (EFSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, SBC)

rOp8 (FFM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, SBC)
rOp16(FFM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, SBC)
rOpM (FFSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, SBC)

rOp8 (E3M1,     NAMED(StackRelative),                    WRAP_NONE, SBC)
rOp16(E3M0,     NAMED(StackRelative),                    WRAP_NONE, SBC)
rOpM (E3Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, SBC)

rOp8 (F3M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, SBC)
rOp16(F3M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, SBC)
rOpM (F3Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, SBC)

/* STA */
wOp8 (85M1,     NAMED(Direct),                           WRAP_BANK, STA)
wOp16(85M0,     NAMED(Direct),                           WRAP_BANK, STA)
wOpM (85Slow,   NAMED(DirectSlow),                       WRAP_BANK, STA)

wOpE1(95,       NAMED(DirectIndexedXE1),                 WRAP_BANK, STA)
wOp8 (95E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, STA)
wOp16(95E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, STA)
wOpM (95Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, STA)

wOpE1(92,       NAMED(DirectIndirectE1),                 WRAP_NONE, STA)
wOp8 (92E0M1,   NAMED(DirectIndirectE0),                 WRAP_NONE, STA)
wOp16(92E0M0,   NAMED(DirectIndirectE0),                 WRAP_NONE, STA)
wOpM (92Slow,   NAMED(DirectIndirectSlow),               WRAP_NONE, STA)

wOpE1(81,       NAMED(DirectIndexedIndirectE1),          WRAP_NONE, STA)
wOp8 (81E0M1,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, STA)
wOp16(81E0M0,   NAMED(DirectIndexedIndirectE0),          WRAP_NONE, STA)
wOpM (81Slow,   NAMED(DirectIndexedIndirectSlow),        WRAP_NONE, STA)

wOpE1(91,       NAMED(DirectIndirectIndexedE1),          WRAP_NONE, STA)
wOp8 (91E0M1X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, STA)
wOp16(91E0M0X1, NAMED(DirectIndirectIndexedE0X1),        WRAP_NONE, STA)
wOp8 (91E0M1X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, STA)
wOp16(91E0M0X0, NAMED(DirectIndirectIndexedE0X0),        WRAP_NONE, STA)
wOpM (91Slow,   NAMED(DirectIndirectIndexedSlow),        WRAP_NONE, STA)

wOp8 (87M1,     NAMED(DirectIndirectLong),               WRAP_NONE, STA)
wOp16(87M0,     NAMED(DirectIndirectLong),               WRAP_NONE, STA)
wOpM (87Slow,   NAMED(DirectIndirectLongSlow),           WRAP_NONE, STA)

wOp8 (97M1,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, STA)
wOp16(97M0,     NAMED(DirectIndirectIndexedLong),        WRAP_NONE, STA)
wOpM (97Slow,   NAMED(DirectIndirectIndexedLongSlow),    WRAP_NONE, STA)

wOp8 (8DM1,     NAMED(Absolute),                         WRAP_NONE, STA)
wOp16(8DM0,     NAMED(Absolute),                         WRAP_NONE, STA)
wOpM (8DSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, STA)

wOp8 (9DM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, STA)
wOp16(9DM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, STA)
wOp8 (9DM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, STA)
wOp16(9DM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, STA)
wOpM (9DSlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, STA)

wOp8 (99M1X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, STA)
wOp16(99M0X1,   NAMED(AbsoluteIndexedYX1),               WRAP_NONE, STA)
wOp8 (99M1X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, STA)
wOp16(99M0X0,   NAMED(AbsoluteIndexedYX0),               WRAP_NONE, STA)
wOpM (99Slow,   NAMED(AbsoluteIndexedYSlow),             WRAP_NONE, STA)

wOp8 (8FM1,     NAMED(AbsoluteLong),                     WRAP_NONE, STA)
wOp16(8FM0,     NAMED(AbsoluteLong),                     WRAP_NONE, STA)
wOpM (8FSlow,   NAMED(AbsoluteLongSlow),                 WRAP_NONE, STA)

wOp8 (9FM1,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, STA)
wOp16(9FM0,     NAMED(AbsoluteLongIndexedX),             WRAP_NONE, STA)
wOpM (9FSlow,   NAMED(AbsoluteLongIndexedXSlow),         WRAP_NONE, STA)

wOp8 (83M1,     NAMED(StackRelative),                    WRAP_NONE, STA)
wOp16(83M0,     NAMED(StackRelative),                    WRAP_NONE, STA)
wOpM (83Slow,   NAMED(StackRelativeSlow),                WRAP_NONE, STA)

wOp8 (93M1,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, STA)
wOp16(93M0,     NAMED(StackRelativeIndirectIndexed),     WRAP_NONE, STA)
wOpM (93Slow,   NAMED(StackRelativeIndirectIndexedSlow), WRAP_NONE, STA)

/* STX */
wOp8 (86X1,     NAMED(Direct),                           WRAP_BANK, STX)
wOp16(86X0,     NAMED(Direct),                           WRAP_BANK, STX)
wOpX (86Slow,   NAMED(DirectSlow),                       WRAP_BANK, STX)

wOpE1(96,       NAMED(DirectIndexedYE1),                 WRAP_BANK, STX)
wOp8 (96E0X1,   NAMED(DirectIndexedYE0),                 WRAP_BANK, STX)
wOp16(96E0X0,   NAMED(DirectIndexedYE0),                 WRAP_BANK, STX)
wOpX (96Slow,   NAMED(DirectIndexedYSlow),               WRAP_BANK, STX)

wOp8 (8EX1,     NAMED(Absolute),                         WRAP_BANK, STX)
wOp16(8EX0,     NAMED(Absolute),                         WRAP_BANK, STX)
wOpX (8ESlow,   NAMED(AbsoluteSlow),                     WRAP_BANK, STX)

/* STY */
wOp8 (84X1,     NAMED(Direct),                           WRAP_BANK, STY)
wOp16(84X0,     NAMED(Direct),                           WRAP_BANK, STY)
wOpX (84Slow,   NAMED(DirectSlow),                       WRAP_BANK, STY)

wOpE1(94,       NAMED(DirectIndexedXE1),                 WRAP_BANK, STY)
wOp8 (94E0X1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, STY)
wOp16(94E0X0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, STY)
wOpX (94Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, STY)

wOp8 (8CX1,     NAMED(Absolute),                         WRAP_BANK, STY)
wOp16(8CX0,     NAMED(Absolute),                         WRAP_BANK, STY)
wOpX (8CSlow,   NAMED(AbsoluteSlow),                     WRAP_BANK, STY)

/* STZ */
wOp8 (64M1,     NAMED(Direct),                           WRAP_BANK, STZ)
wOp16(64M0,     NAMED(Direct),                           WRAP_BANK, STZ)
wOpM (64Slow,   NAMED(DirectSlow),                       WRAP_BANK, STZ)

wOpE1(74,       NAMED(DirectIndexedXE1),                 WRAP_BANK, STZ)
wOp8 (74E0M1,   NAMED(DirectIndexedXE0),                 WRAP_BANK, STZ)
wOp16(74E0M0,   NAMED(DirectIndexedXE0),                 WRAP_BANK, STZ)
wOpM (74Slow,   NAMED(DirectIndexedXSlow),               WRAP_BANK, STZ)

wOp8 (9CM1,     NAMED(Absolute),                         WRAP_NONE, STZ)
wOp16(9CM0,     NAMED(Absolute),                         WRAP_NONE, STZ)
wOpM (9CSlow,   NAMED(AbsoluteSlow),                     WRAP_NONE, STZ)

wOp8 (9EM1X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, STZ)
wOp16(9EM0X1,   NAMED(AbsoluteIndexedXX1),               WRAP_NONE, STZ)
wOp8 (9EM1X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, STZ)
wOp16(9EM0X0,   NAMED(AbsoluteIndexedXX0),               WRAP_NONE, STZ)
wOpM (9ESlow,   NAMED(AbsoluteIndexedXSlow),             WRAP_NONE, STZ)

/* TRB */
mOp8 (14M1,     NAMED(Direct),                           WRAP_BANK, TRB)
mOp16(14M0,     NAMED(Direct),                           WRAP_BANK, TRB)
mOpM (14Slow,   NAMED(DirectSlow),                       WRAP_BANK, TRB)

mOp8 (1CM1,     NAMED(Absolute),                         WRAP_BANK, TRB)
mOp16(1CM0,     NAMED(Absolute),                         WRAP_BANK, TRB)
mOpM (1CSlow,   NAMED(AbsoluteSlow),                     WRAP_BANK, TRB)

/* TSB */
mOp8 (04M1,     NAMED(Direct),                           WRAP_BANK, TSB)
mOp16(04M0,     NAMED(Direct),                           WRAP_BANK, TSB)
mOpM (04Slow,   NAMED(DirectSlow),                       WRAP_BANK, TSB)

mOp8 (0CM1,     NAMED(Absolute),                         WRAP_BANK, TSB)
mOp16(0CM0,     NAMED(Absolute),                         WRAP_BANK, TSB)
mOpM (0CSlow,   NAMED(AbsoluteSlow),                     WRAP_BANK, TSB)

/* Branch Instructions */
bOps(10, !NAMED(CheckNegative)()) /* BPL */
bOps(30,  NAMED(CheckNegative)()) /* BMI */
bOps(50, !NAMED(CheckOverflow)()) /* BVC */
bOps(70,  NAMED(CheckOverflow)()) /* BVS */
bOps(80,  true)                   /* BRA */
bOps(90, !NAMED(CheckCarry)())    /* BCC */
bOps(B0,  NAMED(CheckCarry)())    /* BCS */
bOps(D0, !NAMED(CheckZero)())     /* BNE */
bOps(F0,  NAMED(CheckZero)())     /* BEQ */

/* BRL */
static void NAMED(Op82)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + NAMED(RelativeLong)(JUMP));
	NAMED(AddCycles)(ONE_CYCLE);
}

static void NAMED(Op82Slow)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + NAMED(RelativeLongSlow)(JUMP));
	NAMED(AddCycles)(ONE_CYCLE);
}

/* Flag Instructions */
static void NAMED(Op18)(void) /* CLC */
{
	NAMED(ClearCarry)();
	NAMED(AddCycles)(ONE_CYCLE);
}

static void NAMED(Op38)(void) /* SEC */
{
	NAMED(SetCarry)();
	NAMED(AddCycles)(ONE_CYCLE);
}

static void NAMED(OpD8)(void) /* CLD */
{
	NAMED(ClearDecimal)();
	NAMED(AddCycles)(ONE_CYCLE);
}

static void NAMED(OpF8)(void) /* SED */
{
	NAMED(SetDecimal)();
	NAMED(AddCycles)(ONE_CYCLE);
}

static void NAMED(Op58)(void) /* CLI */
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ClearIRQ)();
	NAMED(Op58Extra)();
}

static void NAMED(Op78)(void) /* SEI */
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(SetIRQ)();
}

static void NAMED(OpB8)(void) /* CLV */
{
	NAMED(ClearOverflow)();
	NAMED(AddCycles)(ONE_CYCLE);
}

/* DEX/DEY */
static void NAMED(OpCAX1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.XL--;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpCAX0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.X.W--;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpCASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL--;
		NAMED(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W--;
		NAMED(SetZN16)(NAME.Registers.X.W);
	}
}

static void NAMED(Op88X1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.YL--;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(Op88X0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.Y.W--;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(Op88Slow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.YL--;
		NAMED(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W--;
		NAMED(SetZN16)(NAME.Registers.Y.W);
	}
}

/* INX/INY */
static void NAMED(OpE8X1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.XL++;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpE8X0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.X.W++;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpE8Slow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL++;
		NAMED(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W++;
		NAMED(SetZN16)(NAME.Registers.X.W);
	}
}

static void NAMED(OpC8X1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.YL++;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(OpC8X0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();
	NAME.Registers.Y.W++;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(OpC8Slow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(ResetWait)();

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.YL++;
		NAMED(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W++;
		NAMED(SetZN16)(NAME.Registers.Y.W);
	}
}

static void NAMED(OpEA)(void) /* NOP */
{
	NAMED(AddCycles)(ONE_CYCLE);
}

/* PUSH Instructions */
/* PEA */
static void NAMED(OpF4E1)(void)
{
	/* Note: PEA is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t val = (uint16_t) NAMED(Absolute)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;
	NAME.Registers.SH = 1;
}

static void NAMED(OpF4E0)(void)
{
	uint16_t val = (uint16_t) NAMED(Absolute)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;
}

static void NAMED(OpF4Slow)(void)
{
	uint16_t val = (uint16_t) NAMED(AbsoluteSlow)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PEI */
static void NAMED(OpD4E1)(void)
{
	/* Note: PEI is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t val = (uint16_t) NAMED(DirectIndirectE1)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;
	NAME.Registers.SH = 1;
}

static void NAMED(OpD4E0)(void)
{
	uint16_t val = (uint16_t) NAMED(DirectIndirectE0)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;
}

static void NAMED(OpD4Slow)(void)
{
	uint16_t val = (uint16_t) NAMED(DirectIndirectSlow)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PER */
static void NAMED(Op62E1)(void)
{
	/* Note: PER is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t val = (uint16_t) NAMED(RelativeLong)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;
	NAME.Registers.SH = 1;
}

static void NAMED(Op62E0)(void)
{
	uint16_t val = (uint16_t) NAMED(RelativeLong)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;
}

static void NAMED(Op62Slow)(void)
{
	uint16_t val = (uint16_t) NAMED(RelativeLongSlow)(NONE);
	NAMED(PushW)(val);
	NAME.OpenBus = val & 0xff;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PHA */
static void NAMED(Op48E1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushBE)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op48E0M1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op48E0M0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushW)(NAME.Registers.A.W);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op48Slow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(PushBE)(NAME.Registers.AL);
	else if (NAMED(CheckMemory)())
		NAMED(PushB)(NAME.Registers.AL);
	else
		NAMED(PushW)(NAME.Registers.A.W);

	NAME.OpenBus = NAME.Registers.AL;
}

/* PHB */
static void NAMED(Op8BE1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushBE)(NAME.Registers.DB);
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(Op8BE0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.DB);
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(Op8BSlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(PushBE)(NAME.Registers.DB);
	else
		NAMED(PushB)(NAME.Registers.DB);

	NAME.OpenBus = NAME.Registers.DB;
}

/* PHD */
static void NAMED(Op0BE1)(void)
{
	/* Note: PHD is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;
	NAME.Registers.SH = 1;
}

static void NAMED(Op0BE0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;
}

static void NAMED(Op0BSlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PHK */
static void NAMED(Op4BE1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushBE)(NAME.Registers.PB);
	NAME.OpenBus = NAME.Registers.PB;
}

static void NAMED(Op4BE0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.PB);
	NAME.OpenBus = NAME.Registers.PB;
}

static void NAMED(Op4BSlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(PushBE)(NAME.Registers.PB);
	else
		NAMED(PushB)(NAME.Registers.PB);

	NAME.OpenBus = NAME.Registers.PB;
}

/* PHP */
static void NAMED(Op08E1)(void)
{
	NAMED(PackStatus)();
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushBE)(NAME.Registers.PL);
	NAME.OpenBus = NAME.Registers.PL;
}

static void NAMED(Op08E0)(void)
{
	NAMED(PackStatus)();
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.PL);
	NAME.OpenBus = NAME.Registers.PL;
}

static void NAMED(Op08Slow)(void)
{
	NAMED(PackStatus)();
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(PushBE)(NAME.Registers.PL);
	else
		NAMED(PushB)(NAME.Registers.PL);

	NAME.OpenBus = NAME.Registers.PL;
}

/* PHX */
static void NAMED(OpDAE1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushBE)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpDAE0X1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpDAE0X0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushW)(NAME.Registers.X.W);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpDASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(PushBE)(NAME.Registers.XL);
	else if (NAMED(CheckIndex)())
		NAMED(PushB)(NAME.Registers.XL);
	else
		NAMED(PushW)(NAME.Registers.X.W);

	NAME.OpenBus = NAME.Registers.XL;
}

/* PHY */
static void NAMED(Op5AE1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushBE)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op5AE0X1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op5AE0X0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushW)(NAME.Registers.Y.W);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op5ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(PushBE)(NAME.Registers.YL);
	else if (NAMED(CheckIndex)())
		NAMED(PushB)(NAME.Registers.YL);
	else
		NAMED(PushW)(NAME.Registers.Y.W);

	NAME.OpenBus = NAME.Registers.YL;
}

/* PULL Instructions */
/* PLA */
static void NAMED(Op68E1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.AL = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op68E0M1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.AL = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op68E0M0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.A.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.A.W);
	NAME.OpenBus = NAME.Registers.AH;
}

static void NAMED(Op68Slow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);

	if (NAMED(CheckEmulation)())
	{
		NAME.Registers.AL = NAMED(PullBE)();
		NAMED(SetZN8)(NAME.Registers.AL);
		NAME.OpenBus = NAME.Registers.AL;
	}
	else if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL = NAMED(PullB)();
		NAMED(SetZN8)(NAME.Registers.AL);
		NAME.OpenBus = NAME.Registers.AL;
	}
	else
	{
		NAME.Registers.A.W = NAMED(PullW)();
		NAMED(SetZN16)(NAME.Registers.A.W);
		NAME.OpenBus = NAME.Registers.AH;
	}
}

/* PLB */
static void NAMED(OpABE1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.DB = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(OpABE0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.DB = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(OpABSlow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.DB = (NAMED(CheckEmulation)() ? NAMED(PullBE)() : NAMED(PullB)());
	NAMED(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

/* PLD */
static void NAMED(Op2BE1)(void)
{
	/* Note: PLD is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.D.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;
	NAME.Registers.SH = 1;
}

static void NAMED(Op2BE0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.D.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;
}

static void NAMED(Op2BSlow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.D.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PLP */
static void NAMED(Op28E1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.PL = NAMED(PullBE)();
	NAME.OpenBus = NAME.Registers.PL;
	NAMED(SetFlags)(MEMORY | INDEX);
	NAMED(UnpackStatus)();
	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(Op28E0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.PL = NAMED(PullB)();
	NAME.OpenBus = NAME.Registers.PL;
	NAMED(UnpackStatus)();

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(Op28Slow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);

	if (NAMED(CheckEmulation)())
	{
		NAME.Registers.PL = NAMED(PullBE)();
		NAME.OpenBus = NAME.Registers.PL;
		NAMED(SetFlags)(MEMORY | INDEX);
	}
	else
	{
		NAME.Registers.PL = NAMED(PullB)();
		NAME.OpenBus = NAME.Registers.PL;
	}

	NAMED(UnpackStatus)();

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

/* PLX */
static void NAMED(OpFAE1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.XL = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpFAE0X1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.XL = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpFAE0X0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.X.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.X.W);
	NAME.OpenBus = NAME.Registers.XH;
}

static void NAMED(OpFASlow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);

	if (NAMED(CheckEmulation)())
	{
		NAME.Registers.XL = NAMED(PullBE)();
		NAMED(SetZN8)(NAME.Registers.XL);
		NAME.OpenBus = NAME.Registers.XL;
	}
	else if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL = NAMED(PullB)();
		NAMED(SetZN8)(NAME.Registers.XL);
		NAME.OpenBus = NAME.Registers.XL;
	}
	else
	{
		NAME.Registers.X.W = NAMED(PullW)();
		NAMED(SetZN16)(NAME.Registers.X.W);
		NAME.OpenBus = NAME.Registers.XH;
	}
}

/* PLY */
static void NAMED(Op7AE1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.YL = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op7AE0X1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.YL = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op7AE0X0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.Y.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.Y.W);
	NAME.OpenBus = NAME.Registers.YH;
}

static void NAMED(Op7ASlow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);

	if (NAMED(CheckEmulation)())
	{
		NAME.Registers.YL = NAMED(PullBE)();
		NAMED(SetZN8)(NAME.Registers.YL);
		NAME.OpenBus = NAME.Registers.YL;
	}
	else if (NAMED(CheckIndex)())
	{
		NAME.Registers.YL = NAMED(PullB)();
		NAMED(SetZN8)(NAME.Registers.YL);
		NAME.OpenBus = NAME.Registers.YL;
	}
	else
	{
		NAME.Registers.Y.W = NAMED(PullW)();
		NAMED(SetZN16)(NAME.Registers.Y.W);
		NAME.OpenBus = NAME.Registers.YH;
	}
}

/* Transfer Instructions */
/* TAX */
static void NAMED(OpAAX1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.XL = NAME.Registers.AL;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpAAX0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.X.W = NAME.Registers.A.W;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpAASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL = NAME.Registers.AL;
		NAMED(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = NAME.Registers.A.W;
		NAMED(SetZN16)(NAME.Registers.X.W);
	}
}

/* TAY */
static void NAMED(OpA8X1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.YL = NAME.Registers.AL;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(OpA8X0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.Y.W = NAME.Registers.A.W;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(OpA8Slow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.YL = NAME.Registers.AL;
		NAMED(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W = NAME.Registers.A.W;
		NAMED(SetZN16)(NAME.Registers.Y.W);
	}
}

static void NAMED(Op5B)(void) /* TCD */
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.D.W = NAME.Registers.A.W;
	NAMED(SetZN16)(NAME.Registers.D.W);
}

static void NAMED(Op1B)(void) /* TCS */
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.S.W = NAME.Registers.A.W;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

static void NAMED(Op7B)(void) /* TDC */
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.A.W = NAME.Registers.D.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op3B)(void) /* TSC */
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.A.W = NAME.Registers.S.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

/* TSX */
static void NAMED(OpBAX1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.XL = NAME.Registers.SL;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpBAX0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.X.W = NAME.Registers.S.W;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpBASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL = NAME.Registers.SL;
		NAMED(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = NAME.Registers.S.W;
		NAMED(SetZN16)(NAME.Registers.X.W);
	}
}

/* TXA */
static void NAMED(Op8AM1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.AL = NAME.Registers.XL;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op8AM0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.A.W = NAME.Registers.X.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op8ASlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL = NAME.Registers.XL;
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W = NAME.Registers.X.W;
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

static void NAMED(Op9A)(void) /* TXS */
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.S.W = NAME.Registers.X.W;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* TXY */
static void NAMED(Op9BX1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.YL = NAME.Registers.XL;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(Op9BX0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.Y.W = NAME.Registers.X.W;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(Op9BSlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.YL = NAME.Registers.XL;
		NAMED(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W = NAME.Registers.X.W;
		NAMED(SetZN16)(NAME.Registers.Y.W);
	}
}

/* TYA */
static void NAMED(Op98M1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.AL = NAME.Registers.YL;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op98M0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.A.W = NAME.Registers.Y.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op98Slow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckMemory)())
	{
		NAME.Registers.AL = NAME.Registers.YL;
		NAMED(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W = NAME.Registers.Y.W;
		NAMED(SetZN16)(NAME.Registers.A.W);
	}
}

/* TYX */
static void NAMED(OpBBX1)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.XL = NAME.Registers.YL;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpBBX0)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.X.W = NAME.Registers.Y.W;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpBBSlow)(void)
{
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL = NAME.Registers.YL;
		NAMED(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = NAME.Registers.Y.W;
		NAMED(SetZN16)(NAME.Registers.X.W);
	}
}

static void NAMED(OpFB)(void) /* XCE */
{
	uint8_t A1, A2;
	NAMED(AddCycles)(ONE_CYCLE);
	A1 = NAME.Carry;
	A2 = NAME.Registers.PH;
	NAME.Carry = !!(A2 & 1);
	NAME.Registers.PH = A1;

	if (NAMED(CheckEmulation)())
	{
		NAMED(SetFlags)(MEMORY | INDEX);
		NAME.Registers.SH = 1;
	}

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(Op00)(void) /* BRK */
{
	bool emulation;
	uint16_t addr;
	NAMED(AddCycles)(CPUExtra.MemSpeed);
	emulation = NAMED(CheckEmulation)();

	if (emulation)
	{
		NAMED(PushWE)(NAME.Registers.PCw + 1);
		NAMED(PackStatus)();
		NAMED(PushBE)(NAME.Registers.PL);
	}
	else
	{
		NAMED(PushB)(NAME.Registers.PB);
		NAMED(PushW)(NAME.Registers.PCw + 1);
		NAMED(PackStatus)();
		NAMED(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	NAMED(ClearDecimal)();
	NAMED(SetIRQ)();
	addr = NAMED(GetWord)(emulation ? 0xFFFE : 0xFFE6, WRAP_NONE);
	NAMED(SetPCBase)(addr);
	NAME.OpenBus = addr >> 8;
}

static void NAMED(OpcodeIRQ)(void) /* IRQ */
{
	bool emulation;
	NAMED(AddCycles)(CPUExtra.MemSpeed + ONE_CYCLE); /* IRQ and NMI do an opcode fetch as their first "IO" cycle. */
	emulation = NAMED(CheckEmulation)();

	if (emulation)
	{
		NAMED(PushWE)(NAME.Registers.PCw);
		NAMED(PackStatus)();
		NAMED(PushBE)(NAME.Registers.PL);
	}
	else
	{
		NAMED(PushB)(NAME.Registers.PB);
		NAMED(PushW)(NAME.Registers.PCw);
		NAMED(PackStatus)();
		NAMED(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	NAMED(ClearDecimal)();
	NAMED(SetIRQ)();
	NAMED(OpcodeIRQExtra)(emulation);
}

static void NAMED(OpcodeNMI)(void) /* NMI */
{
	bool emulation;
	NAMED(AddCycles)(CPUExtra.MemSpeed + ONE_CYCLE); /* IRQ and NMI do an opcode fetch as their first "IO" cycle. */
	emulation = NAMED(CheckEmulation)();

	if (emulation)
	{
		NAMED(PushWE)(NAME.Registers.PCw);
		NAMED(PackStatus)();
		NAMED(PushBE)(NAME.Registers.PL);
	}
	else
	{
		NAMED(PushB)(NAME.Registers.PB);
		NAMED(PushW)(NAME.Registers.PCw);
		NAMED(PackStatus)();
		NAMED(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	NAMED(ClearDecimal)();
	NAMED(SetIRQ)();
	NAMED(OpcodeNMIExtra)(emulation);
}

static void NAMED(Op02)(void) /* COP */
{
	bool emulation;
	uint16_t addr;
	NAMED(AddCycles)(CPUExtra.MemSpeed);
	emulation = NAMED(CheckEmulation)();

	if (emulation)
	{
		NAMED(PushWE)(NAME.Registers.PCw + 1);
		NAMED(PackStatus)();
		NAMED(PushBE)(NAME.Registers.PL);
	}
	else
	{
		NAMED(PushB)(NAME.Registers.PB);
		NAMED(PushW)(NAME.Registers.PCw + 1);
		NAMED(PackStatus)();
		NAMED(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	NAMED(ClearDecimal)();
	NAMED(SetIRQ)();
	addr = NAMED(GetWord)(emulation ? 0xFFF4 : 0xFFE4, WRAP_NONE);
	NAMED(SetPCBase)(addr);
	NAME.OpenBus = addr >> 8;
}

/* JML */
static void NAMED(OpDC)(void)
{
	NAMED(SetPCBase)(NAMED(AbsoluteIndirectLong)(JUMP));
}

static void NAMED(OpDCSlow)(void)
{
	NAMED(SetPCBase)(NAMED(AbsoluteIndirectLongSlow)(JUMP));
}

static void NAMED(Op5C)(void)
{
	NAMED(SetPCBase)(NAMED(AbsoluteLong)(JUMP));
}

static void NAMED(Op5CSlow)(void)
{
	NAMED(SetPCBase)(NAMED(AbsoluteLongSlow)(JUMP));
}

/* JMP */
static void NAMED(Op4C)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + ((uint16_t) NAMED(Absolute)(JUMP)));
	NAMED(Op4CExtra)();
}

static void NAMED(Op4CSlow)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + ((uint16_t) NAMED(AbsoluteSlow)(JUMP)));
	NAMED(Op4CExtra)();
}

static void NAMED(Op6C)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + ((uint16_t) NAMED(AbsoluteIndirect)(JUMP)));
}

static void NAMED(Op6CSlow)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + ((uint16_t) NAMED(AbsoluteIndirectSlow)(JUMP)));
}

static void NAMED(Op7C)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + ((uint16_t) NAMED(AbsoluteIndexedIndirect)(JUMP)));
}

static void NAMED(Op7CSlow)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + ((uint16_t) NAMED(AbsoluteIndexedIndirectSlow)(JUMP)));
}

/* JSL/RTL */
static void NAMED(Op22E1)(void)
{
	/* Note: JSL is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint32_t addr = NAMED(AbsoluteLong)(JSR);
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.PB);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAME.Registers.SH = 1;
	NAMED(SetPCBase)(addr);
}

static void NAMED(Op22E0)(void)
{
	uint32_t addr = NAMED(AbsoluteLong)(JSR);
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.PB);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAMED(SetPCBase)(addr);
}

static void NAMED(Op22Slow)(void)
{
	uint32_t addr = NAMED(AbsoluteLongSlow)(JSR);
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushB)(NAME.Registers.PB);
	NAMED(PushW)(NAME.Registers.PCw - 1);

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;

	NAMED(SetPCBase)(addr);
}

static void NAMED(Op6BE1)(void)
{
	/* Note: RTL is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.PCw = NAMED(PullW)();
	NAME.Registers.PB = NAMED(PullB)();
	NAME.Registers.SH = 1;
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op6BE0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.PCw = NAMED(PullW)();
	NAME.Registers.PB = NAMED(PullB)();
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op6BSlow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.PCw = NAMED(PullW)();
	NAME.Registers.PB = NAMED(PullB)();

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;

	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

/* JSR/RTS */
static void NAMED(Op20E1)(void)
{
	uint16_t addr = NAMED(Absolute)(JSR);
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushWE)(NAME.Registers.PCw - 1);
	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

static void NAMED(Op20E0)(void)
{
	uint16_t addr = NAMED(Absolute)(JSR);
	NAMED(AddCycles)(ONE_CYCLE);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

static void NAMED(Op20Slow)(void)
{
	uint16_t addr = NAMED(AbsoluteSlow)(JSR);
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(PushWE)(NAME.Registers.PCw - 1);
	else
		NAMED(PushW)(NAME.Registers.PCw - 1);

	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

/* JSR (a,X) */
static void NAMED(OpFCE1)(void)
{
	/* Note: JSR (a,X) is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t addr = NAMED(AbsoluteIndexedIndirect)(JSR);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAME.Registers.SH = 1;
	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

static void NAMED(OpFCE0)(void)
{
	uint16_t addr = NAMED(AbsoluteIndexedIndirect)(JSR);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

static void NAMED(OpFCSlow)(void)
{
	uint16_t addr = NAMED(AbsoluteIndexedIndirectSlow)(JSR);
	NAMED(PushW)(NAME.Registers.PCw - 1);

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;

	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

static void NAMED(Op60E1)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.PCw = NAMED(PullWE)();
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op60E0)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);
	NAME.Registers.PCw = NAMED(PullW)();
	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op60Slow)(void)
{
	NAMED(AddCycles)(TWO_CYCLES);

	if (NAMED(CheckEmulation)())
		NAME.Registers.PCw = NAMED(PullWE)();
	else
		NAME.Registers.PCw = NAMED(PullW)();

	NAMED(AddCycles)(ONE_CYCLE);
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

/* MVN/MVP */
static void NAMED(Op54X1)(void)
{
	uint32_t SrcBank;
	NAME.Registers.DB = NAMED(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = NAMED(Immediate8)(NONE);
	NAME.OpenBus = NAMED(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	NAMED(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.XL++;
	NAME.Registers.YL++;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	NAMED(AddCycles)(TWO_CYCLES);
}

static void NAMED(Op54X0)(void)
{
	uint32_t SrcBank;
	NAME.Registers.DB = NAMED(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = NAMED(Immediate8)(NONE);
	NAME.OpenBus = NAMED(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	NAMED(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.X.W++;
	NAME.Registers.Y.W++;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	NAMED(AddCycles)(TWO_CYCLES);
}

static void NAMED(Op54Slow)(void)
{
	uint32_t SrcBank;
	NAME.OpenBus = NAME.Registers.DB = NAMED(Immediate8Slow)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = NAMED(Immediate8Slow)(NONE);
	NAME.OpenBus = NAMED(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	NAMED(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL++;
		NAME.Registers.YL++;
	}
	else
	{
		NAME.Registers.X.W++;
		NAME.Registers.Y.W++;
	}

	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	NAMED(AddCycles)(TWO_CYCLES);
}

static void NAMED(Op44X1)(void)
{
	uint32_t SrcBank;
	NAME.Registers.DB = NAMED(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = NAMED(Immediate8)(NONE);
	NAME.OpenBus = NAMED(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	NAMED(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.XL--;
	NAME.Registers.YL--;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	NAMED(AddCycles)(TWO_CYCLES);
}

static void NAMED(Op44X0)(void)
{
	uint32_t SrcBank;
	NAME.Registers.DB = NAMED(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = NAMED(Immediate8)(NONE);
	NAME.OpenBus = NAMED(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	NAMED(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.X.W--;
	NAME.Registers.Y.W--;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	NAMED(AddCycles)(TWO_CYCLES);
}

static void NAMED(Op44Slow)(void)
{
	uint32_t SrcBank;
	NAME.OpenBus = NAME.Registers.DB = NAMED(Immediate8Slow)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = NAMED(Immediate8Slow)(NONE);
	NAME.OpenBus = NAMED(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	NAMED(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XL--;
		NAME.Registers.YL--;
	}
	else
	{
		NAME.Registers.X.W--;
		NAME.Registers.Y.W--;
	}

	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	NAMED(AddCycles)(TWO_CYCLES);
}

/* REP/SEP */
static void NAMED(OpC2)(void)
{
	uint8_t Work8 = ~NAMED(Immediate8)(READ);
	NAME.Registers.PL &= Work8;
	NAME.Carry = !!(NAME.Carry & Work8);
	NAME.Overflow = !!(NAME.Overflow & (Work8 >> 6));
	NAME.Negative &= Work8;
	NAME.Zero = (NAME.Zero | (~Work8 & ZERO));
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(OpC2Slow)(void)
{
	uint8_t Work8 = ~NAMED(Immediate8Slow)(READ);
	NAME.Registers.PL &= Work8;
	NAME.Carry = !!(NAME.Carry & Work8);
	NAME.Overflow = !!(NAME.Overflow & (Work8 >> 6));
	NAME.Negative &= Work8;
	NAME.Zero = (NAME.Zero | (~Work8 & ZERO));
	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(OpE2)(void)
{
	uint8_t Work8 = NAMED(Immediate8)(READ);
	NAME.Registers.PL |= Work8;
	NAME.Carry = !!(NAME.Carry | (Work8 & 1));
	NAME.Overflow = !!(NAME.Overflow | ((Work8 >> 6) & 1));
	NAME.Negative |= Work8;

	if (Work8 & ZERO)
		NAME.Zero = 0;

	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(OpE2Slow)(void)
{
	uint8_t Work8 = NAMED(Immediate8Slow)(READ);
	NAME.Registers.PL |= Work8;
	NAME.Carry = !!(NAME.Carry | (Work8 & 1));
	NAME.Overflow = !!(NAME.Overflow | ((Work8 >> 6) & 1));
	NAME.Negative |= Work8;

	if (Work8 & ZERO)
		NAME.Zero = 0;

	NAMED(AddCycles)(ONE_CYCLE);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(OpEB)(void) /* XBA */
{
	uint8_t Work8 = NAME.Registers.AL;
	NAME.Registers.AL = NAME.Registers.AH;
	NAME.Registers.AH = Work8;
	NAMED(SetZN8)(NAME.Registers.AL);
	NAMED(AddCycles)(TWO_CYCLES);
}

static void NAMED(Op40Slow)(void) /* RTI */
{
	NAMED(AddCycles)(TWO_CYCLES);

	if (!NAMED(CheckEmulation)())
	{
		NAME.Registers.PL = NAMED(PullB)();
		NAMED(UnpackStatus)();
		NAME.Registers.PCw = NAMED(PullW)();
		NAME.Registers.PB = NAMED(PullB)();
		NAME.OpenBus = NAME.Registers.PB;
		NAME.ShiftedPB = NAME.Registers.PB << 16;
	}
	else
	{
		NAME.Registers.PL = NAMED(PullBE)();
		NAMED(UnpackStatus)();
		NAME.Registers.PCw = NAMED(PullWE)();
		NAME.OpenBus = NAME.Registers.PCh;
		NAMED(SetFlags)(MEMORY | INDEX);
	}

	NAMED(SetPCBase)(NAME.Registers.PBPC);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	NAME.ModeChanged = true;
	NAMED(FixCycles)();
}

static void NAMED(OpCB)(void) /* WAI */
{
	NAME.WaitingForInterrupt = true;
	NAME.Registers.PCw--;
	NAMED(OpCBExtra)();
}

static void NAMED(OpDB)(void) /* STP */
{
	NAME.Registers.PCw--;
}

static void NAMED(Op42)(void) /* WDM */
{
	(void) NAMED(GetWord)(NAME.Registers.PBPC, WRAP_NONE);
	NAME.Registers.PCw++;
}

SCPU                    NAME;
CONCAT(S, NAMED(Extra)) NAMED(Extra);

/* Opcode Table Definitions */
#define DISPATCH_OPCODE_GEN(O00, O01, O02, O03, O04, O05, O06, O07, O08, O09, O0A, O0B, O0C, O0D, O0E, O0F,                             \
                            O10, O11, O12, O13, O14, O15, O16, O17, O18, O19, O1A, O1B, O1C, O1D, O1E, O1F,                             \
                            O20, O21, O22, O23, O24, O25, O26, O27, O28, O29, O2A, O2B, O2C, O2D, O2E, O2F,                             \
                            O30, O31, O32, O33, O34, O35, O36, O37, O38, O39, O3A, O3B, O3C, O3D, O3E, O3F,                             \
                            O40, O41, O42, O43, O44, O45, O46, O47, O48, O49, O4A, O4B, O4C, O4D, O4E, O4F,                             \
                            O50, O51, O52, O53, O54, O55, O56, O57, O58, O59, O5A, O5B, O5C, O5D, O5E, O5F,                             \
                            O60, O61, O62, O63, O64, O65, O66, O67, O68, O69, O6A, O6B, O6C, O6D, O6E, O6F,                             \
                            O70, O71, O72, O73, O74, O75, O76, O77, O78, O79, O7A, O7B, O7C, O7D, O7E, O7F,                             \
                            O80, O81, O82, O83, O84, O85, O86, O87, O88, O89, O8A, O8B, O8C, O8D, O8E, O8F,                             \
                            O90, O91, O92, O93, O94, O95, O96, O97, O98, O99, O9A, O9B, O9C, O9D, O9E, O9F,                             \
                            OA0, OA1, OA2, OA3, OA4, OA5, OA6, OA7, OA8, OA9, OAA, OAB, OAC, OAD, OAE, OAF,                             \
                            OB0, OB1, OB2, OB3, OB4, OB5, OB6, OB7, OB8, OB9, OBA, OBB, OBC, OBD, OBE, OBF,                             \
                            OC0, OC1, OC2, OC3, OC4, OC5, OC6, OC7, OC8, OC9, OCA, OCB, OCC, OCD, OCE, OCF,                             \
                            OD0, OD1, OD2, OD3, OD4, OD5, OD6, OD7, OD8, OD9, ODA, ODB, ODC, ODD, ODE, ODF,                             \
                            OE0, OE1, OE2, OE3, OE4, OE5, OE6, OE7, OE8, OE9, OEA, OEB, OEC, OED, OEE, OEF,                             \
                            OF0, OF1, OF2, OF3, OF4, OF5, OF6, OF7, OF8, OF9, OFA, OFB, OFC, OFD, OFE, OFF)                             \
	switch (op)                                                                                                                         \
	{                                                                                                                                   \
		case 0x00: NAMED(O00)(); break; case 0x01: NAMED(O01)(); break; case 0x02: NAMED(O02)(); break; case 0x03: NAMED(O03)(); break; \
		case 0x04: NAMED(O04)(); break; case 0x05: NAMED(O05)(); break; case 0x06: NAMED(O06)(); break; case 0x07: NAMED(O07)(); break; \
		case 0x08: NAMED(O08)(); break; case 0x09: NAMED(O09)(); break; case 0x0a: NAMED(O0A)(); break; case 0x0b: NAMED(O0B)(); break; \
		case 0x0c: NAMED(O0C)(); break; case 0x0d: NAMED(O0D)(); break; case 0x0e: NAMED(O0E)(); break; case 0x0f: NAMED(O0F)(); break; \
		case 0x10: NAMED(O10)(); break; case 0x11: NAMED(O11)(); break; case 0x12: NAMED(O12)(); break; case 0x13: NAMED(O13)(); break; \
		case 0x14: NAMED(O14)(); break; case 0x15: NAMED(O15)(); break; case 0x16: NAMED(O16)(); break; case 0x17: NAMED(O17)(); break; \
		case 0x18: NAMED(O18)(); break; case 0x19: NAMED(O19)(); break; case 0x1a: NAMED(O1A)(); break; case 0x1b: NAMED(O1B)(); break; \
		case 0x1c: NAMED(O1C)(); break; case 0x1d: NAMED(O1D)(); break; case 0x1e: NAMED(O1E)(); break; case 0x1f: NAMED(O1F)(); break; \
		case 0x20: NAMED(O20)(); break; case 0x21: NAMED(O21)(); break; case 0x22: NAMED(O22)(); break; case 0x23: NAMED(O23)(); break; \
		case 0x24: NAMED(O24)(); break; case 0x25: NAMED(O25)(); break; case 0x26: NAMED(O26)(); break; case 0x27: NAMED(O27)(); break; \
		case 0x28: NAMED(O28)(); break; case 0x29: NAMED(O29)(); break; case 0x2a: NAMED(O2A)(); break; case 0x2b: NAMED(O2B)(); break; \
		case 0x2c: NAMED(O2C)(); break; case 0x2d: NAMED(O2D)(); break; case 0x2e: NAMED(O2E)(); break; case 0x2f: NAMED(O2F)(); break; \
		case 0x30: NAMED(O30)(); break; case 0x31: NAMED(O31)(); break; case 0x32: NAMED(O32)(); break; case 0x33: NAMED(O33)(); break; \
		case 0x34: NAMED(O34)(); break; case 0x35: NAMED(O35)(); break; case 0x36: NAMED(O36)(); break; case 0x37: NAMED(O37)(); break; \
		case 0x38: NAMED(O38)(); break; case 0x39: NAMED(O39)(); break; case 0x3a: NAMED(O3A)(); break; case 0x3b: NAMED(O3B)(); break; \
		case 0x3c: NAMED(O3C)(); break; case 0x3d: NAMED(O3D)(); break; case 0x3e: NAMED(O3E)(); break; case 0x3f: NAMED(O3F)(); break; \
		case 0x40: NAMED(O40)(); break; case 0x41: NAMED(O41)(); break; case 0x42: NAMED(O42)(); break; case 0x43: NAMED(O43)(); break; \
		case 0x44: NAMED(O44)(); break; case 0x45: NAMED(O45)(); break; case 0x46: NAMED(O46)(); break; case 0x47: NAMED(O47)(); break; \
		case 0x48: NAMED(O48)(); break; case 0x49: NAMED(O49)(); break; case 0x4a: NAMED(O4A)(); break; case 0x4b: NAMED(O4B)(); break; \
		case 0x4c: NAMED(O4C)(); break; case 0x4d: NAMED(O4D)(); break; case 0x4e: NAMED(O4E)(); break; case 0x4f: NAMED(O4F)(); break; \
		case 0x50: NAMED(O50)(); break; case 0x51: NAMED(O51)(); break; case 0x52: NAMED(O52)(); break; case 0x53: NAMED(O53)(); break; \
		case 0x54: NAMED(O54)(); break; case 0x55: NAMED(O55)(); break; case 0x56: NAMED(O56)(); break; case 0x57: NAMED(O57)(); break; \
		case 0x58: NAMED(O58)(); break; case 0x59: NAMED(O59)(); break; case 0x5a: NAMED(O5A)(); break; case 0x5b: NAMED(O5B)(); break; \
		case 0x5c: NAMED(O5C)(); break; case 0x5d: NAMED(O5D)(); break; case 0x5e: NAMED(O5E)(); break; case 0x5f: NAMED(O5F)(); break; \
		case 0x60: NAMED(O60)(); break; case 0x61: NAMED(O61)(); break; case 0x62: NAMED(O62)(); break; case 0x63: NAMED(O63)(); break; \
		case 0x64: NAMED(O64)(); break; case 0x65: NAMED(O65)(); break; case 0x66: NAMED(O66)(); break; case 0x67: NAMED(O67)(); break; \
		case 0x68: NAMED(O68)(); break; case 0x69: NAMED(O69)(); break; case 0x6a: NAMED(O6A)(); break; case 0x6b: NAMED(O6B)(); break; \
		case 0x6c: NAMED(O6C)(); break; case 0x6d: NAMED(O6D)(); break; case 0x6e: NAMED(O6E)(); break; case 0x6f: NAMED(O6F)(); break; \
		case 0x70: NAMED(O70)(); break; case 0x71: NAMED(O71)(); break; case 0x72: NAMED(O72)(); break; case 0x73: NAMED(O73)(); break; \
		case 0x74: NAMED(O74)(); break; case 0x75: NAMED(O75)(); break; case 0x76: NAMED(O76)(); break; case 0x77: NAMED(O77)(); break; \
		case 0x78: NAMED(O78)(); break; case 0x79: NAMED(O79)(); break; case 0x7a: NAMED(O7A)(); break; case 0x7b: NAMED(O7B)(); break; \
		case 0x7c: NAMED(O7C)(); break; case 0x7d: NAMED(O7D)(); break; case 0x7e: NAMED(O7E)(); break; case 0x7f: NAMED(O7F)(); break; \
		case 0x80: NAMED(O80)(); break; case 0x81: NAMED(O81)(); break; case 0x82: NAMED(O82)(); break; case 0x83: NAMED(O83)(); break; \
		case 0x84: NAMED(O84)(); break; case 0x85: NAMED(O85)(); break; case 0x86: NAMED(O86)(); break; case 0x87: NAMED(O87)(); break; \
		case 0x88: NAMED(O88)(); break; case 0x89: NAMED(O89)(); break; case 0x8a: NAMED(O8A)(); break; case 0x8b: NAMED(O8B)(); break; \
		case 0x8c: NAMED(O8C)(); break; case 0x8d: NAMED(O8D)(); break; case 0x8e: NAMED(O8E)(); break; case 0x8f: NAMED(O8F)(); break; \
		case 0x90: NAMED(O90)(); break; case 0x91: NAMED(O91)(); break; case 0x92: NAMED(O92)(); break; case 0x93: NAMED(O93)(); break; \
		case 0x94: NAMED(O94)(); break; case 0x95: NAMED(O95)(); break; case 0x96: NAMED(O96)(); break; case 0x97: NAMED(O97)(); break; \
		case 0x98: NAMED(O98)(); break; case 0x99: NAMED(O99)(); break; case 0x9a: NAMED(O9A)(); break; case 0x9b: NAMED(O9B)(); break; \
		case 0x9c: NAMED(O9C)(); break; case 0x9d: NAMED(O9D)(); break; case 0x9e: NAMED(O9E)(); break; case 0x9f: NAMED(O9F)(); break; \
		case 0xa0: NAMED(OA0)(); break; case 0xa1: NAMED(OA1)(); break; case 0xa2: NAMED(OA2)(); break; case 0xa3: NAMED(OA3)(); break; \
		case 0xa4: NAMED(OA4)(); break; case 0xa5: NAMED(OA5)(); break; case 0xa6: NAMED(OA6)(); break; case 0xa7: NAMED(OA7)(); break; \
		case 0xa8: NAMED(OA8)(); break; case 0xa9: NAMED(OA9)(); break; case 0xaa: NAMED(OAA)(); break; case 0xab: NAMED(OAB)(); break; \
		case 0xac: NAMED(OAC)(); break; case 0xad: NAMED(OAD)(); break; case 0xae: NAMED(OAE)(); break; case 0xaf: NAMED(OAF)(); break; \
		case 0xb0: NAMED(OB0)(); break; case 0xb1: NAMED(OB1)(); break; case 0xb2: NAMED(OB2)(); break; case 0xb3: NAMED(OB3)(); break; \
		case 0xb4: NAMED(OB4)(); break; case 0xb5: NAMED(OB5)(); break; case 0xb6: NAMED(OB6)(); break; case 0xb7: NAMED(OB7)(); break; \
		case 0xb8: NAMED(OB8)(); break; case 0xb9: NAMED(OB9)(); break; case 0xba: NAMED(OBA)(); break; case 0xbb: NAMED(OBB)(); break; \
		case 0xbc: NAMED(OBC)(); break; case 0xbd: NAMED(OBD)(); break; case 0xbe: NAMED(OBE)(); break; case 0xbf: NAMED(OBF)(); break; \
		case 0xc0: NAMED(OC0)(); break; case 0xc1: NAMED(OC1)(); break; case 0xc2: NAMED(OC2)(); break; case 0xc3: NAMED(OC3)(); break; \
		case 0xc4: NAMED(OC4)(); break; case 0xc5: NAMED(OC5)(); break; case 0xc6: NAMED(OC6)(); break; case 0xc7: NAMED(OC7)(); break; \
		case 0xc8: NAMED(OC8)(); break; case 0xc9: NAMED(OC9)(); break; case 0xca: NAMED(OCA)(); break; case 0xcb: NAMED(OCB)(); break; \
		case 0xcc: NAMED(OCC)(); break; case 0xcd: NAMED(OCD)(); break; case 0xce: NAMED(OCE)(); break; case 0xcf: NAMED(OCF)(); break; \
		case 0xd0: NAMED(OD0)(); break; case 0xd1: NAMED(OD1)(); break; case 0xd2: NAMED(OD2)(); break; case 0xd3: NAMED(OD3)(); break; \
		case 0xd4: NAMED(OD4)(); break; case 0xd5: NAMED(OD5)(); break; case 0xd6: NAMED(OD6)(); break; case 0xd7: NAMED(OD7)(); break; \
		case 0xd8: NAMED(OD8)(); break; case 0xd9: NAMED(OD9)(); break; case 0xda: NAMED(ODA)(); break; case 0xdb: NAMED(ODB)(); break; \
		case 0xdc: NAMED(ODC)(); break; case 0xdd: NAMED(ODD)(); break; case 0xde: NAMED(ODE)(); break; case 0xdf: NAMED(ODF)(); break; \
		case 0xe0: NAMED(OE0)(); break; case 0xe1: NAMED(OE1)(); break; case 0xe2: NAMED(OE2)(); break; case 0xe3: NAMED(OE3)(); break; \
		case 0xe4: NAMED(OE4)(); break; case 0xe5: NAMED(OE5)(); break; case 0xe6: NAMED(OE6)(); break; case 0xe7: NAMED(OE7)(); break; \
		case 0xe8: NAMED(OE8)(); break; case 0xe9: NAMED(OE9)(); break; case 0xea: NAMED(OEA)(); break; case 0xeb: NAMED(OEB)(); break; \
		case 0xec: NAMED(OEC)(); break; case 0xed: NAMED(OED)(); break; case 0xee: NAMED(OEE)(); break; case 0xef: NAMED(OEF)(); break; \
		case 0xf0: NAMED(OF0)(); break; case 0xf1: NAMED(OF1)(); break; case 0xf2: NAMED(OF2)(); break; case 0xf3: NAMED(OF3)(); break; \
		case 0xf4: NAMED(OF4)(); break; case 0xf5: NAMED(OF5)(); break; case 0xf6: NAMED(OF6)(); break; case 0xf7: NAMED(OF7)(); break; \
		case 0xf8: NAMED(OF8)(); break; case 0xf9: NAMED(OF9)(); break; case 0xfa: NAMED(OFA)(); break; case 0xfb: NAMED(OFB)(); break; \
		case 0xfc: NAMED(OFC)(); break; case 0xfd: NAMED(OFD)(); break; case 0xfe: NAMED(OFE)(); break; case 0xff: NAMED(OFF)(); break; \
		default: break;                                                                                                                 \
	}

#define DEFINE_DISPATCH_FUNCS()                                                           \
static noinline void NAMED(DispatchE1)(uint8_t op)                                        \
{                                                                                         \
	DISPATCH_OPCODE_GEN(                                                                  \
		Op00,     Op01E1,   Op02,     Op03M1,   Op04M1,   Op05M1,   Op06M1,   Op07M1,     \
		Op08E1,   Op09M1,   Op0AM1,   Op0BE1,   Op0CM1,   Op0DM1,   Op0EM1,   Op0FM1,     \
		Op10E1,   Op11E1,   Op12E1,   Op13M1,   Op14M1,   Op15E1,   Op16E1,   Op17M1,     \
		Op18,     Op19M1X1, Op1AM1,   Op1B,     Op1CM1,   Op1DM1X1, Op1EM1X1, Op1FM1,     \
		Op20E1,   Op21E1,   Op22E1,   Op23M1,   Op24M1,   Op25M1,   Op26M1,   Op27M1,     \
		Op28E1,   Op29M1,   Op2AM1,   Op2BE1,   Op2CM1,   Op2DM1,   Op2EM1,   Op2FM1,     \
		Op30E1,   Op31E1,   Op32E1,   Op33M1,   Op34E1,   Op35E1,   Op36E1,   Op37M1,     \
		Op38,     Op39M1X1, Op3AM1,   Op3B,     Op3CM1X1, Op3DM1X1, Op3EM1X1, Op3FM1,     \
		Op40Slow, Op41E1,   Op42,     Op43M1,   Op44X1,   Op45M1,   Op46M1,   Op47M1,     \
		Op48E1,   Op49M1,   Op4AM1,   Op4BE1,   Op4C,     Op4DM1,   Op4EM1,   Op4FM1,     \
		Op50E1,   Op51E1,   Op52E1,   Op53M1,   Op54X1,   Op55E1,   Op56E1,   Op57M1,     \
		Op58,     Op59M1X1, Op5AE1,   Op5B,     Op5C,     Op5DM1X1, Op5EM1X1, Op5FM1,     \
		Op60E1,   Op61E1,   Op62E1,   Op63M1,   Op64M1,   Op65M1,   Op66M1,   Op67M1,     \
		Op68E1,   Op69M1,   Op6AM1,   Op6BE1,   Op6C,     Op6DM1,   Op6EM1,   Op6FM1,     \
		Op70E1,   Op71E1,   Op72E1,   Op73M1,   Op74E1,   Op75E1,   Op76E1,   Op77M1,     \
		Op78,     Op79M1X1, Op7AE1,   Op7B,     Op7C,     Op7DM1X1, Op7EM1X1, Op7FM1,     \
		Op80E1,   Op81E1,   Op82,     Op83M1,   Op84X1,   Op85M1,   Op86X1,   Op87M1,     \
		Op88X1,   Op89M1,   Op8AM1,   Op8BE1,   Op8CX1,   Op8DM1,   Op8EX1,   Op8FM1,     \
		Op90E1,   Op91E1,   Op92E1,   Op93M1,   Op94E1,   Op95E1,   Op96E1,   Op97M1,     \
		Op98M1,   Op99M1X1, Op9A,     Op9BX1,   Op9CM1,   Op9DM1X1, Op9EM1X1, Op9FM1,     \
		OpA0X1,   OpA1E1,   OpA2X1,   OpA3M1,   OpA4X1,   OpA5M1,   OpA6X1,   OpA7M1,     \
		OpA8X1,   OpA9M1,   OpAAX1,   OpABE1,   OpACX1,   OpADM1,   OpAEX1,   OpAFM1,     \
		OpB0E1,   OpB1E1,   OpB2E1,   OpB3M1,   OpB4E1,   OpB5E1,   OpB6E1,   OpB7M1,     \
		OpB8,     OpB9M1X1, OpBAX1,   OpBBX1,   OpBCX1,   OpBDM1X1, OpBEX1,   OpBFM1,     \
		OpC0X1,   OpC1E1,   OpC2,     OpC3M1,   OpC4X1,   OpC5M1,   OpC6M1,   OpC7M1,     \
		OpC8X1,   OpC9M1,   OpCAX1,   OpCB,     OpCCX1,   OpCDM1,   OpCEM1,   OpCFM1,     \
		OpD0E1,   OpD1E1,   OpD2E1,   OpD3M1,   OpD4E1,   OpD5E1,   OpD6E1,   OpD7M1,     \
		OpD8,     OpD9M1X1, OpDAE1,   OpDB,     OpDC,     OpDDM1X1, OpDEM1X1, OpDFM1,     \
		OpE0X1,   OpE1E1,   OpE2,     OpE3M1,   OpE4X1,   OpE5M1,   OpE6M1,   OpE7M1,     \
		OpE8X1,   OpE9M1,   OpEA,     OpEB,     OpECX1,   OpEDM1,   OpEEM1,   OpEFM1,     \
		OpF0E1,   OpF1E1,   OpF2E1,   OpF3M1,   OpF4E1,   OpF5E1,   OpF6E1,   OpF7M1,     \
		OpF8,     OpF9M1X1, OpFAE1,   OpFB,     OpFCE1,   OpFDM1X1, OpFEM1X1, OpFFM1)     \
}                                                                                         \
                                                                                          \
static noinline void NAMED(DispatchM1X1)(uint8_t op)                                      \
{                                                                                         \
	DISPATCH_OPCODE_GEN(                                                                  \
		Op00,     Op01E0M1,   Op02,     Op03M1,   Op04M1,   Op05M1,   Op06M1,   Op07M1,   \
		Op08E0,   Op09M1,     Op0AM1,   Op0BE0,   Op0CM1,   Op0DM1,   Op0EM1,   Op0FM1,   \
		Op10E0,   Op11E0M1X1, Op12E0M1, Op13M1,   Op14M1,   Op15E0M1, Op16E0M1, Op17M1,   \
		Op18,     Op19M1X1,   Op1AM1,   Op1B,     Op1CM1,   Op1DM1X1, Op1EM1X1, Op1FM1,   \
		Op20E0,   Op21E0M1,   Op22E0,   Op23M1,   Op24M1,   Op25M1,   Op26M1,   Op27M1,   \
		Op28E0,   Op29M1,     Op2AM1,   Op2BE0,   Op2CM1,   Op2DM1,   Op2EM1,   Op2FM1,   \
		Op30E0,   Op31E0M1X1, Op32E0M1, Op33M1,   Op34E0M1, Op35E0M1, Op36E0M1, Op37M1,   \
		Op38,     Op39M1X1,   Op3AM1,   Op3B,     Op3CM1X1, Op3DM1X1, Op3EM1X1, Op3FM1,   \
		Op40Slow, Op41E0M1,   Op42,     Op43M1,   Op44X1,   Op45M1,   Op46M1,   Op47M1,   \
		Op48E0M1, Op49M1,     Op4AM1,   Op4BE0,   Op4C,     Op4DM1,   Op4EM1,   Op4FM1,   \
		Op50E0,   Op51E0M1X1, Op52E0M1, Op53M1,   Op54X1,   Op55E0M1, Op56E0M1, Op57M1,   \
		Op58,     Op59M1X1,   Op5AE0X1, Op5B,     Op5C,     Op5DM1X1, Op5EM1X1, Op5FM1,   \
		Op60E0,   Op61E0M1,   Op62E0,   Op63M1,   Op64M1,   Op65M1,   Op66M1,   Op67M1,   \
		Op68E0M1, Op69M1,     Op6AM1,   Op6BE0,   Op6C,     Op6DM1,   Op6EM1,   Op6FM1,   \
		Op70E0,   Op71E0M1X1, Op72E0M1, Op73M1,   Op74E0M1, Op75E0M1, Op76E0M1, Op77M1,   \
		Op78,     Op79M1X1,   Op7AE0X1, Op7B,     Op7C,     Op7DM1X1, Op7EM1X1, Op7FM1,   \
		Op80E0,   Op81E0M1,   Op82,     Op83M1,   Op84X1,   Op85M1,   Op86X1,   Op87M1,   \
		Op88X1,   Op89M1,     Op8AM1,   Op8BE0,   Op8CX1,   Op8DM1,   Op8EX1,   Op8FM1,   \
		Op90E0,   Op91E0M1X1, Op92E0M1, Op93M1,   Op94E0X1, Op95E0M1, Op96E0X1, Op97M1,   \
		Op98M1,   Op99M1X1,   Op9A,     Op9BX1,   Op9CM1,   Op9DM1X1, Op9EM1X1, Op9FM1,   \
		OpA0X1,   OpA1E0M1,   OpA2X1,   OpA3M1,   OpA4X1,   OpA5M1,   OpA6X1,   OpA7M1,   \
		OpA8X1,   OpA9M1,     OpAAX1,   OpABE0,   OpACX1,   OpADM1,   OpAEX1,   OpAFM1,   \
		OpB0E0,   OpB1E0M1X1, OpB2E0M1, OpB3M1,   OpB4E0X1, OpB5E0M1, OpB6E0X1, OpB7M1,   \
		OpB8,     OpB9M1X1,   OpBAX1,   OpBBX1,   OpBCX1,   OpBDM1X1, OpBEX1,   OpBFM1,   \
		OpC0X1,   OpC1E0M1,   OpC2,     OpC3M1,   OpC4X1,   OpC5M1,   OpC6M1,   OpC7M1,   \
		OpC8X1,   OpC9M1,     OpCAX1,   OpCB,     OpCCX1,   OpCDM1,   OpCEM1,   OpCFM1,   \
		OpD0E0,   OpD1E0M1X1, OpD2E0M1, OpD3M1,   OpD4E0,   OpD5E0M1, OpD6E0M1, OpD7M1,   \
		OpD8,     OpD9M1X1,   OpDAE0X1, OpDB,     OpDC,     OpDDM1X1, OpDEM1X1, OpDFM1,   \
		OpE0X1,   OpE1E0M1,   OpE2,     OpE3M1,   OpE4X1,   OpE5M1,   OpE6M1,   OpE7M1,   \
		OpE8X1,   OpE9M1,     OpEA,     OpEB,     OpECX1,   OpEDM1,   OpEEM1,   OpEFM1,   \
		OpF0E0,   OpF1E0M1X1, OpF2E0M1, OpF3M1,   OpF4E0,   OpF5E0M1, OpF6E0M1, OpF7M1,   \
		OpF8,     OpF9M1X1,   OpFAE0X1, OpFB,     OpFCE0,   OpFDM1X1, OpFEM1X1, OpFFM1)   \
}                                                                                         \
                                                                                          \
static noinline void NAMED(DispatchM1X0)(uint8_t op)                                      \
{                                                                                         \
	DISPATCH_OPCODE_GEN(                                                                  \
		Op00,     Op01E0M1,   Op02,     Op03M1,   Op04M1,   Op05M1,   Op06M1,   Op07M1,   \
		Op08E0,   Op09M1,     Op0AM1,   Op0BE0,   Op0CM1,   Op0DM1,   Op0EM1,   Op0FM1,   \
		Op10E0,   Op11E0M1X0, Op12E0M1, Op13M1,   Op14M1,   Op15E0M1, Op16E0M1, Op17M1,   \
		Op18,     Op19M1X0,   Op1AM1,   Op1B,     Op1CM1,   Op1DM1X0, Op1EM1X0, Op1FM1,   \
		Op20E0,   Op21E0M1,   Op22E0,   Op23M1,   Op24M1,   Op25M1,   Op26M1,   Op27M1,   \
		Op28E0,   Op29M1,     Op2AM1,   Op2BE0,   Op2CM1,   Op2DM1,   Op2EM1,   Op2FM1,   \
		Op30E0,   Op31E0M1X0, Op32E0M1, Op33M1,   Op34E0M1, Op35E0M1, Op36E0M1, Op37M1,   \
		Op38,     Op39M1X0,   Op3AM1,   Op3B,     Op3CM1X0, Op3DM1X0, Op3EM1X0, Op3FM1,   \
		Op40Slow, Op41E0M1,   Op42,     Op43M1,   Op44X0,   Op45M1,   Op46M1,   Op47M1,   \
		Op48E0M1, Op49M1,     Op4AM1,   Op4BE0,   Op4C,     Op4DM1,   Op4EM1,   Op4FM1,   \
		Op50E0,   Op51E0M1X0, Op52E0M1, Op53M1,   Op54X0,   Op55E0M1, Op56E0M1, Op57M1,   \
		Op58,     Op59M1X0,   Op5AE0X0, Op5B,     Op5C,     Op5DM1X0, Op5EM1X0, Op5FM1,   \
		Op60E0,   Op61E0M1,   Op62E0,   Op63M1,   Op64M1,   Op65M1,   Op66M1,   Op67M1,   \
		Op68E0M1, Op69M1,     Op6AM1,   Op6BE0,   Op6C,     Op6DM1,   Op6EM1,   Op6FM1,   \
		Op70E0,   Op71E0M1X0, Op72E0M1, Op73M1,   Op74E0M1, Op75E0M1, Op76E0M1, Op77M1,   \
		Op78,     Op79M1X0,   Op7AE0X0, Op7B,     Op7C,     Op7DM1X0, Op7EM1X0, Op7FM1,   \
		Op80E0,   Op81E0M1,   Op82,     Op83M1,   Op84X0,   Op85M1,   Op86X0,   Op87M1,   \
		Op88X0,   Op89M1,     Op8AM1,   Op8BE0,   Op8CX0,   Op8DM1,   Op8EX0,   Op8FM1,   \
		Op90E0,   Op91E0M1X0, Op92E0M1, Op93M1,   Op94E0X0, Op95E0M1, Op96E0X0, Op97M1,   \
		Op98M1,   Op99M1X0,   Op9A,     Op9BX0,   Op9CM1,   Op9DM1X0, Op9EM1X0, Op9FM1,   \
		OpA0X0,   OpA1E0M1,   OpA2X0,   OpA3M1,   OpA4X0,   OpA5M1,   OpA6X0,   OpA7M1,   \
		OpA8X0,   OpA9M1,     OpAAX0,   OpABE0,   OpACX0,   OpADM1,   OpAEX0,   OpAFM1,   \
		OpB0E0,   OpB1E0M1X0, OpB2E0M1, OpB3M1,   OpB4E0X0, OpB5E0M1, OpB6E0X0, OpB7M1,   \
		OpB8,     OpB9M1X0,   OpBAX0,   OpBBX0,   OpBCX0,   OpBDM1X0, OpBEX0,   OpBFM1,   \
		OpC0X0,   OpC1E0M1,   OpC2,     OpC3M1,   OpC4X0,   OpC5M1,   OpC6M1,   OpC7M1,   \
		OpC8X0,   OpC9M1,     OpCAX0,   OpCB,     OpCCX0,   OpCDM1,   OpCEM1,   OpCFM1,   \
		OpD0E0,   OpD1E0M1X0, OpD2E0M1, OpD3M1,   OpD4E0,   OpD5E0M1, OpD6E0M1, OpD7M1,   \
		OpD8,     OpD9M1X0,   OpDAE0X0, OpDB,     OpDC,     OpDDM1X0, OpDEM1X0, OpDFM1,   \
		OpE0X0,   OpE1E0M1,   OpE2,     OpE3M1,   OpE4X0,   OpE5M1,   OpE6M1,   OpE7M1,   \
		OpE8X0,   OpE9M1,     OpEA,     OpEB,     OpECX0,   OpEDM1,   OpEEM1,   OpEFM1,   \
		OpF0E0,   OpF1E0M1X0, OpF2E0M1, OpF3M1,   OpF4E0,   OpF5E0M1, OpF6E0M1, OpF7M1,   \
		OpF8,     OpF9M1X0,   OpFAE0X0, OpFB,     OpFCE0,   OpFDM1X0, OpFEM1X0, OpFFM1)   \
}                                                                                         \
                                                                                          \
static noinline void NAMED(DispatchM0X0)(uint8_t op)                                      \
{                                                                                         \
	DISPATCH_OPCODE_GEN(                                                                  \
		Op00,     Op01E0M0,   Op02,     Op03M0,   Op04M0,   Op05M0,   Op06M0,   Op07M0,   \
		Op08E0,   Op09M0,     Op0AM0,   Op0BE0,   Op0CM0,   Op0DM0,   Op0EM0,   Op0FM0,   \
		Op10E0,   Op11E0M0X0, Op12E0M0, Op13M0,   Op14M0,   Op15E0M0, Op16E0M0, Op17M0,   \
		Op18,     Op19M0X0,   Op1AM0,   Op1B,     Op1CM0,   Op1DM0X0, Op1EM0X0, Op1FM0,   \
		Op20E0,   Op21E0M0,   Op22E0,   Op23M0,   Op24M0,   Op25M0,   Op26M0,   Op27M0,   \
		Op28E0,   Op29M0,     Op2AM0,   Op2BE0,   Op2CM0,   Op2DM0,   Op2EM0,   Op2FM0,   \
		Op30E0,   Op31E0M0X0, Op32E0M0, Op33M0,   Op34E0M0, Op35E0M0, Op36E0M0, Op37M0,   \
		Op38,     Op39M0X0,   Op3AM0,   Op3B,     Op3CM0X0, Op3DM0X0, Op3EM0X0, Op3FM0,   \
		Op40Slow, Op41E0M0,   Op42,     Op43M0,   Op44X0,   Op45M0,   Op46M0,   Op47M0,   \
		Op48E0M0, Op49M0,     Op4AM0,   Op4BE0,   Op4C,     Op4DM0,   Op4EM0,   Op4FM0,   \
		Op50E0,   Op51E0M0X0, Op52E0M0, Op53M0,   Op54X0,   Op55E0M0, Op56E0M0, Op57M0,   \
		Op58,     Op59M0X0,   Op5AE0X0, Op5B,     Op5C,     Op5DM0X0, Op5EM0X0, Op5FM0,   \
		Op60E0,   Op61E0M0,   Op62E0,   Op63M0,   Op64M0,   Op65M0,   Op66M0,   Op67M0,   \
		Op68E0M0, Op69M0,     Op6AM0,   Op6BE0,   Op6C,     Op6DM0,   Op6EM0,   Op6FM0,   \
		Op70E0,   Op71E0M0X0, Op72E0M0, Op73M0,   Op74E0M0, Op75E0M0, Op76E0M0, Op77M0,   \
		Op78,     Op79M0X0,   Op7AE0X0, Op7B,     Op7C,     Op7DM0X0, Op7EM0X0, Op7FM0,   \
		Op80E0,   Op81E0M0,   Op82,     Op83M0,   Op84X0,   Op85M0,   Op86X0,   Op87M0,   \
		Op88X0,   Op89M0,     Op8AM0,   Op8BE0,   Op8CX0,   Op8DM0,   Op8EX0,   Op8FM0,   \
		Op90E0,   Op91E0M0X0, Op92E0M0, Op93M0,   Op94E0X0, Op95E0M0, Op96E0X0, Op97M0,   \
		Op98M0,   Op99M0X0,   Op9A,     Op9BX0,   Op9CM0,   Op9DM0X0, Op9EM0X0, Op9FM0,   \
		OpA0X0,   OpA1E0M0,   OpA2X0,   OpA3M0,   OpA4X0,   OpA5M0,   OpA6X0,   OpA7M0,   \
		OpA8X0,   OpA9M0,     OpAAX0,   OpABE0,   OpACX0,   OpADM0,   OpAEX0,   OpAFM0,   \
		OpB0E0,   OpB1E0M0X0, OpB2E0M0, OpB3M0,   OpB4E0X0, OpB5E0M0, OpB6E0X0, OpB7M0,   \
		OpB8,     OpB9M0X0,   OpBAX0,   OpBBX0,   OpBCX0,   OpBDM0X0, OpBEX0,   OpBFM0,   \
		OpC0X0,   OpC1E0M0,   OpC2,     OpC3M0,   OpC4X0,   OpC5M0,   OpC6M0,   OpC7M0,   \
		OpC8X0,   OpC9M0,     OpCAX0,   OpCB,     OpCCX0,   OpCDM0,   OpCEM0,   OpCFM0,   \
		OpD0E0,   OpD1E0M0X0, OpD2E0M0, OpD3M0,   OpD4E0,   OpD5E0M0, OpD6E0M0, OpD7M0,   \
		OpD8,     OpD9M0X0,   OpDAE0X0, OpDB,     OpDC,     OpDDM0X0, OpDEM0X0, OpDFM0,   \
		OpE0X0,   OpE1E0M0,   OpE2,     OpE3M0,   OpE4X0,   OpE5M0,   OpE6M0,   OpE7M0,   \
		OpE8X0,   OpE9M0,     OpEA,     OpEB,     OpECX0,   OpEDM0,   OpEEM0,   OpEFM0,   \
		OpF0E0,   OpF1E0M0X0, OpF2E0M0, OpF3M0,   OpF4E0,   OpF5E0M0, OpF6E0M0, OpF7M0,   \
		OpF8,     OpF9M0X0,   OpFAE0X0, OpFB,     OpFCE0,   OpFDM0X0, OpFEM0X0, OpFFM0)   \
}                                                                                         \
                                                                                          \
static noinline void NAMED(DispatchM0X1)(uint8_t op)                                      \
{                                                                                         \
	DISPATCH_OPCODE_GEN(                                                                  \
		Op00,     Op01E0M0,   Op02,     Op03M0,   Op04M0,   Op05M0,   Op06M0,   Op07M0,   \
		Op08E0,   Op09M0,     Op0AM0,   Op0BE0,   Op0CM0,   Op0DM0,   Op0EM0,   Op0FM0,   \
		Op10E0,   Op11E0M0X1, Op12E0M0, Op13M0,   Op14M0,   Op15E0M0, Op16E0M0, Op17M0,   \
		Op18,     Op19M0X1,   Op1AM0,   Op1B,     Op1CM0,   Op1DM0X1, Op1EM0X1, Op1FM0,   \
		Op20E0,   Op21E0M0,   Op22E0,   Op23M0,   Op24M0,   Op25M0,   Op26M0,   Op27M0,   \
		Op28E0,   Op29M0,     Op2AM0,   Op2BE0,   Op2CM0,   Op2DM0,   Op2EM0,   Op2FM0,   \
		Op30E0,   Op31E0M0X1, Op32E0M0, Op33M0,   Op34E0M0, Op35E0M0, Op36E0M0, Op37M0,   \
		Op38,     Op39M0X1,   Op3AM0,   Op3B,     Op3CM0X1, Op3DM0X1, Op3EM0X1, Op3FM0,   \
		Op40Slow, Op41E0M0,   Op42,     Op43M0,   Op44X1,   Op45M0,   Op46M0,   Op47M0,   \
		Op48E0M0, Op49M0,     Op4AM0,   Op4BE0,   Op4C,     Op4DM0,   Op4EM0,   Op4FM0,   \
		Op50E0,   Op51E0M0X1, Op52E0M0, Op53M0,   Op54X1,   Op55E0M0, Op56E0M0, Op57M0,   \
		Op58,     Op59M0X1,   Op5AE0X1, Op5B,     Op5C,     Op5DM0X1, Op5EM0X1, Op5FM0,   \
		Op60E0,   Op61E0M0,   Op62E0,   Op63M0,   Op64M0,   Op65M0,   Op66M0,   Op67M0,   \
		Op68E0M0, Op69M0,     Op6AM0,   Op6BE0,   Op6C,     Op6DM0,   Op6EM0,   Op6FM0,   \
		Op70E0,   Op71E0M0X1, Op72E0M0, Op73M0,   Op74E0M0, Op75E0M0, Op76E0M0, Op77M0,   \
		Op78,     Op79M0X1,   Op7AE0X1, Op7B,     Op7C,     Op7DM0X1, Op7EM0X1, Op7FM0,   \
		Op80E0,   Op81E0M0,   Op82,     Op83M0,   Op84X1,   Op85M0,   Op86X1,   Op87M0,   \
		Op88X1,   Op89M0,     Op8AM0,   Op8BE0,   Op8CX1,   Op8DM0,   Op8EX1,   Op8FM0,   \
		Op90E0,   Op91E0M0X1, Op92E0M0, Op93M0,   Op94E0X1, Op95E0M0, Op96E0X1, Op97M0,   \
		Op98M0,   Op99M0X1,   Op9A,     Op9BX1,   Op9CM0,   Op9DM0X1, Op9EM0X1, Op9FM0,   \
		OpA0X1,   OpA1E0M0,   OpA2X1,   OpA3M0,   OpA4X1,   OpA5M0,   OpA6X1,   OpA7M0,   \
		OpA8X1,   OpA9M0,     OpAAX1,   OpABE0,   OpACX1,   OpADM0,   OpAEX1,   OpAFM0,   \
		OpB0E0,   OpB1E0M0X1, OpB2E0M0, OpB3M0,   OpB4E0X1, OpB5E0M0, OpB6E0X1, OpB7M0,   \
		OpB8,     OpB9M0X1,   OpBAX1,   OpBBX1,   OpBCX1,   OpBDM0X1, OpBEX1,   OpBFM0,   \
		OpC0X1,   OpC1E0M0,   OpC2,     OpC3M0,   OpC4X1,   OpC5M0,   OpC6M0,   OpC7M0,   \
		OpC8X1,   OpC9M0,     OpCAX1,   OpCB,     OpCCX1,   OpCDM0,   OpCEM0,   OpCFM0,   \
		OpD0E0,   OpD1E0M0X1, OpD2E0M0, OpD3M0,   OpD4E0,   OpD5E0M0, OpD6E0M0, OpD7M0,   \
		OpD8,     OpD9M0X1,   OpDAE0X1, OpDB,     OpDC,     OpDDM0X1, OpDEM0X1, OpDFM0,   \
		OpE0X1,   OpE1E0M0,   OpE2,     OpE3M0,   OpE4X1,   OpE5M0,   OpE6M0,   OpE7M0,   \
		OpE8X1,   OpE9M0,     OpEA,     OpEB,     OpECX1,   OpEDM0,   OpEEM0,   OpEFM0,   \
		OpF0E0,   OpF1E0M0X1, OpF2E0M0, OpF3M0,   OpF4E0,   OpF5E0M0, OpF6E0M0, OpF7M0,   \
		OpF8,     OpF9M0X1,   OpFAE0X1, OpFB,     OpFCE0,   OpFDM0X1, OpFEM0X1, OpFFM0)   \
}                                                                                         \
                                                                                          \
static noinline void NAMED(DispatchSlow)(uint8_t op)                                      \
{                                                                                         \
	DISPATCH_OPCODE_GEN(                                                                  \
		Op00,       Op01Slow, Op02,     Op03Slow, Op04Slow, Op05Slow, Op06Slow, Op07Slow, \
		Op08Slow,   Op09Slow, Op0ASlow, Op0BSlow, Op0CSlow, Op0DSlow, Op0ESlow, Op0FSlow, \
		Op10Slow,   Op11Slow, Op12Slow, Op13Slow, Op14Slow, Op15Slow, Op16Slow, Op17Slow, \
		Op18,       Op19Slow, Op1ASlow, Op1B,     Op1CSlow, Op1DSlow, Op1ESlow, Op1FSlow, \
		Op20Slow,   Op21Slow, Op22Slow, Op23Slow, Op24Slow, Op25Slow, Op26Slow, Op27Slow, \
		Op28Slow,   Op29Slow, Op2ASlow, Op2BSlow, Op2CSlow, Op2DSlow, Op2ESlow, Op2FSlow, \
		Op30Slow,   Op31Slow, Op32Slow, Op33Slow, Op34Slow, Op35Slow, Op36Slow, Op37Slow, \
		Op38,       Op39Slow, Op3ASlow, Op3B,     Op3CSlow, Op3DSlow, Op3ESlow, Op3FSlow, \
		Op40Slow,   Op41Slow, Op42,     Op43Slow, Op44Slow, Op45Slow, Op46Slow, Op47Slow, \
		Op48Slow,   Op49Slow, Op4ASlow, Op4BSlow, Op4CSlow, Op4DSlow, Op4ESlow, Op4FSlow, \
		Op50Slow,   Op51Slow, Op52Slow, Op53Slow, Op54Slow, Op55Slow, Op56Slow, Op57Slow, \
		Op58,       Op59Slow, Op5ASlow, Op5B,     Op5CSlow, Op5DSlow, Op5ESlow, Op5FSlow, \
		Op60Slow,   Op61Slow, Op62Slow, Op63Slow, Op64Slow, Op65Slow, Op66Slow, Op67Slow, \
		Op68Slow,   Op69Slow, Op6ASlow, Op6BSlow, Op6CSlow, Op6DSlow, Op6ESlow, Op6FSlow, \
		Op70Slow,   Op71Slow, Op72Slow, Op73Slow, Op74Slow, Op75Slow, Op76Slow, Op77Slow, \
		Op78,       Op79Slow, Op7ASlow, Op7B,     Op7CSlow, Op7DSlow, Op7ESlow, Op7FSlow, \
		Op80Slow,   Op81Slow, Op82Slow, Op83Slow, Op84Slow, Op85Slow, Op86Slow, Op87Slow, \
		Op88Slow,   Op89Slow, Op8ASlow, Op8BSlow, Op8CSlow, Op8DSlow, Op8ESlow, Op8FSlow, \
		Op90Slow,   Op91Slow, Op92Slow, Op93Slow, Op94Slow, Op95Slow, Op96Slow, Op97Slow, \
		Op98Slow,   Op99Slow, Op9A,     Op9BSlow, Op9CSlow, Op9DSlow, Op9ESlow, Op9FSlow, \
		OpA0Slow,   OpA1Slow, OpA2Slow, OpA3Slow, OpA4Slow, OpA5Slow, OpA6Slow, OpA7Slow, \
		OpA8Slow,   OpA9Slow, OpAASlow, OpABSlow, OpACSlow, OpADSlow, OpAESlow, OpAFSlow, \
		OpB0Slow,   OpB1Slow, OpB2Slow, OpB3Slow, OpB4Slow, OpB5Slow, OpB6Slow, OpB7Slow, \
		OpB8,       OpB9Slow, OpBASlow, OpBBSlow, OpBCSlow, OpBDSlow, OpBESlow, OpBFSlow, \
		OpC0Slow,   OpC1Slow, OpC2Slow, OpC3Slow, OpC4Slow, OpC5Slow, OpC6Slow, OpC7Slow, \
		OpC8Slow,   OpC9Slow, OpCASlow, OpCB,     OpCCSlow, OpCDSlow, OpCESlow, OpCFSlow, \
		OpD0Slow,   OpD1Slow, OpD2Slow, OpD3Slow, OpD4Slow, OpD5Slow, OpD6Slow, OpD7Slow, \
		OpD8,       OpD9Slow, OpDASlow, OpDB,     OpDCSlow, OpDDSlow, OpDESlow, OpDFSlow, \
		OpE0Slow,   OpE1Slow, OpE2Slow, OpE3Slow, OpE4Slow, OpE5Slow, OpE6Slow, OpE7Slow, \
		OpE8Slow,   OpE9Slow, OpEA,     OpEB,     OpECSlow, OpEDSlow, OpEESlow, OpEFSlow, \
		OpF0Slow,   OpF1Slow, OpF2Slow, OpF3Slow, OpF4Slow, OpF5Slow, OpF6Slow, OpF7Slow, \
		OpF8,       OpF9Slow, OpFASlow, OpFB,     OpFCSlow, OpFDSlow, OpFESlow, OpFFSlow) \
}
