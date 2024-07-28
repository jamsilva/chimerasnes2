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

	NAMED(AddCycles)(Timings.OneCycle);

	if (emulation && NAME.Registers.PCh != newPC.B.h)
		NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Carry = !!(NAME.Registers.AL & 0x80);
	NAME.Registers.AL <<= 1;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op0AM0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Carry = !!(NAME.Registers.AH & 0x80);
	NAME.Registers.A.W <<= 1;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op0ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.AL--;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op3AM0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.A.W--;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op3ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.AL++;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op1AM0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.A.W++;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op1ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Carry = !!(NAME.Registers.AL & 1);
	NAME.Registers.AL >>= 1;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op4AM0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Carry = !!(NAME.Registers.A.W & 1);
	NAME.Registers.A.W >>= 1;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op4ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	w = (((uint16_t) NAME.Registers.AL) << 1) | NAMED(CheckCarry)();
	NAME.Carry = (w >= 0x100);
	NAME.Registers.AL = (uint8_t) w;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op2AM0)(void)
{
	uint32_t w;
	NAMED(AddCycles)(Timings.OneCycle);
	w = (((uint32_t) NAME.Registers.A.W) << 1) | NAMED(CheckCarry)();
	NAME.Carry = (w >= 0x10000);
	NAME.Registers.A.W = (uint16_t) w;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op2ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	w = ((uint16_t) NAME.Registers.AL) | (((uint16_t) NAMED(CheckCarry)()) << 8);
	NAME.Carry = !!(w & 1);
	NAME.Registers.AL = (uint8_t) (w >> 1);
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op6AM0)(void)
{
	uint32_t w;
	NAMED(AddCycles)(Timings.OneCycle);
	w = ((uint32_t) NAME.Registers.A.W) | (((uint32_t) NAMED(CheckCarry)()) << 16);
	NAME.Carry = !!(w & 1);
	NAME.Registers.A.W = (uint16_t) (w >> 1);
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op6ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
bOps(B0,  NAMED(CheckCarry)())    /* BCS */
bOps(90, !NAMED(CheckCarry)())    /* BCC */
bOps(F0,  NAMED(CheckZero)())     /* BEQ */
bOps(D0, !NAMED(CheckZero)())     /* BNE */
bOps(30,  NAMED(CheckNegative)()) /* BMI */
bOps(10, !NAMED(CheckNegative)()) /* BPL */
bOps(70,  NAMED(CheckOverflow)()) /* BVS */
bOps(50, !NAMED(CheckOverflow)()) /* BVC */
bOps(80,  true)                   /* BRA */

/* BRL */
static void NAMED(Op82)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + NAMED(RelativeLong)(JUMP));
	NAMED(AddCycles)(Timings.OneCycle);
}

static void NAMED(Op82Slow)(void)
{
	NAMED(SetPCBase)(NAME.ShiftedPB + NAMED(RelativeLongSlow)(JUMP));
	NAMED(AddCycles)(Timings.OneCycle);
}

/* Flag Instructions */
static void NAMED(Op18)(void) /* CLC */
{
	NAMED(ClearCarry)();
	NAMED(AddCycles)(Timings.OneCycle);
}

static void NAMED(Op38)(void) /* SEC */
{
	NAMED(SetCarry)();
	NAMED(AddCycles)(Timings.OneCycle);
}

static void NAMED(OpD8)(void) /* CLD */
{
	NAMED(ClearDecimal)();
	NAMED(AddCycles)(Timings.OneCycle);
}

static void NAMED(OpF8)(void) /* SED */
{
	NAMED(SetDecimal)();
	NAMED(AddCycles)(Timings.OneCycle);
}

static void NAMED(Op58)(void) /* CLI */
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ClearIRQ)();
	NAMED(Op58Extra)();
}

static void NAMED(Op78)(void) /* SEI */
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetIRQ)();
}

static void NAMED(OpB8)(void) /* CLV */
{
	NAMED(ClearOverflow)();
	NAMED(AddCycles)(Timings.OneCycle);
}

/* DEX/DEY */
static void NAMED(OpCAX1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.XL--;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpCAX0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.X.W--;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpCASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.YL--;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(Op88X0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.Y.W--;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(Op88Slow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.XL++;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpE8X0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.X.W++;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpE8Slow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.YL++;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(OpC8X0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(ResetWait)();
	NAME.Registers.Y.W++;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(OpC8Slow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushBE)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op48E0M1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op48E0M0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushW)(NAME.Registers.A.W);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op48Slow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushBE)(NAME.Registers.DB);
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(Op8BE0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.DB);
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(Op8BSlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;
	NAME.Registers.SH = 1;
}

static void NAMED(Op0BE0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;
}

static void NAMED(Op0BSlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PHK */
static void NAMED(Op4BE1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushBE)(NAME.Registers.PB);
	NAME.OpenBus = NAME.Registers.PB;
}

static void NAMED(Op4BE0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.PB);
	NAME.OpenBus = NAME.Registers.PB;
}

static void NAMED(Op4BSlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushBE)(NAME.Registers.PL);
	NAME.OpenBus = NAME.Registers.PL;
}

static void NAMED(Op08E0)(void)
{
	NAMED(PackStatus)();
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.PL);
	NAME.OpenBus = NAME.Registers.PL;
}

static void NAMED(Op08Slow)(void)
{
	NAMED(PackStatus)();
	NAMED(AddCycles)(Timings.OneCycle);

	if (NAMED(CheckEmulation)())
		NAMED(PushBE)(NAME.Registers.PL);
	else
		NAMED(PushB)(NAME.Registers.PL);

	NAME.OpenBus = NAME.Registers.PL;
}

/* PHX */
static void NAMED(OpDAE1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushBE)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpDAE0X1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpDAE0X0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushW)(NAME.Registers.X.W);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpDASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushBE)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op5AE0X1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op5AE0X0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushW)(NAME.Registers.Y.W);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op5ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.AL = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op68E0M1)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.AL = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void NAMED(Op68E0M0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.A.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.A.W);
	NAME.OpenBus = NAME.Registers.AH;
}

static void NAMED(Op68Slow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);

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
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.DB = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(OpABE0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.DB = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

static void NAMED(OpABSlow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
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
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.D.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;
	NAME.Registers.SH = 1;
}

static void NAMED(Op2BE0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.D.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;
}

static void NAMED(Op2BSlow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.D.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PLP */
static void NAMED(Op28E1)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PL = NAMED(PullBE)();
	NAME.OpenBus = NAME.Registers.PL;
	NAMED(SetFlags)(MEMORY | INDEX);
	NAMED(UnpackStatus)();
}

static void NAMED(Op28E0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PL = NAMED(PullB)();
	NAME.OpenBus = NAME.Registers.PL;
	NAMED(UnpackStatus)();

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}
}

static void NAMED(Op28Slow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);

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
}

/* PLX */
static void NAMED(OpFAE1)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.XL = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpFAE0X1)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.XL = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void NAMED(OpFAE0X0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.X.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.X.W);
	NAME.OpenBus = NAME.Registers.XH;
}

static void NAMED(OpFASlow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);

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
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.YL = NAMED(PullBE)();
	NAMED(SetZN8)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op7AE0X1)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.YL = NAMED(PullB)();
	NAMED(SetZN8)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void NAMED(Op7AE0X0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.Y.W = NAMED(PullW)();
	NAMED(SetZN16)(NAME.Registers.Y.W);
	NAME.OpenBus = NAME.Registers.YH;
}

static void NAMED(Op7ASlow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.XL = NAME.Registers.AL;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpAAX0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.X.W = NAME.Registers.A.W;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpAASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.YL = NAME.Registers.AL;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(OpA8X0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.Y.W = NAME.Registers.A.W;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(OpA8Slow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.D.W = NAME.Registers.A.W;
	NAMED(SetZN16)(NAME.Registers.D.W);
}

static void NAMED(Op1B)(void) /* TCS */
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.S.W = NAME.Registers.A.W;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

static void NAMED(Op7B)(void) /* TDC */
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.D.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op3B)(void) /* TSC */
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.S.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

/* TSX */
static void NAMED(OpBAX1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.XL = NAME.Registers.SL;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpBAX0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.X.W = NAME.Registers.S.W;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpBASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.AL = NAME.Registers.XL;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op8AM0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.X.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op8ASlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.S.W = NAME.Registers.X.W;

	if (NAMED(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* TXY */
static void NAMED(Op9BX1)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.YL = NAME.Registers.XL;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static void NAMED(Op9BX0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.Y.W = NAME.Registers.X.W;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static void NAMED(Op9BSlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.AL = NAME.Registers.YL;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static void NAMED(Op98M0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.Y.W;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static void NAMED(Op98Slow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.XL = NAME.Registers.YL;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static void NAMED(OpBBX0)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.X.W = NAME.Registers.Y.W;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static void NAMED(OpBBSlow)(void)
{
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(CPUExtra.MemSpeed + Timings.OneCycle); /* IRQ and NMI do an opcode fetch as their first "IO" cycle. */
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
	NAMED(AddCycles)(CPUExtra.MemSpeed + Timings.OneCycle); /* IRQ and NMI do an opcode fetch as their first "IO" cycle. */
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.PB);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAME.Registers.SH = 1;
	NAMED(SetPCBase)(addr);
}

static void NAMED(Op22E0)(void)
{
	uint32_t addr = NAMED(AbsoluteLong)(JSR);
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushB)(NAME.Registers.PB);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAMED(SetPCBase)(addr);
}

static void NAMED(Op22Slow)(void)
{
	uint32_t addr = NAMED(AbsoluteLongSlow)(JSR);
	NAMED(AddCycles)(Timings.OneCycle);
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
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = NAMED(PullW)();
	NAME.Registers.PB = NAMED(PullB)();
	NAME.Registers.SH = 1;
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op6BE0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = NAMED(PullW)();
	NAME.Registers.PB = NAMED(PullB)();
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op6BSlow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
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
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushWE)(NAME.Registers.PCw - 1);
	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

static void NAMED(Op20E0)(void)
{
	uint16_t addr = NAMED(Absolute)(JSR);
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(PushW)(NAME.Registers.PCw - 1);
	NAMED(SetPCBase)(NAME.ShiftedPB + addr);
}

static void NAMED(Op20Slow)(void)
{
	uint16_t addr = NAMED(AbsoluteSlow)(JSR);
	NAMED(AddCycles)(Timings.OneCycle);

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
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = NAMED(PullWE)();
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op60E0)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = NAMED(PullW)();
	NAMED(AddCycles)(Timings.OneCycle);
	NAME.Registers.PCw++;
	NAMED(SetPCBase)(NAME.Registers.PBPC);
}

static void NAMED(Op60Slow)(void)
{
	NAMED(AddCycles)(Timings.TwoCycles);

	if (NAMED(CheckEmulation)())
		NAME.Registers.PCw = NAMED(PullWE)();
	else
		NAME.Registers.PCw = NAMED(PullW)();

	NAMED(AddCycles)(Timings.OneCycle);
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

	NAMED(AddCycles)(Timings.TwoCycles);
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

	NAMED(AddCycles)(Timings.TwoCycles);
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

	NAMED(AddCycles)(Timings.TwoCycles);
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

	NAMED(AddCycles)(Timings.TwoCycles);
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

	NAMED(AddCycles)(Timings.TwoCycles);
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

	NAMED(AddCycles)(Timings.TwoCycles);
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
	NAMED(AddCycles)(Timings.OneCycle);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}
}

static void NAMED(OpC2Slow)(void)
{
	uint8_t Work8 = ~NAMED(Immediate8Slow)(READ);
	NAME.Registers.PL &= Work8;
	NAME.Carry = !!(NAME.Carry & Work8);
	NAME.Overflow = !!(NAME.Overflow & (Work8 >> 6));
	NAME.Negative &= Work8;
	NAME.Zero = (NAME.Zero | (~Work8 & ZERO));
	NAMED(AddCycles)(Timings.OneCycle);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}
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

	NAMED(AddCycles)(Timings.OneCycle);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}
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

	NAMED(AddCycles)(Timings.OneCycle);

	if (NAMED(CheckEmulation)())
		NAMED(SetFlags)(MEMORY | INDEX);

	if (NAMED(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}
}

static void NAMED(OpEB)(void) /* XBA */
{
	uint8_t Work8 = NAME.Registers.AL;
	NAME.Registers.AL = NAME.Registers.AH;
	NAME.Registers.AH = Work8;
	NAMED(SetZN8)(NAME.Registers.AL);
	NAMED(AddCycles)(Timings.TwoCycles);
}

static void NAMED(Op40Slow)(void) /* RTI */
{
	NAMED(AddCycles)(Timings.TwoCycles);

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
}

static void NAMED(OpCB)(void) /* WAI */
{
	NAME.WaitingForInterrupt = true;
	NAME.Registers.PCw--;
	NAMED(OpCBExtra)();
}

static void NAMED(OpDB)(void) /* STP / SNESAdvance speed hack, not implemented in snes9xTYL | snes9x-euphoria */
{
	uint8_t  NextByte;
	uint32_t OpAddress;
	int8_t   BranchOffset;

	if (!Settings.ROMHacks)
	{
		NAME.Registers.PCw--;
		NAME.Flags |= HALTED_FLAG;
		return;
	}

	if (NAME.PCBase)
		NextByte = NAME.PCBase[NAME.Registers.PCw++];
	else
		NextByte = NAME.OpenBus = CPUGetByte(NAME.Registers.PBPC);

	NAMED(ForceShutdown)();
	BranchOffset = (NextByte & 0x7F) | ((NextByte & 0x40) << 1);
	OpAddress = ((int32_t) NAME.Registers.PCw + BranchOffset) & 0xffff;
	NAMED(bOpBody)(OpAddress, NAMED(CheckZero)() == !!(NextByte & 0x80), NAMED(CheckEmulation)());
}

static void NAMED(Op42)(void) /* WDM / SNESAdvance speed hack, as implemented in snes9xTYL / snes9x-euphoria */
{
	uint8_t  NextByte;
	uint32_t OpAddress;
	int8_t   BranchOffset;

	if (!Settings.ROMHacks)
	{
		NAMED(GetWord)(NAME.Registers.PBPC, WRAP_NONE);
		NAME.Registers.PCw++;
		return;
	}

	if (NAME.PCBase)
		NextByte = NAME.PCBase[NAME.Registers.PCw++];
	else
		NextByte = NAME.OpenBus = CPUGetByte(NAME.Registers.PBPC);

	NAMED(ForceShutdown)();
	BranchOffset = 0xF0 | (NextByte & 0xF); /* always negative */
	OpAddress = ((int32_t) NAME.Registers.PCw + BranchOffset) & 0xffff;

	switch (NextByte & 0xF0)
	{
		case 0xB0: /* BCS */
			NAMED(bOpBody)(OpAddress,  NAMED(CheckCarry)(),    NAMED(CheckEmulation)());
			return;
		case 0x90: /* BCC */
			NAMED(bOpBody)(OpAddress, !NAMED(CheckCarry)(),    NAMED(CheckEmulation)());
			return;
		case 0xF0: /* BEQ */
			NAMED(bOpBody)(OpAddress,  NAMED(CheckZero)(),     NAMED(CheckEmulation)());
			return;
		case 0xD0: /* BNE */
			NAMED(bOpBody)(OpAddress, !NAMED(CheckZero)(),     NAMED(CheckEmulation)());
			return;
		case 0x30: /* BMI */
			NAMED(bOpBody)(OpAddress,  NAMED(CheckNegative)(), NAMED(CheckEmulation)());
			return;
		case 0x10: /* BPL */
			NAMED(bOpBody)(OpAddress, !NAMED(CheckNegative)(), NAMED(CheckEmulation)());
			return;
		case 0x70: /* BVS */
			NAMED(bOpBody)(OpAddress,  NAMED(CheckOverflow)(), NAMED(CheckEmulation)());
			return;
		case 0x50: /* BVC */
			NAMED(bOpBody)(OpAddress, !NAMED(CheckOverflow)(), NAMED(CheckEmulation)());
			return;
		case 0x80: /* BRA */
			NAMED(bOpBody)(OpAddress,  true,                   NAMED(CheckEmulation)());
			return;
	}
}

SCPU                    NAME;
CONCAT(S, NAMED(Extra)) NAMED(Extra);

/* Opcode Table Definitions */
#define OPCODE_TAB_E1                                                                                                              \
static const SOpcode NAMED(Opcodes)[] =                                                                                            \
{NAMED(Op00),     NAMED(Op01E1),   NAMED(Op02),   NAMED(Op03M1), NAMED(Op04M1),   NAMED(Op05M1),   NAMED(Op06M1),   NAMED(Op07M1), \
 NAMED(Op08E1),   NAMED(Op09M1),   NAMED(Op0AM1), NAMED(Op0BE1), NAMED(Op0CM1),   NAMED(Op0DM1),   NAMED(Op0EM1),   NAMED(Op0FM1), \
 NAMED(Op10E1),   NAMED(Op11E1),   NAMED(Op12E1), NAMED(Op13M1), NAMED(Op14M1),   NAMED(Op15E1),   NAMED(Op16E1),   NAMED(Op17M1), \
 NAMED(Op18),     NAMED(Op19M1X1), NAMED(Op1AM1), NAMED(Op1B),   NAMED(Op1CM1),   NAMED(Op1DM1X1), NAMED(Op1EM1X1), NAMED(Op1FM1), \
 NAMED(Op20E1),   NAMED(Op21E1),   NAMED(Op22E1), NAMED(Op23M1), NAMED(Op24M1),   NAMED(Op25M1),   NAMED(Op26M1),   NAMED(Op27M1), \
 NAMED(Op28E1),   NAMED(Op29M1),   NAMED(Op2AM1), NAMED(Op2BE1), NAMED(Op2CM1),   NAMED(Op2DM1),   NAMED(Op2EM1),   NAMED(Op2FM1), \
 NAMED(Op30E1),   NAMED(Op31E1),   NAMED(Op32E1), NAMED(Op33M1), NAMED(Op34E1),   NAMED(Op35E1),   NAMED(Op36E1),   NAMED(Op37M1), \
 NAMED(Op38),     NAMED(Op39M1X1), NAMED(Op3AM1), NAMED(Op3B),   NAMED(Op3CM1X1), NAMED(Op3DM1X1), NAMED(Op3EM1X1), NAMED(Op3FM1), \
 NAMED(Op40Slow), NAMED(Op41E1),   NAMED(Op42),   NAMED(Op43M1), NAMED(Op44X1),   NAMED(Op45M1),   NAMED(Op46M1),   NAMED(Op47M1), \
 NAMED(Op48E1),   NAMED(Op49M1),   NAMED(Op4AM1), NAMED(Op4BE1), NAMED(Op4C),     NAMED(Op4DM1),   NAMED(Op4EM1),   NAMED(Op4FM1), \
 NAMED(Op50E1),   NAMED(Op51E1),   NAMED(Op52E1), NAMED(Op53M1), NAMED(Op54X1),   NAMED(Op55E1),   NAMED(Op56E1),   NAMED(Op57M1), \
 NAMED(Op58),     NAMED(Op59M1X1), NAMED(Op5AE1), NAMED(Op5B),   NAMED(Op5C),     NAMED(Op5DM1X1), NAMED(Op5EM1X1), NAMED(Op5FM1), \
 NAMED(Op60E1),   NAMED(Op61E1),   NAMED(Op62E1), NAMED(Op63M1), NAMED(Op64M1),   NAMED(Op65M1),   NAMED(Op66M1),   NAMED(Op67M1), \
 NAMED(Op68E1),   NAMED(Op69M1),   NAMED(Op6AM1), NAMED(Op6BE1), NAMED(Op6C),     NAMED(Op6DM1),   NAMED(Op6EM1),   NAMED(Op6FM1), \
 NAMED(Op70E1),   NAMED(Op71E1),   NAMED(Op72E1), NAMED(Op73M1), NAMED(Op74E1),   NAMED(Op75E1),   NAMED(Op76E1),   NAMED(Op77M1), \
 NAMED(Op78),     NAMED(Op79M1X1), NAMED(Op7AE1), NAMED(Op7B),   NAMED(Op7C),     NAMED(Op7DM1X1), NAMED(Op7EM1X1), NAMED(Op7FM1), \
 NAMED(Op80E1),   NAMED(Op81E1),   NAMED(Op82),   NAMED(Op83M1), NAMED(Op84X1),   NAMED(Op85M1),   NAMED(Op86X1),   NAMED(Op87M1), \
 NAMED(Op88X1),   NAMED(Op89M1),   NAMED(Op8AM1), NAMED(Op8BE1), NAMED(Op8CX1),   NAMED(Op8DM1),   NAMED(Op8EX1),   NAMED(Op8FM1), \
 NAMED(Op90E1),   NAMED(Op91E1),   NAMED(Op92E1), NAMED(Op93M1), NAMED(Op94E1),   NAMED(Op95E1),   NAMED(Op96E1),   NAMED(Op97M1), \
 NAMED(Op98M1),   NAMED(Op99M1X1), NAMED(Op9A),   NAMED(Op9BX1), NAMED(Op9CM1),   NAMED(Op9DM1X1), NAMED(Op9EM1X1), NAMED(Op9FM1), \
 NAMED(OpA0X1),   NAMED(OpA1E1),   NAMED(OpA2X1), NAMED(OpA3M1), NAMED(OpA4X1),   NAMED(OpA5M1),   NAMED(OpA6X1),   NAMED(OpA7M1), \
 NAMED(OpA8X1),   NAMED(OpA9M1),   NAMED(OpAAX1), NAMED(OpABE1), NAMED(OpACX1),   NAMED(OpADM1),   NAMED(OpAEX1),   NAMED(OpAFM1), \
 NAMED(OpB0E1),   NAMED(OpB1E1),   NAMED(OpB2E1), NAMED(OpB3M1), NAMED(OpB4E1),   NAMED(OpB5E1),   NAMED(OpB6E1),   NAMED(OpB7M1), \
 NAMED(OpB8),     NAMED(OpB9M1X1), NAMED(OpBAX1), NAMED(OpBBX1), NAMED(OpBCX1),   NAMED(OpBDM1X1), NAMED(OpBEX1),   NAMED(OpBFM1), \
 NAMED(OpC0X1),   NAMED(OpC1E1),   NAMED(OpC2),   NAMED(OpC3M1), NAMED(OpC4X1),   NAMED(OpC5M1),   NAMED(OpC6M1),   NAMED(OpC7M1), \
 NAMED(OpC8X1),   NAMED(OpC9M1),   NAMED(OpCAX1), NAMED(OpCB),   NAMED(OpCCX1),   NAMED(OpCDM1),   NAMED(OpCEM1),   NAMED(OpCFM1), \
 NAMED(OpD0E1),   NAMED(OpD1E1),   NAMED(OpD2E1), NAMED(OpD3M1), NAMED(OpD4E1),   NAMED(OpD5E1),   NAMED(OpD6E1),   NAMED(OpD7M1), \
 NAMED(OpD8),     NAMED(OpD9M1X1), NAMED(OpDAE1), NAMED(OpDB),   NAMED(OpDC),     NAMED(OpDDM1X1), NAMED(OpDEM1X1), NAMED(OpDFM1), \
 NAMED(OpE0X1),   NAMED(OpE1E1),   NAMED(OpE2),   NAMED(OpE3M1), NAMED(OpE4X1),   NAMED(OpE5M1),   NAMED(OpE6M1),   NAMED(OpE7M1), \
 NAMED(OpE8X1),   NAMED(OpE9M1),   NAMED(OpEA),   NAMED(OpEB),   NAMED(OpECX1),   NAMED(OpEDM1),   NAMED(OpEEM1),   NAMED(OpEFM1), \
 NAMED(OpF0E1),   NAMED(OpF1E1),   NAMED(OpF2E1), NAMED(OpF3M1), NAMED(OpF4E1),   NAMED(OpF5E1),   NAMED(OpF6E1),   NAMED(OpF7M1), \
 NAMED(OpF8),     NAMED(OpF9M1X1), NAMED(OpFAE1), NAMED(OpFB),   NAMED(OpFCE1),   NAMED(OpFDM1X1), NAMED(OpFEM1X1), NAMED(OpFFM1)}

#define OPCODE_TAB_M1X1                                                                                                                \
static const SOpcode NAMED(Opcodes)[] =                                                                                                \
{NAMED(Op00),     NAMED(Op01E0M1),   NAMED(Op02),     NAMED(Op03M1), NAMED(Op04M1),   NAMED(Op05M1),   NAMED(Op06M1),   NAMED(Op07M1), \
 NAMED(Op08E0),   NAMED(Op09M1),     NAMED(Op0AM1),   NAMED(Op0BE0), NAMED(Op0CM1),   NAMED(Op0DM1),   NAMED(Op0EM1),   NAMED(Op0FM1), \
 NAMED(Op10E0),   NAMED(Op11E0M1X1), NAMED(Op12E0M1), NAMED(Op13M1), NAMED(Op14M1),   NAMED(Op15E0M1), NAMED(Op16E0M1), NAMED(Op17M1), \
 NAMED(Op18),     NAMED(Op19M1X1),   NAMED(Op1AM1),   NAMED(Op1B),   NAMED(Op1CM1),   NAMED(Op1DM1X1), NAMED(Op1EM1X1), NAMED(Op1FM1), \
 NAMED(Op20E0),   NAMED(Op21E0M1),   NAMED(Op22E0),   NAMED(Op23M1), NAMED(Op24M1),   NAMED(Op25M1),   NAMED(Op26M1),   NAMED(Op27M1), \
 NAMED(Op28E0),   NAMED(Op29M1),     NAMED(Op2AM1),   NAMED(Op2BE0), NAMED(Op2CM1),   NAMED(Op2DM1),   NAMED(Op2EM1),   NAMED(Op2FM1), \
 NAMED(Op30E0),   NAMED(Op31E0M1X1), NAMED(Op32E0M1), NAMED(Op33M1), NAMED(Op34E0M1), NAMED(Op35E0M1), NAMED(Op36E0M1), NAMED(Op37M1), \
 NAMED(Op38),     NAMED(Op39M1X1),   NAMED(Op3AM1),   NAMED(Op3B),   NAMED(Op3CM1X1), NAMED(Op3DM1X1), NAMED(Op3EM1X1), NAMED(Op3FM1), \
 NAMED(Op40Slow), NAMED(Op41E0M1),   NAMED(Op42),     NAMED(Op43M1), NAMED(Op44X1),   NAMED(Op45M1),   NAMED(Op46M1),   NAMED(Op47M1), \
 NAMED(Op48E0M1), NAMED(Op49M1),     NAMED(Op4AM1),   NAMED(Op4BE0), NAMED(Op4C),     NAMED(Op4DM1),   NAMED(Op4EM1),   NAMED(Op4FM1), \
 NAMED(Op50E0),   NAMED(Op51E0M1X1), NAMED(Op52E0M1), NAMED(Op53M1), NAMED(Op54X1),   NAMED(Op55E0M1), NAMED(Op56E0M1), NAMED(Op57M1), \
 NAMED(Op58),     NAMED(Op59M1X1),   NAMED(Op5AE0X1), NAMED(Op5B),   NAMED(Op5C),     NAMED(Op5DM1X1), NAMED(Op5EM1X1), NAMED(Op5FM1), \
 NAMED(Op60E0),   NAMED(Op61E0M1),   NAMED(Op62E0),   NAMED(Op63M1), NAMED(Op64M1),   NAMED(Op65M1),   NAMED(Op66M1),   NAMED(Op67M1), \
 NAMED(Op68E0M1), NAMED(Op69M1),     NAMED(Op6AM1),   NAMED(Op6BE0), NAMED(Op6C),     NAMED(Op6DM1),   NAMED(Op6EM1),   NAMED(Op6FM1), \
 NAMED(Op70E0),   NAMED(Op71E0M1X1), NAMED(Op72E0M1), NAMED(Op73M1), NAMED(Op74E0M1), NAMED(Op75E0M1), NAMED(Op76E0M1), NAMED(Op77M1), \
 NAMED(Op78),     NAMED(Op79M1X1),   NAMED(Op7AE0X1), NAMED(Op7B),   NAMED(Op7C),     NAMED(Op7DM1X1), NAMED(Op7EM1X1), NAMED(Op7FM1), \
 NAMED(Op80E0),   NAMED(Op81E0M1),   NAMED(Op82),     NAMED(Op83M1), NAMED(Op84X1),   NAMED(Op85M1),   NAMED(Op86X1),   NAMED(Op87M1), \
 NAMED(Op88X1),   NAMED(Op89M1),     NAMED(Op8AM1),   NAMED(Op8BE0), NAMED(Op8CX1),   NAMED(Op8DM1),   NAMED(Op8EX1),   NAMED(Op8FM1), \
 NAMED(Op90E0),   NAMED(Op91E0M1X1), NAMED(Op92E0M1), NAMED(Op93M1), NAMED(Op94E0X1), NAMED(Op95E0M1), NAMED(Op96E0X1), NAMED(Op97M1), \
 NAMED(Op98M1),   NAMED(Op99M1X1),   NAMED(Op9A),     NAMED(Op9BX1), NAMED(Op9CM1),   NAMED(Op9DM1X1), NAMED(Op9EM1X1), NAMED(Op9FM1), \
 NAMED(OpA0X1),   NAMED(OpA1E0M1),   NAMED(OpA2X1),   NAMED(OpA3M1), NAMED(OpA4X1),   NAMED(OpA5M1),   NAMED(OpA6X1),   NAMED(OpA7M1), \
 NAMED(OpA8X1),   NAMED(OpA9M1),     NAMED(OpAAX1),   NAMED(OpABE0), NAMED(OpACX1),   NAMED(OpADM1),   NAMED(OpAEX1),   NAMED(OpAFM1), \
 NAMED(OpB0E0),   NAMED(OpB1E0M1X1), NAMED(OpB2E0M1), NAMED(OpB3M1), NAMED(OpB4E0X1), NAMED(OpB5E0M1), NAMED(OpB6E0X1), NAMED(OpB7M1), \
 NAMED(OpB8),     NAMED(OpB9M1X1),   NAMED(OpBAX1),   NAMED(OpBBX1), NAMED(OpBCX1),   NAMED(OpBDM1X1), NAMED(OpBEX1),   NAMED(OpBFM1), \
 NAMED(OpC0X1),   NAMED(OpC1E0M1),   NAMED(OpC2),     NAMED(OpC3M1), NAMED(OpC4X1),   NAMED(OpC5M1),   NAMED(OpC6M1),   NAMED(OpC7M1), \
 NAMED(OpC8X1),   NAMED(OpC9M1),     NAMED(OpCAX1),   NAMED(OpCB),   NAMED(OpCCX1),   NAMED(OpCDM1),   NAMED(OpCEM1),   NAMED(OpCFM1), \
 NAMED(OpD0E0),   NAMED(OpD1E0M1X1), NAMED(OpD2E0M1), NAMED(OpD3M1), NAMED(OpD4E0),   NAMED(OpD5E0M1), NAMED(OpD6E0M1), NAMED(OpD7M1), \
 NAMED(OpD8),     NAMED(OpD9M1X1),   NAMED(OpDAE0X1), NAMED(OpDB),   NAMED(OpDC),     NAMED(OpDDM1X1), NAMED(OpDEM1X1), NAMED(OpDFM1), \
 NAMED(OpE0X1),   NAMED(OpE1E0M1),   NAMED(OpE2),     NAMED(OpE3M1), NAMED(OpE4X1),   NAMED(OpE5M1),   NAMED(OpE6M1),   NAMED(OpE7M1), \
 NAMED(OpE8X1),   NAMED(OpE9M1),     NAMED(OpEA),     NAMED(OpEB),   NAMED(OpECX1),   NAMED(OpEDM1),   NAMED(OpEEM1),   NAMED(OpEFM1), \
 NAMED(OpF0E0),   NAMED(OpF1E0M1X1), NAMED(OpF2E0M1), NAMED(OpF3M1), NAMED(OpF4E0),   NAMED(OpF5E0M1), NAMED(OpF6E0M1), NAMED(OpF7M1), \
 NAMED(OpF8),     NAMED(OpF9M1X1),   NAMED(OpFAE0X1), NAMED(OpFB),   NAMED(OpFCE0),   NAMED(OpFDM1X1), NAMED(OpFEM1X1), NAMED(OpFFM1)}

#define OPCODE_TAB_M1X0                                                                                                                \
static const SOpcode NAMED(Opcodes)[] =                                                                                                \
{NAMED(Op00),     NAMED(Op01E0M1),   NAMED(Op02),     NAMED(Op03M1), NAMED(Op04M1),   NAMED(Op05M1),   NAMED(Op06M1),   NAMED(Op07M1), \
 NAMED(Op08E0),   NAMED(Op09M1),     NAMED(Op0AM1),   NAMED(Op0BE0), NAMED(Op0CM1),   NAMED(Op0DM1),   NAMED(Op0EM1),   NAMED(Op0FM1), \
 NAMED(Op10E0),   NAMED(Op11E0M1X0), NAMED(Op12E0M1), NAMED(Op13M1), NAMED(Op14M1),   NAMED(Op15E0M1), NAMED(Op16E0M1), NAMED(Op17M1), \
 NAMED(Op18),     NAMED(Op19M1X0),   NAMED(Op1AM1),   NAMED(Op1B),   NAMED(Op1CM1),   NAMED(Op1DM1X0), NAMED(Op1EM1X0), NAMED(Op1FM1), \
 NAMED(Op20E0),   NAMED(Op21E0M1),   NAMED(Op22E0),   NAMED(Op23M1), NAMED(Op24M1),   NAMED(Op25M1),   NAMED(Op26M1),   NAMED(Op27M1), \
 NAMED(Op28E0),   NAMED(Op29M1),     NAMED(Op2AM1),   NAMED(Op2BE0), NAMED(Op2CM1),   NAMED(Op2DM1),   NAMED(Op2EM1),   NAMED(Op2FM1), \
 NAMED(Op30E0),   NAMED(Op31E0M1X0), NAMED(Op32E0M1), NAMED(Op33M1), NAMED(Op34E0M1), NAMED(Op35E0M1), NAMED(Op36E0M1), NAMED(Op37M1), \
 NAMED(Op38),     NAMED(Op39M1X0),   NAMED(Op3AM1),   NAMED(Op3B),   NAMED(Op3CM1X0), NAMED(Op3DM1X0), NAMED(Op3EM1X0), NAMED(Op3FM1), \
 NAMED(Op40Slow), NAMED(Op41E0M1),   NAMED(Op42),     NAMED(Op43M1), NAMED(Op44X0),   NAMED(Op45M1),   NAMED(Op46M1),   NAMED(Op47M1), \
 NAMED(Op48E0M1), NAMED(Op49M1),     NAMED(Op4AM1),   NAMED(Op4BE0), NAMED(Op4C),     NAMED(Op4DM1),   NAMED(Op4EM1),   NAMED(Op4FM1), \
 NAMED(Op50E0),   NAMED(Op51E0M1X0), NAMED(Op52E0M1), NAMED(Op53M1), NAMED(Op54X0),   NAMED(Op55E0M1), NAMED(Op56E0M1), NAMED(Op57M1), \
 NAMED(Op58),     NAMED(Op59M1X0),   NAMED(Op5AE0X0), NAMED(Op5B),   NAMED(Op5C),     NAMED(Op5DM1X0), NAMED(Op5EM1X0), NAMED(Op5FM1), \
 NAMED(Op60E0),   NAMED(Op61E0M1),   NAMED(Op62E0),   NAMED(Op63M1), NAMED(Op64M1),   NAMED(Op65M1),   NAMED(Op66M1),   NAMED(Op67M1), \
 NAMED(Op68E0M1), NAMED(Op69M1),     NAMED(Op6AM1),   NAMED(Op6BE0), NAMED(Op6C),     NAMED(Op6DM1),   NAMED(Op6EM1),   NAMED(Op6FM1), \
 NAMED(Op70E0),   NAMED(Op71E0M1X0), NAMED(Op72E0M1), NAMED(Op73M1), NAMED(Op74E0M1), NAMED(Op75E0M1), NAMED(Op76E0M1), NAMED(Op77M1), \
 NAMED(Op78),     NAMED(Op79M1X0),   NAMED(Op7AE0X0), NAMED(Op7B),   NAMED(Op7C),     NAMED(Op7DM1X0), NAMED(Op7EM1X0), NAMED(Op7FM1), \
 NAMED(Op80E0),   NAMED(Op81E0M1),   NAMED(Op82),     NAMED(Op83M1), NAMED(Op84X0),   NAMED(Op85M1),   NAMED(Op86X0),   NAMED(Op87M1), \
 NAMED(Op88X0),   NAMED(Op89M1),     NAMED(Op8AM1),   NAMED(Op8BE0), NAMED(Op8CX0),   NAMED(Op8DM1),   NAMED(Op8EX0),   NAMED(Op8FM1), \
 NAMED(Op90E0),   NAMED(Op91E0M1X0), NAMED(Op92E0M1), NAMED(Op93M1), NAMED(Op94E0X0), NAMED(Op95E0M1), NAMED(Op96E0X0), NAMED(Op97M1), \
 NAMED(Op98M1),   NAMED(Op99M1X0),   NAMED(Op9A),     NAMED(Op9BX0), NAMED(Op9CM1),   NAMED(Op9DM1X0), NAMED(Op9EM1X0), NAMED(Op9FM1), \
 NAMED(OpA0X0),   NAMED(OpA1E0M1),   NAMED(OpA2X0),   NAMED(OpA3M1), NAMED(OpA4X0),   NAMED(OpA5M1),   NAMED(OpA6X0),   NAMED(OpA7M1), \
 NAMED(OpA8X0),   NAMED(OpA9M1),     NAMED(OpAAX0),   NAMED(OpABE0), NAMED(OpACX0),   NAMED(OpADM1),   NAMED(OpAEX0),   NAMED(OpAFM1), \
 NAMED(OpB0E0),   NAMED(OpB1E0M1X0), NAMED(OpB2E0M1), NAMED(OpB3M1), NAMED(OpB4E0X0), NAMED(OpB5E0M1), NAMED(OpB6E0X0), NAMED(OpB7M1), \
 NAMED(OpB8),     NAMED(OpB9M1X0),   NAMED(OpBAX0),   NAMED(OpBBX0), NAMED(OpBCX0),   NAMED(OpBDM1X0), NAMED(OpBEX0),   NAMED(OpBFM1), \
 NAMED(OpC0X0),   NAMED(OpC1E0M1),   NAMED(OpC2),     NAMED(OpC3M1), NAMED(OpC4X0),   NAMED(OpC5M1),   NAMED(OpC6M1),   NAMED(OpC7M1), \
 NAMED(OpC8X0),   NAMED(OpC9M1),     NAMED(OpCAX0),   NAMED(OpCB),   NAMED(OpCCX0),   NAMED(OpCDM1),   NAMED(OpCEM1),   NAMED(OpCFM1), \
 NAMED(OpD0E0),   NAMED(OpD1E0M1X0), NAMED(OpD2E0M1), NAMED(OpD3M1), NAMED(OpD4E0),   NAMED(OpD5E0M1), NAMED(OpD6E0M1), NAMED(OpD7M1), \
 NAMED(OpD8),     NAMED(OpD9M1X0),   NAMED(OpDAE0X0), NAMED(OpDB),   NAMED(OpDC),     NAMED(OpDDM1X0), NAMED(OpDEM1X0), NAMED(OpDFM1), \
 NAMED(OpE0X0),   NAMED(OpE1E0M1),   NAMED(OpE2),     NAMED(OpE3M1), NAMED(OpE4X0),   NAMED(OpE5M1),   NAMED(OpE6M1),   NAMED(OpE7M1), \
 NAMED(OpE8X0),   NAMED(OpE9M1),     NAMED(OpEA),     NAMED(OpEB),   NAMED(OpECX0),   NAMED(OpEDM1),   NAMED(OpEEM1),   NAMED(OpEFM1), \
 NAMED(OpF0E0),   NAMED(OpF1E0M1X0), NAMED(OpF2E0M1), NAMED(OpF3M1), NAMED(OpF4E0),   NAMED(OpF5E0M1), NAMED(OpF6E0M1), NAMED(OpF7M1), \
 NAMED(OpF8),     NAMED(OpF9M1X0),   NAMED(OpFAE0X0), NAMED(OpFB),   NAMED(OpFCE0),   NAMED(OpFDM1X0), NAMED(OpFEM1X0), NAMED(OpFFM1)}

#define OPCODE_TAB_M0X0                                                                                                                \
static const SOpcode NAMED(Opcodes)[] =                                                                                                \
{NAMED(Op00),     NAMED(Op01E0M0),   NAMED(Op02),     NAMED(Op03M0), NAMED(Op04M0),   NAMED(Op05M0),   NAMED(Op06M0),   NAMED(Op07M0), \
 NAMED(Op08E0),   NAMED(Op09M0),     NAMED(Op0AM0),   NAMED(Op0BE0), NAMED(Op0CM0),   NAMED(Op0DM0),   NAMED(Op0EM0),   NAMED(Op0FM0), \
 NAMED(Op10E0),   NAMED(Op11E0M0X0), NAMED(Op12E0M0), NAMED(Op13M0), NAMED(Op14M0),   NAMED(Op15E0M0), NAMED(Op16E0M0), NAMED(Op17M0), \
 NAMED(Op18),     NAMED(Op19M0X0),   NAMED(Op1AM0),   NAMED(Op1B),   NAMED(Op1CM0),   NAMED(Op1DM0X0), NAMED(Op1EM0X0), NAMED(Op1FM0), \
 NAMED(Op20E0),   NAMED(Op21E0M0),   NAMED(Op22E0),   NAMED(Op23M0), NAMED(Op24M0),   NAMED(Op25M0),   NAMED(Op26M0),   NAMED(Op27M0), \
 NAMED(Op28E0),   NAMED(Op29M0),     NAMED(Op2AM0),   NAMED(Op2BE0), NAMED(Op2CM0),   NAMED(Op2DM0),   NAMED(Op2EM0),   NAMED(Op2FM0), \
 NAMED(Op30E0),   NAMED(Op31E0M0X0), NAMED(Op32E0M0), NAMED(Op33M0), NAMED(Op34E0M0), NAMED(Op35E0M0), NAMED(Op36E0M0), NAMED(Op37M0), \
 NAMED(Op38),     NAMED(Op39M0X0),   NAMED(Op3AM0),   NAMED(Op3B),   NAMED(Op3CM0X0), NAMED(Op3DM0X0), NAMED(Op3EM0X0), NAMED(Op3FM0), \
 NAMED(Op40Slow), NAMED(Op41E0M0),   NAMED(Op42),     NAMED(Op43M0), NAMED(Op44X0),   NAMED(Op45M0),   NAMED(Op46M0),   NAMED(Op47M0), \
 NAMED(Op48E0M0), NAMED(Op49M0),     NAMED(Op4AM0),   NAMED(Op4BE0), NAMED(Op4C),     NAMED(Op4DM0),   NAMED(Op4EM0),   NAMED(Op4FM0), \
 NAMED(Op50E0),   NAMED(Op51E0M0X0), NAMED(Op52E0M0), NAMED(Op53M0), NAMED(Op54X0),   NAMED(Op55E0M0), NAMED(Op56E0M0), NAMED(Op57M0), \
 NAMED(Op58),     NAMED(Op59M0X0),   NAMED(Op5AE0X0), NAMED(Op5B),   NAMED(Op5C),     NAMED(Op5DM0X0), NAMED(Op5EM0X0), NAMED(Op5FM0), \
 NAMED(Op60E0),   NAMED(Op61E0M0),   NAMED(Op62E0),   NAMED(Op63M0), NAMED(Op64M0),   NAMED(Op65M0),   NAMED(Op66M0),   NAMED(Op67M0), \
 NAMED(Op68E0M0), NAMED(Op69M0),     NAMED(Op6AM0),   NAMED(Op6BE0), NAMED(Op6C),     NAMED(Op6DM0),   NAMED(Op6EM0),   NAMED(Op6FM0), \
 NAMED(Op70E0),   NAMED(Op71E0M0X0), NAMED(Op72E0M0), NAMED(Op73M0), NAMED(Op74E0M0), NAMED(Op75E0M0), NAMED(Op76E0M0), NAMED(Op77M0), \
 NAMED(Op78),     NAMED(Op79M0X0),   NAMED(Op7AE0X0), NAMED(Op7B),   NAMED(Op7C),     NAMED(Op7DM0X0), NAMED(Op7EM0X0), NAMED(Op7FM0), \
 NAMED(Op80E0),   NAMED(Op81E0M0),   NAMED(Op82),     NAMED(Op83M0), NAMED(Op84X0),   NAMED(Op85M0),   NAMED(Op86X0),   NAMED(Op87M0), \
 NAMED(Op88X0),   NAMED(Op89M0),     NAMED(Op8AM0),   NAMED(Op8BE0), NAMED(Op8CX0),   NAMED(Op8DM0),   NAMED(Op8EX0),   NAMED(Op8FM0), \
 NAMED(Op90E0),   NAMED(Op91E0M0X0), NAMED(Op92E0M0), NAMED(Op93M0), NAMED(Op94E0X0), NAMED(Op95E0M0), NAMED(Op96E0X0), NAMED(Op97M0), \
 NAMED(Op98M0),   NAMED(Op99M0X0),   NAMED(Op9A),     NAMED(Op9BX0), NAMED(Op9CM0),   NAMED(Op9DM0X0), NAMED(Op9EM0X0), NAMED(Op9FM0), \
 NAMED(OpA0X0),   NAMED(OpA1E0M0),   NAMED(OpA2X0),   NAMED(OpA3M0), NAMED(OpA4X0),   NAMED(OpA5M0),   NAMED(OpA6X0),   NAMED(OpA7M0), \
 NAMED(OpA8X0),   NAMED(OpA9M0),     NAMED(OpAAX0),   NAMED(OpABE0), NAMED(OpACX0),   NAMED(OpADM0),   NAMED(OpAEX0),   NAMED(OpAFM0), \
 NAMED(OpB0E0),   NAMED(OpB1E0M0X0), NAMED(OpB2E0M0), NAMED(OpB3M0), NAMED(OpB4E0X0), NAMED(OpB5E0M0), NAMED(OpB6E0X0), NAMED(OpB7M0), \
 NAMED(OpB8),     NAMED(OpB9M0X0),   NAMED(OpBAX0),   NAMED(OpBBX0), NAMED(OpBCX0),   NAMED(OpBDM0X0), NAMED(OpBEX0),   NAMED(OpBFM0), \
 NAMED(OpC0X0),   NAMED(OpC1E0M0),   NAMED(OpC2),     NAMED(OpC3M0), NAMED(OpC4X0),   NAMED(OpC5M0),   NAMED(OpC6M0),   NAMED(OpC7M0), \
 NAMED(OpC8X0),   NAMED(OpC9M0),     NAMED(OpCAX0),   NAMED(OpCB),   NAMED(OpCCX0),   NAMED(OpCDM0),   NAMED(OpCEM0),   NAMED(OpCFM0), \
 NAMED(OpD0E0),   NAMED(OpD1E0M0X0), NAMED(OpD2E0M0), NAMED(OpD3M0), NAMED(OpD4E0),   NAMED(OpD5E0M0), NAMED(OpD6E0M0), NAMED(OpD7M0), \
 NAMED(OpD8),     NAMED(OpD9M0X0),   NAMED(OpDAE0X0), NAMED(OpDB),   NAMED(OpDC),     NAMED(OpDDM0X0), NAMED(OpDEM0X0), NAMED(OpDFM0), \
 NAMED(OpE0X0),   NAMED(OpE1E0M0),   NAMED(OpE2),     NAMED(OpE3M0), NAMED(OpE4X0),   NAMED(OpE5M0),   NAMED(OpE6M0),   NAMED(OpE7M0), \
 NAMED(OpE8X0),   NAMED(OpE9M0),     NAMED(OpEA),     NAMED(OpEB),   NAMED(OpECX0),   NAMED(OpEDM0),   NAMED(OpEEM0),   NAMED(OpEFM0), \
 NAMED(OpF0E0),   NAMED(OpF1E0M0X0), NAMED(OpF2E0M0), NAMED(OpF3M0), NAMED(OpF4E0),   NAMED(OpF5E0M0), NAMED(OpF6E0M0), NAMED(OpF7M0), \
 NAMED(OpF8),     NAMED(OpF9M0X0),   NAMED(OpFAE0X0), NAMED(OpFB),   NAMED(OpFCE0),   NAMED(OpFDM0X0), NAMED(OpFEM0X0), NAMED(OpFFM0)}

#define OPCODE_TAB_M0X1                                                                                                                \
static const SOpcode NAMED(Opcodes)[] =                                                                                                \
{NAMED(Op00),     NAMED(Op01E0M0),   NAMED(Op02),     NAMED(Op03M0), NAMED(Op04M0),   NAMED(Op05M0),   NAMED(Op06M0),   NAMED(Op07M0), \
 NAMED(Op08E0),   NAMED(Op09M0),     NAMED(Op0AM0),   NAMED(Op0BE0), NAMED(Op0CM0),   NAMED(Op0DM0),   NAMED(Op0EM0),   NAMED(Op0FM0), \
 NAMED(Op10E0),   NAMED(Op11E0M0X1), NAMED(Op12E0M0), NAMED(Op13M0), NAMED(Op14M0),   NAMED(Op15E0M0), NAMED(Op16E0M0), NAMED(Op17M0), \
 NAMED(Op18),     NAMED(Op19M0X1),   NAMED(Op1AM0),   NAMED(Op1B),   NAMED(Op1CM0),   NAMED(Op1DM0X1), NAMED(Op1EM0X1), NAMED(Op1FM0), \
 NAMED(Op20E0),   NAMED(Op21E0M0),   NAMED(Op22E0),   NAMED(Op23M0), NAMED(Op24M0),   NAMED(Op25M0),   NAMED(Op26M0),   NAMED(Op27M0), \
 NAMED(Op28E0),   NAMED(Op29M0),     NAMED(Op2AM0),   NAMED(Op2BE0), NAMED(Op2CM0),   NAMED(Op2DM0),   NAMED(Op2EM0),   NAMED(Op2FM0), \
 NAMED(Op30E0),   NAMED(Op31E0M0X1), NAMED(Op32E0M0), NAMED(Op33M0), NAMED(Op34E0M0), NAMED(Op35E0M0), NAMED(Op36E0M0), NAMED(Op37M0), \
 NAMED(Op38),     NAMED(Op39M0X1),   NAMED(Op3AM0),   NAMED(Op3B),   NAMED(Op3CM0X1), NAMED(Op3DM0X1), NAMED(Op3EM0X1), NAMED(Op3FM0), \
 NAMED(Op40Slow), NAMED(Op41E0M0),   NAMED(Op42),     NAMED(Op43M0), NAMED(Op44X1),   NAMED(Op45M0),   NAMED(Op46M0),   NAMED(Op47M0), \
 NAMED(Op48E0M0), NAMED(Op49M0),     NAMED(Op4AM0),   NAMED(Op4BE0), NAMED(Op4C),     NAMED(Op4DM0),   NAMED(Op4EM0),   NAMED(Op4FM0), \
 NAMED(Op50E0),   NAMED(Op51E0M0X1), NAMED(Op52E0M0), NAMED(Op53M0), NAMED(Op54X1),   NAMED(Op55E0M0), NAMED(Op56E0M0), NAMED(Op57M0), \
 NAMED(Op58),     NAMED(Op59M0X1),   NAMED(Op5AE0X1), NAMED(Op5B),   NAMED(Op5C),     NAMED(Op5DM0X1), NAMED(Op5EM0X1), NAMED(Op5FM0), \
 NAMED(Op60E0),   NAMED(Op61E0M0),   NAMED(Op62E0),   NAMED(Op63M0), NAMED(Op64M0),   NAMED(Op65M0),   NAMED(Op66M0),   NAMED(Op67M0), \
 NAMED(Op68E0M0), NAMED(Op69M0),     NAMED(Op6AM0),   NAMED(Op6BE0), NAMED(Op6C),     NAMED(Op6DM0),   NAMED(Op6EM0),   NAMED(Op6FM0), \
 NAMED(Op70E0),   NAMED(Op71E0M0X1), NAMED(Op72E0M0), NAMED(Op73M0), NAMED(Op74E0M0), NAMED(Op75E0M0), NAMED(Op76E0M0), NAMED(Op77M0), \
 NAMED(Op78),     NAMED(Op79M0X1),   NAMED(Op7AE0X1), NAMED(Op7B),   NAMED(Op7C),     NAMED(Op7DM0X1), NAMED(Op7EM0X1), NAMED(Op7FM0), \
 NAMED(Op80E0),   NAMED(Op81E0M0),   NAMED(Op82),     NAMED(Op83M0), NAMED(Op84X1),   NAMED(Op85M0),   NAMED(Op86X1),   NAMED(Op87M0), \
 NAMED(Op88X1),   NAMED(Op89M0),     NAMED(Op8AM0),   NAMED(Op8BE0), NAMED(Op8CX1),   NAMED(Op8DM0),   NAMED(Op8EX1),   NAMED(Op8FM0), \
 NAMED(Op90E0),   NAMED(Op91E0M0X1), NAMED(Op92E0M0), NAMED(Op93M0), NAMED(Op94E0X1), NAMED(Op95E0M0), NAMED(Op96E0X1), NAMED(Op97M0), \
 NAMED(Op98M0),   NAMED(Op99M0X1),   NAMED(Op9A),     NAMED(Op9BX1), NAMED(Op9CM0),   NAMED(Op9DM0X1), NAMED(Op9EM0X1), NAMED(Op9FM0), \
 NAMED(OpA0X1),   NAMED(OpA1E0M0),   NAMED(OpA2X1),   NAMED(OpA3M0), NAMED(OpA4X1),   NAMED(OpA5M0),   NAMED(OpA6X1),   NAMED(OpA7M0), \
 NAMED(OpA8X1),   NAMED(OpA9M0),     NAMED(OpAAX1),   NAMED(OpABE0), NAMED(OpACX1),   NAMED(OpADM0),   NAMED(OpAEX1),   NAMED(OpAFM0), \
 NAMED(OpB0E0),   NAMED(OpB1E0M0X1), NAMED(OpB2E0M0), NAMED(OpB3M0), NAMED(OpB4E0X1), NAMED(OpB5E0M0), NAMED(OpB6E0X1), NAMED(OpB7M0), \
 NAMED(OpB8),     NAMED(OpB9M0X1),   NAMED(OpBAX1),   NAMED(OpBBX1), NAMED(OpBCX1),   NAMED(OpBDM0X1), NAMED(OpBEX1),   NAMED(OpBFM0), \
 NAMED(OpC0X1),   NAMED(OpC1E0M0),   NAMED(OpC2),     NAMED(OpC3M0), NAMED(OpC4X1),   NAMED(OpC5M0),   NAMED(OpC6M0),   NAMED(OpC7M0), \
 NAMED(OpC8X1),   NAMED(OpC9M0),     NAMED(OpCAX1),   NAMED(OpCB),   NAMED(OpCCX1),   NAMED(OpCDM0),   NAMED(OpCEM0),   NAMED(OpCFM0), \
 NAMED(OpD0E0),   NAMED(OpD1E0M0X1), NAMED(OpD2E0M0), NAMED(OpD3M0), NAMED(OpD4E0),   NAMED(OpD5E0M0), NAMED(OpD6E0M0), NAMED(OpD7M0), \
 NAMED(OpD8),     NAMED(OpD9M0X1),   NAMED(OpDAE0X1), NAMED(OpDB),   NAMED(OpDC),     NAMED(OpDDM0X1), NAMED(OpDEM0X1), NAMED(OpDFM0), \
 NAMED(OpE0X1),   NAMED(OpE1E0M0),   NAMED(OpE2),     NAMED(OpE3M0), NAMED(OpE4X1),   NAMED(OpE5M0),   NAMED(OpE6M0),   NAMED(OpE7M0), \
 NAMED(OpE8X1),   NAMED(OpE9M0),     NAMED(OpEA),     NAMED(OpEB),   NAMED(OpECX1),   NAMED(OpEDM0),   NAMED(OpEEM0),   NAMED(OpEFM0), \
 NAMED(OpF0E0),   NAMED(OpF1E0M0X1), NAMED(OpF2E0M0), NAMED(OpF3M0), NAMED(OpF4E0),   NAMED(OpF5E0M0), NAMED(OpF6E0M0), NAMED(OpF7M0), \
 NAMED(OpF8),     NAMED(OpF9M0X1),   NAMED(OpFAE0X1), NAMED(OpFB),   NAMED(OpFCE0),   NAMED(OpFDM0X1), NAMED(OpFEM0X1), NAMED(OpFFM0)}

#define OPCODE_TAB_SLOW                                                                                                                  \
static const SOpcode NAMED(OpcodesSlow)[] =                                                                                              \
{NAMED(Op00),     NAMED(Op01Slow), NAMED(Op02),     NAMED(Op03Slow), NAMED(Op04Slow), NAMED(Op05Slow), NAMED(Op06Slow), NAMED(Op07Slow), \
 NAMED(Op08Slow), NAMED(Op09Slow), NAMED(Op0ASlow), NAMED(Op0BSlow), NAMED(Op0CSlow), NAMED(Op0DSlow), NAMED(Op0ESlow), NAMED(Op0FSlow), \
 NAMED(Op10Slow), NAMED(Op11Slow), NAMED(Op12Slow), NAMED(Op13Slow), NAMED(Op14Slow), NAMED(Op15Slow), NAMED(Op16Slow), NAMED(Op17Slow), \
 NAMED(Op18),     NAMED(Op19Slow), NAMED(Op1ASlow), NAMED(Op1B),     NAMED(Op1CSlow), NAMED(Op1DSlow), NAMED(Op1ESlow), NAMED(Op1FSlow), \
 NAMED(Op20Slow), NAMED(Op21Slow), NAMED(Op22Slow), NAMED(Op23Slow), NAMED(Op24Slow), NAMED(Op25Slow), NAMED(Op26Slow), NAMED(Op27Slow), \
 NAMED(Op28Slow), NAMED(Op29Slow), NAMED(Op2ASlow), NAMED(Op2BSlow), NAMED(Op2CSlow), NAMED(Op2DSlow), NAMED(Op2ESlow), NAMED(Op2FSlow), \
 NAMED(Op30Slow), NAMED(Op31Slow), NAMED(Op32Slow), NAMED(Op33Slow), NAMED(Op34Slow), NAMED(Op35Slow), NAMED(Op36Slow), NAMED(Op37Slow), \
 NAMED(Op38),     NAMED(Op39Slow), NAMED(Op3ASlow), NAMED(Op3B),     NAMED(Op3CSlow), NAMED(Op3DSlow), NAMED(Op3ESlow), NAMED(Op3FSlow), \
 NAMED(Op40Slow), NAMED(Op41Slow), NAMED(Op42),     NAMED(Op43Slow), NAMED(Op44Slow), NAMED(Op45Slow), NAMED(Op46Slow), NAMED(Op47Slow), \
 NAMED(Op48Slow), NAMED(Op49Slow), NAMED(Op4ASlow), NAMED(Op4BSlow), NAMED(Op4CSlow), NAMED(Op4DSlow), NAMED(Op4ESlow), NAMED(Op4FSlow), \
 NAMED(Op50Slow), NAMED(Op51Slow), NAMED(Op52Slow), NAMED(Op53Slow), NAMED(Op54Slow), NAMED(Op55Slow), NAMED(Op56Slow), NAMED(Op57Slow), \
 NAMED(Op58),     NAMED(Op59Slow), NAMED(Op5ASlow), NAMED(Op5B),     NAMED(Op5CSlow), NAMED(Op5DSlow), NAMED(Op5ESlow), NAMED(Op5FSlow), \
 NAMED(Op60Slow), NAMED(Op61Slow), NAMED(Op62Slow), NAMED(Op63Slow), NAMED(Op64Slow), NAMED(Op65Slow), NAMED(Op66Slow), NAMED(Op67Slow), \
 NAMED(Op68Slow), NAMED(Op69Slow), NAMED(Op6ASlow), NAMED(Op6BSlow), NAMED(Op6CSlow), NAMED(Op6DSlow), NAMED(Op6ESlow), NAMED(Op6FSlow), \
 NAMED(Op70Slow), NAMED(Op71Slow), NAMED(Op72Slow), NAMED(Op73Slow), NAMED(Op74Slow), NAMED(Op75Slow), NAMED(Op76Slow), NAMED(Op77Slow), \
 NAMED(Op78),     NAMED(Op79Slow), NAMED(Op7ASlow), NAMED(Op7B),     NAMED(Op7CSlow), NAMED(Op7DSlow), NAMED(Op7ESlow), NAMED(Op7FSlow), \
 NAMED(Op80Slow), NAMED(Op81Slow), NAMED(Op82Slow), NAMED(Op83Slow), NAMED(Op84Slow), NAMED(Op85Slow), NAMED(Op86Slow), NAMED(Op87Slow), \
 NAMED(Op88Slow), NAMED(Op89Slow), NAMED(Op8ASlow), NAMED(Op8BSlow), NAMED(Op8CSlow), NAMED(Op8DSlow), NAMED(Op8ESlow), NAMED(Op8FSlow), \
 NAMED(Op90Slow), NAMED(Op91Slow), NAMED(Op92Slow), NAMED(Op93Slow), NAMED(Op94Slow), NAMED(Op95Slow), NAMED(Op96Slow), NAMED(Op97Slow), \
 NAMED(Op98Slow), NAMED(Op99Slow), NAMED(Op9A),     NAMED(Op9BSlow), NAMED(Op9CSlow), NAMED(Op9DSlow), NAMED(Op9ESlow), NAMED(Op9FSlow), \
 NAMED(OpA0Slow), NAMED(OpA1Slow), NAMED(OpA2Slow), NAMED(OpA3Slow), NAMED(OpA4Slow), NAMED(OpA5Slow), NAMED(OpA6Slow), NAMED(OpA7Slow), \
 NAMED(OpA8Slow), NAMED(OpA9Slow), NAMED(OpAASlow), NAMED(OpABSlow), NAMED(OpACSlow), NAMED(OpADSlow), NAMED(OpAESlow), NAMED(OpAFSlow), \
 NAMED(OpB0Slow), NAMED(OpB1Slow), NAMED(OpB2Slow), NAMED(OpB3Slow), NAMED(OpB4Slow), NAMED(OpB5Slow), NAMED(OpB6Slow), NAMED(OpB7Slow), \
 NAMED(OpB8),     NAMED(OpB9Slow), NAMED(OpBASlow), NAMED(OpBBSlow), NAMED(OpBCSlow), NAMED(OpBDSlow), NAMED(OpBESlow), NAMED(OpBFSlow), \
 NAMED(OpC0Slow), NAMED(OpC1Slow), NAMED(OpC2Slow), NAMED(OpC3Slow), NAMED(OpC4Slow), NAMED(OpC5Slow), NAMED(OpC6Slow), NAMED(OpC7Slow), \
 NAMED(OpC8Slow), NAMED(OpC9Slow), NAMED(OpCASlow), NAMED(OpCB),     NAMED(OpCCSlow), NAMED(OpCDSlow), NAMED(OpCESlow), NAMED(OpCFSlow), \
 NAMED(OpD0Slow), NAMED(OpD1Slow), NAMED(OpD2Slow), NAMED(OpD3Slow), NAMED(OpD4Slow), NAMED(OpD5Slow), NAMED(OpD6Slow), NAMED(OpD7Slow), \
 NAMED(OpD8),     NAMED(OpD9Slow), NAMED(OpDASlow), NAMED(OpDB),     NAMED(OpDCSlow), NAMED(OpDDSlow), NAMED(OpDESlow), NAMED(OpDFSlow), \
 NAMED(OpE0Slow), NAMED(OpE1Slow), NAMED(OpE2Slow), NAMED(OpE3Slow), NAMED(OpE4Slow), NAMED(OpE5Slow), NAMED(OpE6Slow), NAMED(OpE7Slow), \
 NAMED(OpE8Slow), NAMED(OpE9Slow), NAMED(OpEA),     NAMED(OpEB),     NAMED(OpECSlow), NAMED(OpEDSlow), NAMED(OpEESlow), NAMED(OpEFSlow), \
 NAMED(OpF0Slow), NAMED(OpF1Slow), NAMED(OpF2Slow), NAMED(OpF3Slow), NAMED(OpF4Slow), NAMED(OpF5Slow), NAMED(OpF6Slow), NAMED(OpF7Slow), \
 NAMED(OpF8),     NAMED(OpF9Slow), NAMED(OpFASlow), NAMED(OpFB),     NAMED(OpFCSlow), NAMED(OpFDSlow), NAMED(OpFESlow), NAMED(OpFFSlow)}
