#include "addressing.i"
#include "operations.i"

#define rOp8Body(addressing, wrap, function)                     \
{                                                                \
	uint8_t val = NAME.OpenBus = PRE(GetByte)(addressing(READ)); \
	PRE(function##8)(val);                                       \
}

#define rOp16Body(addressing, wrap, function)            \
{                                                        \
	uint16_t val = PRE(GetWord)(addressing(READ), wrap); \
	NAME.OpenBus = (uint8_t) (val >> 8);                 \
	PRE(function##16)(val);                              \
}

#define rOp8(name, addressing, wrap, function) \
	static void PRE(Op##name)() rOp8Body(addressing, wrap, function)

#define rOp16(name, addressing, wrap, function) \
	static void PRE(Op##name)() rOp16Body(addressing, wrap, function)

#define rOpE1(name, addressing, wrap, function) \
	rOp8(name##E1, addressing, wrap, function)

#define rOpC(name, condition, addressing, wrap, function) \
	static void PRE(Op##name)()                           \
	{                                                     \
		if (PRE(Check##condition)())                      \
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
	PRE(function##8)(addressing(mode));             \
}

#define wmOp16Body(addressing, wrap, function, mode) \
{                                                    \
	PRE(function##16)(addressing(mode), wrap);       \
}

#define wmOpC(name, condition, addressing, wrap, function, mode)  \
	static void PRE(Op##name)()                                   \
	{                                                             \
		if (PRE(Check##condition)())                              \
			wmOp8Body(addressing, wrap, function, mode)           \
		else                                                      \
			wmOp16Body(addressing, wrap, function, mode)          \
	}

#define wOp8(name, addressing, wrap, function) \
	static void PRE(Op##name)() wmOp8Body(addressing, wrap, function, WRITE)

#define mOp8(name, addressing, wrap, function) \
	static void PRE(Op##name)() wmOp8Body(addressing, wrap, function, MODIFY)

#define wOp16(name, addressing, wrap, function) \
	static void PRE(Op##name)() wmOp16Body(addressing, wrap, function, WRITE)

#define mOp16(name, addressing, wrap, function) \
	static void PRE(Op##name)() wmOp16Body(addressing, wrap, function, MODIFY)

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

#define bOps(Name, Check, Cond) \
	static void PRE(Op##Name##E1)()   { PRE(bOpBody)(PRE(Relative)    (JUMP), Check, Cond, true); }  \
	static void PRE(Op##Name##E0)()   { PRE(bOpBody)(PRE(Relative)    (JUMP), Check, Cond, false); } \
	static void PRE(Op##Name##Slow)() { PRE(bOpBody)(PRE(RelativeSlow)(JUMP), Check, Cond, PRE(CheckEmulation)()); }

static inline bool PRE(NoCheck)(uint16_t opAddress)
{
	(void) opAddress;
	return false;
}

static inline void PRE(bOpBody)(uint16_t newPCw, bool (*check)(uint16_t), bool condition, bool emulation)
{
	pair newPC;
	newPC.W = newPCw;

	if (check(newPC.W))
		return;

	if (!condition)
	{
		PRE(SetWaitCounter)();
		return;
	}

	PRE(AddCycles)(Timings.OneCycle);

	if (emulation && NAME.Registers.PCh != newPC.B.h)
		PRE(AddCycles)(Timings.OneCycle);

	if ((NAME.Registers.PCw & ~MEMMAP_MASK) != (newPC.W & ~MEMMAP_MASK))
		PRE(SetPCBase)(NAME.ShiftedPB | newPC.W);
	else
		NAME.Registers.PCw = newPC.W;

	PRE(Shutdown)();
}

/* ADC */
static void PRE(Op69M1)()
{
	PRE(ADC8)(PRE(Immediate8)(READ));
}

static void PRE(Op69M0)()
{
	PRE(ADC16)(PRE(Immediate16)(READ));
}

static void PRE(Op69Slow)()
{
	if (PRE(CheckMemory)())
		PRE(ADC8)(PRE(Immediate8Slow)(READ));
	else
		PRE(ADC16)(PRE(Immediate16Slow)(READ));
}

rOp8 (65M1,     PRE(Direct),                           WRAP_BANK, ADC)
rOp16(65M0,     PRE(Direct),                           WRAP_BANK, ADC)
rOpM (65Slow,   PRE(DirectSlow),                       WRAP_BANK, ADC)

rOpE1(75,       PRE(DirectIndexedXE1),                 WRAP_BANK, ADC)
rOp8 (75E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, ADC)
rOp16(75E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, ADC)
rOpM (75Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, ADC)

rOpE1(72,       PRE(DirectIndirectE1),                 WRAP_NONE, ADC)
rOp8 (72E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, ADC)
rOp16(72E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, ADC)
rOpM (72Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, ADC)

rOpE1(61,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, ADC)
rOp8 (61E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, ADC)
rOp16(61E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, ADC)
rOpM (61Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, ADC)

rOpE1(71,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, ADC)
rOp8 (71E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, ADC)
rOp16(71E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, ADC)
rOp8 (71E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, ADC)
rOp16(71E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, ADC)
rOpM (71Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, ADC)

rOp8 (67M1,     PRE(DirectIndirectLong),               WRAP_NONE, ADC)
rOp16(67M0,     PRE(DirectIndirectLong),               WRAP_NONE, ADC)
rOpM (67Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, ADC)

rOp8 (77M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, ADC)
rOp16(77M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, ADC)
rOpM (77Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, ADC)

rOp8 (6DM1,     PRE(Absolute),                         WRAP_NONE, ADC)
rOp16(6DM0,     PRE(Absolute),                         WRAP_NONE, ADC)
rOpM (6DSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, ADC)

rOp8 (7DM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ADC)
rOp16(7DM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ADC)
rOp8 (7DM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ADC)
rOp16(7DM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ADC)
rOpM (7DSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, ADC)

rOp8 (79M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, ADC)
rOp16(79M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, ADC)
rOp8 (79M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, ADC)
rOp16(79M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, ADC)
rOpM (79Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, ADC)

rOp8 (6FM1,     PRE(AbsoluteLong),                     WRAP_NONE, ADC)
rOp16(6FM0,     PRE(AbsoluteLong),                     WRAP_NONE, ADC)
rOpM (6FSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, ADC)

rOp8 (7FM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, ADC)
rOp16(7FM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, ADC)
rOpM (7FSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, ADC)

rOp8 (63M1,     PRE(StackRelative),                    WRAP_NONE, ADC)
rOp16(63M0,     PRE(StackRelative),                    WRAP_NONE, ADC)
rOpM (63Slow,   PRE(StackRelativeSlow),                WRAP_NONE, ADC)

rOp8 (73M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, ADC)
rOp16(73M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, ADC)
rOpM (73Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, ADC)

/* AND */
static void PRE(Op29M1)()
{
	NAME.Registers.AL &= PRE(Immediate8)(READ);
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op29M0)()
{
	NAME.Registers.A.W &= PRE(Immediate16)(READ);
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op29Slow)()
{
	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL &= PRE(Immediate8Slow)(READ);
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W &= PRE(Immediate16Slow)(READ);
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (25M1,     PRE(Direct),                           WRAP_BANK, AND)
rOp16(25M0,     PRE(Direct),                           WRAP_BANK, AND)
rOpM (25Slow,   PRE(DirectSlow),                       WRAP_BANK, AND)

rOpE1(35,       PRE(DirectIndexedXE1),                 WRAP_BANK, AND)
rOp8 (35E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, AND)
rOp16(35E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, AND)
rOpM (35Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, AND)

rOpE1(32,       PRE(DirectIndirectE1),                 WRAP_NONE, AND)
rOp8 (32E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, AND)
rOp16(32E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, AND)
rOpM (32Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, AND)

rOpE1(21,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, AND)
rOp8 (21E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, AND)
rOp16(21E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, AND)
rOpM (21Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, AND)

rOpE1(31,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, AND)
rOp8 (31E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, AND)
rOp16(31E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, AND)
rOp8 (31E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, AND)
rOp16(31E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, AND)
rOpM (31Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, AND)

rOp8 (27M1,     PRE(DirectIndirectLong),               WRAP_NONE, AND)
rOp16(27M0,     PRE(DirectIndirectLong),               WRAP_NONE, AND)
rOpM (27Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, AND)

rOp8 (37M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, AND)
rOp16(37M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, AND)
rOpM (37Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, AND)

rOp8 (2DM1,     PRE(Absolute),                         WRAP_NONE, AND)
rOp16(2DM0,     PRE(Absolute),                         WRAP_NONE, AND)
rOpM (2DSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, AND)

rOp8 (3DM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, AND)
rOp16(3DM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, AND)
rOp8 (3DM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, AND)
rOp16(3DM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, AND)
rOpM (3DSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, AND)

rOp8 (39M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, AND)
rOp16(39M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, AND)
rOp8 (39M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, AND)
rOp16(39M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, AND)
rOpM (39Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, AND)

rOp8 (2FM1,     PRE(AbsoluteLong),                     WRAP_NONE, AND)
rOp16(2FM0,     PRE(AbsoluteLong),                     WRAP_NONE, AND)
rOpM (2FSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, AND)

rOp8 (3FM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, AND)
rOp16(3FM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, AND)
rOpM (3FSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, AND)

rOp8 (23M1,     PRE(StackRelative),                    WRAP_NONE, AND)
rOp16(23M0,     PRE(StackRelative),                    WRAP_NONE, AND)
rOpM (23Slow,   PRE(StackRelativeSlow),                WRAP_NONE, AND)

rOp8 (33M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, AND)
rOp16(33M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, AND)
rOpM (33Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, AND)

/* ASL */
static void PRE(Op0AM1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Carry = (bool) (NAME.Registers.AL & 0x80);
	NAME.Registers.AL <<= 1;
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op0AM0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Carry = (bool) (NAME.Registers.AH & 0x80);
	NAME.Registers.A.W <<= 1;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op0ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckMemory)())
	{
		NAME.Carry = (bool) (NAME.Registers.AL & 0x80);
		NAME.Registers.AL <<= 1;
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Carry = (bool) (NAME.Registers.AH & 0x80);
		NAME.Registers.A.W <<= 1;
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (06M1,     PRE(Direct),                           WRAP_BANK, ASL)
mOp16(06M0,     PRE(Direct),                           WRAP_BANK, ASL)
mOpM (06Slow,   PRE(DirectSlow),                       WRAP_BANK, ASL)

mOpE1(16,       PRE(DirectIndexedXE1),                 WRAP_BANK, ASL)
mOp8 (16E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, ASL)
mOp16(16E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, ASL)
mOpM (16Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, ASL)

mOp8 (0EM1,     PRE(Absolute),                         WRAP_NONE, ASL)
mOp16(0EM0,     PRE(Absolute),                         WRAP_NONE, ASL)
mOpM (0ESlow,   PRE(AbsoluteSlow),                     WRAP_NONE, ASL)

mOp8 (1EM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ASL)
mOp16(1EM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ASL)
mOp8 (1EM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ASL)
mOp16(1EM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ASL)
mOpM (1ESlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, ASL)

/* BIT */
static void PRE(Op89M1)()
{
	NAME.Zero = (bool) (NAME.Registers.AL & PRE(Immediate8)(READ));
}

static void PRE(Op89M0)()
{
	NAME.Zero = (bool) (NAME.Registers.A.W & PRE(Immediate16)(READ));
}

static void PRE(Op89Slow)()
{
	if (PRE(CheckMemory)())
		NAME.Zero = (bool) (NAME.Registers.AL & PRE(Immediate8Slow)(READ));
	else
		NAME.Zero = (bool) (NAME.Registers.A.W & PRE(Immediate16Slow)(READ));
}

rOp8 (24M1,     PRE(Direct),                           WRAP_BANK, BIT)
rOp16(24M0,     PRE(Direct),                           WRAP_BANK, BIT)
rOpM (24Slow,   PRE(DirectSlow),                       WRAP_BANK, BIT)

rOpE1(34,       PRE(DirectIndexedXE1),                 WRAP_BANK, BIT)
rOp8 (34E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, BIT)
rOp16(34E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, BIT)
rOpM (34Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, BIT)

rOp8 (2CM1,     PRE(Absolute),                         WRAP_NONE, BIT)
rOp16(2CM0,     PRE(Absolute),                         WRAP_NONE, BIT)
rOpM (2CSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, BIT)

rOp8 (3CM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, BIT)
rOp16(3CM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, BIT)
rOp8 (3CM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, BIT)
rOp16(3CM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, BIT)
rOpM (3CSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, BIT)

/* CMP */
static void PRE(OpC9M1)()
{
	int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) PRE(Immediate8)(READ);
	NAME.Carry = (Int16 >= 0);
	PRE(SetZN8)((uint8_t) Int16);
}

static void PRE(OpC9M0)()
{
	int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) PRE(Immediate16)(READ);
	NAME.Carry = (Int32 >= 0);
	PRE(SetZN16)((uint16_t) Int32);
}

static void PRE(OpC9Slow)()
{
	if (PRE(CheckMemory)())
	{
		int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) PRE(Immediate8Slow)(READ);
		NAME.Carry = (Int16 >= 0);
		PRE(SetZN8)((uint8_t) Int16);
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) PRE(Immediate16Slow)(READ);
		NAME.Carry = (Int32 >= 0);
		PRE(SetZN16)((uint16_t) Int32);
	}
}

rOp8 (C5M1,     PRE(Direct),                           WRAP_BANK, CMP)
rOp16(C5M0,     PRE(Direct),                           WRAP_BANK, CMP)
rOpM (C5Slow,   PRE(DirectSlow),                       WRAP_BANK, CMP)

rOpE1(D5,       PRE(DirectIndexedXE1),                 WRAP_BANK, CMP)
rOp8 (D5E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, CMP)
rOp16(D5E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, CMP)
rOpM (D5Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, CMP)

rOpE1(D2,       PRE(DirectIndirectE1),                 WRAP_NONE, CMP)
rOp8 (D2E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, CMP)
rOp16(D2E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, CMP)
rOpM (D2Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, CMP)

rOpE1(C1,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, CMP)
rOp8 (C1E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, CMP)
rOp16(C1E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, CMP)
rOpM (C1Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, CMP)

rOpE1(D1,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, CMP)
rOp8 (D1E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, CMP)
rOp16(D1E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, CMP)
rOp8 (D1E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, CMP)
rOp16(D1E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, CMP)
rOpM (D1Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, CMP)

rOp8 (C7M1,     PRE(DirectIndirectLong),               WRAP_NONE, CMP)
rOp16(C7M0,     PRE(DirectIndirectLong),               WRAP_NONE, CMP)
rOpM (C7Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, CMP)

rOp8 (D7M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, CMP)
rOp16(D7M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, CMP)
rOpM (D7Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, CMP)

rOp8 (CDM1,     PRE(Absolute),                         WRAP_NONE, CMP)
rOp16(CDM0,     PRE(Absolute),                         WRAP_NONE, CMP)
rOpM (CDSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, CMP)

rOp8 (DDM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, CMP)
rOp16(DDM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, CMP)
rOp8 (DDM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, CMP)
rOp16(DDM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, CMP)
rOpM (DDSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, CMP)

rOp8 (D9M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, CMP)
rOp16(D9M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, CMP)
rOp8 (D9M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, CMP)
rOp16(D9M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, CMP)
rOpM (D9Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, CMP)

rOp8 (CFM1,     PRE(AbsoluteLong),                     WRAP_NONE, CMP)
rOp16(CFM0,     PRE(AbsoluteLong),                     WRAP_NONE, CMP)
rOpM (CFSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, CMP)

rOp8 (DFM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, CMP)
rOp16(DFM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, CMP)
rOpM (DFSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, CMP)

rOp8 (C3M1,     PRE(StackRelative),                    WRAP_NONE, CMP)
rOp16(C3M0,     PRE(StackRelative),                    WRAP_NONE, CMP)
rOpM (C3Slow,   PRE(StackRelativeSlow),                WRAP_NONE, CMP)

rOp8 (D3M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, CMP)
rOp16(D3M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, CMP)
rOpM (D3Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, CMP)

/* CPX */
static void PRE(OpE0X1)()
{
	int16_t Int16 = (int16_t) NAME.Registers.XL - (int16_t) PRE(Immediate8)(READ);
	NAME.Carry = (Int16 >= 0);
	PRE(SetZN8)((uint8_t) Int16);
}

static void PRE(OpE0X0)()
{
	int32_t Int32 = (int32_t) NAME.Registers.X.W - (int32_t) PRE(Immediate16)(READ);
	NAME.Carry = (Int32 >= 0);
	PRE(SetZN16)((uint16_t) Int32);
}

static void PRE(OpE0Slow)()
{
	if (PRE(CheckIndex)())
	{
		int16_t Int16 = (int16_t) NAME.Registers.XL - (int16_t) PRE(Immediate8Slow)(READ);
		NAME.Carry = (Int16 >= 0);
		PRE(SetZN8)((uint8_t) Int16);
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.X.W - (int32_t) PRE(Immediate16Slow)(READ);
		NAME.Carry = (Int32 >= 0);
		PRE(SetZN16)((uint16_t) Int32);
	}
}

rOp8 (E4X1,     PRE(Direct),                           WRAP_BANK, CPX)
rOp16(E4X0,     PRE(Direct),                           WRAP_BANK, CPX)
rOpX (E4Slow,   PRE(DirectSlow),                       WRAP_BANK, CPX)

rOp8 (ECX1,     PRE(Absolute),                         WRAP_NONE, CPX)
rOp16(ECX0,     PRE(Absolute),                         WRAP_NONE, CPX)
rOpX (ECSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, CPX)

/* CPY */
static void PRE(OpC0X1)()
{
	int16_t Int16 = (int16_t) NAME.Registers.YL - (int16_t) PRE(Immediate8)(READ);
	NAME.Carry = (Int16 >= 0);
	PRE(SetZN8)((uint8_t) Int16);
}

static void PRE(OpC0X0)()
{
	int32_t Int32 = (int32_t) NAME.Registers.Y.W - (int32_t) PRE(Immediate16)(READ);
	NAME.Carry = (Int32 >= 0);
	PRE(SetZN16)((uint16_t) Int32);
}

static void PRE(OpC0Slow)()
{
	if (PRE(CheckIndex)())
	{
		int16_t Int16 = (int16_t) NAME.Registers.YL - (int16_t) PRE(Immediate8Slow)(READ);
		NAME.Carry = (Int16 >= 0);
		PRE(SetZN8)((uint8_t) Int16);
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.Y.W - (int32_t) PRE(Immediate16Slow)(READ);
		NAME.Carry = (Int32 >= 0);
		PRE(SetZN16)((uint16_t) Int32);
	}
}

rOp8 (C4X1,     PRE(Direct),                           WRAP_BANK, CPY)
rOp16(C4X0,     PRE(Direct),                           WRAP_BANK, CPY)
rOpX (C4Slow,   PRE(DirectSlow),                       WRAP_BANK, CPY)

rOp8 (CCX1,     PRE(Absolute),                         WRAP_NONE, CPY)
rOp16(CCX0,     PRE(Absolute),                         WRAP_NONE, CPY)
rOpX (CCSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, CPY)

/* DEC */
static void PRE(Op3AM1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.AL--;
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op3AM0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.A.W--;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op3ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();

	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL--;
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W--;
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (C6M1,     PRE(Direct),                           WRAP_BANK, DEC)
mOp16(C6M0,     PRE(Direct),                           WRAP_BANK, DEC)
mOpM (C6Slow,   PRE(DirectSlow),                       WRAP_BANK, DEC)

mOpE1(D6,       PRE(DirectIndexedXE1),                 WRAP_BANK, DEC)
mOp8 (D6E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, DEC)
mOp16(D6E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, DEC)
mOpM (D6Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, DEC)

mOp8 (CEM1,     PRE(Absolute),                         WRAP_NONE, DEC)
mOp16(CEM0,     PRE(Absolute),                         WRAP_NONE, DEC)
mOpM (CESlow,   PRE(AbsoluteSlow),                     WRAP_NONE, DEC)

mOp8 (DEM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, DEC)
mOp16(DEM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, DEC)
mOp8 (DEM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, DEC)
mOp16(DEM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, DEC)
mOpM (DESlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, DEC)

/* EOR */
static void PRE(Op49M1)()
{
	NAME.Registers.AL ^= PRE(Immediate8)(READ);
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op49M0)()
{
	NAME.Registers.A.W ^= PRE(Immediate16)(READ);
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op49Slow)()
{
	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL ^= PRE(Immediate8Slow)(READ);
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W ^= PRE(Immediate16Slow)(READ);
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (45M1,     PRE(Direct),                           WRAP_BANK, EOR)
rOp16(45M0,     PRE(Direct),                           WRAP_BANK, EOR)
rOpM (45Slow,   PRE(DirectSlow),                       WRAP_BANK, EOR)

rOpE1(55,       PRE(DirectIndexedXE1),                 WRAP_BANK, EOR)
rOp8 (55E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, EOR)
rOp16(55E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, EOR)
rOpM (55Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, EOR)

rOpE1(52,       PRE(DirectIndirectE1),                 WRAP_NONE, EOR)
rOp8 (52E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, EOR)
rOp16(52E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, EOR)
rOpM (52Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, EOR)

rOpE1(41,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, EOR)
rOp8 (41E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, EOR)
rOp16(41E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, EOR)
rOpM (41Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, EOR)

rOpE1(51,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, EOR)
rOp8 (51E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, EOR)
rOp16(51E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, EOR)
rOp8 (51E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, EOR)
rOp16(51E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, EOR)
rOpM (51Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, EOR)

rOp8 (47M1,     PRE(DirectIndirectLong),               WRAP_NONE, EOR)
rOp16(47M0,     PRE(DirectIndirectLong),               WRAP_NONE, EOR)
rOpM (47Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, EOR)

rOp8 (57M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, EOR)
rOp16(57M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, EOR)
rOpM (57Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, EOR)

rOp8 (4DM1,     PRE(Absolute),                         WRAP_NONE, EOR)
rOp16(4DM0,     PRE(Absolute),                         WRAP_NONE, EOR)
rOpM (4DSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, EOR)

rOp8 (5DM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, EOR)
rOp16(5DM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, EOR)
rOp8 (5DM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, EOR)
rOp16(5DM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, EOR)
rOpM (5DSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, EOR)

rOp8 (59M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, EOR)
rOp16(59M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, EOR)
rOp8 (59M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, EOR)
rOp16(59M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, EOR)
rOpM (59Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, EOR)

rOp8 (4FM1,     PRE(AbsoluteLong),                     WRAP_NONE, EOR)
rOp16(4FM0,     PRE(AbsoluteLong),                     WRAP_NONE, EOR)
rOpM (4FSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, EOR)

rOp8 (5FM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, EOR)
rOp16(5FM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, EOR)
rOpM (5FSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, EOR)

rOp8 (43M1,     PRE(StackRelative),                    WRAP_NONE, EOR)
rOp16(43M0,     PRE(StackRelative),                    WRAP_NONE, EOR)
rOpM (43Slow,   PRE(StackRelativeSlow),                WRAP_NONE, EOR)

rOp8 (53M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, EOR)
rOp16(53M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, EOR)
rOpM (53Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, EOR)

/* INC */
static void PRE(Op1AM1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.AL++;
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op1AM0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.A.W++;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op1ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();

	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL++;
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W++;
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (E6M1,     PRE(Direct),                           WRAP_BANK, INC)
mOp16(E6M0,     PRE(Direct),                           WRAP_BANK, INC)
mOpM (E6Slow,   PRE(DirectSlow),                       WRAP_BANK, INC)

mOpE1(F6,       PRE(DirectIndexedXE1),                 WRAP_BANK, INC)
mOp8 (F6E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, INC)
mOp16(F6E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, INC)
mOpM (F6Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, INC)

mOp8 (EEM1,     PRE(Absolute),                         WRAP_NONE, INC)
mOp16(EEM0,     PRE(Absolute),                         WRAP_NONE, INC)
mOpM (EESlow,   PRE(AbsoluteSlow),                     WRAP_NONE, INC)

mOp8 (FEM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, INC)
mOp16(FEM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, INC)
mOp8 (FEM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, INC)
mOp16(FEM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, INC)
mOpM (FESlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, INC)

/* LDA */
static void PRE(OpA9M1)()
{
	NAME.Registers.AL = PRE(Immediate8)(READ);
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(OpA9M0)()
{
	NAME.Registers.A.W = PRE(Immediate16)(READ);
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(OpA9Slow)()
{
	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL = PRE(Immediate8Slow)(READ);
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W = PRE(Immediate16Slow)(READ);
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (A5M1,     PRE(Direct),                           WRAP_BANK, LDA)
rOp16(A5M0,     PRE(Direct),                           WRAP_BANK, LDA)
rOpM (A5Slow,   PRE(DirectSlow),                       WRAP_BANK, LDA)

rOpE1(B5,       PRE(DirectIndexedXE1),                 WRAP_BANK, LDA)
rOp8 (B5E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, LDA)
rOp16(B5E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, LDA)
rOpM (B5Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, LDA)

rOpE1(B2,       PRE(DirectIndirectE1),                 WRAP_NONE, LDA)
rOp8 (B2E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, LDA)
rOp16(B2E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, LDA)
rOpM (B2Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, LDA)

rOpE1(A1,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, LDA)
rOp8 (A1E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, LDA)
rOp16(A1E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, LDA)
rOpM (A1Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, LDA)

rOpE1(B1,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, LDA)
rOp8 (B1E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, LDA)
rOp16(B1E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, LDA)
rOp8 (B1E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, LDA)
rOp16(B1E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, LDA)
rOpM (B1Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, LDA)

rOp8 (A7M1,     PRE(DirectIndirectLong),               WRAP_NONE, LDA)
rOp16(A7M0,     PRE(DirectIndirectLong),               WRAP_NONE, LDA)
rOpM (A7Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, LDA)

rOp8 (B7M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, LDA)
rOp16(B7M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, LDA)
rOpM (B7Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, LDA)

rOp8 (ADM1,     PRE(Absolute),                         WRAP_NONE, LDA)
rOp16(ADM0,     PRE(Absolute),                         WRAP_NONE, LDA)
rOpM (ADSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, LDA)

rOp8 (BDM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, LDA)
rOp16(BDM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, LDA)
rOp8 (BDM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, LDA)
rOp16(BDM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, LDA)
rOpM (BDSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, LDA)

rOp8 (B9M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, LDA)
rOp16(B9M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, LDA)
rOp8 (B9M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, LDA)
rOp16(B9M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, LDA)
rOpM (B9Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, LDA)

rOp8 (AFM1,     PRE(AbsoluteLong),                     WRAP_NONE, LDA)
rOp16(AFM0,     PRE(AbsoluteLong),                     WRAP_NONE, LDA)
rOpM (AFSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, LDA)

rOp8 (BFM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, LDA)
rOp16(BFM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, LDA)
rOpM (BFSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, LDA)

rOp8 (A3M1,     PRE(StackRelative),                    WRAP_NONE, LDA)
rOp16(A3M0,     PRE(StackRelative),                    WRAP_NONE, LDA)
rOpM (A3Slow,   PRE(StackRelativeSlow),                WRAP_NONE, LDA)

rOp8 (B3M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, LDA)
rOp16(B3M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, LDA)
rOpM (B3Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, LDA)

/* LDX */
static void PRE(OpA2X1)()
{
	NAME.Registers.XL = PRE(Immediate8)(READ);
	PRE(SetZN8)(NAME.Registers.XL);
}

static void PRE(OpA2X0)()
{
	NAME.Registers.X.W = PRE(Immediate16)(READ);
	PRE(SetZN16)(NAME.Registers.X.W);
}

static void PRE(OpA2Slow)()
{
	if (PRE(CheckIndex)())
	{
		NAME.Registers.XL = PRE(Immediate8Slow)(READ);
		PRE(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = PRE(Immediate16Slow)(READ);
		PRE(SetZN16)(NAME.Registers.X.W);
	}
}

rOp8 (A6X1,     PRE(Direct),                           WRAP_BANK, LDX)
rOp16(A6X0,     PRE(Direct),                           WRAP_BANK, LDX)
rOpX (A6Slow,   PRE(DirectSlow),                       WRAP_BANK, LDX)

rOpE1(B6,       PRE(DirectIndexedYE1),                 WRAP_BANK, LDX)
rOp8 (B6E0X1,   PRE(DirectIndexedYE0),                 WRAP_BANK, LDX)
rOp16(B6E0X0,   PRE(DirectIndexedYE0),                 WRAP_BANK, LDX)
rOpX (B6Slow,   PRE(DirectIndexedYSlow),               WRAP_BANK, LDX)

rOp8 (AEX1,     PRE(Absolute),                         WRAP_BANK, LDX)
rOp16(AEX0,     PRE(Absolute),                         WRAP_BANK, LDX)
rOpX (AESlow,   PRE(AbsoluteSlow),                     WRAP_BANK, LDX)

rOp8 (BEX1,     PRE(AbsoluteIndexedYX1),               WRAP_BANK, LDX)
rOp16(BEX0,     PRE(AbsoluteIndexedYX0),               WRAP_BANK, LDX)
rOpX (BESlow,   PRE(AbsoluteIndexedYSlow),             WRAP_BANK, LDX)

/* LDY */
static void PRE(OpA0X1)()
{
	NAME.Registers.YL = PRE(Immediate8)(READ);
	PRE(SetZN8)(NAME.Registers.YL);
}

static void PRE(OpA0X0)()
{
	NAME.Registers.Y.W = PRE(Immediate16)(READ);
	PRE(SetZN16)(NAME.Registers.Y.W);
}

static void PRE(OpA0Slow)()
{
	if (PRE(CheckIndex)())
	{
		NAME.Registers.YL = PRE(Immediate8Slow)(READ);
		PRE(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W = PRE(Immediate16Slow)(READ);
		PRE(SetZN16)(NAME.Registers.Y.W);
	}
}

rOp8 (A4X1,     PRE(Direct),                           WRAP_BANK, LDY)
rOp16(A4X0,     PRE(Direct),                           WRAP_BANK, LDY)
rOpX (A4Slow,   PRE(DirectSlow),                       WRAP_BANK, LDY)

rOpE1(B4,       PRE(DirectIndexedXE1),                 WRAP_BANK, LDY)
rOp8 (B4E0X1,   PRE(DirectIndexedXE0),                 WRAP_BANK, LDY)
rOp16(B4E0X0,   PRE(DirectIndexedXE0),                 WRAP_BANK, LDY)
rOpX (B4Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, LDY)

rOp8 (ACX1,     PRE(Absolute),                         WRAP_BANK, LDY)
rOp16(ACX0,     PRE(Absolute),                         WRAP_BANK, LDY)
rOpX (ACSlow,   PRE(AbsoluteSlow),                     WRAP_BANK, LDY)

rOp8 (BCX1,     PRE(AbsoluteIndexedXX1),               WRAP_BANK, LDY)
rOp16(BCX0,     PRE(AbsoluteIndexedXX0),               WRAP_BANK, LDY)
rOpX (BCSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_BANK, LDY)

/* LSR */
static void PRE(Op4AM1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Carry = NAME.Registers.AL & 1;
	NAME.Registers.AL >>= 1;
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op4AM0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Carry = NAME.Registers.A.W & 1;
	NAME.Registers.A.W >>= 1;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op4ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckMemory)())
	{
		NAME.Carry = NAME.Registers.AL & 1;
		NAME.Registers.AL >>= 1;
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Carry = NAME.Registers.A.W & 1;
		NAME.Registers.A.W >>= 1;
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (46M1,     PRE(Direct),                           WRAP_BANK, LSR)
mOp16(46M0,     PRE(Direct),                           WRAP_BANK, LSR)
mOpM (46Slow,   PRE(DirectSlow),                       WRAP_BANK, LSR)

mOpE1(56,       PRE(DirectIndexedXE1),                 WRAP_BANK, LSR)
mOp8 (56E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, LSR)
mOp16(56E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, LSR)
mOpM (56Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, LSR)

mOp8 (4EM1,     PRE(Absolute),                         WRAP_NONE, LSR)
mOp16(4EM0,     PRE(Absolute),                         WRAP_NONE, LSR)
mOpM (4ESlow,   PRE(AbsoluteSlow),                     WRAP_NONE, LSR)

mOp8 (5EM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, LSR)
mOp16(5EM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, LSR)
mOp8 (5EM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, LSR)
mOp16(5EM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, LSR)
mOpM (5ESlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, LSR)

/* ORA */
static void PRE(Op09M1)()
{
	NAME.Registers.AL |= PRE(Immediate8)(READ);
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op09M0)()
{
	NAME.Registers.A.W |= PRE(Immediate16)(READ);
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op09Slow)()
{
	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL |= PRE(Immediate8Slow)(READ);
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W |= PRE(Immediate16Slow)(READ);
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

rOp8 (05M1,     PRE(Direct),                           WRAP_BANK, ORA)
rOp16(05M0,     PRE(Direct),                           WRAP_BANK, ORA)
rOpM (05Slow,   PRE(DirectSlow),                       WRAP_BANK, ORA)

rOpE1(15,       PRE(DirectIndexedXE1),                 WRAP_BANK, ORA)
rOp8 (15E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, ORA)
rOp16(15E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, ORA)
rOpM (15Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, ORA)

rOpE1(12,       PRE(DirectIndirectE1),                 WRAP_NONE, ORA)
rOp8 (12E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, ORA)
rOp16(12E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, ORA)
rOpM (12Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, ORA)

rOpE1(01,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, ORA)
rOp8 (01E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, ORA)
rOp16(01E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, ORA)
rOpM (01Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, ORA)

rOpE1(11,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, ORA)
rOp8 (11E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, ORA)
rOp16(11E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, ORA)
rOp8 (11E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, ORA)
rOp16(11E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, ORA)
rOpM (11Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, ORA)

rOp8 (07M1,     PRE(DirectIndirectLong),               WRAP_NONE, ORA)
rOp16(07M0,     PRE(DirectIndirectLong),               WRAP_NONE, ORA)
rOpM (07Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, ORA)

rOp8 (17M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, ORA)
rOp16(17M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, ORA)
rOpM (17Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, ORA)

rOp8 (0DM1,     PRE(Absolute),                         WRAP_NONE, ORA)
rOp16(0DM0,     PRE(Absolute),                         WRAP_NONE, ORA)
rOpM (0DSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, ORA)

rOp8 (1DM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ORA)
rOp16(1DM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ORA)
rOp8 (1DM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ORA)
rOp16(1DM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ORA)
rOpM (1DSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, ORA)

rOp8 (19M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, ORA)
rOp16(19M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, ORA)
rOp8 (19M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, ORA)
rOp16(19M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, ORA)
rOpM (19Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, ORA)

rOp8 (0FM1,     PRE(AbsoluteLong),                     WRAP_NONE, ORA)
rOp16(0FM0,     PRE(AbsoluteLong),                     WRAP_NONE, ORA)
rOpM (0FSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, ORA)

rOp8 (1FM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, ORA)
rOp16(1FM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, ORA)
rOpM (1FSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, ORA)

rOp8 (03M1,     PRE(StackRelative),                    WRAP_NONE, ORA)
rOp16(03M0,     PRE(StackRelative),                    WRAP_NONE, ORA)
rOpM (03Slow,   PRE(StackRelativeSlow),                WRAP_NONE, ORA)

rOp8 (13M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, ORA)
rOp16(13M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, ORA)
rOpM (13Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, ORA)

/* ROL */
static void PRE(Op2AM1)()
{
	uint16_t w;
	PRE(AddCycles)(Timings.OneCycle);
	w = (((uint16_t) NAME.Registers.AL) << 1) | PRE(CheckCarry)();
	NAME.Carry = (w > 0xff);
	NAME.Registers.AL = (uint8_t) w;
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op2AM0)()
{
	uint32_t w;
	PRE(AddCycles)(Timings.OneCycle);
	w = (((uint32_t) NAME.Registers.A.W) << 1) | PRE(CheckCarry)();
	NAME.Carry = (w > 0xffff);
	NAME.Registers.A.W = (uint16_t) w;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op2ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckMemory)())
	{
		uint16_t w = (((uint16_t) NAME.Registers.AL) << 1) | PRE(CheckCarry)();
		NAME.Carry = (w > 0xff);
		NAME.Registers.AL = (uint8_t) w;
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		uint32_t w = (((uint32_t) NAME.Registers.A.W) << 1) | PRE(CheckCarry)();
		NAME.Carry = (w > 0xffff);
		NAME.Registers.A.W = (uint16_t) w;
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (26M1,     PRE(Direct),                           WRAP_BANK, ROL)
mOp16(26M0,     PRE(Direct),                           WRAP_BANK, ROL)
mOpM (26Slow,   PRE(DirectSlow),                       WRAP_BANK, ROL)

mOpE1(36,       PRE(DirectIndexedXE1),                 WRAP_BANK, ROL)
mOp8 (36E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, ROL)
mOp16(36E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, ROL)
mOpM (36Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, ROL)

mOp8 (2EM1,     PRE(Absolute),                         WRAP_NONE, ROL)
mOp16(2EM0,     PRE(Absolute),                         WRAP_NONE, ROL)
mOpM (2ESlow,   PRE(AbsoluteSlow),                     WRAP_NONE, ROL)

mOp8 (3EM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ROL)
mOp16(3EM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ROL)
mOp8 (3EM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ROL)
mOp16(3EM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ROL)
mOpM (3ESlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, ROL)

/* ROR */
static void PRE(Op6AM1)()
{
	uint16_t w;
	PRE(AddCycles)(Timings.OneCycle);
	w = ((uint16_t) NAME.Registers.AL) | (((uint16_t) PRE(CheckCarry)()) << 8);
	NAME.Carry = (bool) (w & 1);
	NAME.Registers.AL = (uint8_t) (w >> 1);
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op6AM0)()
{
	uint32_t w;
	PRE(AddCycles)(Timings.OneCycle);
	w = ((uint32_t) NAME.Registers.A.W) | (((uint32_t) PRE(CheckCarry)()) << 16);
	NAME.Carry = (bool) (w & 1);
	NAME.Registers.A.W = (uint16_t) (w >> 1);
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op6ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckMemory)())
	{
		uint16_t w = ((uint16_t) NAME.Registers.AL) | (((uint16_t) PRE(CheckCarry)()) << 8);
		NAME.Carry = (bool) (w & 1);
		NAME.Registers.AL = (uint8_t) (w >> 1);
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		uint32_t w = ((uint32_t) NAME.Registers.A.W) | (((uint32_t) PRE(CheckCarry)()) << 16);
		NAME.Carry = (bool) (w & 1);
		NAME.Registers.A.W = (uint16_t) (w >> 1);
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

mOp8 (66M1,     PRE(Direct),                           WRAP_BANK, ROR)
mOp16(66M0,     PRE(Direct),                           WRAP_BANK, ROR)
mOpM (66Slow,   PRE(DirectSlow),                       WRAP_BANK, ROR)

mOpE1(76,       PRE(DirectIndexedXE1),                 WRAP_BANK, ROR)
mOp8 (76E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, ROR)
mOp16(76E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, ROR)
mOpM (76Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, ROR)

mOp8 (6EM1,     PRE(Absolute),                         WRAP_NONE, ROR)
mOp16(6EM0,     PRE(Absolute),                         WRAP_NONE, ROR)
mOpM (6ESlow,   PRE(AbsoluteSlow),                     WRAP_NONE, ROR)

mOp8 (7EM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ROR)
mOp16(7EM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, ROR)
mOp8 (7EM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ROR)
mOp16(7EM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, ROR)
mOpM (7ESlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, ROR)

/* SBC */
static void PRE(OpE9M1)()
{
	PRE(SBC8)(PRE(Immediate8)(READ));
}

static void PRE(OpE9M0)()
{
	PRE(SBC16)(PRE(Immediate16)(READ));
}

static void PRE(OpE9Slow)()
{
	if (PRE(CheckMemory)())
		PRE(SBC8)(PRE(Immediate8Slow)(READ));
	else
		PRE(SBC16)(PRE(Immediate16Slow)(READ));
}

rOp8 (E5M1,     PRE(Direct),                           WRAP_BANK, SBC)
rOp16(E5M0,     PRE(Direct),                           WRAP_BANK, SBC)
rOpM (E5Slow,   PRE(DirectSlow),                       WRAP_BANK, SBC)

rOpE1(F5,       PRE(DirectIndexedXE1),                 WRAP_BANK, SBC)
rOp8 (F5E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, SBC)
rOp16(F5E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, SBC)
rOpM (F5Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, SBC)

rOpE1(F2,       PRE(DirectIndirectE1),                 WRAP_NONE, SBC)
rOp8 (F2E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, SBC)
rOp16(F2E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, SBC)
rOpM (F2Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, SBC)

rOpE1(E1,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, SBC)
rOp8 (E1E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, SBC)
rOp16(E1E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, SBC)
rOpM (E1Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, SBC)

rOpE1(F1,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, SBC)
rOp8 (F1E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, SBC)
rOp16(F1E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, SBC)
rOp8 (F1E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, SBC)
rOp16(F1E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, SBC)
rOpM (F1Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, SBC)

rOp8 (E7M1,     PRE(DirectIndirectLong),               WRAP_NONE, SBC)
rOp16(E7M0,     PRE(DirectIndirectLong),               WRAP_NONE, SBC)
rOpM (E7Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, SBC)

rOp8 (F7M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, SBC)
rOp16(F7M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, SBC)
rOpM (F7Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, SBC)

rOp8 (EDM1,     PRE(Absolute),                         WRAP_NONE, SBC)
rOp16(EDM0,     PRE(Absolute),                         WRAP_NONE, SBC)
rOpM (EDSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, SBC)

rOp8 (FDM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, SBC)
rOp16(FDM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, SBC)
rOp8 (FDM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, SBC)
rOp16(FDM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, SBC)
rOpM (FDSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, SBC)

rOp8 (F9M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, SBC)
rOp16(F9M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, SBC)
rOp8 (F9M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, SBC)
rOp16(F9M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, SBC)
rOpM (F9Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, SBC)

rOp8 (EFM1,     PRE(AbsoluteLong),                     WRAP_NONE, SBC)
rOp16(EFM0,     PRE(AbsoluteLong),                     WRAP_NONE, SBC)
rOpM (EFSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, SBC)

rOp8 (FFM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, SBC)
rOp16(FFM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, SBC)
rOpM (FFSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, SBC)

rOp8 (E3M1,     PRE(StackRelative),                    WRAP_NONE, SBC)
rOp16(E3M0,     PRE(StackRelative),                    WRAP_NONE, SBC)
rOpM (E3Slow,   PRE(StackRelativeSlow),                WRAP_NONE, SBC)

rOp8 (F3M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, SBC)
rOp16(F3M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, SBC)
rOpM (F3Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, SBC)

/* STA */
wOp8 (85M1,     PRE(Direct),                           WRAP_BANK, STA)
wOp16(85M0,     PRE(Direct),                           WRAP_BANK, STA)
wOpM (85Slow,   PRE(DirectSlow),                       WRAP_BANK, STA)

wOpE1(95,       PRE(DirectIndexedXE1),                 WRAP_BANK, STA)
wOp8 (95E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, STA)
wOp16(95E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, STA)
wOpM (95Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, STA)

wOpE1(92,       PRE(DirectIndirectE1),                 WRAP_NONE, STA)
wOp8 (92E0M1,   PRE(DirectIndirectE0),                 WRAP_NONE, STA)
wOp16(92E0M0,   PRE(DirectIndirectE0),                 WRAP_NONE, STA)
wOpM (92Slow,   PRE(DirectIndirectSlow),               WRAP_NONE, STA)

wOpE1(81,       PRE(DirectIndexedIndirectE1),          WRAP_NONE, STA)
wOp8 (81E0M1,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, STA)
wOp16(81E0M0,   PRE(DirectIndexedIndirectE0),          WRAP_NONE, STA)
wOpM (81Slow,   PRE(DirectIndexedIndirectSlow),        WRAP_NONE, STA)

wOpE1(91,       PRE(DirectIndirectIndexedE1),          WRAP_NONE, STA)
wOp8 (91E0M1X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, STA)
wOp16(91E0M0X1, PRE(DirectIndirectIndexedE0X1),        WRAP_NONE, STA)
wOp8 (91E0M1X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, STA)
wOp16(91E0M0X0, PRE(DirectIndirectIndexedE0X0),        WRAP_NONE, STA)
wOpM (91Slow,   PRE(DirectIndirectIndexedSlow),        WRAP_NONE, STA)

wOp8 (87M1,     PRE(DirectIndirectLong),               WRAP_NONE, STA)
wOp16(87M0,     PRE(DirectIndirectLong),               WRAP_NONE, STA)
wOpM (87Slow,   PRE(DirectIndirectLongSlow),           WRAP_NONE, STA)

wOp8 (97M1,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, STA)
wOp16(97M0,     PRE(DirectIndirectIndexedLong),        WRAP_NONE, STA)
wOpM (97Slow,   PRE(DirectIndirectIndexedLongSlow),    WRAP_NONE, STA)

wOp8 (8DM1,     PRE(Absolute),                         WRAP_NONE, STA)
wOp16(8DM0,     PRE(Absolute),                         WRAP_NONE, STA)
wOpM (8DSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, STA)

wOp8 (9DM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, STA)
wOp16(9DM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, STA)
wOp8 (9DM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, STA)
wOp16(9DM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, STA)
wOpM (9DSlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, STA)

wOp8 (99M1X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, STA)
wOp16(99M0X1,   PRE(AbsoluteIndexedYX1),               WRAP_NONE, STA)
wOp8 (99M1X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, STA)
wOp16(99M0X0,   PRE(AbsoluteIndexedYX0),               WRAP_NONE, STA)
wOpM (99Slow,   PRE(AbsoluteIndexedYSlow),             WRAP_NONE, STA)

wOp8 (8FM1,     PRE(AbsoluteLong),                     WRAP_NONE, STA)
wOp16(8FM0,     PRE(AbsoluteLong),                     WRAP_NONE, STA)
wOpM (8FSlow,   PRE(AbsoluteLongSlow),                 WRAP_NONE, STA)

wOp8 (9FM1,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, STA)
wOp16(9FM0,     PRE(AbsoluteLongIndexedX),             WRAP_NONE, STA)
wOpM (9FSlow,   PRE(AbsoluteLongIndexedXSlow),         WRAP_NONE, STA)

wOp8 (83M1,     PRE(StackRelative),                    WRAP_NONE, STA)
wOp16(83M0,     PRE(StackRelative),                    WRAP_NONE, STA)
wOpM (83Slow,   PRE(StackRelativeSlow),                WRAP_NONE, STA)

wOp8 (93M1,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, STA)
wOp16(93M0,     PRE(StackRelativeIndirectIndexed),     WRAP_NONE, STA)
wOpM (93Slow,   PRE(StackRelativeIndirectIndexedSlow), WRAP_NONE, STA)

/* STX */
wOp8 (86X1,     PRE(Direct),                           WRAP_BANK, STX)
wOp16(86X0,     PRE(Direct),                           WRAP_BANK, STX)
wOpX (86Slow,   PRE(DirectSlow),                       WRAP_BANK, STX)

wOpE1(96,       PRE(DirectIndexedYE1),                 WRAP_BANK, STX)
wOp8 (96E0X1,   PRE(DirectIndexedYE0),                 WRAP_BANK, STX)
wOp16(96E0X0,   PRE(DirectIndexedYE0),                 WRAP_BANK, STX)
wOpX (96Slow,   PRE(DirectIndexedYSlow),               WRAP_BANK, STX)

wOp8 (8EX1,     PRE(Absolute),                         WRAP_BANK, STX)
wOp16(8EX0,     PRE(Absolute),                         WRAP_BANK, STX)
wOpX (8ESlow,   PRE(AbsoluteSlow),                     WRAP_BANK, STX)

/* STY */
wOp8 (84X1,     PRE(Direct),                           WRAP_BANK, STY)
wOp16(84X0,     PRE(Direct),                           WRAP_BANK, STY)
wOpX (84Slow,   PRE(DirectSlow),                       WRAP_BANK, STY)

wOpE1(94,       PRE(DirectIndexedXE1),                 WRAP_BANK, STY)
wOp8 (94E0X1,   PRE(DirectIndexedXE0),                 WRAP_BANK, STY)
wOp16(94E0X0,   PRE(DirectIndexedXE0),                 WRAP_BANK, STY)
wOpX (94Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, STY)

wOp8 (8CX1,     PRE(Absolute),                         WRAP_BANK, STY)
wOp16(8CX0,     PRE(Absolute),                         WRAP_BANK, STY)
wOpX (8CSlow,   PRE(AbsoluteSlow),                     WRAP_BANK, STY)

/* STZ */
wOp8 (64M1,     PRE(Direct),                           WRAP_BANK, STZ)
wOp16(64M0,     PRE(Direct),                           WRAP_BANK, STZ)
wOpM (64Slow,   PRE(DirectSlow),                       WRAP_BANK, STZ)

wOpE1(74,       PRE(DirectIndexedXE1),                 WRAP_BANK, STZ)
wOp8 (74E0M1,   PRE(DirectIndexedXE0),                 WRAP_BANK, STZ)
wOp16(74E0M0,   PRE(DirectIndexedXE0),                 WRAP_BANK, STZ)
wOpM (74Slow,   PRE(DirectIndexedXSlow),               WRAP_BANK, STZ)

wOp8 (9CM1,     PRE(Absolute),                         WRAP_NONE, STZ)
wOp16(9CM0,     PRE(Absolute),                         WRAP_NONE, STZ)
wOpM (9CSlow,   PRE(AbsoluteSlow),                     WRAP_NONE, STZ)

wOp8 (9EM1X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, STZ)
wOp16(9EM0X1,   PRE(AbsoluteIndexedXX1),               WRAP_NONE, STZ)
wOp8 (9EM1X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, STZ)
wOp16(9EM0X0,   PRE(AbsoluteIndexedXX0),               WRAP_NONE, STZ)
wOpM (9ESlow,   PRE(AbsoluteIndexedXSlow),             WRAP_NONE, STZ)

/* TRB */
mOp8 (14M1,     PRE(Direct),                           WRAP_BANK, TRB)
mOp16(14M0,     PRE(Direct),                           WRAP_BANK, TRB)
mOpM (14Slow,   PRE(DirectSlow),                       WRAP_BANK, TRB)

mOp8 (1CM1,     PRE(Absolute),                         WRAP_BANK, TRB)
mOp16(1CM0,     PRE(Absolute),                         WRAP_BANK, TRB)
mOpM (1CSlow,   PRE(AbsoluteSlow),                     WRAP_BANK, TRB)

/* TSB */
mOp8 (04M1,     PRE(Direct),                           WRAP_BANK, TSB)
mOp16(04M0,     PRE(Direct),                           WRAP_BANK, TSB)
mOpM (04Slow,   PRE(DirectSlow),                       WRAP_BANK, TSB)

mOp8 (0CM1,     PRE(Absolute),                         WRAP_BANK, TSB)
mOp16(0CM0,     PRE(Absolute),                         WRAP_BANK, TSB)
mOpM (0CSlow,   PRE(AbsoluteSlow),                     WRAP_BANK, TSB)

/* Branch Instructions */
bOps(90, PRE(BranchCheck), !PRE(CheckCarry)())    /* BCC */
bOps(B0, PRE(BranchCheck),  PRE(CheckCarry)())    /* BCS */
bOps(F0, PRE(BranchCheck),  PRE(CheckZero)())     /* BEQ */
bOps(D0, PRE(BranchCheck), !PRE(CheckZero)())     /* BNE */
bOps(30, PRE(BranchCheck),  PRE(CheckNegative)()) /* BMI */
bOps(10, PRE(BranchCheck), !PRE(CheckNegative)()) /* BPL */
bOps(50, PRE(BranchCheck), !PRE(CheckOverflow)()) /* BVC */
bOps(70, PRE(BranchCheck),  PRE(CheckOverflow)()) /* BVS */
bOps(80, PRE(NoCheck),      true)                 /* BRA */

/* BRL */
static void PRE(Op82)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + PRE(RelativeLong)(JUMP));
}

static void PRE(Op82Slow)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + PRE(RelativeLongSlow)(JUMP));
}

/* Flag Instructions */
static void PRE(Op18)() /* CLC */
{
	PRE(ClearCarry)();
	PRE(AddCycles)(Timings.OneCycle);
}

static void PRE(Op38)() /* SEC */
{
	PRE(SetCarry)();
	PRE(AddCycles)(Timings.OneCycle);
}

static void PRE(OpD8)() /* CLD */
{
	PRE(ClearDecimal)();
	PRE(AddCycles)(Timings.OneCycle);
}

static void PRE(OpF8)() /* SED */
{
	PRE(SetDecimal)();
	PRE(AddCycles)(Timings.OneCycle);
}

static void PRE(Op58)() /* CLI */
{
	PRE(ClearIRQ)();
	PRE(AddCycles)(Timings.OneCycle);
}

static void PRE(Op78)() /* SEI */
{
	PRE(SetIRQ)();
	PRE(AddCycles)(Timings.OneCycle);
}

static void PRE(OpB8)() /* CLV */
{
	PRE(ClearOverflow)();
	PRE(AddCycles)(Timings.OneCycle);
}

/* DEX/DEY */
static void PRE(OpCAX1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.XL--;
	PRE(SetZN8)(NAME.Registers.XL);
}

static void PRE(OpCAX0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.X.W--;
	PRE(SetZN16)(NAME.Registers.X.W);
}

static void PRE(OpCASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XL--;
		PRE(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W--;
		PRE(SetZN16)(NAME.Registers.X.W);
	}
}

static void PRE(Op88X1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.YL--;
	PRE(SetZN8)(NAME.Registers.YL);
}

static void PRE(Op88X0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.Y.W--;
	PRE(SetZN16)(NAME.Registers.Y.W);
}

static void PRE(Op88Slow)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();

	if (PRE(CheckIndex)())
	{
		NAME.Registers.YL--;
		PRE(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W--;
		PRE(SetZN16)(NAME.Registers.Y.W);
	}
}

/* INX/INY */
static void PRE(OpE8X1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.XL++;
	PRE(SetZN8)(NAME.Registers.XL);
}

static void PRE(OpE8X0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.X.W++;
	PRE(SetZN16)(NAME.Registers.X.W);
}

static void PRE(OpE8Slow)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XL++;
		PRE(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W++;
		PRE(SetZN16)(NAME.Registers.X.W);
	}
}

static void PRE(OpC8X1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.YL++;
	PRE(SetZN8)(NAME.Registers.YL);
}

static void PRE(OpC8X0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();
	NAME.Registers.Y.W++;
	PRE(SetZN16)(NAME.Registers.Y.W);
}

static void PRE(OpC8Slow)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(ResetWait)();

	if (PRE(CheckIndex)())
	{
		NAME.Registers.YL++;
		PRE(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W++;
		PRE(SetZN16)(NAME.Registers.Y.W);
	}
}

static void PRE(OpEA)() /* NOP */
{
	PRE(AddCycles)(Timings.OneCycle);
}

/* PUSH Instructions */
/* PEA */
static void PRE(OpF4E1)()
{
	/* Note: PEA is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t val = (uint16_t) PRE(Absolute)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;
	NAME.Registers.SH = 1;
}

static void PRE(OpF4E0)()
{
	uint16_t val = (uint16_t) PRE(Absolute)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;
}

static void PRE(OpF4Slow)()
{
	uint16_t val = (uint16_t) PRE(AbsoluteSlow)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PEI */
static void PRE(OpD4E1)()
{
	/* Note: PEI is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t val = (uint16_t) PRE(DirectIndirectE1)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;
	NAME.Registers.SH = 1;
}

static void PRE(OpD4E0)()
{
	uint16_t val = (uint16_t) PRE(DirectIndirectE0)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;
}

static void PRE(OpD4Slow)()
{
	uint16_t val = (uint16_t) PRE(DirectIndirectSlow)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PER */
static void PRE(Op62E1)()
{
	/* Note: PER is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t val = (uint16_t) PRE(RelativeLong)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;
	NAME.Registers.SH = 1;
}

static void PRE(Op62E0)()
{
	uint16_t val = (uint16_t) PRE(RelativeLong)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;
}

static void PRE(Op62Slow)()
{
	uint16_t val = (uint16_t) PRE(RelativeLongSlow)(NONE);
	PRE(PushW)(val);
	NAME.OpenBus = val & 0xff;

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PHA */
static void PRE(Op48E1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushBE)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void PRE(Op48E0M1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushB)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void PRE(Op48E0M0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushW)(NAME.Registers.A.W);
	NAME.OpenBus = NAME.Registers.AL;
}

static void PRE(Op48Slow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(PushBE)(NAME.Registers.AL);
	else if (PRE(CheckMemory)())
		PRE(PushB)(NAME.Registers.AL);
	else
		PRE(PushW)(NAME.Registers.A.W);

	NAME.OpenBus = NAME.Registers.AL;
}

/* PHB */
static void PRE(Op8BE1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushBE)(NAME.Registers.DB);
	NAME.OpenBus = NAME.Registers.DB;
}

static void PRE(Op8BE0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushB)(NAME.Registers.DB);
	NAME.OpenBus = NAME.Registers.DB;
}

static void PRE(Op8BSlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(PushBE)(NAME.Registers.DB);
	else
		PRE(PushB)(NAME.Registers.DB);

	NAME.OpenBus = NAME.Registers.DB;
}

/* PHD */
static void PRE(Op0BE1)()
{
	/* Note: PHD is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;
	NAME.Registers.SH = 1;
}

static void PRE(Op0BE0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;
}

static void PRE(Op0BSlow)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushW)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DL;

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PHK */
static void PRE(Op4BE1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushBE)(NAME.Registers.PB);
	NAME.OpenBus = NAME.Registers.PB;
}

static void PRE(Op4BE0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushB)(NAME.Registers.PB);
	NAME.OpenBus = NAME.Registers.PB;
}

static void PRE(Op4BSlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(PushBE)(NAME.Registers.PB);
	else
		PRE(PushB)(NAME.Registers.PB);

	NAME.OpenBus = NAME.Registers.PB;
}

/* PHP */
static void PRE(Op08E1)()
{
	PRE(PackStatus)();
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushBE)(NAME.Registers.PL);
	NAME.OpenBus = NAME.Registers.PL;
}

static void PRE(Op08E0)()
{
	PRE(PackStatus)();
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushB)(NAME.Registers.PL);
	NAME.OpenBus = NAME.Registers.PL;
}

static void PRE(Op08Slow)()
{
	PRE(PackStatus)();
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(PushBE)(NAME.Registers.PL);
	else
		PRE(PushB)(NAME.Registers.PL);

	NAME.OpenBus = NAME.Registers.PL;
}

/* PHX */
static void PRE(OpDAE1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushBE)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void PRE(OpDAE0X1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushB)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void PRE(OpDAE0X0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushW)(NAME.Registers.X.W);
	NAME.OpenBus = NAME.Registers.XL;
}

static void PRE(OpDASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(PushBE)(NAME.Registers.XL);
	else if (PRE(CheckIndex)())
		PRE(PushB)(NAME.Registers.XL);
	else
		PRE(PushW)(NAME.Registers.X.W);

	NAME.OpenBus = NAME.Registers.XL;
}

/* PHY */
static void PRE(Op5AE1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushBE)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void PRE(Op5AE0X1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushB)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void PRE(Op5AE0X0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushW)(NAME.Registers.Y.W);
	NAME.OpenBus = NAME.Registers.YL;
}

static void PRE(Op5ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(PushBE)(NAME.Registers.YL);
	else if (PRE(CheckIndex)())
		PRE(PushB)(NAME.Registers.YL);
	else
		PRE(PushW)(NAME.Registers.Y.W);

	NAME.OpenBus = NAME.Registers.YL;
}

/* PULL Instructions */
/* PLA */
static void PRE(Op68E1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.AL = PRE(PullBE)();
	PRE(SetZN8)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void PRE(Op68E0M1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.AL = PRE(PullB)();
	PRE(SetZN8)(NAME.Registers.AL);
	NAME.OpenBus = NAME.Registers.AL;
}

static void PRE(Op68E0M0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.A.W = PRE(PullW)();
	PRE(SetZN16)(NAME.Registers.A.W);
	NAME.OpenBus = NAME.Registers.AH;
}

static void PRE(Op68Slow)()
{
	PRE(AddCycles)(Timings.TwoCycles);

	if (PRE(CheckEmulation)())
	{
		NAME.Registers.AL = PRE(PullBE)();
		PRE(SetZN8)(NAME.Registers.AL);
		NAME.OpenBus = NAME.Registers.AL;
	}
	else if (PRE(CheckMemory)())
	{
		NAME.Registers.AL = PRE(PullB)();
		PRE(SetZN8)(NAME.Registers.AL);
		NAME.OpenBus = NAME.Registers.AL;
	}
	else
	{
		NAME.Registers.A.W = PRE(PullW)();
		PRE(SetZN16)(NAME.Registers.A.W);
		NAME.OpenBus = NAME.Registers.AH;
	}
}

/* PLB */
static void PRE(OpABE1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.DB = PRE(PullBE)();
	PRE(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

static void PRE(OpABE0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.DB = PRE(PullB)();
	PRE(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

static void PRE(OpABSlow)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.DB = (PRE(CheckEmulation)() ? PRE(PullBE)() : PRE(PullB)());
	PRE(SetZN8)(NAME.Registers.DB);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = NAME.Registers.DB;
}

/* PLD */
static void PRE(Op2BE1)()
{
	/* Note: PLD is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.D.W = PRE(PullW)();
	PRE(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;
	NAME.Registers.SH = 1;
}

static void PRE(Op2BE0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.D.W = PRE(PullW)();
	PRE(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;
}

static void PRE(Op2BSlow)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.D.W = PRE(PullW)();
	PRE(SetZN16)(NAME.Registers.D.W);
	NAME.OpenBus = NAME.Registers.DH;

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* PLP */
static void PRE(Op28E1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PL = PRE(PullBE)();
	NAME.OpenBus = NAME.Registers.PL;
	PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);
	PRE(UnpackStatus)();
	PRE(FixCycles)();
}

static void PRE(Op28E0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PL = PRE(PullB)();
	NAME.OpenBus = NAME.Registers.PL;
	PRE(UnpackStatus)();

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

static void PRE(Op28Slow)()
{
	PRE(AddCycles)(Timings.TwoCycles);

	if (PRE(CheckEmulation)())
	{
		NAME.Registers.PL = PRE(PullBE)();
		NAME.OpenBus = NAME.Registers.PL;
		PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);
	}
	else
	{
		NAME.Registers.PL = PRE(PullB)();
		NAME.OpenBus = NAME.Registers.PL;
	}

	PRE(UnpackStatus)();

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

/* PLX */
static void PRE(OpFAE1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.XL = PRE(PullBE)();
	PRE(SetZN8)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void PRE(OpFAE0X1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.XL = PRE(PullB)();
	PRE(SetZN8)(NAME.Registers.XL);
	NAME.OpenBus = NAME.Registers.XL;
}

static void PRE(OpFAE0X0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.X.W = PRE(PullW)();
	PRE(SetZN16)(NAME.Registers.X.W);
	NAME.OpenBus = NAME.Registers.XH;
}

static void PRE(OpFASlow)()
{
	PRE(AddCycles)(Timings.TwoCycles);

	if (PRE(CheckEmulation)())
	{
		NAME.Registers.XL = PRE(PullBE)();
		PRE(SetZN8)(NAME.Registers.XL);
		NAME.OpenBus = NAME.Registers.XL;
	}
	else if (PRE(CheckIndex)())
	{
		NAME.Registers.XL = PRE(PullB)();
		PRE(SetZN8)(NAME.Registers.XL);
		NAME.OpenBus = NAME.Registers.XL;
	}
	else
	{
		NAME.Registers.X.W = PRE(PullW)();
		PRE(SetZN16)(NAME.Registers.X.W);
		NAME.OpenBus = NAME.Registers.XH;
	}
}

/* PLY */
static void PRE(Op7AE1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.YL = PRE(PullBE)();
	PRE(SetZN8)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void PRE(Op7AE0X1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.YL = PRE(PullB)();
	PRE(SetZN8)(NAME.Registers.YL);
	NAME.OpenBus = NAME.Registers.YL;
}

static void PRE(Op7AE0X0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.Y.W = PRE(PullW)();
	PRE(SetZN16)(NAME.Registers.Y.W);
	NAME.OpenBus = NAME.Registers.YH;
}

static void PRE(Op7ASlow)()
{
	PRE(AddCycles)(Timings.TwoCycles);

	if (PRE(CheckEmulation)())
	{
		NAME.Registers.YL = PRE(PullBE)();
		PRE(SetZN8)(NAME.Registers.YL);
		NAME.OpenBus = NAME.Registers.YL;
	}
	else if (PRE(CheckIndex)())
	{
		NAME.Registers.YL = PRE(PullB)();
		PRE(SetZN8)(NAME.Registers.YL);
		NAME.OpenBus = NAME.Registers.YL;
	}
	else
	{
		NAME.Registers.Y.W = PRE(PullW)();
		PRE(SetZN16)(NAME.Registers.Y.W);
		NAME.OpenBus = NAME.Registers.YH;
	}
}

/* Transfer Instructions */
/* TAX */
static void PRE(OpAAX1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.XL = NAME.Registers.AL;
	PRE(SetZN8)(NAME.Registers.XL);
}

static void PRE(OpAAX0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.X.W = NAME.Registers.A.W;
	PRE(SetZN16)(NAME.Registers.X.W);
}

static void PRE(OpAASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XL = NAME.Registers.AL;
		PRE(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = NAME.Registers.A.W;
		PRE(SetZN16)(NAME.Registers.X.W);
	}
}

/* TAY */
static void PRE(OpA8X1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.YL = NAME.Registers.AL;
	PRE(SetZN8)(NAME.Registers.YL);
}

static void PRE(OpA8X0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.Y.W = NAME.Registers.A.W;
	PRE(SetZN16)(NAME.Registers.Y.W);
}

static void PRE(OpA8Slow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.YL = NAME.Registers.AL;
		PRE(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W = NAME.Registers.A.W;
		PRE(SetZN16)(NAME.Registers.Y.W);
	}
}

static void PRE(Op5B)() /* TCD */
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.D.W = NAME.Registers.A.W;
	PRE(SetZN16)(NAME.Registers.D.W);
}

static void PRE(Op1B)() /* TCS */
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.S.W = NAME.Registers.A.W;

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;
}

static void PRE(Op7B)() /* TDC */
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.D.W;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op3B)() /* TSC */
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.S.W;
	PRE(SetZN16)(NAME.Registers.A.W);
}

/* TSX */
static void PRE(OpBAX1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.XL = NAME.Registers.SL;
	PRE(SetZN8)(NAME.Registers.XL);
}

static void PRE(OpBAX0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.X.W = NAME.Registers.S.W;
	PRE(SetZN16)(NAME.Registers.X.W);
}

static void PRE(OpBASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XL = NAME.Registers.SL;
		PRE(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = NAME.Registers.S.W;
		PRE(SetZN16)(NAME.Registers.X.W);
	}
}

/* TXA */
static void PRE(Op8AM1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.AL = NAME.Registers.XL;
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op8AM0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.X.W;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op8ASlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL = NAME.Registers.XL;
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W = NAME.Registers.X.W;
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

static void PRE(Op9A)() /* TXS */
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.S.W = NAME.Registers.X.W;

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;
}

/* TXY */
static void PRE(Op9BX1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.YL = NAME.Registers.XL;
	PRE(SetZN8)(NAME.Registers.YL);
}

static void PRE(Op9BX0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.Y.W = NAME.Registers.X.W;
	PRE(SetZN16)(NAME.Registers.Y.W);
}

static void PRE(Op9BSlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.YL = NAME.Registers.XL;
		PRE(SetZN8)(NAME.Registers.YL);
	}
	else
	{
		NAME.Registers.Y.W = NAME.Registers.X.W;
		PRE(SetZN16)(NAME.Registers.Y.W);
	}
}

/* TYA */
static void PRE(Op98M1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.AL = NAME.Registers.YL;
	PRE(SetZN8)(NAME.Registers.AL);
}

static void PRE(Op98M0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.A.W = NAME.Registers.Y.W;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static void PRE(Op98Slow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckMemory)())
	{
		NAME.Registers.AL = NAME.Registers.YL;
		PRE(SetZN8)(NAME.Registers.AL);
	}
	else
	{
		NAME.Registers.A.W = NAME.Registers.Y.W;
		PRE(SetZN16)(NAME.Registers.A.W);
	}
}

/* TYX */
static void PRE(OpBBX1)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.XL = NAME.Registers.YL;
	PRE(SetZN8)(NAME.Registers.XL);
}

static void PRE(OpBBX0)()
{
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.X.W = NAME.Registers.Y.W;
	PRE(SetZN16)(NAME.Registers.X.W);
}

static void PRE(OpBBSlow)()
{
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XL = NAME.Registers.YL;
		PRE(SetZN8)(NAME.Registers.XL);
	}
	else
	{
		NAME.Registers.X.W = NAME.Registers.Y.W;
		PRE(SetZN16)(NAME.Registers.X.W);
	}
}

static void PRE(OpFB)() /* XCE */
{
	uint8_t A1, A2;
	PRE(AddCycles)(Timings.OneCycle);
	A1 = NAME.Carry;
	A2 = NAME.Registers.PH;
	NAME.Carry = (bool) (A2 & 1);
	NAME.Registers.PH = A1;

	if (PRE(CheckEmulation)())
	{
		PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);
		NAME.Registers.SH = 1;
	}

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

static void PRE(Op00)() /* BRK */
{
	bool emulation;
	uint16_t addr;
	PRE(AddCycles)(CPU.MemSpeed);
	emulation = PRE(CheckEmulation)();

	if (emulation)
	{
		PRE(PushWE)(NAME.Registers.PCw + 1);
		PRE(PackStatus)();
		PRE(PushBE)(NAME.Registers.PL);
	}
	else
	{
		PRE(PushB)(NAME.Registers.PB);
		PRE(PushW)(NAME.Registers.PCw + 1);
		PRE(PackStatus)();
		PRE(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	PRE(ClearDecimal)();
	PRE(SetIRQ)();
	addr = PRE(GetWord)(emulation ? 0xFFFE : 0xFFE6, WRAP_NONE);
	PRE(SetPCBase)(addr);
	NAME.OpenBus = addr >> 8;
}

void PRE(OpcodeIRQ)() /* IRQ */
{
	bool emulation;
	PRE(AddCycles)(CPU.MemSpeed + Timings.OneCycle); /* IRQ and NMI do an opcode fetch as their first "IO" cycle. */
	emulation = PRE(CheckEmulation)();

	if (emulation)
	{
		PRE(PushWE)(NAME.Registers.PCw);
		PRE(PackStatus)();
		PRE(PushBE)(NAME.Registers.PL);
	}
	else
	{
		PRE(PushB)(NAME.Registers.PB);
		PRE(PushW)(NAME.Registers.PCw);
		PRE(PackStatus)();
		PRE(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	PRE(ClearDecimal)();
	PRE(SetIRQ)();
	PRE(OpcodeIRQExtra)(emulation);
}

void PRE(OpcodeNMI)() /* NMI */
{
	bool emulation;
	PRE(AddCycles)(CPU.MemSpeed + Timings.OneCycle); /* IRQ and NMI do an opcode fetch as their first "IO" cycle. */
	emulation = PRE(CheckEmulation)();

	if (emulation)
	{
		PRE(PushWE)(NAME.Registers.PCw);
		PRE(PackStatus)();
		PRE(PushBE)(NAME.Registers.PL);
	}
	else
	{
		PRE(PushB)(NAME.Registers.PB);
		PRE(PushW)(NAME.Registers.PCw);
		PRE(PackStatus)();
		PRE(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	PRE(ClearDecimal)();
	PRE(SetIRQ)();
	PRE(OpcodeNMIExtra)(emulation);
}

static void PRE(Op02)() /* COP */
{
	bool emulation;
	uint16_t addr;
	PRE(AddCycles)(CPU.MemSpeed);
	emulation = PRE(CheckEmulation)();

	if (emulation)
	{
		PRE(PushWE)(NAME.Registers.PCw + 1);
		PRE(PackStatus)();
		PRE(PushBE)(NAME.Registers.PL);
	}
	else
	{
		PRE(PushB)(NAME.Registers.PB);
		PRE(PushW)(NAME.Registers.PCw + 1);
		PRE(PackStatus)();
		PRE(PushB)(NAME.Registers.PL);
	}

	NAME.OpenBus = NAME.Registers.PL;
	PRE(ClearDecimal)();
	PRE(SetIRQ)();
	addr = PRE(GetWord)(emulation ? 0xFFF4 : 0xFFE4, WRAP_NONE);
	PRE(SetPCBase)(addr);
	NAME.OpenBus = addr >> 8;
}

/* JML */
static void PRE(OpDC)()
{
	PRE(SetPCBase)(PRE(AbsoluteIndirectLong)(JUMP));
}

static void PRE(OpDCSlow)()
{
	PRE(SetPCBase)(PRE(AbsoluteIndirectLongSlow)(JUMP));
}

static void PRE(Op5C)()
{
	PRE(SetPCBase)(PRE(AbsoluteLong)(JUMP));
}

static void PRE(Op5CSlow)()
{
	PRE(SetPCBase)(PRE(AbsoluteLongSlow)(JUMP));
}

/* JMP */
static void PRE(Op4C)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + ((uint16_t) PRE(Absolute)(JUMP)));
	PRE(Op4CExtra)();
}

static void PRE(Op4CSlow)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + ((uint16_t) PRE(AbsoluteSlow)(JUMP)));
	PRE(Op4CExtra)();
}

static void PRE(Op6C)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + ((uint16_t) PRE(AbsoluteIndirect)(JUMP)));
}

static void PRE(Op6CSlow)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + ((uint16_t) PRE(AbsoluteIndirectSlow)(JUMP)));
}

static void PRE(Op7C)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + ((uint16_t) PRE(AbsoluteIndexedIndirect)(JUMP)));
}

static void PRE(Op7CSlow)()
{
	PRE(SetPCBase)(NAME.ShiftedPB + ((uint16_t) PRE(AbsoluteIndexedIndirectSlow)(JUMP)));
}

/* JSL/RTL */
static void PRE(Op22E1)()
{
	/* Note: JSL is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint32_t addr = PRE(AbsoluteLong)(JSR);
	PRE(PushB)(NAME.Registers.PB);
	PRE(PushW)(NAME.Registers.PCw - 1);
	NAME.Registers.SH = 1;
	PRE(SetPCBase)(addr);
}

static void PRE(Op22E0)()
{
	uint32_t addr = PRE(AbsoluteLong)(JSR);
	PRE(PushB)(NAME.Registers.PB);
	PRE(PushW)(NAME.Registers.PCw - 1);
	PRE(SetPCBase)(addr);
}

static void PRE(Op22Slow)()
{
	uint32_t addr = PRE(AbsoluteLongSlow)(JSR);
	PRE(PushB)(NAME.Registers.PB);
	PRE(PushW)(NAME.Registers.PCw - 1);

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;

	PRE(SetPCBase)(addr);
}

static void PRE(Op6BE1)()
{
	/* Note: RTL is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = PRE(PullW)();
	NAME.Registers.PB = PRE(PullB)();
	NAME.Registers.SH = 1;
	NAME.Registers.PCw++;
	PRE(SetPCBase)(NAME.Registers.PBPC);
}

static void PRE(Op6BE0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = PRE(PullW)();
	NAME.Registers.PB = PRE(PullB)();
	NAME.Registers.PCw++;
	PRE(SetPCBase)(NAME.Registers.PBPC);
}

static void PRE(Op6BSlow)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = PRE(PullW)();
	NAME.Registers.PB = PRE(PullB)();

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;

	NAME.Registers.PCw++;
	PRE(SetPCBase)(NAME.Registers.PBPC);
}

/* JSR/RTS */
static void PRE(Op20E1)()
{
	uint16_t addr = PRE(Absolute)(JSR);
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushWE)(NAME.Registers.PCw - 1);
	PRE(SetPCBase)(NAME.ShiftedPB + addr);
}

static void PRE(Op20E0)()
{
	uint16_t addr = PRE(Absolute)(JSR);
	PRE(AddCycles)(Timings.OneCycle);
	PRE(PushW)(NAME.Registers.PCw - 1);
	PRE(SetPCBase)(NAME.ShiftedPB + addr);
}

static void PRE(Op20Slow)()
{
	uint16_t addr = PRE(AbsoluteSlow)(JSR);
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(PushWE)(NAME.Registers.PCw - 1);
	else
		PRE(PushW)(NAME.Registers.PCw - 1);

	PRE(SetPCBase)(NAME.ShiftedPB + addr);
}

/* JSR (a,X) */
static void PRE(OpFCE1)()
{
	/* Note: JSR (a,X) is a new instruction,
	 * and so doesn't respect the emu-mode stack bounds. */
	uint16_t addr = PRE(AbsoluteIndexedIndirect)(JSR);
	PRE(PushW)(NAME.Registers.PCw - 1);
	NAME.Registers.SH = 1;
	PRE(SetPCBase)(NAME.ShiftedPB + addr);
}

static void PRE(OpFCE0)()
{
	uint16_t addr = PRE(AbsoluteIndexedIndirect)(JSR);
	PRE(PushW)(NAME.Registers.PCw - 1);
	PRE(SetPCBase)(NAME.ShiftedPB + addr);
}

static void PRE(OpFCSlow)()
{
	uint16_t addr = PRE(AbsoluteIndexedIndirectSlow)(JSR);
	PRE(PushW)(NAME.Registers.PCw - 1);

	if (PRE(CheckEmulation)())
		NAME.Registers.SH = 1;

	PRE(SetPCBase)(NAME.ShiftedPB + addr);
}

static void PRE(Op60E1)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = PRE(PullWE)();
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.PCw++;
	PRE(SetPCBase)(NAME.Registers.PBPC);
}

static void PRE(Op60E0)()
{
	PRE(AddCycles)(Timings.TwoCycles);
	NAME.Registers.PCw = PRE(PullW)();
	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.PCw++;
	PRE(SetPCBase)(NAME.Registers.PBPC);
}

static void PRE(Op60Slow)()
{
	PRE(AddCycles)(Timings.TwoCycles);

	if (PRE(CheckEmulation)())
		NAME.Registers.PCw = PRE(PullWE)();
	else
		NAME.Registers.PCw = PRE(PullW)();

	PRE(AddCycles)(Timings.OneCycle);
	NAME.Registers.PCw++;
	PRE(SetPCBase)(NAME.Registers.PBPC);
}

/* MVN/MVP */
static void PRE(Op54X1)()
{
	uint32_t SrcBank;
	NAME.Registers.DB = PRE(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = PRE(Immediate8)(NONE);
	NAME.OpenBus = PRE(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	PRE(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.XL++;
	NAME.Registers.YL++;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	PRE(AddCycles)(Timings.TwoCycles);
}

static void PRE(Op54X0)()
{
	uint32_t SrcBank;
	NAME.Registers.DB = PRE(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = PRE(Immediate8)(NONE);
	NAME.OpenBus = PRE(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	PRE(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.X.W++;
	NAME.Registers.Y.W++;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	PRE(AddCycles)(Timings.TwoCycles);
}

static void PRE(Op54Slow)()
{
	uint32_t SrcBank;
	NAME.OpenBus = NAME.Registers.DB = PRE(Immediate8Slow)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = PRE(Immediate8Slow)(NONE);
	NAME.OpenBus = PRE(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	PRE(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);

	if (PRE(CheckIndex)())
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

	PRE(AddCycles)(Timings.TwoCycles);
}

static void PRE(Op44X1)()
{
	uint32_t SrcBank;
	NAME.Registers.DB = PRE(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = PRE(Immediate8)(NONE);
	NAME.OpenBus = PRE(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	PRE(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.XL--;
	NAME.Registers.YL--;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	PRE(AddCycles)(Timings.TwoCycles);
}

static void PRE(Op44X0)()
{
	uint32_t SrcBank;
	NAME.Registers.DB = PRE(Immediate8)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = PRE(Immediate8)(NONE);
	NAME.OpenBus = PRE(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	PRE(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);
	NAME.Registers.X.W--;
	NAME.Registers.Y.W--;
	NAME.Registers.A.W--;

	if (NAME.Registers.A.W != 0xffff)
		NAME.Registers.PCw -= 3;

	PRE(AddCycles)(Timings.TwoCycles);
}

static void PRE(Op44Slow)()
{
	uint32_t SrcBank;
	NAME.OpenBus = NAME.Registers.DB = PRE(Immediate8Slow)(NONE);
	NAME.ShiftedDB = NAME.Registers.DB << 16;
	NAME.OpenBus = SrcBank = PRE(Immediate8Slow)(NONE);
	NAME.OpenBus = PRE(GetByte)((SrcBank << 16) + NAME.Registers.X.W);
	PRE(SetByte)(NAME.OpenBus, NAME.ShiftedDB + NAME.Registers.Y.W);

	if (PRE(CheckIndex)())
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

	PRE(AddCycles)(Timings.TwoCycles);
}

/* REP/SEP */
static void PRE(OpC2)()
{
	uint8_t Work8 = ~PRE(Immediate8)(READ);
	NAME.Registers.PL &= Work8;
	NAME.Carry &= Work8;
	NAME.Overflow &= (Work8 >> 6);
	NAME.Negative &= Work8;
	NAME.Zero |= ~Work8 & ZERO;
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

static void PRE(OpC2Slow)()
{
	uint8_t Work8 = ~PRE(Immediate8Slow)(READ);
	NAME.Registers.PL &= Work8;
	NAME.Carry &= Work8;
	NAME.Overflow &= (Work8 >> 6);
	NAME.Negative &= Work8;
	NAME.Zero |= ~Work8 & ZERO;
	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

static void PRE(OpE2)()
{
	uint8_t Work8 = PRE(Immediate8)(READ);
	NAME.Registers.PL |= Work8;
	NAME.Carry |= (bool) (Work8 & 1);
	NAME.Overflow |= (Work8 >> 6) & 1;
	NAME.Negative |= Work8;

	if (Work8 & ZERO)
		NAME.Zero = 0;

	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

static void PRE(OpE2Slow)()
{
	uint8_t Work8 = PRE(Immediate8Slow)(READ);
	NAME.Registers.PL |= Work8;
	NAME.Carry |= Work8 & 1;
	NAME.Overflow |= (Work8 >> 6) & 1;
	NAME.Negative |= Work8;

	if (Work8 & ZERO)
		NAME.Zero = 0;

	PRE(AddCycles)(Timings.OneCycle);

	if (PRE(CheckEmulation)())
		PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

static void PRE(OpEB)() /* XBA */
{
	uint8_t Work8 = NAME.Registers.AL;
	NAME.Registers.AL = NAME.Registers.AH;
	NAME.Registers.AH = Work8;
	PRE(SetZN8)(NAME.Registers.AL);
	PRE(AddCycles)(Timings.TwoCycles);
}

static void PRE(Op40Slow)() /* RTI */
{
	PRE(AddCycles)(Timings.TwoCycles);

	if (!PRE(CheckEmulation)())
	{
		NAME.Registers.PL = PRE(PullB)();
		PRE(UnpackStatus)();
		NAME.Registers.PCw = PRE(PullW)();
		NAME.Registers.PB = PRE(PullB)();
		NAME.OpenBus = NAME.Registers.PB;
		NAME.ShiftedPB = NAME.Registers.PB << 16;
	}
	else
	{
		NAME.Registers.PL = PRE(PullBE)();
		PRE(UnpackStatus)();
		NAME.Registers.PCw = PRE(PullWE)();
		NAME.OpenBus = NAME.Registers.PCh;
		PRE(SetFlags)(MEMORY_FLAG | INDEX_FLAG);
	}

	PRE(SetPCBase)(NAME.Registers.PBPC);

	if (PRE(CheckIndex)())
	{
		NAME.Registers.XH = 0;
		NAME.Registers.YH = 0;
	}

	PRE(FixCycles)();
}

/* STP/WAI */
static void PRE(OpCB)() /* WAI */
{
	NAME.WaitingForInterrupt = true;
	NAME.Registers.PCw--;
	PRE(OpCBExtra)();
}

static void PRE(OpDB)() /* STP */
{
	NAME.Registers.PCw--;
	NAME.Flags |= HALTED_FLAG;
}

static void PRE(Op42)() /* WDM (Reserved PRE(Opcode)) */
{
	PRE(GetWord)(NAME.Registers.PBPC, WRAP_NONE);
	NAME.Registers.PCw++;
}

/* CPU PRE(Opcode) Table Definitions */
SOpcode PRE(OpcodesE1)[256] =
{
	PRE(Op00),     PRE(Op01E1),   PRE(Op02),   PRE(Op03M1), PRE(Op04M1),   PRE(Op05M1),   PRE(Op06M1),   PRE(Op07M1),
	PRE(Op08E1),   PRE(Op09M1),   PRE(Op0AM1), PRE(Op0BE1), PRE(Op0CM1),   PRE(Op0DM1),   PRE(Op0EM1),   PRE(Op0FM1),
	PRE(Op10E1),   PRE(Op11E1),   PRE(Op12E1), PRE(Op13M1), PRE(Op14M1),   PRE(Op15E1),   PRE(Op16E1),   PRE(Op17M1),
	PRE(Op18),     PRE(Op19M1X1), PRE(Op1AM1), PRE(Op1B),   PRE(Op1CM1),   PRE(Op1DM1X1), PRE(Op1EM1X1), PRE(Op1FM1),
	PRE(Op20E1),   PRE(Op21E1),   PRE(Op22E1), PRE(Op23M1), PRE(Op24M1),   PRE(Op25M1),   PRE(Op26M1),   PRE(Op27M1),
	PRE(Op28E1),   PRE(Op29M1),   PRE(Op2AM1), PRE(Op2BE1), PRE(Op2CM1),   PRE(Op2DM1),   PRE(Op2EM1),   PRE(Op2FM1),
	PRE(Op30E1),   PRE(Op31E1),   PRE(Op32E1), PRE(Op33M1), PRE(Op34E1),   PRE(Op35E1),   PRE(Op36E1),   PRE(Op37M1),
	PRE(Op38),     PRE(Op39M1X1), PRE(Op3AM1), PRE(Op3B),   PRE(Op3CM1X1), PRE(Op3DM1X1), PRE(Op3EM1X1), PRE(Op3FM1),
	PRE(Op40Slow), PRE(Op41E1),   PRE(Op42),   PRE(Op43M1), PRE(Op44X1),   PRE(Op45M1),   PRE(Op46M1),   PRE(Op47M1),
	PRE(Op48E1),   PRE(Op49M1),   PRE(Op4AM1), PRE(Op4BE1), PRE(Op4C),     PRE(Op4DM1),   PRE(Op4EM1),   PRE(Op4FM1),
	PRE(Op50E1),   PRE(Op51E1),   PRE(Op52E1), PRE(Op53M1), PRE(Op54X1),   PRE(Op55E1),   PRE(Op56E1),   PRE(Op57M1),
	PRE(Op58),     PRE(Op59M1X1), PRE(Op5AE1), PRE(Op5B),   PRE(Op5C),     PRE(Op5DM1X1), PRE(Op5EM1X1), PRE(Op5FM1),
	PRE(Op60E1),   PRE(Op61E1),   PRE(Op62E1), PRE(Op63M1), PRE(Op64M1),   PRE(Op65M1),   PRE(Op66M1),   PRE(Op67M1),
	PRE(Op68E1),   PRE(Op69M1),   PRE(Op6AM1), PRE(Op6BE1), PRE(Op6C),     PRE(Op6DM1),   PRE(Op6EM1),   PRE(Op6FM1),
	PRE(Op70E1),   PRE(Op71E1),   PRE(Op72E1), PRE(Op73M1), PRE(Op74E1),   PRE(Op75E1),   PRE(Op76E1),   PRE(Op77M1),
	PRE(Op78),     PRE(Op79M1X1), PRE(Op7AE1), PRE(Op7B),   PRE(Op7C),     PRE(Op7DM1X1), PRE(Op7EM1X1), PRE(Op7FM1),
	PRE(Op80E1),   PRE(Op81E1),   PRE(Op82),   PRE(Op83M1), PRE(Op84X1),   PRE(Op85M1),   PRE(Op86X1),   PRE(Op87M1),
	PRE(Op88X1),   PRE(Op89M1),   PRE(Op8AM1), PRE(Op8BE1), PRE(Op8CX1),   PRE(Op8DM1),   PRE(Op8EX1),   PRE(Op8FM1),
	PRE(Op90E1),   PRE(Op91E1),   PRE(Op92E1), PRE(Op93M1), PRE(Op94E1),   PRE(Op95E1),   PRE(Op96E1),   PRE(Op97M1),
	PRE(Op98M1),   PRE(Op99M1X1), PRE(Op9A),   PRE(Op9BX1), PRE(Op9CM1),   PRE(Op9DM1X1), PRE(Op9EM1X1), PRE(Op9FM1),
	PRE(OpA0X1),   PRE(OpA1E1),   PRE(OpA2X1), PRE(OpA3M1), PRE(OpA4X1),   PRE(OpA5M1),   PRE(OpA6X1),   PRE(OpA7M1),
	PRE(OpA8X1),   PRE(OpA9M1),   PRE(OpAAX1), PRE(OpABE1), PRE(OpACX1),   PRE(OpADM1),   PRE(OpAEX1),   PRE(OpAFM1),
	PRE(OpB0E1),   PRE(OpB1E1),   PRE(OpB2E1), PRE(OpB3M1), PRE(OpB4E1),   PRE(OpB5E1),   PRE(OpB6E1),   PRE(OpB7M1),
	PRE(OpB8),     PRE(OpB9M1X1), PRE(OpBAX1), PRE(OpBBX1), PRE(OpBCX1),   PRE(OpBDM1X1), PRE(OpBEX1),   PRE(OpBFM1),
	PRE(OpC0X1),   PRE(OpC1E1),   PRE(OpC2),   PRE(OpC3M1), PRE(OpC4X1),   PRE(OpC5M1),   PRE(OpC6M1),   PRE(OpC7M1),
	PRE(OpC8X1),   PRE(OpC9M1),   PRE(OpCAX1), PRE(OpCB),   PRE(OpCCX1),   PRE(OpCDM1),   PRE(OpCEM1),   PRE(OpCFM1),
	PRE(OpD0E1),   PRE(OpD1E1),   PRE(OpD2E1), PRE(OpD3M1), PRE(OpD4E1),   PRE(OpD5E1),   PRE(OpD6E1),   PRE(OpD7M1),
	PRE(OpD8),     PRE(OpD9M1X1), PRE(OpDAE1), PRE(OpDB),   PRE(OpDC),     PRE(OpDDM1X1), PRE(OpDEM1X1), PRE(OpDFM1),
	PRE(OpE0X1),   PRE(OpE1E1),   PRE(OpE2),   PRE(OpE3M1), PRE(OpE4X1),   PRE(OpE5M1),   PRE(OpE6M1),   PRE(OpE7M1),
	PRE(OpE8X1),   PRE(OpE9M1),   PRE(OpEA),   PRE(OpEB),   PRE(OpECX1),   PRE(OpEDM1),   PRE(OpEEM1),   PRE(OpEFM1),
	PRE(OpF0E1),   PRE(OpF1E1),   PRE(OpF2E1), PRE(OpF3M1), PRE(OpF4E1),   PRE(OpF5E1),   PRE(OpF6E1),   PRE(OpF7M1),
	PRE(OpF8),     PRE(OpF9M1X1), PRE(OpFAE1), PRE(OpFB),   PRE(OpFCE1),   PRE(OpFDM1X1), PRE(OpFEM1X1), PRE(OpFFM1)
};

SOpcode PRE(OpcodesM1X1)[256] =
{
	PRE(Op00),     PRE(Op01E0M1),   PRE(Op02),     PRE(Op03M1), PRE(Op04M1),   PRE(Op05M1),   PRE(Op06M1),   PRE(Op07M1),
	PRE(Op08E0),   PRE(Op09M1),     PRE(Op0AM1),   PRE(Op0BE0), PRE(Op0CM1),   PRE(Op0DM1),   PRE(Op0EM1),   PRE(Op0FM1),
	PRE(Op10E0),   PRE(Op11E0M1X1), PRE(Op12E0M1), PRE(Op13M1), PRE(Op14M1),   PRE(Op15E0M1), PRE(Op16E0M1), PRE(Op17M1),
	PRE(Op18),     PRE(Op19M1X1),   PRE(Op1AM1),   PRE(Op1B),   PRE(Op1CM1),   PRE(Op1DM1X1), PRE(Op1EM1X1), PRE(Op1FM1),
	PRE(Op20E0),   PRE(Op21E0M1),   PRE(Op22E0),   PRE(Op23M1), PRE(Op24M1),   PRE(Op25M1),   PRE(Op26M1),   PRE(Op27M1),
	PRE(Op28E0),   PRE(Op29M1),     PRE(Op2AM1),   PRE(Op2BE0), PRE(Op2CM1),   PRE(Op2DM1),   PRE(Op2EM1),   PRE(Op2FM1),
	PRE(Op30E0),   PRE(Op31E0M1X1), PRE(Op32E0M1), PRE(Op33M1), PRE(Op34E0M1), PRE(Op35E0M1), PRE(Op36E0M1), PRE(Op37M1),
	PRE(Op38),     PRE(Op39M1X1),   PRE(Op3AM1),   PRE(Op3B),   PRE(Op3CM1X1), PRE(Op3DM1X1), PRE(Op3EM1X1), PRE(Op3FM1),
	PRE(Op40Slow), PRE(Op41E0M1),   PRE(Op42),     PRE(Op43M1), PRE(Op44X1),   PRE(Op45M1),   PRE(Op46M1),   PRE(Op47M1),
	PRE(Op48E0M1), PRE(Op49M1),     PRE(Op4AM1),   PRE(Op4BE0), PRE(Op4C),     PRE(Op4DM1),   PRE(Op4EM1),   PRE(Op4FM1),
	PRE(Op50E0),   PRE(Op51E0M1X1), PRE(Op52E0M1), PRE(Op53M1), PRE(Op54X1),   PRE(Op55E0M1), PRE(Op56E0M1), PRE(Op57M1),
	PRE(Op58),     PRE(Op59M1X1),   PRE(Op5AE0X1), PRE(Op5B),   PRE(Op5C),     PRE(Op5DM1X1), PRE(Op5EM1X1), PRE(Op5FM1),
	PRE(Op60E0),   PRE(Op61E0M1),   PRE(Op62E0),   PRE(Op63M1), PRE(Op64M1),   PRE(Op65M1),   PRE(Op66M1),   PRE(Op67M1),
	PRE(Op68E0M1), PRE(Op69M1),     PRE(Op6AM1),   PRE(Op6BE0), PRE(Op6C),     PRE(Op6DM1),   PRE(Op6EM1),   PRE(Op6FM1),
	PRE(Op70E0),   PRE(Op71E0M1X1), PRE(Op72E0M1), PRE(Op73M1), PRE(Op74E0M1), PRE(Op75E0M1), PRE(Op76E0M1), PRE(Op77M1),
	PRE(Op78),     PRE(Op79M1X1),   PRE(Op7AE0X1), PRE(Op7B),   PRE(Op7C),     PRE(Op7DM1X1), PRE(Op7EM1X1), PRE(Op7FM1),
	PRE(Op80E0),   PRE(Op81E0M1),   PRE(Op82),     PRE(Op83M1), PRE(Op84X1),   PRE(Op85M1),   PRE(Op86X1),   PRE(Op87M1),
	PRE(Op88X1),   PRE(Op89M1),     PRE(Op8AM1),   PRE(Op8BE0), PRE(Op8CX1),   PRE(Op8DM1),   PRE(Op8EX1),   PRE(Op8FM1),
	PRE(Op90E0),   PRE(Op91E0M1X1), PRE(Op92E0M1), PRE(Op93M1), PRE(Op94E0X1), PRE(Op95E0M1), PRE(Op96E0X1), PRE(Op97M1),
	PRE(Op98M1),   PRE(Op99M1X1),   PRE(Op9A),     PRE(Op9BX1), PRE(Op9CM1),   PRE(Op9DM1X1), PRE(Op9EM1X1), PRE(Op9FM1),
	PRE(OpA0X1),   PRE(OpA1E0M1),   PRE(OpA2X1),   PRE(OpA3M1), PRE(OpA4X1),   PRE(OpA5M1),   PRE(OpA6X1),   PRE(OpA7M1),
	PRE(OpA8X1),   PRE(OpA9M1),     PRE(OpAAX1),   PRE(OpABE0), PRE(OpACX1),   PRE(OpADM1),   PRE(OpAEX1),   PRE(OpAFM1),
	PRE(OpB0E0),   PRE(OpB1E0M1X1), PRE(OpB2E0M1), PRE(OpB3M1), PRE(OpB4E0X1), PRE(OpB5E0M1), PRE(OpB6E0X1), PRE(OpB7M1),
	PRE(OpB8),     PRE(OpB9M1X1),   PRE(OpBAX1),   PRE(OpBBX1), PRE(OpBCX1),   PRE(OpBDM1X1), PRE(OpBEX1),   PRE(OpBFM1),
	PRE(OpC0X1),   PRE(OpC1E0M1),   PRE(OpC2),     PRE(OpC3M1), PRE(OpC4X1),   PRE(OpC5M1),   PRE(OpC6M1),   PRE(OpC7M1),
	PRE(OpC8X1),   PRE(OpC9M1),     PRE(OpCAX1),   PRE(OpCB),   PRE(OpCCX1),   PRE(OpCDM1),   PRE(OpCEM1),   PRE(OpCFM1),
	PRE(OpD0E0),   PRE(OpD1E0M1X1), PRE(OpD2E0M1), PRE(OpD3M1), PRE(OpD4E0),   PRE(OpD5E0M1), PRE(OpD6E0M1), PRE(OpD7M1),
	PRE(OpD8),     PRE(OpD9M1X1),   PRE(OpDAE0X1), PRE(OpDB),   PRE(OpDC),     PRE(OpDDM1X1), PRE(OpDEM1X1), PRE(OpDFM1),
	PRE(OpE0X1),   PRE(OpE1E0M1),   PRE(OpE2),     PRE(OpE3M1), PRE(OpE4X1),   PRE(OpE5M1),   PRE(OpE6M1),   PRE(OpE7M1),
	PRE(OpE8X1),   PRE(OpE9M1),     PRE(OpEA),     PRE(OpEB),   PRE(OpECX1),   PRE(OpEDM1),   PRE(OpEEM1),   PRE(OpEFM1),
	PRE(OpF0E0),   PRE(OpF1E0M1X1), PRE(OpF2E0M1), PRE(OpF3M1), PRE(OpF4E0),   PRE(OpF5E0M1), PRE(OpF6E0M1), PRE(OpF7M1),
	PRE(OpF8),     PRE(OpF9M1X1),   PRE(OpFAE0X1), PRE(OpFB),   PRE(OpFCE0),   PRE(OpFDM1X1), PRE(OpFEM1X1), PRE(OpFFM1)
};

SOpcode PRE(OpcodesM1X0)[256] =
{
	PRE(Op00),     PRE(Op01E0M1),   PRE(Op02),     PRE(Op03M1), PRE(Op04M1),   PRE(Op05M1),   PRE(Op06M1),   PRE(Op07M1),
	PRE(Op08E0),   PRE(Op09M1),     PRE(Op0AM1),   PRE(Op0BE0), PRE(Op0CM1),   PRE(Op0DM1),   PRE(Op0EM1),   PRE(Op0FM1),
	PRE(Op10E0),   PRE(Op11E0M1X0), PRE(Op12E0M1), PRE(Op13M1), PRE(Op14M1),   PRE(Op15E0M1), PRE(Op16E0M1), PRE(Op17M1),
	PRE(Op18),     PRE(Op19M1X0),   PRE(Op1AM1),   PRE(Op1B),   PRE(Op1CM1),   PRE(Op1DM1X0), PRE(Op1EM1X0), PRE(Op1FM1),
	PRE(Op20E0),   PRE(Op21E0M1),   PRE(Op22E0),   PRE(Op23M1), PRE(Op24M1),   PRE(Op25M1),   PRE(Op26M1),   PRE(Op27M1),
	PRE(Op28E0),   PRE(Op29M1),     PRE(Op2AM1),   PRE(Op2BE0), PRE(Op2CM1),   PRE(Op2DM1),   PRE(Op2EM1),   PRE(Op2FM1),
	PRE(Op30E0),   PRE(Op31E0M1X0), PRE(Op32E0M1), PRE(Op33M1), PRE(Op34E0M1), PRE(Op35E0M1), PRE(Op36E0M1), PRE(Op37M1),
	PRE(Op38),     PRE(Op39M1X0),   PRE(Op3AM1),   PRE(Op3B),   PRE(Op3CM1X0), PRE(Op3DM1X0), PRE(Op3EM1X0), PRE(Op3FM1),
	PRE(Op40Slow), PRE(Op41E0M1),   PRE(Op42),     PRE(Op43M1), PRE(Op44X0),   PRE(Op45M1),   PRE(Op46M1),   PRE(Op47M1),
	PRE(Op48E0M1), PRE(Op49M1),     PRE(Op4AM1),   PRE(Op4BE0), PRE(Op4C),     PRE(Op4DM1),   PRE(Op4EM1),   PRE(Op4FM1),
	PRE(Op50E0),   PRE(Op51E0M1X0), PRE(Op52E0M1), PRE(Op53M1), PRE(Op54X0),   PRE(Op55E0M1), PRE(Op56E0M1), PRE(Op57M1),
	PRE(Op58),     PRE(Op59M1X0),   PRE(Op5AE0X0), PRE(Op5B),   PRE(Op5C),     PRE(Op5DM1X0), PRE(Op5EM1X0), PRE(Op5FM1),
	PRE(Op60E0),   PRE(Op61E0M1),   PRE(Op62E0),   PRE(Op63M1), PRE(Op64M1),   PRE(Op65M1),   PRE(Op66M1),   PRE(Op67M1),
	PRE(Op68E0M1), PRE(Op69M1),     PRE(Op6AM1),   PRE(Op6BE0), PRE(Op6C),     PRE(Op6DM1),   PRE(Op6EM1),   PRE(Op6FM1),
	PRE(Op70E0),   PRE(Op71E0M1X0), PRE(Op72E0M1), PRE(Op73M1), PRE(Op74E0M1), PRE(Op75E0M1), PRE(Op76E0M1), PRE(Op77M1),
	PRE(Op78),     PRE(Op79M1X0),   PRE(Op7AE0X0), PRE(Op7B),   PRE(Op7C),     PRE(Op7DM1X0), PRE(Op7EM1X0), PRE(Op7FM1),
	PRE(Op80E0),   PRE(Op81E0M1),   PRE(Op82),     PRE(Op83M1), PRE(Op84X0),   PRE(Op85M1),   PRE(Op86X0),   PRE(Op87M1),
	PRE(Op88X0),   PRE(Op89M1),     PRE(Op8AM1),   PRE(Op8BE0), PRE(Op8CX0),   PRE(Op8DM1),   PRE(Op8EX0),   PRE(Op8FM1),
	PRE(Op90E0),   PRE(Op91E0M1X0), PRE(Op92E0M1), PRE(Op93M1), PRE(Op94E0X0), PRE(Op95E0M1), PRE(Op96E0X0), PRE(Op97M1),
	PRE(Op98M1),   PRE(Op99M1X0),   PRE(Op9A),     PRE(Op9BX0), PRE(Op9CM1),   PRE(Op9DM1X0), PRE(Op9EM1X0), PRE(Op9FM1),
	PRE(OpA0X0),   PRE(OpA1E0M1),   PRE(OpA2X0),   PRE(OpA3M1), PRE(OpA4X0),   PRE(OpA5M1),   PRE(OpA6X0),   PRE(OpA7M1),
	PRE(OpA8X0),   PRE(OpA9M1),     PRE(OpAAX0),   PRE(OpABE0), PRE(OpACX0),   PRE(OpADM1),   PRE(OpAEX0),   PRE(OpAFM1),
	PRE(OpB0E0),   PRE(OpB1E0M1X0), PRE(OpB2E0M1), PRE(OpB3M1), PRE(OpB4E0X0), PRE(OpB5E0M1), PRE(OpB6E0X0), PRE(OpB7M1),
	PRE(OpB8),     PRE(OpB9M1X0),   PRE(OpBAX0),   PRE(OpBBX0), PRE(OpBCX0),   PRE(OpBDM1X0), PRE(OpBEX0),   PRE(OpBFM1),
	PRE(OpC0X0),   PRE(OpC1E0M1),   PRE(OpC2),     PRE(OpC3M1), PRE(OpC4X0),   PRE(OpC5M1),   PRE(OpC6M1),   PRE(OpC7M1),
	PRE(OpC8X0),   PRE(OpC9M1),     PRE(OpCAX0),   PRE(OpCB),   PRE(OpCCX0),   PRE(OpCDM1),   PRE(OpCEM1),   PRE(OpCFM1),
	PRE(OpD0E0),   PRE(OpD1E0M1X0), PRE(OpD2E0M1), PRE(OpD3M1), PRE(OpD4E0),   PRE(OpD5E0M1), PRE(OpD6E0M1), PRE(OpD7M1),
	PRE(OpD8),     PRE(OpD9M1X0),   PRE(OpDAE0X0), PRE(OpDB),   PRE(OpDC),     PRE(OpDDM1X0), PRE(OpDEM1X0), PRE(OpDFM1),
	PRE(OpE0X0),   PRE(OpE1E0M1),   PRE(OpE2),     PRE(OpE3M1), PRE(OpE4X0),   PRE(OpE5M1),   PRE(OpE6M1),   PRE(OpE7M1),
	PRE(OpE8X0),   PRE(OpE9M1),     PRE(OpEA),     PRE(OpEB),   PRE(OpECX0),   PRE(OpEDM1),   PRE(OpEEM1),   PRE(OpEFM1),
	PRE(OpF0E0),   PRE(OpF1E0M1X0), PRE(OpF2E0M1), PRE(OpF3M1), PRE(OpF4E0),   PRE(OpF5E0M1), PRE(OpF6E0M1), PRE(OpF7M1),
	PRE(OpF8),     PRE(OpF9M1X0),   PRE(OpFAE0X0), PRE(OpFB),   PRE(OpFCE0),   PRE(OpFDM1X0), PRE(OpFEM1X0), PRE(OpFFM1)
};

SOpcode PRE(OpcodesM0X0)[256] =
{
	PRE(Op00),     PRE(Op01E0M0),   PRE(Op02),     PRE(Op03M0), PRE(Op04M0),   PRE(Op05M0),   PRE(Op06M0),   PRE(Op07M0),
	PRE(Op08E0),   PRE(Op09M0),     PRE(Op0AM0),   PRE(Op0BE0), PRE(Op0CM0),   PRE(Op0DM0),   PRE(Op0EM0),   PRE(Op0FM0),
	PRE(Op10E0),   PRE(Op11E0M0X0), PRE(Op12E0M0), PRE(Op13M0), PRE(Op14M0),   PRE(Op15E0M0), PRE(Op16E0M0), PRE(Op17M0),
	PRE(Op18),     PRE(Op19M0X0),   PRE(Op1AM0),   PRE(Op1B),   PRE(Op1CM0),   PRE(Op1DM0X0), PRE(Op1EM0X0), PRE(Op1FM0),
	PRE(Op20E0),   PRE(Op21E0M0),   PRE(Op22E0),   PRE(Op23M0), PRE(Op24M0),   PRE(Op25M0),   PRE(Op26M0),   PRE(Op27M0),
	PRE(Op28E0),   PRE(Op29M0),     PRE(Op2AM0),   PRE(Op2BE0), PRE(Op2CM0),   PRE(Op2DM0),   PRE(Op2EM0),   PRE(Op2FM0),
	PRE(Op30E0),   PRE(Op31E0M0X0), PRE(Op32E0M0), PRE(Op33M0), PRE(Op34E0M0), PRE(Op35E0M0), PRE(Op36E0M0), PRE(Op37M0),
	PRE(Op38),     PRE(Op39M0X0),   PRE(Op3AM0),   PRE(Op3B),   PRE(Op3CM0X0), PRE(Op3DM0X0), PRE(Op3EM0X0), PRE(Op3FM0),
	PRE(Op40Slow), PRE(Op41E0M0),   PRE(Op42),     PRE(Op43M0), PRE(Op44X0),   PRE(Op45M0),   PRE(Op46M0),   PRE(Op47M0),
	PRE(Op48E0M0), PRE(Op49M0),     PRE(Op4AM0),   PRE(Op4BE0), PRE(Op4C),     PRE(Op4DM0),   PRE(Op4EM0),   PRE(Op4FM0),
	PRE(Op50E0),   PRE(Op51E0M0X0), PRE(Op52E0M0), PRE(Op53M0), PRE(Op54X0),   PRE(Op55E0M0), PRE(Op56E0M0), PRE(Op57M0),
	PRE(Op58),     PRE(Op59M0X0),   PRE(Op5AE0X0), PRE(Op5B),   PRE(Op5C),     PRE(Op5DM0X0), PRE(Op5EM0X0), PRE(Op5FM0),
	PRE(Op60E0),   PRE(Op61E0M0),   PRE(Op62E0),   PRE(Op63M0), PRE(Op64M0),   PRE(Op65M0),   PRE(Op66M0),   PRE(Op67M0),
	PRE(Op68E0M0), PRE(Op69M0),     PRE(Op6AM0),   PRE(Op6BE0), PRE(Op6C),     PRE(Op6DM0),   PRE(Op6EM0),   PRE(Op6FM0),
	PRE(Op70E0),   PRE(Op71E0M0X0), PRE(Op72E0M0), PRE(Op73M0), PRE(Op74E0M0), PRE(Op75E0M0), PRE(Op76E0M0), PRE(Op77M0),
	PRE(Op78),     PRE(Op79M0X0),   PRE(Op7AE0X0), PRE(Op7B),   PRE(Op7C),     PRE(Op7DM0X0), PRE(Op7EM0X0), PRE(Op7FM0),
	PRE(Op80E0),   PRE(Op81E0M0),   PRE(Op82),     PRE(Op83M0), PRE(Op84X0),   PRE(Op85M0),   PRE(Op86X0),   PRE(Op87M0),
	PRE(Op88X0),   PRE(Op89M0),     PRE(Op8AM0),   PRE(Op8BE0), PRE(Op8CX0),   PRE(Op8DM0),   PRE(Op8EX0),   PRE(Op8FM0),
	PRE(Op90E0),   PRE(Op91E0M0X0), PRE(Op92E0M0), PRE(Op93M0), PRE(Op94E0X0), PRE(Op95E0M0), PRE(Op96E0X0), PRE(Op97M0),
	PRE(Op98M0),   PRE(Op99M0X0),   PRE(Op9A),     PRE(Op9BX0), PRE(Op9CM0),   PRE(Op9DM0X0), PRE(Op9EM0X0), PRE(Op9FM0),
	PRE(OpA0X0),   PRE(OpA1E0M0),   PRE(OpA2X0),   PRE(OpA3M0), PRE(OpA4X0),   PRE(OpA5M0),   PRE(OpA6X0),   PRE(OpA7M0),
	PRE(OpA8X0),   PRE(OpA9M0),     PRE(OpAAX0),   PRE(OpABE0), PRE(OpACX0),   PRE(OpADM0),   PRE(OpAEX0),   PRE(OpAFM0),
	PRE(OpB0E0),   PRE(OpB1E0M0X0), PRE(OpB2E0M0), PRE(OpB3M0), PRE(OpB4E0X0), PRE(OpB5E0M0), PRE(OpB6E0X0), PRE(OpB7M0),
	PRE(OpB8),     PRE(OpB9M0X0),   PRE(OpBAX0),   PRE(OpBBX0), PRE(OpBCX0),   PRE(OpBDM0X0), PRE(OpBEX0),   PRE(OpBFM0),
	PRE(OpC0X0),   PRE(OpC1E0M0),   PRE(OpC2),     PRE(OpC3M0), PRE(OpC4X0),   PRE(OpC5M0),   PRE(OpC6M0),   PRE(OpC7M0),
	PRE(OpC8X0),   PRE(OpC9M0),     PRE(OpCAX0),   PRE(OpCB),   PRE(OpCCX0),   PRE(OpCDM0),   PRE(OpCEM0),   PRE(OpCFM0),
	PRE(OpD0E0),   PRE(OpD1E0M0X0), PRE(OpD2E0M0), PRE(OpD3M0), PRE(OpD4E0),   PRE(OpD5E0M0), PRE(OpD6E0M0), PRE(OpD7M0),
	PRE(OpD8),     PRE(OpD9M0X0),   PRE(OpDAE0X0), PRE(OpDB),   PRE(OpDC),     PRE(OpDDM0X0), PRE(OpDEM0X0), PRE(OpDFM0),
	PRE(OpE0X0),   PRE(OpE1E0M0),   PRE(OpE2),     PRE(OpE3M0), PRE(OpE4X0),   PRE(OpE5M0),   PRE(OpE6M0),   PRE(OpE7M0),
	PRE(OpE8X0),   PRE(OpE9M0),     PRE(OpEA),     PRE(OpEB),   PRE(OpECX0),   PRE(OpEDM0),   PRE(OpEEM0),   PRE(OpEFM0),
	PRE(OpF0E0),   PRE(OpF1E0M0X0), PRE(OpF2E0M0), PRE(OpF3M0), PRE(OpF4E0),   PRE(OpF5E0M0), PRE(OpF6E0M0), PRE(OpF7M0),
	PRE(OpF8),     PRE(OpF9M0X0),   PRE(OpFAE0X0), PRE(OpFB),   PRE(OpFCE0),   PRE(OpFDM0X0), PRE(OpFEM0X0), PRE(OpFFM0)
};

SOpcode PRE(OpcodesM0X1)[256] =
{
	PRE(Op00),     PRE(Op01E0M0),   PRE(Op02),     PRE(Op03M0), PRE(Op04M0),   PRE(Op05M0),   PRE(Op06M0),   PRE(Op07M0),
	PRE(Op08E0),   PRE(Op09M0),     PRE(Op0AM0),   PRE(Op0BE0), PRE(Op0CM0),   PRE(Op0DM0),   PRE(Op0EM0),   PRE(Op0FM0),
	PRE(Op10E0),   PRE(Op11E0M0X1), PRE(Op12E0M0), PRE(Op13M0), PRE(Op14M0),   PRE(Op15E0M0), PRE(Op16E0M0), PRE(Op17M0),
	PRE(Op18),     PRE(Op19M0X1),   PRE(Op1AM0),   PRE(Op1B),   PRE(Op1CM0),   PRE(Op1DM0X1), PRE(Op1EM0X1), PRE(Op1FM0),
	PRE(Op20E0),   PRE(Op21E0M0),   PRE(Op22E0),   PRE(Op23M0), PRE(Op24M0),   PRE(Op25M0),   PRE(Op26M0),   PRE(Op27M0),
	PRE(Op28E0),   PRE(Op29M0),     PRE(Op2AM0),   PRE(Op2BE0), PRE(Op2CM0),   PRE(Op2DM0),   PRE(Op2EM0),   PRE(Op2FM0),
	PRE(Op30E0),   PRE(Op31E0M0X1), PRE(Op32E0M0), PRE(Op33M0), PRE(Op34E0M0), PRE(Op35E0M0), PRE(Op36E0M0), PRE(Op37M0),
	PRE(Op38),     PRE(Op39M0X1),   PRE(Op3AM0),   PRE(Op3B),   PRE(Op3CM0X1), PRE(Op3DM0X1), PRE(Op3EM0X1), PRE(Op3FM0),
	PRE(Op40Slow), PRE(Op41E0M0),   PRE(Op42),     PRE(Op43M0), PRE(Op44X1),   PRE(Op45M0),   PRE(Op46M0),   PRE(Op47M0),
	PRE(Op48E0M0), PRE(Op49M0),     PRE(Op4AM0),   PRE(Op4BE0), PRE(Op4C),     PRE(Op4DM0),   PRE(Op4EM0),   PRE(Op4FM0),
	PRE(Op50E0),   PRE(Op51E0M0X1), PRE(Op52E0M0), PRE(Op53M0), PRE(Op54X1),   PRE(Op55E0M0), PRE(Op56E0M0), PRE(Op57M0),
	PRE(Op58),     PRE(Op59M0X1),   PRE(Op5AE0X1), PRE(Op5B),   PRE(Op5C),     PRE(Op5DM0X1), PRE(Op5EM0X1), PRE(Op5FM0),
	PRE(Op60E0),   PRE(Op61E0M0),   PRE(Op62E0),   PRE(Op63M0), PRE(Op64M0),   PRE(Op65M0),   PRE(Op66M0),   PRE(Op67M0),
	PRE(Op68E0M0), PRE(Op69M0),     PRE(Op6AM0),   PRE(Op6BE0), PRE(Op6C),     PRE(Op6DM0),   PRE(Op6EM0),   PRE(Op6FM0),
	PRE(Op70E0),   PRE(Op71E0M0X1), PRE(Op72E0M0), PRE(Op73M0), PRE(Op74E0M0), PRE(Op75E0M0), PRE(Op76E0M0), PRE(Op77M0),
	PRE(Op78),     PRE(Op79M0X1),   PRE(Op7AE0X1), PRE(Op7B),   PRE(Op7C),     PRE(Op7DM0X1), PRE(Op7EM0X1), PRE(Op7FM0),
	PRE(Op80E0),   PRE(Op81E0M0),   PRE(Op82),     PRE(Op83M0), PRE(Op84X1),   PRE(Op85M0),   PRE(Op86X1),   PRE(Op87M0),
	PRE(Op88X1),   PRE(Op89M0),     PRE(Op8AM0),   PRE(Op8BE0), PRE(Op8CX1),   PRE(Op8DM0),   PRE(Op8EX1),   PRE(Op8FM0),
	PRE(Op90E0),   PRE(Op91E0M0X1), PRE(Op92E0M0), PRE(Op93M0), PRE(Op94E0X1), PRE(Op95E0M0), PRE(Op96E0X1), PRE(Op97M0),
	PRE(Op98M0),   PRE(Op99M0X1),   PRE(Op9A),     PRE(Op9BX1), PRE(Op9CM0),   PRE(Op9DM0X1), PRE(Op9EM0X1), PRE(Op9FM0),
	PRE(OpA0X1),   PRE(OpA1E0M0),   PRE(OpA2X1),   PRE(OpA3M0), PRE(OpA4X1),   PRE(OpA5M0),   PRE(OpA6X1),   PRE(OpA7M0),
	PRE(OpA8X1),   PRE(OpA9M0),     PRE(OpAAX1),   PRE(OpABE0), PRE(OpACX1),   PRE(OpADM0),   PRE(OpAEX1),   PRE(OpAFM0),
	PRE(OpB0E0),   PRE(OpB1E0M0X1), PRE(OpB2E0M0), PRE(OpB3M0), PRE(OpB4E0X1), PRE(OpB5E0M0), PRE(OpB6E0X1), PRE(OpB7M0),
	PRE(OpB8),     PRE(OpB9M0X1),   PRE(OpBAX1),   PRE(OpBBX1), PRE(OpBCX1),   PRE(OpBDM0X1), PRE(OpBEX1),   PRE(OpBFM0),
	PRE(OpC0X1),   PRE(OpC1E0M0),   PRE(OpC2),     PRE(OpC3M0), PRE(OpC4X1),   PRE(OpC5M0),   PRE(OpC6M0),   PRE(OpC7M0),
	PRE(OpC8X1),   PRE(OpC9M0),     PRE(OpCAX1),   PRE(OpCB),   PRE(OpCCX1),   PRE(OpCDM0),   PRE(OpCEM0),   PRE(OpCFM0),
	PRE(OpD0E0),   PRE(OpD1E0M0X1), PRE(OpD2E0M0), PRE(OpD3M0), PRE(OpD4E0),   PRE(OpD5E0M0), PRE(OpD6E0M0), PRE(OpD7M0),
	PRE(OpD8),     PRE(OpD9M0X1),   PRE(OpDAE0X1), PRE(OpDB),   PRE(OpDC),     PRE(OpDDM0X1), PRE(OpDEM0X1), PRE(OpDFM0),
	PRE(OpE0X1),   PRE(OpE1E0M0),   PRE(OpE2),     PRE(OpE3M0), PRE(OpE4X1),   PRE(OpE5M0),   PRE(OpE6M0),   PRE(OpE7M0),
	PRE(OpE8X1),   PRE(OpE9M0),     PRE(OpEA),     PRE(OpEB),   PRE(OpECX1),   PRE(OpEDM0),   PRE(OpEEM0),   PRE(OpEFM0),
	PRE(OpF0E0),   PRE(OpF1E0M0X1), PRE(OpF2E0M0), PRE(OpF3M0), PRE(OpF4E0),   PRE(OpF5E0M0), PRE(OpF6E0M0), PRE(OpF7M0),
	PRE(OpF8),     PRE(OpF9M0X1),   PRE(OpFAE0X1), PRE(OpFB),   PRE(OpFCE0),   PRE(OpFDM0X1), PRE(OpFEM0X1), PRE(OpFFM0)
};

SOpcode PRE(OpcodesSlow)[256] =
{
	PRE(Op00),     PRE(Op01Slow), PRE(Op02),     PRE(Op03Slow), PRE(Op04Slow), PRE(Op05Slow), PRE(Op06Slow), PRE(Op07Slow),
	PRE(Op08Slow), PRE(Op09Slow), PRE(Op0ASlow), PRE(Op0BSlow), PRE(Op0CSlow), PRE(Op0DSlow), PRE(Op0ESlow), PRE(Op0FSlow),
	PRE(Op10Slow), PRE(Op11Slow), PRE(Op12Slow), PRE(Op13Slow), PRE(Op14Slow), PRE(Op15Slow), PRE(Op16Slow), PRE(Op17Slow),
	PRE(Op18),     PRE(Op19Slow), PRE(Op1ASlow), PRE(Op1B),     PRE(Op1CSlow), PRE(Op1DSlow), PRE(Op1ESlow), PRE(Op1FSlow),
	PRE(Op20Slow), PRE(Op21Slow), PRE(Op22Slow), PRE(Op23Slow), PRE(Op24Slow), PRE(Op25Slow), PRE(Op26Slow), PRE(Op27Slow),
	PRE(Op28Slow), PRE(Op29Slow), PRE(Op2ASlow), PRE(Op2BSlow), PRE(Op2CSlow), PRE(Op2DSlow), PRE(Op2ESlow), PRE(Op2FSlow),
	PRE(Op30Slow), PRE(Op31Slow), PRE(Op32Slow), PRE(Op33Slow), PRE(Op34Slow), PRE(Op35Slow), PRE(Op36Slow), PRE(Op37Slow),
	PRE(Op38),     PRE(Op39Slow), PRE(Op3ASlow), PRE(Op3B),     PRE(Op3CSlow), PRE(Op3DSlow), PRE(Op3ESlow), PRE(Op3FSlow),
	PRE(Op40Slow), PRE(Op41Slow), PRE(Op42),     PRE(Op43Slow), PRE(Op44Slow), PRE(Op45Slow), PRE(Op46Slow), PRE(Op47Slow),
	PRE(Op48Slow), PRE(Op49Slow), PRE(Op4ASlow), PRE(Op4BSlow), PRE(Op4CSlow), PRE(Op4DSlow), PRE(Op4ESlow), PRE(Op4FSlow),
	PRE(Op50Slow), PRE(Op51Slow), PRE(Op52Slow), PRE(Op53Slow), PRE(Op54Slow), PRE(Op55Slow), PRE(Op56Slow), PRE(Op57Slow),
	PRE(Op58),     PRE(Op59Slow), PRE(Op5ASlow), PRE(Op5B),     PRE(Op5CSlow), PRE(Op5DSlow), PRE(Op5ESlow), PRE(Op5FSlow),
	PRE(Op60Slow), PRE(Op61Slow), PRE(Op62Slow), PRE(Op63Slow), PRE(Op64Slow), PRE(Op65Slow), PRE(Op66Slow), PRE(Op67Slow),
	PRE(Op68Slow), PRE(Op69Slow), PRE(Op6ASlow), PRE(Op6BSlow), PRE(Op6CSlow), PRE(Op6DSlow), PRE(Op6ESlow), PRE(Op6FSlow),
	PRE(Op70Slow), PRE(Op71Slow), PRE(Op72Slow), PRE(Op73Slow), PRE(Op74Slow), PRE(Op75Slow), PRE(Op76Slow), PRE(Op77Slow),
	PRE(Op78),     PRE(Op79Slow), PRE(Op7ASlow), PRE(Op7B),     PRE(Op7CSlow), PRE(Op7DSlow), PRE(Op7ESlow), PRE(Op7FSlow),
	PRE(Op80Slow), PRE(Op81Slow), PRE(Op82Slow), PRE(Op83Slow), PRE(Op84Slow), PRE(Op85Slow), PRE(Op86Slow), PRE(Op87Slow),
	PRE(Op88Slow), PRE(Op89Slow), PRE(Op8ASlow), PRE(Op8BSlow), PRE(Op8CSlow), PRE(Op8DSlow), PRE(Op8ESlow), PRE(Op8FSlow),
	PRE(Op90Slow), PRE(Op91Slow), PRE(Op92Slow), PRE(Op93Slow), PRE(Op94Slow), PRE(Op95Slow), PRE(Op96Slow), PRE(Op97Slow),
	PRE(Op98Slow), PRE(Op99Slow), PRE(Op9A),     PRE(Op9BSlow), PRE(Op9CSlow), PRE(Op9DSlow), PRE(Op9ESlow), PRE(Op9FSlow),
	PRE(OpA0Slow), PRE(OpA1Slow), PRE(OpA2Slow), PRE(OpA3Slow), PRE(OpA4Slow), PRE(OpA5Slow), PRE(OpA6Slow), PRE(OpA7Slow),
	PRE(OpA8Slow), PRE(OpA9Slow), PRE(OpAASlow), PRE(OpABSlow), PRE(OpACSlow), PRE(OpADSlow), PRE(OpAESlow), PRE(OpAFSlow),
	PRE(OpB0Slow), PRE(OpB1Slow), PRE(OpB2Slow), PRE(OpB3Slow), PRE(OpB4Slow), PRE(OpB5Slow), PRE(OpB6Slow), PRE(OpB7Slow),
	PRE(OpB8),     PRE(OpB9Slow), PRE(OpBASlow), PRE(OpBBSlow), PRE(OpBCSlow), PRE(OpBDSlow), PRE(OpBESlow), PRE(OpBFSlow),
	PRE(OpC0Slow), PRE(OpC1Slow), PRE(OpC2Slow), PRE(OpC3Slow), PRE(OpC4Slow), PRE(OpC5Slow), PRE(OpC6Slow), PRE(OpC7Slow),
	PRE(OpC8Slow), PRE(OpC9Slow), PRE(OpCASlow), PRE(OpCB),     PRE(OpCCSlow), PRE(OpCDSlow), PRE(OpCESlow), PRE(OpCFSlow),
	PRE(OpD0Slow), PRE(OpD1Slow), PRE(OpD2Slow), PRE(OpD3Slow), PRE(OpD4Slow), PRE(OpD5Slow), PRE(OpD6Slow), PRE(OpD7Slow),
	PRE(OpD8),     PRE(OpD9Slow), PRE(OpDASlow), PRE(OpDB),     PRE(OpDCSlow), PRE(OpDDSlow), PRE(OpDESlow), PRE(OpDFSlow),
	PRE(OpE0Slow), PRE(OpE1Slow), PRE(OpE2Slow), PRE(OpE3Slow), PRE(OpE4Slow), PRE(OpE5Slow), PRE(OpE6Slow), PRE(OpE7Slow),
	PRE(OpE8Slow), PRE(OpE9Slow), PRE(OpEA),     PRE(OpEB),     PRE(OpECSlow), PRE(OpEDSlow), PRE(OpEESlow), PRE(OpEFSlow),
	PRE(OpF0Slow), PRE(OpF1Slow), PRE(OpF2Slow), PRE(OpF3Slow), PRE(OpF4Slow), PRE(OpF5Slow), PRE(OpF6Slow), PRE(OpF7Slow),
	PRE(OpF8),     PRE(OpF9Slow), PRE(OpFASlow), PRE(OpFB),     PRE(OpFCSlow), PRE(OpFDSlow), PRE(OpFESlow), PRE(OpFFSlow)
};
