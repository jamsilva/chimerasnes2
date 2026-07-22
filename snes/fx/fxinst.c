#include "chisnes.h"
#include "fxinst.h"
#include "fxemu.h"

static inline int32_t FXIsZero(uint16_t s)
{
	return !!s;
}

static inline bool FXSignOf(uint16_t s)
{
	return !!(s & 0x8000);
}

static inline bool FXOverflowed(int32_t s)
{
	return s < -0x8000 || s >= 0x8000;
}

/* Codes used:
 * rn   = a GSU register (r0 - r15)
 * #n   = 4 bit immediate value
 * #pp  = 8 bit immediate value
 * (yy) = 8 bit word address (0x0000 - 0x01fe)
 * #xx  = 16 bit immediate value
 * (xx) = 16 bit address (0x0000 - 0xffff)
 */

static void FXOp00(void) /* 00 - stop - stop GSU execution (and maybe generate an IRQ) */
{
	FX.StatusReg &= ~FLG_G;

	if (!(FX.RegMemory[GSU_CFGR] & 0x80)) /* Check if we need to generate an IRQ */
		FX.StatusReg |= FLG_IRQ;

	FX.PlotOptionReg = 0;
	FX.Pipe = 1;
	FXClearFlags();
	FX.R[15]++;
}

static void FXOp01(void) /* 01 - nop - no operation */
{
	FXClearFlags();
	FX.R[15]++;
}

static void FXOp02(void) /* 02 - cache - reintialize GSU cache */
{
	FX.CacheBaseReg = FX.R[15] & 0xfff0;
	FX.CacheActive = true;
	FXClearFlags();
	FX.R[15]++;
}

static void FXOp03(void) /* 03 - lsr - logic shift right */
{
	uint16_t v = *FX.S >> 1;
	FX.Carry = !!(*FX.S & 1);
	FX.Sign  = FXSignOf(v);
	FX.Zero  = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp04(void) /* 04 - rol - rotate left */
{
	uint16_t v = (*FX.S << 1) | FX.Carry;
	FX.Carry = !!(*FX.S & 0x8000);
	FX.Sign  = FXSignOf(v);
	FX.Zero  = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp05(void) /* 05 - bra - branch always */
{
	uint8_t v = FX.Pipe;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15] += SignExtend8s(v);
}

/* Branch on condition */
static inline void FXBranchOnCondition(bool cond)
{
	uint8_t v = FX.Pipe;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];

	if (cond)
		FX.R[15] += SignExtend8s(v);
	else
		FX.R[15]++;
}

static void FXOp07(void) /* 06 - blt - branch on less than */
{
	FXBranchOnCondition(FX.Sign != FX.Overflow);
}

static void FXOp06(void) /* 07 - bge - branch on greater or equals */
{
	FXBranchOnCondition(FX.Sign == FX.Overflow);
}

static void FXOp08(void) /* 08 - bne - branch on not equal */
{
	FXBranchOnCondition(FX.Zero);
}

static void FXOp09(void) /* 09 - beq - branch on equal */
{
	FXBranchOnCondition(!FX.Zero);
}

static void FXOp0A(void) /* 0a - bpl - branch on plus */
{
	FXBranchOnCondition(!FX.Sign);
}

static void FXOp0B(void) /* 0b - bmi - branch on minus */
{
	FXBranchOnCondition(FX.Sign);
}

static void FXOp0C(void) /* 0c - bcc - branch on carry clear */
{
	FXBranchOnCondition(!FX.Carry);
}

static void FXOp0D(void) /* 0d - bcs - branch on carry set */
{
	FXBranchOnCondition(FX.Carry);
}

static void FXOp0E(void) /* 0e - bvc - branch on overflow clear */
{
	FXBranchOnCondition(!FX.Overflow);
}

static void FXOp0F(void) /* 0f - bvs - branch on overflow set */
{
	FXBranchOnCondition(FX.Overflow);
}

/* 10-1f - to rn - set register n as destination register */
/* 10-1f(B) - move rn - move one register to another (if B flag is set) */
static inline void FXToMove(uint8_t reg)
{
	if (FX.StatusReg & FLG_B)
	{
		FX.R[reg] = *FX.S;
		FXClearFlags();

		if (reg == 14)
			FX.ROMBuffer = FX.ROMBank[FX.R[14]];

		if (reg != 15)
			FX.R[15]++;
	}
	else
	{
		FX.D = FX.R + reg;
		FX.R[15]++;
	}
}

static void FXOp10(void)
{
	FXToMove(0);
}

static void FXOp11(void)
{
	FXToMove(1);
}

static void FXOp12(void)
{
	FXToMove(2);
}

static void FXOp13(void)
{
	FXToMove(3);
}

static void FXOp14(void)
{
	FXToMove(4);
}

static void FXOp15(void)
{
	FXToMove(5);
}

static void FXOp16(void)
{
	FXToMove(6);
}

static void FXOp17(void)
{
	FXToMove(7);
}

static void FXOp18(void)
{
	FXToMove(8);
}

static void FXOp19(void)
{
	FXToMove(9);
}

static void FXOp1A(void)
{
	FXToMove(10);
}

static void FXOp1B(void)
{
	FXToMove(11);
}

static void FXOp1C(void)
{
	FXToMove(12);
}

static void FXOp1D(void)
{
	FXToMove(13);
}

static void FXOp1E(void)
{
	FXToMove(14);
}

static void FXOp1F(void)
{
	FXToMove(15);
}

/* 20-2f - to rn - set register n as source and destination register */
static inline void FXWith(uint8_t reg)
{
	FX.StatusReg |= FLG_B;
	FX.S = FX.D = FX.R + reg;
	FX.R[15]++;
}

static void FXOp20(void)
{
	FXWith(0);
}

static void FXOp21(void)
{
	FXWith(1);
}

static void FXOp22(void)
{
	FXWith(2);
}

static void FXOp23(void)
{
	FXWith(3);
}

static void FXOp24(void)
{
	FXWith(4);
}

static void FXOp25(void)
{
	FXWith(5);
}

static void FXOp26(void)
{
	FXWith(6);
}

static void FXOp27(void)
{
	FXWith(7);
}

static void FXOp28(void)
{
	FXWith(8);
}

static void FXOp29(void)
{
	FXWith(9);
}

static void FXOp2A(void)
{
	FXWith(10);
}

static void FXOp2B(void)
{
	FXWith(11);
}

static void FXOp2C(void)
{
	FXWith(12);
}

static void FXOp2D(void)
{
	FXWith(13);
}

static void FXOp2E(void)
{
	FXWith(14);
}

static void FXOp2F(void)
{
	FXWith(15);
}

/* 30-3b - stw (rn) - store word */
static inline void FXStoreWord(uint8_t reg)
{
	FX.LastRAMAddress = FX.R[reg];
	FX.RAMBank[FX.R[reg]]     = (uint8_t)  *FX.S;
	FX.RAMBank[FX.R[reg] ^ 1] = (uint8_t) (*FX.S >> 8);
	FXClearFlags();
	FX.R[15]++;
}

static void FXOp30A02(void)
{
	FXStoreWord(0);
}

static void FXOp31A02(void)
{
	FXStoreWord(1);
}

static void FXOp32A02(void)
{
	FXStoreWord(2);
}

static void FXOp33A02(void)
{
	FXStoreWord(3);
}

static void FXOp34A02(void)
{
	FXStoreWord(4);
}

static void FXOp35A02(void)
{
	FXStoreWord(5);
}

static void FXOp36A02(void)
{
	FXStoreWord(6);
}

static void FXOp37A02(void)
{
	FXStoreWord(7);
}

static void FXOp38A02(void)
{
	FXStoreWord(8);
}

static void FXOp39A02(void)
{
	FXStoreWord(9);
}

static void FXOp3AA02(void)
{
	FXStoreWord(10);
}

static void FXOp3BA02(void)
{
	FXStoreWord(11);
}

/* 30-3b(ALT1) - stb (rn) - store byte */
static inline void FXStoreByte(uint8_t reg)
{
	FX.LastRAMAddress = FX.R[reg];
	FX.RAMBank[FX.R[reg]] = (uint8_t) *FX.S;
	FXClearFlags();
	FX.R[15]++;
}

static void FXOp30A13(void)
{
	FXStoreByte(0);
}

static void FXOp31A13(void)
{
	FXStoreByte(1);
}

static void FXOp32A13(void)
{
	FXStoreByte(2);
}

static void FXOp33A13(void)
{
	FXStoreByte(3);
}

static void FXOp34A13(void)
{
	FXStoreByte(4);
}

static void FXOp35A13(void)
{
	FXStoreByte(5);
}

static void FXOp36A13(void)
{
	FXStoreByte(6);
}

static void FXOp37A13(void)
{
	FXStoreByte(7);
}

static void FXOp38A13(void)
{
	FXStoreByte(8);
}

static void FXOp39A13(void)
{
	FXStoreByte(9);
}

static void FXOp3AA13(void)
{
	FXStoreByte(10);
}

static void FXOp3BA13(void)
{
	FXStoreByte(11);
}

static void FXOp3C(void) /* 3c - loop - decrement loop counter, and branch on not zero */
{
	uint16_t v = --FX.R[12];
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);

	if (FX.Zero)
		FX.R[15] = FX.R[13];
	else
		FX.R[15]++;

	FXClearFlags();
}

static void FXOp3D(void) /* 3d - alt1 - set alt1 mode */
{
	FXSetOpcodes(1);
	FX.StatusReg |= FLG_ALT1;
	FX.StatusReg &= ~(FLG_B | FLG_ALT2);
	FX.R[15]++;
}

static void FXOp3E(void) /* 3e - alt2 - set alt2 mode */
{
	FXSetOpcodes(2);
	FX.StatusReg |= FLG_ALT2;
	FX.StatusReg &= ~(FLG_B | FLG_ALT1);
	FX.R[15]++;
}

static void FXOp3F(void) /* 3f - alt3 - set alt3 mode */
{
	FXSetOpcodes(3);
	FX.StatusReg |= (FLG_ALT1 | FLG_ALT2);
	FX.StatusReg &= ~FLG_B;
	FX.R[15]++;
}

/* 40-4b - ldw (rn) - load word from RAM */
static inline void FXLoadWord(uint8_t reg)
{
	uint16_t v;
	FX.LastRAMAddress = FX.R[reg];
	v  =  (uint16_t) FX.RAMBank[FX.R[reg]];
	v |= ((uint16_t) FX.RAMBank[FX.R[reg] ^ 1]) << 8;
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp40A02(void)
{
	FXLoadWord(0);
}

static void FXOp41A02(void)
{
	FXLoadWord(1);
}

static void FXOp42A02(void)
{
	FXLoadWord(2);
}

static void FXOp43A02(void)
{
	FXLoadWord(3);
}

static void FXOp44A02(void)
{
	FXLoadWord(4);
}

static void FXOp45A02(void)
{
	FXLoadWord(5);
}

static void FXOp46A02(void)
{
	FXLoadWord(6);
}

static void FXOp47A02(void)
{
	FXLoadWord(7);
}

static void FXOp48A02(void)
{
	FXLoadWord(8);
}

static void FXOp49A02(void)
{
	FXLoadWord(9);
}

static void FXOp4AA02(void)
{
	FXLoadWord(10);
}

static void FXOp4BA02(void)
{
	FXLoadWord(11);
}

static void FXObj(void)
{
}

static void FXPlot2Bit(void) /* 4c - plot - plot pixel with FX.R[1],FX.R[2] as x,y and the color register as the color */
{
	uint8_t x = (uint8_t) FX.R[1];
	uint8_t y = (uint8_t) FX.R[2];
	uint8_t* a;
	uint8_t v, c;
	FX.R[15]++;
	FXClearFlags();
	FX.R[1]++;

	if (!(FX.PlotOptionReg & 0x01) && !(FX.ColorReg & 0xf))
		return;

	if (FX.PlotOptionReg & 0x02)
		c = (x ^ y) & 1 ? (FX.ColorReg >> 4) : FX.ColorReg;
	else
		c = FX.ColorReg;

	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	ASSIGN_BIT(a[0x00], c & 0x01, v);
	ASSIGN_BIT(a[0x01], c & 0x02, v);
}

static void FXPlot4Bit(void) /* 4c - plot - plot pixel with FX.R[1],FX.R[2] as x,y and the color register as the color */
{
	uint8_t x = (uint8_t) FX.R[1];
	uint8_t y = (uint8_t) FX.R[2];
	uint8_t* a;
	uint8_t v, c;
	FX.R[15]++;
	FXClearFlags();
	FX.R[1]++;

	if (!(FX.PlotOptionReg & 0x01) && !(FX.ColorReg & 0xf))
		return;

	if (FX.PlotOptionReg & 0x02)
		c = (x ^ y) & 1 ? (FX.ColorReg >> 4) : FX.ColorReg;
	else
		c = FX.ColorReg;

	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	ASSIGN_BIT(a[0x00], c & 0x01, v);
	ASSIGN_BIT(a[0x01], c & 0x02, v);
	ASSIGN_BIT(a[0x10], c & 0x04, v);
	ASSIGN_BIT(a[0x11], c & 0x08, v);
}

static void FXPlot8Bit(void) /* 8c - plot - plot pixel with FX.R[1],FX.R[2] as x,y and the color register as the color */
{
	uint8_t x = (uint8_t) FX.R[1];
	uint8_t y = (uint8_t) FX.R[2];
	uint8_t* a;
	uint8_t v, c;
	FX.R[15]++;
	FXClearFlags();
	FX.R[1]++;
	c = FX.ColorReg;

	if (!(FX.PlotOptionReg & 0x10))
	{
		if (!(FX.PlotOptionReg & 0x01) && (!c || ((FX.PlotOptionReg & 0x08) && !(c & 0xf))))
			return;
	}
	else if (!(FX.PlotOptionReg & 0x01) && !c)
		return;

	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	ASSIGN_BIT(a[0x00], c & 0x01, v);
	ASSIGN_BIT(a[0x01], c & 0x02, v);
	ASSIGN_BIT(a[0x10], c & 0x04, v);
	ASSIGN_BIT(a[0x11], c & 0x08, v);
	ASSIGN_BIT(a[0x20], c & 0x10, v);
	ASSIGN_BIT(a[0x21], c & 0x20, v);
	ASSIGN_BIT(a[0x30], c & 0x40, v);
	ASSIGN_BIT(a[0x31], c & 0x80, v);
}

static void FXOp4CA02(void)
{
	static const SOpcode plot[] = {&FXPlot2Bit, &FXPlot4Bit, &FXPlot4Bit, &FXPlot8Bit, &FXObj};
	plot[FX.Mode]();
}

/* 40-4b(ALT1) - ldb (rn) - load byte */
static inline void FXLoadByte(uint8_t reg)
{
	uint8_t v;
	FX.LastRAMAddress = FX.R[reg];
	v =   FX.RAMBank[FX.R[reg]];
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp40A13(void)
{
	FXLoadByte(0);
}

static void FXOp41A13(void)
{
	FXLoadByte(1);
}

static void FXOp42A13(void)
{
	FXLoadByte(2);
}

static void FXOp43A13(void)
{
	FXLoadByte(3);
}

static void FXOp44A13(void)
{
	FXLoadByte(4);
}

static void FXOp45A13(void)
{
	FXLoadByte(5);
}

static void FXOp46A13(void)
{
	FXLoadByte(6);
}

static void FXOp47A13(void)
{
	FXLoadByte(7);
}

static void FXOp48A13(void)
{
	FXLoadByte(8);
}

static void FXOp49A13(void)
{
	FXLoadByte(9);
}

static void FXOp4AA13(void)
{
	FXLoadByte(10);
}

static void FXOp4BA13(void)
{
	FXLoadByte(11);
}

static void FXRpix2Bit(void) /* 2c(ALT1) - rpix - read color of the pixel with FX.R[1],FX.R[2] as x,y */
{
	const uint8_t* a;
	uint8_t x = (uint8_t) FX.R[1];
	uint8_t y = (uint8_t) FX.R[2];
	uint8_t v;
	FX.R[15]++;
	FXClearFlags();
	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	*FX.D = 0;
	*FX.D |= (!!(a[0] & v)) << 0;
	*FX.D |= (!!(a[1] & v)) << 1;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXRpix4Bit(void) /* 4c(ALT1) - rpix - read color of the pixel with FX.R[1],FX.R[2] as x,y */
{
	const uint8_t* a;
	uint8_t x = (uint8_t) FX.R[1];
	uint8_t y = (uint8_t) FX.R[2];
	uint8_t v;
	FX.R[15]++;
	FXClearFlags();
	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	*FX.D = 0;
	*FX.D |= (!!(a[0x00] & v)) << 0;
	*FX.D |= (!!(a[0x01] & v)) << 1;
	*FX.D |= (!!(a[0x10] & v)) << 2;
	*FX.D |= (!!(a[0x11] & v)) << 3;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXRpix8Bit(void) /* 4c(ALT1) - rpix - read color of the pixel with FX.R[1],FX.R[2] as x,y */
{
	const uint8_t* a;
	uint8_t x = (uint8_t) FX.R[1];
	uint8_t y = (uint8_t) FX.R[2];
	uint8_t v;
	FX.R[15]++;
	FXClearFlags();
	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	*FX.D = 0;
	*FX.D |= (!!(a[0x00] & v)) << 0;
	*FX.D |= (!!(a[0x01] & v)) << 1;
	*FX.D |= (!!(a[0x10] & v)) << 2;
	*FX.D |= (!!(a[0x11] & v)) << 3;
	*FX.D |= (!!(a[0x20] & v)) << 4;
	*FX.D |= (!!(a[0x21] & v)) << 5;
	*FX.D |= (!!(a[0x30] & v)) << 6;
	*FX.D |= (!!(a[0x31] & v)) << 7;
	FX.Zero = FXIsZero(*FX.D);

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXOp4CA13(void)
{
	static const SOpcode rpix[] = {&FXRpix2Bit, &FXRpix4Bit, &FXRpix4Bit, &FXRpix8Bit, &FXObj};
	rpix[FX.Mode]();
}

static void FXOp4D(void) /* 4d - swap - swap upper and lower byte of a register */
{
	uint16_t v = ReadSwapped16u(FX.S);
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp4EA02(void) /* 4e - color - copy source register to color register */
{
	uint8_t c = (uint8_t) *FX.S;

	if (FX.PlotOptionReg & 0x04)
		c = (c & 0xf0) | (c >> 4);

	if (FX.PlotOptionReg & 0x08)
	{
		FX.ColorReg &= 0xf0;
		FX.ColorReg |= c & 0x0f;
	}
	else
		FX.ColorReg = c;

	FXClearFlags();
	FX.R[15]++;
}

static void FXOp4EA13(void) /* 4e(ALT1) - cmode - set plot option register */
{
	FX.PlotOptionReg = *FX.S;

	if (FX.PlotOptionReg & 0x10)
		FX.ScreenHeight = 256; /* OBJ Mode (for drawing into sprites) */
	else
		FX.ScreenHeight = FX.ScreenRealHeight;

	FXComputeScreenPointers();
	FXClearFlags();
	FX.R[15]++;
}

static void FXOp4F(void) /* 4f - not - perform xor with 1 on all bits */
{
	uint16_t v = ~*FX.S;
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

/* 50-5f - add rn - add, register + register */
static inline void FXAdd(uint8_t reg)
{
	int32_t s = SignExtend16u(*FX.S) + SignExtend16u(FX.R[reg]);
	FX.Carry    = (s >= 0x10000);
	FX.Overflow = FXOverflowed(~(*FX.S ^ FX.R[reg]) & (FX.R[reg] ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	*FX.D = s;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp50A0(void)
{
	FXAdd(0);
}

static void FXOp51A0(void)
{
	FXAdd(1);
}

static void FXOp52A0(void)
{
	FXAdd(2);
}

static void FXOp53A0(void)
{
	FXAdd(3);
}

static void FXOp54A0(void)
{
	FXAdd(4);
}

static void FXOp55A0(void)
{
	FXAdd(5);
}

static void FXOp56A0(void)
{
	FXAdd(6);
}

static void FXOp57A0(void)
{
	FXAdd(7);
}

static void FXOp58A0(void)
{
	FXAdd(8);
}

static void FXOp59A0(void)
{
	FXAdd(9);
}

static void FXOp5AA0(void)
{
	FXAdd(10);
}

static void FXOp5BA0(void)
{
	FXAdd(11);
}

static void FXOp5CA0(void)
{
	FXAdd(12);
}

static void FXOp5DA0(void)
{
	FXAdd(13);
}

static void FXOp5EA0(void)
{
	FXAdd(14);
}

static void FXOp5FA0(void)
{
	FXAdd(15);
}

/* 50-5f(ALT1) - adc rn - add with carry, register + register */
static inline void FXAddWithCarry(uint8_t reg)
{
	int32_t s = SignExtend16u(*FX.S) + SignExtend16u(FX.R[reg]) + FX.Carry;
	FX.Carry    = (s >= 0x10000);
	FX.Overflow = FXOverflowed(~(*FX.S ^ FX.R[reg]) & (FX.R[reg] ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	*FX.D = s;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp50A1(void)
{
	FXAddWithCarry(0);
}

static void FXOp51A1(void)
{
	FXAddWithCarry(1);
}

static void FXOp52A1(void)
{
	FXAddWithCarry(2);
}

static void FXOp53A1(void)
{
	FXAddWithCarry(3);
}

static void FXOp54A1(void)
{
	FXAddWithCarry(4);
}

static void FXOp55A1(void)
{
	FXAddWithCarry(5);
}

static void FXOp56A1(void)
{
	FXAddWithCarry(6);
}

static void FXOp57A1(void)
{
	FXAddWithCarry(7);
}

static void FXOp58A1(void)
{
	FXAddWithCarry(8);
}

static void FXOp59A1(void)
{
	FXAddWithCarry(9);
}

static void FXOp5AA1(void)
{
	FXAddWithCarry(10);
}

static void FXOp5BA1(void)
{
	FXAddWithCarry(11);
}

static void FXOp5CA1(void)
{
	FXAddWithCarry(12);
}

static void FXOp5DA1(void)
{
	FXAddWithCarry(13);
}

static void FXOp5EA1(void)
{
	FXAddWithCarry(14);
}

static void FXOp5FA1(void)
{
	FXAddWithCarry(15);
}

/* 50-5f(ALT2) - add #n - add, register + immediate */
static inline void FXAddImmediate(uint8_t imm)
{
	int32_t s = SignExtend16u(*FX.S) + imm;
	FX.Carry    = (s >= 0x10000);
	FX.Overflow = FXOverflowed(~(*FX.S ^ imm) & (imm ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	*FX.D = s;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp50A2(void)
{
	FXAddImmediate(0);
}

static void FXOp51A2(void)
{
	FXAddImmediate(1);
}

static void FXOp52A2(void)
{
	FXAddImmediate(2);
}

static void FXOp53A2(void)
{
	FXAddImmediate(3);
}

static void FXOp54A2(void)
{
	FXAddImmediate(4);
}

static void FXOp55A2(void)
{
	FXAddImmediate(5);
}

static void FXOp56A2(void)
{
	FXAddImmediate(6);
}

static void FXOp57A2(void)
{
	FXAddImmediate(7);
}

static void FXOp58A2(void)
{
	FXAddImmediate(8);
}

static void FXOp59A2(void)
{
	FXAddImmediate(9);
}

static void FXOp5AA2(void)
{
	FXAddImmediate(10);
}

static void FXOp5BA2(void)
{
	FXAddImmediate(11);
}

static void FXOp5CA2(void)
{
	FXAddImmediate(12);
}

static void FXOp5DA2(void)
{
	FXAddImmediate(13);
}

static void FXOp5EA2(void)
{
	FXAddImmediate(14);
}

static void FXOp5FA2(void)
{
	FXAddImmediate(15);
}

/* 50-5f(ALT3) - adc #n - add with carry, register + immediate */
static inline void FXAddImmediateWithCarry(uint8_t imm)
{
	int32_t s = SignExtend16u(*FX.S) + imm + FX.Carry;
	FX.Carry    = (s >= 0x10000);
	FX.Overflow = FXOverflowed(~(*FX.S ^ imm) & (imm ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	*FX.D = s;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp50A3(void)
{
	FXAddImmediateWithCarry(0);
}

static void FXOp51A3(void)
{
	FXAddImmediateWithCarry(1);
}

static void FXOp52A3(void)
{
	FXAddImmediateWithCarry(2);
}

static void FXOp53A3(void)
{
	FXAddImmediateWithCarry(3);
}

static void FXOp54A3(void)
{
	FXAddImmediateWithCarry(4);
}

static void FXOp55A3(void)
{
	FXAddImmediateWithCarry(5);
}

static void FXOp56A3(void)
{
	FXAddImmediateWithCarry(6);
}

static void FXOp57A3(void)
{
	FXAddImmediateWithCarry(7);
}

static void FXOp58A3(void)
{
	FXAddImmediateWithCarry(8);
}

static void FXOp59A3(void)
{
	FXAddImmediateWithCarry(9);
}

static void FXOp5AA3(void)
{
	FXAddImmediateWithCarry(10);
}

static void FXOp5BA3(void)
{
	FXAddImmediateWithCarry(11);
}

static void FXOp5CA3(void)
{
	FXAddImmediateWithCarry(12);
}

static void FXOp5DA3(void)
{
	FXAddImmediateWithCarry(13);
}

static void FXOp5EA3(void)
{
	FXAddImmediateWithCarry(14);
}

static void FXOp5FA3(void)
{
	FXAddImmediateWithCarry(15);
}

/* 60-6f - sub rn - subtract, register - register */
static inline void FXSubtract(uint8_t reg)
{
	int32_t s = SignExtend16u(*FX.S) - SignExtend16u(FX.R[reg]);
	FX.Carry    = (s >= 0);
	FX.Overflow = FXOverflowed((*FX.S ^ FX.R[reg]) & (*FX.S ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	*FX.D = s;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp60A0(void)
{
	FXSubtract(0);
}

static void FXOp61A0(void)
{
	FXSubtract(1);
}

static void FXOp62A0(void)
{
	FXSubtract(2);
}

static void FXOp63A0(void)
{
	FXSubtract(3);
}

static void FXOp64A0(void)
{
	FXSubtract(4);
}

static void FXOp65A0(void)
{
	FXSubtract(5);
}

static void FXOp66A0(void)
{
	FXSubtract(6);
}

static void FXOp67A0(void)
{
	FXSubtract(7);
}

static void FXOp68A0(void)
{
	FXSubtract(8);
}

static void FXOp69A0(void)
{
	FXSubtract(9);
}

static void FXOp6AA0(void)
{
	FXSubtract(10);
}

static void FXOp6BA0(void)
{
	FXSubtract(11);
}

static void FXOp6CA0(void)
{
	FXSubtract(12);
}

static void FXOp6DA0(void)
{
	FXSubtract(13);
}

static void FXOp6EA0(void)
{
	FXSubtract(14);
}

static void FXOp6FA0(void)
{
	FXSubtract(15);
}

/* 60-6f(ALT1) - sbc rn - subtract with carry, register - register */
static inline void FXSubtractWithCarry(uint8_t reg)
{
	int32_t s = SignExtend16u(*FX.S) - SignExtend16u(FX.R[reg]) - !FX.Carry;
	FX.Carry    = (s >= 0);
	FX.Overflow = FXOverflowed((*FX.S ^ FX.R[reg]) & (*FX.S ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	*FX.D = s;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp60A1(void)
{
	FXSubtractWithCarry(0);
}

static void FXOp61A1(void)
{
	FXSubtractWithCarry(1);
}

static void FXOp62A1(void)
{
	FXSubtractWithCarry(2);
}

static void FXOp63A1(void)
{
	FXSubtractWithCarry(3);
}

static void FXOp64A1(void)
{
	FXSubtractWithCarry(4);
}

static void FXOp65A1(void)
{
	FXSubtractWithCarry(5);
}

static void FXOp66A1(void)
{
	FXSubtractWithCarry(6);
}

static void FXOp67A1(void)
{
	FXSubtractWithCarry(7);
}

static void FXOp68A1(void)
{
	FXSubtractWithCarry(8);
}

static void FXOp69A1(void)
{
	FXSubtractWithCarry(9);
}

static void FXOp6AA1(void)
{
	FXSubtractWithCarry(10);
}

static void FXOp6BA1(void)
{
	FXSubtractWithCarry(11);
}

static void FXOp6CA1(void)
{
	FXSubtractWithCarry(12);
}

static void FXOp6DA1(void)
{
	FXSubtractWithCarry(13);
}

static void FXOp6EA1(void)
{
	FXSubtractWithCarry(14);
}

static void FXOp6FA1(void)
{
	FXSubtractWithCarry(15);
}

/* 60-6f(ALT2) - sub #n - subtract, register - immediate */
static inline void FXSubtractImmediate(uint8_t imm)
{
	int32_t s = SignExtend16u(*FX.S) - imm;
	FX.Carry    = (s >= 0);
	FX.Overflow = FXOverflowed((*FX.S ^ imm) & (*FX.S ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	*FX.D = s;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp60A2(void)
{
	FXSubtractImmediate(0);
}

static void FXOp61A2(void)
{
	FXSubtractImmediate(1);
}

static void FXOp62A2(void)
{
	FXSubtractImmediate(2);
}

static void FXOp63A2(void)
{
	FXSubtractImmediate(3);
}

static void FXOp64A2(void)
{
	FXSubtractImmediate(4);
}

static void FXOp65A2(void)
{
	FXSubtractImmediate(5);
}

static void FXOp66A2(void)
{
	FXSubtractImmediate(6);
}

static void FXOp67A2(void)
{
	FXSubtractImmediate(7);
}

static void FXOp68A2(void)
{
	FXSubtractImmediate(8);
}

static void FXOp69A2(void)
{
	FXSubtractImmediate(9);
}

static void FXOp6AA2(void)
{
	FXSubtractImmediate(10);
}

static void FXOp6BA2(void)
{
	FXSubtractImmediate(11);
}

static void FXOp6CA2(void)
{
	FXSubtractImmediate(12);
}

static void FXOp6DA2(void)
{
	FXSubtractImmediate(13);
}

static void FXOp6EA2(void)
{
	FXSubtractImmediate(14);
}

static void FXOp6FA2(void)
{
	FXSubtractImmediate(15);
}

/* 60-6f(ALT3) - cmp rn - compare, register, register */
static inline void FXCompare(uint8_t reg)
{
	int32_t s = SignExtend16u(*FX.S) - SignExtend16u(FX.R[reg]);
	FX.Carry    = (s >= 0);
	FX.Overflow = FXOverflowed((*FX.S ^ FX.R[reg]) & (*FX.S ^ s) & 0x8000);
	FX.Sign     = FXSignOf((uint16_t) s);
	FX.Zero     = FXIsZero((uint16_t) s);
	FX.R[15]++;
	FXClearFlags();
}

static void FXOp60A3(void)
{
	FXCompare(0);
}

static void FXOp61A3(void)
{
	FXCompare(1);
}

static void FXOp62A3(void)
{
	FXCompare(2);
}

static void FXOp63A3(void)
{
	FXCompare(3);
}

static void FXOp64A3(void)
{
	FXCompare(4);
}

static void FXOp65A3(void)
{
	FXCompare(5);
}

static void FXOp66A3(void)
{
	FXCompare(6);
}

static void FXOp67A3(void)
{
	FXCompare(7);
}

static void FXOp68A3(void)
{
	FXCompare(8);
}

static void FXOp69A3(void)
{
	FXCompare(9);
}

static void FXOp6AA3(void)
{
	FXCompare(10);
}

static void FXOp6BA3(void)
{
	FXCompare(11);
}

static void FXOp6CA3(void)
{
	FXCompare(12);
}

static void FXOp6DA3(void)
{
	FXCompare(13);
}

static void FXOp6EA3(void)
{
	FXCompare(14);
}

static void FXOp6FA3(void)
{
	FXCompare(15);
}

static void FXOp70(void) /* 70 - merge - FX.R[7] as upper byte, FX.R[8] as lower byte (used for texture-mapping) */
{
	uint16_t v = (FX.R[7] & 0xff00) | ((FX.R[8] & 0xff00) >> 8);
	FX.Carry    = !!(v & 0xe0e0);
	FX.Overflow = FXOverflowed(ShiftLeft32s(v & 0xc0c0, 16));
	FX.Sign     = FXSignOf(v | (v << 8));
	FX.Zero     = FXIsZero(!(v & 0xf0f0));
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

/* 71-7f - and rn - register & register */
static inline void FXAnd(uint8_t reg)
{
	uint16_t v = *FX.S & FX.R[reg];
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp71A0(void)
{
	FXAnd(1);
}

static void FXOp72A0(void)
{
	FXAnd(2);
}

static void FXOp73A0(void)
{
	FXAnd(3);
}

static void FXOp74A0(void)
{
	FXAnd(4);
}

static void FXOp75A0(void)
{
	FXAnd(5);
}

static void FXOp76A0(void)
{
	FXAnd(6);
}

static void FXOp77A0(void)
{
	FXAnd(7);
}

static void FXOp78A0(void)
{
	FXAnd(8);
}

static void FXOp79A0(void)
{
	FXAnd(9);
}

static void FXOp7AA0(void)
{
	FXAnd(10);
}

static void FXOp7BA0(void)
{
	FXAnd(11);
}

static void FXOp7CA0(void)
{
	FXAnd(12);
}

static void FXOp7DA0(void)
{
	FXAnd(13);
}

static void FXOp7EA0(void)
{
	FXAnd(14);
}

static void FXOp7FA0(void)
{
	FXAnd(15);
}

/* 71-7f(ALT1) - bic rn - register & ~register */
static inline void FXBitClearMask(uint8_t reg)
{
	uint16_t v = *FX.S & ~FX.R[reg];
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp71A1(void)
{
	FXBitClearMask(1);
}

static void FXOp72A1(void)
{
	FXBitClearMask(2);
}

static void FXOp73A1(void)
{
	FXBitClearMask(3);
}

static void FXOp74A1(void)
{
	FXBitClearMask(4);
}

static void FXOp75A1(void)
{
	FXBitClearMask(5);
}

static void FXOp76A1(void)
{
	FXBitClearMask(6);
}

static void FXOp77A1(void)
{
	FXBitClearMask(7);
}

static void FXOp78A1(void)
{
	FXBitClearMask(8);
}

static void FXOp79A1(void)
{
	FXBitClearMask(9);
}

static void FXOp7AA1(void)
{
	FXBitClearMask(10);
}

static void FXOp7BA1(void)
{
	FXBitClearMask(11);
}

static void FXOp7CA1(void)
{
	FXBitClearMask(12);
}

static void FXOp7DA1(void)
{
	FXBitClearMask(13);
}

static void FXOp7EA1(void)
{
	FXBitClearMask(14);
}

static void FXOp7FA1(void)
{
	FXBitClearMask(15);
}

/* 71-7f(ALT2) - and #n - register & immediate */
static inline void FXAndImmediate(uint8_t imm)
{
	uint16_t v = *FX.S & imm;
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp71A2(void)
{
	FXAndImmediate(1);
}

static void FXOp72A2(void)
{
	FXAndImmediate(2);
}

static void FXOp73A2(void)
{
	FXAndImmediate(3);
}

static void FXOp74A2(void)
{
	FXAndImmediate(4);
}

static void FXOp75A2(void)
{
	FXAndImmediate(5);
}

static void FXOp76A2(void)
{
	FXAndImmediate(6);
}

static void FXOp77A2(void)
{
	FXAndImmediate(7);
}

static void FXOp78A2(void)
{
	FXAndImmediate(8);
}

static void FXOp79A2(void)
{
	FXAndImmediate(9);
}

static void FXOp7AA2(void)
{
	FXAndImmediate(10);
}

static void FXOp7BA2(void)
{
	FXAndImmediate(11);
}

static void FXOp7CA2(void)
{
	FXAndImmediate(12);
}

static void FXOp7DA2(void)
{
	FXAndImmediate(13);
}

static void FXOp7EA2(void)
{
	FXAndImmediate(14);
}

static void FXOp7FA2(void)
{
	FXAndImmediate(15);
}

/* 71-7f(ALT3) - bic #n - register & ~immediate */
static inline void FXBitClearMaskImmediate(uint8_t imm)
{
	uint16_t v = *FX.S & ~imm;
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp71A3(void)
{
	FXBitClearMaskImmediate(1);
}

static void FXOp72A3(void)
{
	FXBitClearMaskImmediate(2);
}

static void FXOp73A3(void)
{
	FXBitClearMaskImmediate(3);
}

static void FXOp74A3(void)
{
	FXBitClearMaskImmediate(4);
}

static void FXOp75A3(void)
{
	FXBitClearMaskImmediate(5);
}

static void FXOp76A3(void)
{
	FXBitClearMaskImmediate(6);
}

static void FXOp77A3(void)
{
	FXBitClearMaskImmediate(7);
}

static void FXOp78A3(void)
{
	FXBitClearMaskImmediate(8);
}

static void FXOp79A3(void)
{
	FXBitClearMaskImmediate(9);
}

static void FXOp7AA3(void)
{
	FXBitClearMaskImmediate(10);
}

static void FXOp7BA3(void)
{
	FXBitClearMaskImmediate(11);
}

static void FXOp7CA3(void)
{
	FXBitClearMaskImmediate(12);
}

static void FXOp7DA3(void)
{
	FXBitClearMaskImmediate(13);
}

static void FXOp7EA3(void)
{
	FXBitClearMaskImmediate(14);
}

static void FXOp7FA3(void)
{
	FXBitClearMaskImmediate(15);
}

/* 80-8f - mult rn - 8 bit to 16 bit signed multiply, register * register */
static inline void FXMultiply(uint8_t reg)
{
	uint16_t v = (uint16_t) (SignExtend8s(*FX.S) * SignExtend8s(FX.R[reg]));
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp80A0(void)
{
	FXMultiply(0);
}

static void FXOp81A0(void)
{
	FXMultiply(1);
}

static void FXOp82A0(void)
{
	FXMultiply(2);
}

static void FXOp83A0(void)
{
	FXMultiply(3);
}

static void FXOp84A0(void)
{
	FXMultiply(4);
}

static void FXOp85A0(void)
{
	FXMultiply(5);
}

static void FXOp86A0(void)
{
	FXMultiply(6);
}

static void FXOp87A0(void)
{
	FXMultiply(7);
}

static void FXOp88A0(void)
{
	FXMultiply(8);
}

static void FXOp89A0(void)
{
	FXMultiply(9);
}

static void FXOp8AA0(void)
{
	FXMultiply(10);
}

static void FXOp8BA0(void)
{
	FXMultiply(11);
}

static void FXOp8CA0(void)
{
	FXMultiply(12);
}

static void FXOp8DA0(void)
{
	FXMultiply(13);
}

static void FXOp8EA0(void)
{
	FXMultiply(14);
}

static void FXOp8FA0(void)
{
	FXMultiply(15);
}

/* 80-8f(ALT1) - umult rn - 8 bit to 16 bit unsigned multiply, register * register */
static inline void FXUnsignedMultiply(uint8_t reg)
{
	uint16_t v = (*FX.S & 0xff) * (FX.R[reg] & 0xff);
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp80A1(void)
{
	FXUnsignedMultiply(0);
}

static void FXOp81A1(void)
{
	FXUnsignedMultiply(1);
}

static void FXOp82A1(void)
{
	FXUnsignedMultiply(2);
}

static void FXOp83A1(void)
{
	FXUnsignedMultiply(3);
}

static void FXOp84A1(void)
{
	FXUnsignedMultiply(4);
}

static void FXOp85A1(void)
{
	FXUnsignedMultiply(5);
}

static void FXOp86A1(void)
{
	FXUnsignedMultiply(6);
}

static void FXOp87A1(void)
{
	FXUnsignedMultiply(7);
}

static void FXOp88A1(void)
{
	FXUnsignedMultiply(8);
}

static void FXOp89A1(void)
{
	FXUnsignedMultiply(9);
}

static void FXOp8AA1(void)
{
	FXUnsignedMultiply(10);
}

static void FXOp8BA1(void)
{
	FXUnsignedMultiply(11);
}

static void FXOp8CA1(void)
{
	FXUnsignedMultiply(12);
}

static void FXOp8DA1(void)
{
	FXUnsignedMultiply(13);
}

static void FXOp8EA1(void)
{
	FXUnsignedMultiply(14);
}

static void FXOp8FA1(void)
{
	FXUnsignedMultiply(15);
}

/* 80-8f(ALT2) - mult #n - 8 bit to 16 bit signed multiply, register * immediate */
static inline void FXMultiplyImmediate(uint8_t imm)
{
	uint16_t v = (uint16_t) (SignExtend8s(*FX.S) * imm);
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp80A2(void)
{
	FXMultiplyImmediate(0);
}

static void FXOp81A2(void)
{
	FXMultiplyImmediate(1);
}

static void FXOp82A2(void)
{
	FXMultiplyImmediate(2);
}

static void FXOp83A2(void)
{
	FXMultiplyImmediate(3);
}

static void FXOp84A2(void)
{
	FXMultiplyImmediate(4);
}

static void FXOp85A2(void)
{
	FXMultiplyImmediate(5);
}

static void FXOp86A2(void)
{
	FXMultiplyImmediate(6);
}

static void FXOp87A2(void)
{
	FXMultiplyImmediate(7);
}

static void FXOp88A2(void)
{
	FXMultiplyImmediate(8);
}

static void FXOp89A2(void)
{
	FXMultiplyImmediate(9);
}

static void FXOp8AA2(void)
{
	FXMultiplyImmediate(10);
}

static void FXOp8BA2(void)
{
	FXMultiplyImmediate(11);
}

static void FXOp8CA2(void)
{
	FXMultiplyImmediate(12);
}

static void FXOp8DA2(void)
{
	FXMultiplyImmediate(13);
}

static void FXOp8EA2(void)
{
	FXMultiplyImmediate(14);
}

static void FXOp8FA2(void)
{
	FXMultiplyImmediate(15);
}

/* 80-8f(ALT3) - umult #n - 8 bit to 16 bit unsigned multiply, register * immediate */
static inline void FXUnsignedMultiplyImmediate(uint8_t imm)
{
	uint16_t v = (*FX.S & 0xff) * imm;
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp80A3(void)
{
	FXUnsignedMultiplyImmediate(0);
}

static void FXOp81A3(void)
{
	FXUnsignedMultiplyImmediate(1);
}

static void FXOp82A3(void)
{
	FXUnsignedMultiplyImmediate(2);
}

static void FXOp83A3(void)
{
	FXUnsignedMultiplyImmediate(3);
}

static void FXOp84A3(void)
{
	FXUnsignedMultiplyImmediate(4);
}

static void FXOp85A3(void)
{
	FXUnsignedMultiplyImmediate(5);
}

static void FXOp86A3(void)
{
	FXUnsignedMultiplyImmediate(6);
}

static void FXOp87A3(void)
{
	FXUnsignedMultiplyImmediate(7);
}

static void FXOp88A3(void)
{
	FXUnsignedMultiplyImmediate(8);
}

static void FXOp89A3(void)
{
	FXUnsignedMultiplyImmediate(9);
}

static void FXOp8AA3(void)
{
	FXUnsignedMultiplyImmediate(10);
}

static void FXOp8BA3(void)
{
	FXUnsignedMultiplyImmediate(11);
}

static void FXOp8CA3(void)
{
	FXUnsignedMultiplyImmediate(12);
}

static void FXOp8DA3(void)
{
	FXUnsignedMultiplyImmediate(13);
}

static void FXOp8EA3(void)
{
	FXUnsignedMultiplyImmediate(14);
}

static void FXOp8FA3(void)
{
	FXUnsignedMultiplyImmediate(15);
}

static void FXOp90(void) /* 90 - sbk - store word to last accessed RAM address */
{
	FX.RAMBank[FX.LastRAMAddress]     = (uint8_t)  *FX.S;
	FX.RAMBank[FX.LastRAMAddress ^ 1] = (uint8_t) (*FX.S >> 8);
	FXClearFlags();
	FX.R[15]++;
}

/* 91-94 - link #n - FX.R[11] = FX.R[15] + immediate */
static inline void FXLinkImmediate(uint8_t imm)
{
	FX.R[11] = FX.R[15] + imm;
	FXClearFlags();
	FX.R[15]++;
}

static void FXOp91(void)
{
	FXLinkImmediate(1);
}

static void FXOp92(void)
{
	FXLinkImmediate(2);
}

static void FXOp93(void)
{
	FXLinkImmediate(3);
}

static void FXOp94(void)
{
	FXLinkImmediate(4);
}

static void FXOp95(void) /* 95 - sex - sign extend 8 bit to 16 bit */
{
	uint16_t v = (uint16_t) SignExtend8s(*FX.S);
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp96A02(void) /* 96 - asr - aritmetric shift right by one */
{
	uint16_t v = (uint16_t) (SignExtend16s(*FX.S) >> 1);
	FX.Carry = !!(*FX.S & 1);
	FX.Sign  = FXSignOf(v);
	FX.Zero  = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp96A13(void) /* 96(ALT1) - div2 - aritmetric shift right by one */
{
	int32_t s = SignExtend16s(*FX.S);
	uint16_t v;

	if (s == -1)
		v = 0;
	else
		v = (uint16_t) (s >> 1);

	FX.Carry = !!(s & 1);
	FX.Sign  = FXSignOf(v);
	FX.Zero  = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp97(void) /* 97 - ror - rotate right by one */
{
	uint16_t v = (*FX.S >> 1) | (FX.Carry << 15);
	FX.Carry = !!(*FX.S & 1);
	FX.Sign  = FXSignOf(v);
	FX.Zero  = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

/* 98-9d - jmp rn - jump to address of register */
static inline void FXJump(uint8_t reg)
{
	FX.R[15] = FX.R[reg];
	FXClearFlags();
}

static void FXOp98A02(void)
{
	FXJump(8);
}

static void FXOp99A02(void)
{
	FXJump(9);
}

static void FXOp9AA02(void)
{
	FXJump(10);
}

static void FXOp9BA02(void)
{
	FXJump(11);
}

static void FXOp9CA02(void)
{
	FXJump(12);
}

static void FXOp9DA02(void)
{
	FXJump(13);
}

/* 98-9d(ALT1) - ljmp rn - set program bank to source register and jump to address of register */
static inline void FXLongJump(uint8_t reg)
{
	FX.ProgramBankReg = FX.R[reg] & 0x7f;
	FX.ProgramBank = FX.ROMBanks[FX.ProgramBankReg];
	FX.R[15] = *FX.S;
	FX.CacheActive = false;
	FXOp02();
	FX.R[15]--;
}

static void FXOp98A13(void)
{
	FXLongJump(8);
}

static void FXOp99A13(void)
{
	FXLongJump(9);
}

static void FXOp9AA13(void)
{
	FXLongJump(10);
}

static void FXOp9BA13(void)
{
	FXLongJump(11);
}

static void FXOp9CA13(void)
{
	FXLongJump(12);
}

static void FXOp9DA13(void)
{
	FXLongJump(13);
}

static void FXOp9E(void) /* 9e - lob - set upper byte to zero (keep low byte) */
{
	uint16_t v = *FX.S & 0x00ff;
	FX.Sign = FXSignOf(v << 8);
	FX.Zero = FXIsZero(v << 8);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOp9FA02(void) /* 9f - fmult - 16 bit to 32 bit signed multiplication, upper 16 bits only */
{
	uint32_t c = (uint32_t) (SignExtend16s(*FX.S) * SignExtend16s(FX.R[6]));
	uint16_t v = c >> 16;
	FX.Carry = !!(c & 0x8000);
	FX.Sign  = FXSignOf(v);
	FX.Zero  = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

/* 9f(ALT1) - lmult - 16 bit to 32 bit signed multiplication */
static void FXOp9FA13(void)
{
	uint32_t c = (uint32_t) (SignExtend16s(*FX.S) * SignExtend16s(FX.R[6]));
	uint16_t v = c >> 16;
	FX.Carry = !!(c & 0x8000); /* should it be bit 15 of FX.R[4] instead? */
	FX.Sign  = FXSignOf(v);
	FX.Zero  = FXIsZero(v);
	FX.R[4] = c;
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

/* a0-af - ibt rn,#pp - immediate byte transfer */
static inline void FXImmediateByteTransfer(uint8_t reg)
{
	uint8_t v = FX.Pipe;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15]++;
	FX.R[reg] = (uint16_t) SignExtend8s(v);
	FXClearFlags();
}

static void FXOpA0A0(void)
{
	FXImmediateByteTransfer(0);
}

static void FXOpA1A0(void)
{
	FXImmediateByteTransfer(1);
}

static void FXOpA2A0(void)
{
	FXImmediateByteTransfer(2);
}

static void FXOpA3A0(void)
{
	FXImmediateByteTransfer(3);
}

static void FXOpA4A0(void)
{
	FXImmediateByteTransfer(4);
}

static void FXOpA5A0(void)
{
	FXImmediateByteTransfer(5);
}

static void FXOpA6A0(void)
{
	FXImmediateByteTransfer(6);
}

static void FXOpA7A0(void)
{
	FXImmediateByteTransfer(7);
}

static void FXOpA8A0(void)
{
	FXImmediateByteTransfer(8);
}

static void FXOpA9A0(void)
{
	FXImmediateByteTransfer(9);
}

static void FXOpAAA0(void)
{
	FXImmediateByteTransfer(10);
}

static void FXOpABA0(void)
{
	FXImmediateByteTransfer(11);
}

static void FXOpACA0(void)
{
	FXImmediateByteTransfer(12);
}

static void FXOpADA0(void)
{
	FXImmediateByteTransfer(13);
}

static void FXOpAEA0(void)
{
	FXImmediateByteTransfer(14);
	FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXOpAFA0(void)
{
	FXImmediateByteTransfer(15);
}

/* a0-af(ALT1) - lms rn,(yy) - load word from RAM (short address) */
static inline void FXLoadWordShort(uint8_t reg)
{
	FX.LastRAMAddress = ((uint16_t) FX.Pipe) << 1;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15]++;
	FX.R[reg] = Read16u(FX.RAMBank + FX.LastRAMAddress);
	FXClearFlags();
}

static void FXOpA0A13(void)
{
	FXLoadWordShort(0);
}

static void FXOpA1A13(void)
{
	FXLoadWordShort(1);
}

static void FXOpA2A13(void)
{
	FXLoadWordShort(2);
}

static void FXOpA3A13(void)
{
	FXLoadWordShort(3);
}

static void FXOpA4A13(void)
{
	FXLoadWordShort(4);
}

static void FXOpA5A13(void)
{
	FXLoadWordShort(5);
}

static void FXOpA6A13(void)
{
	FXLoadWordShort(6);
}

static void FXOpA7A13(void)
{
	FXLoadWordShort(7);
}

static void FXOpA8A13(void)
{
	FXLoadWordShort(8);
}

static void FXOpA9A13(void)
{
	FXLoadWordShort(9);
}

static void FXOpAAA13(void)
{
	FXLoadWordShort(10);
}

static void FXOpABA13(void)
{
	FXLoadWordShort(11);
}

static void FXOpACA13(void)
{
	FXLoadWordShort(12);
}

static void FXOpADA13(void)
{
	FXLoadWordShort(13);
}

static void FXOpAEA13(void)
{
	FXLoadWordShort(14);
	FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXOpAFA13(void)
{
	FXLoadWordShort(15);
}

/* a0-af(ALT2) - sms (yy),rn - store word in RAM (short address) */
/* If rn == r15, is the value of r15 before or after the extra byte is read? */
static inline void FXStoreWordShort(uint8_t reg)
{
	uint16_t v = FX.R[reg];
	FX.LastRAMAddress = ((uint16_t) FX.Pipe) << 1;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	Write16u(FX.RAMBank + FX.LastRAMAddress, v);
	FXClearFlags();
	FX.R[15]++;
}

static void FXOpA0A2(void)
{
	FXStoreWordShort(0);
}

static void FXOpA1A2(void)
{
	FXStoreWordShort(1);
}

static void FXOpA2A2(void)
{
	FXStoreWordShort(2);
}

static void FXOpA3A2(void)
{
	FXStoreWordShort(3);
}

static void FXOpA4A2(void)
{
	FXStoreWordShort(4);
}

static void FXOpA5A2(void)
{
	FXStoreWordShort(5);
}

static void FXOpA6A2(void)
{
	FXStoreWordShort(6);
}

static void FXOpA7A2(void)
{
	FXStoreWordShort(7);
}

static void FXOpA8A2(void)
{
	FXStoreWordShort(8);
}

static void FXOpA9A2(void)
{
	FXStoreWordShort(9);
}

static void FXOpAAA2(void)
{
	FXStoreWordShort(10);
}

static void FXOpABA2(void)
{
	FXStoreWordShort(11);
}

static void FXOpACA2(void)
{
	FXStoreWordShort(12);
}

static void FXOpADA2(void)
{
	FXStoreWordShort(13);
}

static void FXOpAEA2(void)
{
	FXStoreWordShort(14);
}

static void FXOpAFA2(void)
{
	FXStoreWordShort(15);
}

/* b0-bf - from rn - set source register */
/* b0-bf(B) - moves rn - move register to register, and set flags, (if B flag is set) */
static inline void FXFromMove(uint8_t reg)
{
	if (FX.StatusReg & FLG_B)
	{
		uint16_t v = FX.R[reg];
		FX.Overflow = FXOverflowed((v & 0x80) << 16);
		FX.Sign     = FXSignOf(v);
		FX.Zero     = FXIsZero(v);
		FX.R[15]++;
		*FX.D = v;

		if (FX.D == FX.R + 14)
			FX.ROMBuffer = FX.ROMBank[FX.R[14]];

		FXClearFlags();
	}
	else
	{
		FX.S = FX.R + reg;
		FX.R[15]++;
	}
}

static void FXOpB0(void)
{
	FXFromMove(0);
}

static void FXOpB1(void)
{
	FXFromMove(1);
}

static void FXOpB2(void)
{
	FXFromMove(2);
}

static void FXOpB3(void)
{
	FXFromMove(3);
}

static void FXOpB4(void)
{
	FXFromMove(4);
}

static void FXOpB5(void)
{
	FXFromMove(5);
}

static void FXOpB6(void)
{
	FXFromMove(6);
}

static void FXOpB7(void)
{
	FXFromMove(7);
}

static void FXOpB8(void)
{
	FXFromMove(8);
}

static void FXOpB9(void)
{
	FXFromMove(9);
}

static void FXOpBA(void)
{
	FXFromMove(10);
}

static void FXOpBB(void)
{
	FXFromMove(11);
}

static void FXOpBC(void)
{
	FXFromMove(12);
}

static void FXOpBD(void)
{
	FXFromMove(13);
}

static void FXOpBE(void)
{
	FXFromMove(14);
}

static void FXOpBF(void)
{
	FXFromMove(15);
}

static void FXOpC0(void) /* c0 - hib - move high-byte to low-byte */
{
	uint16_t v = *FX.S & 0xff00;
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v >> 8;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

/* c1-cf - or rn */
static inline void FXOr(uint8_t reg)
{
	uint16_t v = *FX.S | FX.R[reg];
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOpC1A0(void)
{
	FXOr(1);
}

static void FXOpC2A0(void)
{
	FXOr(2);
}

static void FXOpC3A0(void)
{
	FXOr(3);
}

static void FXOpC4A0(void)
{
	FXOr(4);
}

static void FXOpC5A0(void)
{
	FXOr(5);
}

static void FXOpC6A0(void)
{
	FXOr(6);
}

static void FXOpC7A0(void)
{
	FXOr(7);
}

static void FXOpC8A0(void)
{
	FXOr(8);
}

static void FXOpC9A0(void)
{
	FXOr(9);
}

static void FXOpCAA0(void)
{
	FXOr(10);
}

static void FXOpCBA0(void)
{
	FXOr(11);
}

static void FXOpCCA0(void)
{
	FXOr(12);
}

static void FXOpCDA0(void)
{
	FXOr(13);
}

static void FXOpCEA0(void)
{
	FXOr(14);
}

static void FXOpCFA0(void)
{
	FXOr(15);
}

/* c1-cf(ALT1) - xor rn */
static inline void FXXor(uint8_t reg)
{
	uint16_t v = *FX.S ^ FX.R[reg];
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOpC1A1(void)
{
	FXXor(1);
}

static void FXOpC2A1(void)
{
	FXXor(2);
}

static void FXOpC3A1(void)
{
	FXXor(3);
}

static void FXOpC4A1(void)
{
	FXXor(4);
}

static void FXOpC5A1(void)
{
	FXXor(5);
}

static void FXOpC6A1(void)
{
	FXXor(6);
}

static void FXOpC7A1(void)
{
	FXXor(7);
}

static void FXOpC8A1(void)
{
	FXXor(8);
}

static void FXOpC9A1(void)
{
	FXXor(9);
}

static void FXOpCAA1(void)
{
	FXXor(10);
}

static void FXOpCBA1(void)
{
	FXXor(11);
}

static void FXOpCCA1(void)
{
	FXXor(12);
}

static void FXOpCDA1(void)
{
	FXXor(13);
}

static void FXOpCEA1(void)
{
	FXXor(14);
}

static void FXOpCFA1(void)
{
	FXXor(15);
}

/* c1-cf(ALT2) - or #n */
static inline void FXOrImmediate(uint8_t imm)
{
	uint16_t v = *FX.S | imm;
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOpC1A2(void)
{
	FXOrImmediate(1);
}

static void FXOpC2A2(void)
{
	FXOrImmediate(2);
}

static void FXOpC3A2(void)
{
	FXOrImmediate(3);
}

static void FXOpC4A2(void)
{
	FXOrImmediate(4);
}

static void FXOpC5A2(void)
{
	FXOrImmediate(5);
}

static void FXOpC6A2(void)
{
	FXOrImmediate(6);
}

static void FXOpC7A2(void)
{
	FXOrImmediate(7);
}

static void FXOpC8A2(void)
{
	FXOrImmediate(8);
}

static void FXOpC9A2(void)
{
	FXOrImmediate(9);
}

static void FXOpCAA2(void)
{
	FXOrImmediate(10);
}

static void FXOpCBA2(void)
{
	FXOrImmediate(11);
}

static void FXOpCCA2(void)
{
	FXOrImmediate(12);
}

static void FXOpCDA2(void)
{
	FXOrImmediate(13);
}

static void FXOpCEA2(void)
{
	FXOrImmediate(14);
}

static void FXOpCFA2(void)
{
	FXOrImmediate(15);
}

/* c1-cf(ALT3) - xor #n */
static inline void FXXorImmediate(uint8_t imm)
{
	uint16_t v = *FX.S ^ imm;
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOpC1A3(void)
{
	FXXorImmediate(1);
}

static void FXOpC2A3(void)
{
	FXXorImmediate(2);
}

static void FXOpC3A3(void)
{
	FXXorImmediate(3);
}

static void FXOpC4A3(void)
{
	FXXorImmediate(4);
}

static void FXOpC5A3(void)
{
	FXXorImmediate(5);
}

static void FXOpC6A3(void)
{
	FXXorImmediate(6);
}

static void FXOpC7A3(void)
{
	FXXorImmediate(7);
}

static void FXOpC8A3(void)
{
	FXXorImmediate(8);
}

static void FXOpC9A3(void)
{
	FXXorImmediate(9);
}

static void FXOpCAA3(void)
{
	FXXorImmediate(10);
}

static void FXOpCBA3(void)
{
	FXXorImmediate(11);
}

static void FXOpCCA3(void)
{
	FXXorImmediate(12);
}

static void FXOpCDA3(void)
{
	FXXorImmediate(13);
}

static void FXOpCEA3(void)
{
	FXXorImmediate(14);
}

static void FXOpCFA3(void)
{
	FXXorImmediate(15);
}

/* d0-de - inc rn - increase by one */
static inline void FXIncrement(uint8_t reg)
{
	uint16_t v = ++FX.R[reg];
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FXClearFlags();
	FX.R[15]++;
}

static void FXOpD0(void)
{
	FXIncrement(0);
}

static void FXOpD1(void)
{
	FXIncrement(1);
}

static void FXOpD2(void)
{
	FXIncrement(2);
}

static void FXOpD3(void)
{
	FXIncrement(3);
}

static void FXOpD4(void)
{
	FXIncrement(4);
}

static void FXOpD5(void)
{
	FXIncrement(5);
}

static void FXOpD6(void)
{
	FXIncrement(6);
}

static void FXOpD7(void)
{
	FXIncrement(7);
}

static void FXOpD8(void)
{
	FXIncrement(8);
}

static void FXOpD9(void)
{
	FXIncrement(9);
}

static void FXOpDA(void)
{
	FXIncrement(10);
}

static void FXOpDB(void)
{
	FXIncrement(11);
}

static void FXOpDC(void)
{
	FXIncrement(12);
}

static void FXOpDD(void)
{
	FXIncrement(13);
}

static void FXOpDE(void)
{
	FXIncrement(14);
	FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXOpDFA01(void) /* df - getc - transfer ROM buffer to color register */
{
	uint8_t c = FX.ROMBuffer;

	if (FX.PlotOptionReg & 0x04)
		c = (c & 0xf0) | (c >> 4);

	if (FX.PlotOptionReg & 0x08)
	{
		FX.ColorReg &= 0xf0;
		FX.ColorReg |= c & 0x0f;
	}
	else
		FX.ColorReg = c;

	FXClearFlags();
	FX.R[15]++;
}

static void FXOpDFA2(void) /* df(ALT2) - ramb - set current RAM bank */
{
	FX.RAMBankReg = *FX.S & (FX_RAM_BANKS - 1);
	FX.RAMBank = FX.RAMBanks[FX.RAMBankReg & 0x3];
	FXClearFlags();
	FX.R[15]++;
}

static void FXOpDFA3(void) /* df(ALT3) - romb - set current ROM bank */
{
	FX.ROMBankReg = *FX.S & 0x7f;
	FX.ROMBank = FX.ROMBanks[FX.ROMBankReg];
	FXClearFlags();
	FX.R[15]++;
}

/* e0-ee - dec rn - decrement by one */
static inline void FXDecrement(uint8_t reg)
{
	uint16_t v = --FX.R[reg];
	FX.Sign = FXSignOf(v);
	FX.Zero = FXIsZero(v);
	FXClearFlags();
	FX.R[15]++;
}

static void FXOpE0(void)
{
	FXDecrement(0);
}

static void FXOpE1(void)
{
	FXDecrement(1);
}

static void FXOpE2(void)
{
	FXDecrement(2);
}

static void FXOpE3(void)
{
	FXDecrement(3);
}

static void FXOpE4(void)
{
	FXDecrement(4);
}

static void FXOpE5(void)
{
	FXDecrement(5);
}

static void FXOpE6(void)
{
	FXDecrement(6);
}

static void FXOpE7(void)
{
	FXDecrement(7);
}

static void FXOpE8(void)
{
	FXDecrement(8);
}

static void FXOpE9(void)
{
	FXDecrement(9);
}

static void FXOpEA(void)
{
	FXDecrement(10);
}

static void FXOpEB(void)
{
	FXDecrement(11);
}

static void FXOpEC(void)
{
	FXDecrement(12);
}

static void FXOpED(void)
{
	FXDecrement(13);
}

static void FXOpEE(void)
{
	FXDecrement(14);
	FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXOpEFA0(void) /* ef - getb - get byte from ROM at address FX.R[14] */
{
	uint16_t v = (uint16_t) FX.ROMBuffer;
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOpEFA1(void) /* ef(ALT1) - getbh - get high-byte from ROM at address FX.R[14] */
{
	uint16_t c = FX.ROMBuffer;
	uint16_t v = ((uint8_t) *FX.S) | (c << 8);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOpEFA2(void) /* ef(ALT2) - getbl - get low-byte from ROM at address FX.R[14] */
{
	uint16_t c = FX.ROMBuffer;
	uint16_t v = (*FX.S & 0xff00) | c;
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

static void FXOpEFA3(void) /* ef(ALT3) - getbs - get sign extended byte from ROM at address FX.R[14] */
{
	uint16_t v = (uint16_t) SignExtend8s(FX.ROMBuffer);
	FX.R[15]++;
	*FX.D = v;

	if (FX.D == FX.R + 14)
		FX.ROMBuffer = FX.ROMBank[FX.R[14]];

	FXClearFlags();
}

/* f0-ff - iwt rn,#xx - immediate word transfer to register */
static inline void FXImmediateWordTransfer(uint8_t reg)
{
	uint16_t v = FX.Pipe;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15]++;
	v |= FX.Pipe << 8;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15]++;
	FX.R[reg] = v;
	FXClearFlags();
}

static void FXOpF0A0(void)
{
	FXImmediateWordTransfer(0);
}

static void FXOpF1A0(void)
{
	FXImmediateWordTransfer(1);
}

static void FXOpF2A0(void)
{
	FXImmediateWordTransfer(2);
}

static void FXOpF3A0(void)
{
	FXImmediateWordTransfer(3);
}

static void FXOpF4A0(void)
{
	FXImmediateWordTransfer(4);
}

static void FXOpF5A0(void)
{
	FXImmediateWordTransfer(5);
}

static void FXOpF6A0(void)
{
	FXImmediateWordTransfer(6);
}

static void FXOpF7A0(void)
{
	FXImmediateWordTransfer(7);
}

static void FXOpF8A0(void)
{
	FXImmediateWordTransfer(8);
}

static void FXOpF9A0(void)
{
	FXImmediateWordTransfer(9);
}

static void FXOpFAA0(void)
{
	FXImmediateWordTransfer(10);
}

static void FXOpFBA0(void)
{
	FXImmediateWordTransfer(11);
}

static void FXOpFCA0(void)
{
	FXImmediateWordTransfer(12);
}

static void FXOpFDA0(void)
{
	FXImmediateWordTransfer(13);
}

static void FXOpFEA0(void)
{
	FXImmediateWordTransfer(14);
	FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXOpFFA0(void)
{
	FXImmediateWordTransfer(15);
}

/* f0-ff(ALT1) - lm rn,(xx) - load word from RAM */
static inline void FXLoadWordLong(uint8_t reg)
{
	FX.LastRAMAddress = FX.Pipe;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15]++;
	FX.LastRAMAddress |= FX.Pipe << 8;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15]++;
	FX.R[reg]  = FX.RAMBank[FX.LastRAMAddress];
	FX.R[reg] |= FX.RAMBank[FX.LastRAMAddress ^ 1] << 8;
	FXClearFlags();
}

static void FXOpF0A13(void)
{
	FXLoadWordLong(0);
}

static void FXOpF1A13(void)
{
	FXLoadWordLong(1);
}

static void FXOpF2A13(void)
{
	FXLoadWordLong(2);
}

static void FXOpF3A13(void)
{
	FXLoadWordLong(3);
}

static void FXOpF4A13(void)
{
	FXLoadWordLong(4);
}

static void FXOpF5A13(void)
{
	FXLoadWordLong(5);
}

static void FXOpF6A13(void)
{
	FXLoadWordLong(6);
}

static void FXOpF7A13(void)
{
	FXLoadWordLong(7);
}

static void FXOpF8A13(void)
{
	FXLoadWordLong(8);
}

static void FXOpF9A13(void)
{
	FXLoadWordLong(9);
}

static void FXOpFAA13(void)
{
	FXLoadWordLong(10);
}

static void FXOpFBA13(void)
{
	FXLoadWordLong(11);
}

static void FXOpFCA13(void)
{
	FXLoadWordLong(12);
}

static void FXOpFDA13(void)
{
	FXLoadWordLong(13);
}

static void FXOpFEA13(void)
{
	FXLoadWordLong(14);
	FX.ROMBuffer = FX.ROMBank[FX.R[14]];
}

static void FXOpFFA13(void)
{
	FXLoadWordLong(15);
}

/* f0-ff(ALT2) - sm (xx),rn - store word in RAM */
/* If rn == r15, is the value of r15 before or after the extra bytes are read? */
static inline void FXStoreWordLong(uint8_t reg)
{
	uint16_t v = FX.R[reg];
	FX.LastRAMAddress = FX.Pipe;
	FX.R[15]++;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.R[15]++;
	FX.LastRAMAddress |= FX.Pipe << 8;
	FX.Pipe = FX.ProgramBank[FX.R[15]];
	FX.RAMBank[FX.LastRAMAddress]     = (uint8_t)  v;
	FX.RAMBank[FX.LastRAMAddress ^ 1] = (uint8_t) (v >> 8);
	FXClearFlags(); \
	FX.R[15]++;
}

static void FXOpF0A2(void)
{
	FXStoreWordLong(0);
}

static void FXOpF1A2(void)
{
	FXStoreWordLong(1);
}

static void FXOpF2A2(void)
{
	FXStoreWordLong(2);
}

static void FXOpF3A2(void)
{
	FXStoreWordLong(3);
}

static void FXOpF4A2(void)
{
	FXStoreWordLong(4);
}

static void FXOpF5A2(void)
{
	FXStoreWordLong(5);
}

static void FXOpF6A2(void)
{
	FXStoreWordLong(6);
}

static void FXOpF7A2(void)
{
	FXStoreWordLong(7);
}

static void FXOpF8A2(void)
{
	FXStoreWordLong(8);
}

static void FXOpF9A2(void)
{
	FXStoreWordLong(9);
}

static void FXOpFAA2(void)
{
	FXStoreWordLong(10);
}

static void FXOpFBA2(void)
{
	FXStoreWordLong(11);
}

static void FXOpFCA2(void)
{
	FXStoreWordLong(12);
}

static void FXOpFDA2(void)
{
	FXStoreWordLong(13);
}

static void FXOpFEA2(void)
{
	FXStoreWordLong(14);
}

static void FXOpFFA2(void)
{
	FXStoreWordLong(15);
}

void FXSetOpcodes(uint8_t alt)
{
	/* FX Opcode Table Definitions */
	static const SOpcode FXOpcodesA0[] =
	{&FXOp00,    &FXOp01,    &FXOp02,    &FXOp03,    &FXOp04,    &FXOp05,    &FXOp06,    &FXOp07,
	 &FXOp08,    &FXOp09,    &FXOp0A,    &FXOp0B,    &FXOp0C,    &FXOp0D,    &FXOp0E,    &FXOp0F,
	 &FXOp10,    &FXOp11,    &FXOp12,    &FXOp13,    &FXOp14,    &FXOp15,    &FXOp16,    &FXOp17,
	 &FXOp18,    &FXOp19,    &FXOp1A,    &FXOp1B,    &FXOp1C,    &FXOp1D,    &FXOp1E,    &FXOp1F,
	 &FXOp20,    &FXOp21,    &FXOp22,    &FXOp23,    &FXOp24,    &FXOp25,    &FXOp26,    &FXOp27,
	 &FXOp28,    &FXOp29,    &FXOp2A,    &FXOp2B,    &FXOp2C,    &FXOp2D,    &FXOp2E,    &FXOp2F,
	 &FXOp30A02, &FXOp31A02, &FXOp32A02, &FXOp33A02, &FXOp34A02, &FXOp35A02, &FXOp36A02, &FXOp37A02,
	 &FXOp38A02, &FXOp39A02, &FXOp3AA02, &FXOp3BA02, &FXOp3C,    &FXOp3D,    &FXOp3E,    &FXOp3F,
	 &FXOp40A02, &FXOp41A02, &FXOp42A02, &FXOp43A02, &FXOp44A02, &FXOp45A02, &FXOp46A02, &FXOp47A02,
	 &FXOp48A02, &FXOp49A02, &FXOp4AA02, &FXOp4BA02, &FXOp4CA02, &FXOp4D,    &FXOp4EA02, &FXOp4F,
	 &FXOp50A0,  &FXOp51A0,  &FXOp52A0,  &FXOp53A0,  &FXOp54A0,  &FXOp55A0,  &FXOp56A0,  &FXOp57A0,
	 &FXOp58A0,  &FXOp59A0,  &FXOp5AA0,  &FXOp5BA0,  &FXOp5CA0,  &FXOp5DA0,  &FXOp5EA0,  &FXOp5FA0,
	 &FXOp60A0,  &FXOp61A0,  &FXOp62A0,  &FXOp63A0,  &FXOp64A0,  &FXOp65A0,  &FXOp66A0,  &FXOp67A0,
	 &FXOp68A0,  &FXOp69A0,  &FXOp6AA0,  &FXOp6BA0,  &FXOp6CA0,  &FXOp6DA0,  &FXOp6EA0,  &FXOp6FA0,
	 &FXOp70,    &FXOp71A0,  &FXOp72A0,  &FXOp73A0,  &FXOp74A0,  &FXOp75A0,  &FXOp76A0,  &FXOp77A0,
	 &FXOp78A0,  &FXOp79A0,  &FXOp7AA0,  &FXOp7BA0,  &FXOp7CA0,  &FXOp7DA0,  &FXOp7EA0,  &FXOp7FA0,
	 &FXOp80A0,  &FXOp81A0,  &FXOp82A0,  &FXOp83A0,  &FXOp84A0,  &FXOp85A0,  &FXOp86A0,  &FXOp87A0,
	 &FXOp88A0,  &FXOp89A0,  &FXOp8AA0,  &FXOp8BA0,  &FXOp8CA0,  &FXOp8DA0,  &FXOp8EA0,  &FXOp8FA0,
	 &FXOp90,    &FXOp91,    &FXOp92,    &FXOp93,    &FXOp94,    &FXOp95,    &FXOp96A02, &FXOp97,
	 &FXOp98A02, &FXOp99A02, &FXOp9AA02, &FXOp9BA02, &FXOp9CA02, &FXOp9DA02, &FXOp9E,    &FXOp9FA02,
	 &FXOpA0A0 , &FXOpA1A0,  &FXOpA2A0,  &FXOpA3A0,  &FXOpA4A0,  &FXOpA5A0,  &FXOpA6A0,  &FXOpA7A0,
	 &FXOpA8A0,  &FXOpA9A0,  &FXOpAAA0,  &FXOpABA0,  &FXOpACA0,  &FXOpADA0,  &FXOpAEA0,  &FXOpAFA0,
	 &FXOpB0,    &FXOpB1,    &FXOpB2,    &FXOpB3,    &FXOpB4,    &FXOpB5,    &FXOpB6,    &FXOpB7,
	 &FXOpB8,    &FXOpB9,    &FXOpBA,    &FXOpBB,    &FXOpBC,    &FXOpBD,    &FXOpBE,    &FXOpBF,
	 &FXOpC0,    &FXOpC1A0,  &FXOpC2A0,  &FXOpC3A0,  &FXOpC4A0,  &FXOpC5A0,  &FXOpC6A0,  &FXOpC7A0,
	 &FXOpC8A0,  &FXOpC9A0,  &FXOpCAA0,  &FXOpCBA0,  &FXOpCCA0,  &FXOpCDA0,  &FXOpCEA0,  &FXOpCFA0,
	 &FXOpD0,    &FXOpD1,    &FXOpD2,    &FXOpD3,    &FXOpD4,    &FXOpD5,    &FXOpD6,    &FXOpD7,
	 &FXOpD8,    &FXOpD9,    &FXOpDA,    &FXOpDB,    &FXOpDC,    &FXOpDD,    &FXOpDE,    &FXOpDFA01,
	 &FXOpE0,    &FXOpE1,    &FXOpE2,    &FXOpE3,    &FXOpE4,    &FXOpE5,    &FXOpE6,    &FXOpE7,
	 &FXOpE8,    &FXOpE9,    &FXOpEA,    &FXOpEB,    &FXOpEC,    &FXOpED,    &FXOpEE,    &FXOpEFA0,
	 &FXOpF0A0,  &FXOpF1A0,  &FXOpF2A0,  &FXOpF3A0,  &FXOpF4A0,  &FXOpF5A0,  &FXOpF6A0,  &FXOpF7A0,
	 &FXOpF8A0,  &FXOpF9A0,  &FXOpFAA0,  &FXOpFBA0,  &FXOpFCA0,  &FXOpFDA0,  &FXOpFEA0,  &FXOpFFA0};

	static const SOpcode FXOpcodesA1[] =
	{&FXOp00,    &FXOp01,    &FXOp02,    &FXOp03,    &FXOp04,    &FXOp05,    &FXOp06,    &FXOp07,
	 &FXOp08,    &FXOp09,    &FXOp0A,    &FXOp0B,    &FXOp0C,    &FXOp0D,    &FXOp0E,    &FXOp0F,
	 &FXOp10,    &FXOp11,    &FXOp12,    &FXOp13,    &FXOp14,    &FXOp15,    &FXOp16,    &FXOp17,
	 &FXOp18,    &FXOp19,    &FXOp1A,    &FXOp1B,    &FXOp1C,    &FXOp1D,    &FXOp1E,    &FXOp1F,
	 &FXOp20,    &FXOp21,    &FXOp22,    &FXOp23,    &FXOp24,    &FXOp25,    &FXOp26,    &FXOp27,
	 &FXOp28,    &FXOp29,    &FXOp2A,    &FXOp2B,    &FXOp2C,    &FXOp2D,    &FXOp2E,    &FXOp2F,
	 &FXOp30A13, &FXOp31A13, &FXOp32A13, &FXOp33A13, &FXOp34A13, &FXOp35A13, &FXOp36A13, &FXOp37A13,
	 &FXOp38A13, &FXOp39A13, &FXOp3AA13, &FXOp3BA13, &FXOp3C,    &FXOp3D,    &FXOp3E,    &FXOp3F,
	 &FXOp40A13, &FXOp41A13, &FXOp42A13, &FXOp43A13, &FXOp44A13, &FXOp45A13, &FXOp46A13, &FXOp47A13,
	 &FXOp48A13, &FXOp49A13, &FXOp4AA13, &FXOp4BA13, &FXOp4CA13, &FXOp4D,    &FXOp4EA13, &FXOp4F,
	 &FXOp50A1,  &FXOp51A1,  &FXOp52A1,  &FXOp53A1,  &FXOp54A1,  &FXOp55A1,  &FXOp56A1,  &FXOp57A1,
	 &FXOp58A1,  &FXOp59A1,  &FXOp5AA1,  &FXOp5BA1,  &FXOp5CA1,  &FXOp5DA1,  &FXOp5EA1,  &FXOp5FA1,
	 &FXOp60A1,  &FXOp61A1,  &FXOp62A1,  &FXOp63A1,  &FXOp64A1,  &FXOp65A1,  &FXOp66A1,  &FXOp67A1,
	 &FXOp68A1,  &FXOp69A1,  &FXOp6AA1,  &FXOp6BA1,  &FXOp6CA1,  &FXOp6DA1,  &FXOp6EA1,  &FXOp6FA1,
	 &FXOp70,    &FXOp71A1,  &FXOp72A1,  &FXOp73A1,  &FXOp74A1,  &FXOp75A1,  &FXOp76A1,  &FXOp77A1,
	 &FXOp78A1,  &FXOp79A1,  &FXOp7AA1,  &FXOp7BA1,  &FXOp7CA1,  &FXOp7DA1,  &FXOp7EA1,  &FXOp7FA1,
	 &FXOp80A1,  &FXOp81A1,  &FXOp82A1,  &FXOp83A1,  &FXOp84A1,  &FXOp85A1,  &FXOp86A1,  &FXOp87A1,
	 &FXOp88A1,  &FXOp89A1,  &FXOp8AA1,  &FXOp8BA1,  &FXOp8CA1,  &FXOp8DA1,  &FXOp8EA1,  &FXOp8FA1,
	 &FXOp90,    &FXOp91,    &FXOp92,    &FXOp93,    &FXOp94,    &FXOp95,    &FXOp96A13, &FXOp97,
	 &FXOp98A13, &FXOp99A13, &FXOp9AA13, &FXOp9BA13, &FXOp9CA13, &FXOp9DA13, &FXOp9E,    &FXOp9FA13,
	 &FXOpA0A13, &FXOpA1A13, &FXOpA2A13, &FXOpA3A13, &FXOpA4A13, &FXOpA5A13, &FXOpA6A13, &FXOpA7A13,
	 &FXOpA8A13, &FXOpA9A13, &FXOpAAA13, &FXOpABA13, &FXOpACA13, &FXOpADA13, &FXOpAEA13, &FXOpAFA13,
	 &FXOpB0,    &FXOpB1,    &FXOpB2,    &FXOpB3,    &FXOpB4,    &FXOpB5,    &FXOpB6,    &FXOpB7,
	 &FXOpB8,    &FXOpB9,    &FXOpBA,    &FXOpBB,    &FXOpBC,    &FXOpBD,    &FXOpBE,    &FXOpBF,
	 &FXOpC0,    &FXOpC1A1,  &FXOpC2A1,  &FXOpC3A1,  &FXOpC4A1,  &FXOpC5A1,  &FXOpC6A1,  &FXOpC7A1,
	 &FXOpC8A1,  &FXOpC9A1,  &FXOpCAA1,  &FXOpCBA1,  &FXOpCCA1,  &FXOpCDA1,  &FXOpCEA1,  &FXOpCFA1,
	 &FXOpD0,    &FXOpD1,    &FXOpD2,    &FXOpD3,    &FXOpD4,    &FXOpD5,    &FXOpD6,    &FXOpD7,
	 &FXOpD8,    &FXOpD9,    &FXOpDA,    &FXOpDB,    &FXOpDC,    &FXOpDD,    &FXOpDE,    &FXOpDFA01,
	 &FXOpE0,    &FXOpE1,    &FXOpE2,    &FXOpE3,    &FXOpE4,    &FXOpE5,    &FXOpE6,    &FXOpE7,
	 &FXOpE8,    &FXOpE9,    &FXOpEA,    &FXOpEB,    &FXOpEC,    &FXOpED,    &FXOpEE,    &FXOpEFA1,
	 &FXOpF0A13, &FXOpF1A13, &FXOpF2A13, &FXOpF3A13, &FXOpF4A13, &FXOpF5A13, &FXOpF6A13, &FXOpF7A13,
	 &FXOpF8A13, &FXOpF9A13, &FXOpFAA13, &FXOpFBA13, &FXOpFCA13, &FXOpFDA13, &FXOpFEA13, &FXOpFFA13};

	static const SOpcode FXOpcodesA2[] =
	{&FXOp00,    &FXOp01,    &FXOp02,    &FXOp03,    &FXOp04,    &FXOp05,    &FXOp06,    &FXOp07,
	 &FXOp08,    &FXOp09,    &FXOp0A,    &FXOp0B,    &FXOp0C,    &FXOp0D,    &FXOp0E,    &FXOp0F,
	 &FXOp10,    &FXOp11,    &FXOp12,    &FXOp13,    &FXOp14,    &FXOp15,    &FXOp16,    &FXOp17,
	 &FXOp18,    &FXOp19,    &FXOp1A,    &FXOp1B,    &FXOp1C,    &FXOp1D,    &FXOp1E,    &FXOp1F,
	 &FXOp20,    &FXOp21,    &FXOp22,    &FXOp23,    &FXOp24,    &FXOp25,    &FXOp26,    &FXOp27,
	 &FXOp28,    &FXOp29,    &FXOp2A,    &FXOp2B,    &FXOp2C,    &FXOp2D,    &FXOp2E,    &FXOp2F,
	 &FXOp30A02, &FXOp31A02, &FXOp32A02, &FXOp33A02, &FXOp34A02, &FXOp35A02, &FXOp36A02, &FXOp37A02,
	 &FXOp38A02, &FXOp39A02, &FXOp3AA02, &FXOp3BA02, &FXOp3C,    &FXOp3D,    &FXOp3E,    &FXOp3F,
	 &FXOp40A02, &FXOp41A02, &FXOp42A02, &FXOp43A02, &FXOp44A02, &FXOp45A02, &FXOp46A02, &FXOp47A02,
	 &FXOp48A02, &FXOp49A02, &FXOp4AA02, &FXOp4BA02, &FXOp4CA02, &FXOp4D,    &FXOp4EA02, &FXOp4F,
	 &FXOp50A2,  &FXOp51A2,  &FXOp52A2,  &FXOp53A2,  &FXOp54A2,  &FXOp55A2,  &FXOp56A2,  &FXOp57A2,
	 &FXOp58A2,  &FXOp59A2,  &FXOp5AA2,  &FXOp5BA2,  &FXOp5CA2,  &FXOp5DA2,  &FXOp5EA2,  &FXOp5FA2,
	 &FXOp60A2,  &FXOp61A2,  &FXOp62A2,  &FXOp63A2,  &FXOp64A2,  &FXOp65A2,  &FXOp66A2,  &FXOp67A2,
	 &FXOp68A2,  &FXOp69A2,  &FXOp6AA2,  &FXOp6BA2,  &FXOp6CA2,  &FXOp6DA2,  &FXOp6EA2,  &FXOp6FA2,
	 &FXOp70,    &FXOp71A2,  &FXOp72A2,  &FXOp73A2,  &FXOp74A2,  &FXOp75A2,  &FXOp76A2,  &FXOp77A2,
	 &FXOp78A2,  &FXOp79A2,  &FXOp7AA2,  &FXOp7BA2,  &FXOp7CA2,  &FXOp7DA2,  &FXOp7EA2,  &FXOp7FA2,
	 &FXOp80A2,  &FXOp81A2,  &FXOp82A2,  &FXOp83A2,  &FXOp84A2,  &FXOp85A2,  &FXOp86A2,  &FXOp87A2,
	 &FXOp88A2,  &FXOp89A2,  &FXOp8AA2,  &FXOp8BA2,  &FXOp8CA2,  &FXOp8DA2,  &FXOp8EA2,  &FXOp8FA2,
	 &FXOp90,    &FXOp91,    &FXOp92,    &FXOp93,    &FXOp94,    &FXOp95,    &FXOp96A02, &FXOp97,
	 &FXOp98A02, &FXOp99A02, &FXOp9AA02, &FXOp9BA02, &FXOp9CA02, &FXOp9DA02, &FXOp9E,    &FXOp9FA02,
	 &FXOpA0A2,  &FXOpA1A2,  &FXOpA2A2,  &FXOpA3A2,  &FXOpA4A2,  &FXOpA5A2,  &FXOpA6A2,  &FXOpA7A2,
	 &FXOpA8A2,  &FXOpA9A2,  &FXOpAAA2,  &FXOpABA2,  &FXOpACA2,  &FXOpADA2,  &FXOpAEA2,  &FXOpAFA2,
	 &FXOpB0,    &FXOpB1,    &FXOpB2,    &FXOpB3,    &FXOpB4,    &FXOpB5,    &FXOpB6,    &FXOpB7,
	 &FXOpB8,    &FXOpB9,    &FXOpBA,    &FXOpBB,    &FXOpBC,    &FXOpBD,    &FXOpBE,    &FXOpBF,
	 &FXOpC0,    &FXOpC1A2,  &FXOpC2A2,  &FXOpC3A2,  &FXOpC4A2,  &FXOpC5A2,  &FXOpC6A2,  &FXOpC7A2,
	 &FXOpC8A2,  &FXOpC9A2,  &FXOpCAA2,  &FXOpCBA2,  &FXOpCCA2,  &FXOpCDA2,  &FXOpCEA2,  &FXOpCFA2,
	 &FXOpD0,    &FXOpD1,    &FXOpD2,    &FXOpD3,    &FXOpD4,    &FXOpD5,    &FXOpD6,    &FXOpD7,
	 &FXOpD8,    &FXOpD9,    &FXOpDA,    &FXOpDB,    &FXOpDC,    &FXOpDD,    &FXOpDE,    &FXOpDFA2,
	 &FXOpE0,    &FXOpE1,    &FXOpE2,    &FXOpE3,    &FXOpE4,    &FXOpE5,    &FXOpE6,    &FXOpE7,
	 &FXOpE8,    &FXOpE9,    &FXOpEA,    &FXOpEB,    &FXOpEC,    &FXOpED,    &FXOpEE,    &FXOpEFA2,
	 &FXOpF0A2,  &FXOpF1A2,  &FXOpF2A2,  &FXOpF3A2,  &FXOpF4A2,  &FXOpF5A2,  &FXOpF6A2,  &FXOpF7A2,
	 &FXOpF8A2,  &FXOpF9A2,  &FXOpFAA2,  &FXOpFBA2,  &FXOpFCA2,  &FXOpFDA2,  &FXOpFEA2,  &FXOpFFA2};

	static const SOpcode FXOpcodesA3[] =
	{&FXOp00,    &FXOp01,    &FXOp02,    &FXOp03,    &FXOp04,    &FXOp05,    &FXOp06,    &FXOp07,
	 &FXOp08,    &FXOp09,    &FXOp0A,    &FXOp0B,    &FXOp0C,    &FXOp0D,    &FXOp0E,    &FXOp0F,
	 &FXOp10,    &FXOp11,    &FXOp12,    &FXOp13,    &FXOp14,    &FXOp15,    &FXOp16,    &FXOp17,
	 &FXOp18,    &FXOp19,    &FXOp1A,    &FXOp1B,    &FXOp1C,    &FXOp1D,    &FXOp1E,    &FXOp1F,
	 &FXOp20,    &FXOp21,    &FXOp22,    &FXOp23,    &FXOp24,    &FXOp25,    &FXOp26,    &FXOp27,
	 &FXOp28,    &FXOp29,    &FXOp2A,    &FXOp2B,    &FXOp2C,    &FXOp2D,    &FXOp2E,    &FXOp2F,
	 &FXOp30A13, &FXOp31A13, &FXOp32A13, &FXOp33A13, &FXOp34A13, &FXOp35A13, &FXOp36A13, &FXOp37A13,
	 &FXOp38A13, &FXOp39A13, &FXOp3AA13, &FXOp3BA13, &FXOp3C,    &FXOp3D,    &FXOp3E,    &FXOp3F,
	 &FXOp40A13, &FXOp41A13, &FXOp42A13, &FXOp43A13, &FXOp44A13, &FXOp45A13, &FXOp46A13, &FXOp47A13,
	 &FXOp48A13, &FXOp49A13, &FXOp4AA13, &FXOp4BA13, &FXOp4CA13, &FXOp4D,    &FXOp4EA13, &FXOp4F,
	 &FXOp50A3,  &FXOp51A3,  &FXOp52A3,  &FXOp53A3,  &FXOp54A3,  &FXOp55A3,  &FXOp56A3,  &FXOp57A3,
	 &FXOp58A3,  &FXOp59A3,  &FXOp5AA3,  &FXOp5BA3,  &FXOp5CA3,  &FXOp5DA3,  &FXOp5EA3,  &FXOp5FA3,
	 &FXOp60A3,  &FXOp61A3,  &FXOp62A3,  &FXOp63A3,  &FXOp64A3,  &FXOp65A3,  &FXOp66A3,  &FXOp67A3,
	 &FXOp68A3,  &FXOp69A3,  &FXOp6AA3,  &FXOp6BA3,  &FXOp6CA3,  &FXOp6DA3,  &FXOp6EA3,  &FXOp6FA3,
	 &FXOp70,    &FXOp71A3,  &FXOp72A3,  &FXOp73A3,  &FXOp74A3,  &FXOp75A3,  &FXOp76A3,  &FXOp77A3,
	 &FXOp78A3,  &FXOp79A3,  &FXOp7AA3,  &FXOp7BA3,  &FXOp7CA3,  &FXOp7DA3,  &FXOp7EA3,  &FXOp7FA3,
	 &FXOp80A3,  &FXOp81A3,  &FXOp82A3,  &FXOp83A3,  &FXOp84A3,  &FXOp85A3,  &FXOp86A3,  &FXOp87A3,
	 &FXOp88A3,  &FXOp89A3,  &FXOp8AA3,  &FXOp8BA3,  &FXOp8CA3,  &FXOp8DA3,  &FXOp8EA3,  &FXOp8FA3,
	 &FXOp90,    &FXOp91,    &FXOp92,    &FXOp93,    &FXOp94,    &FXOp95,    &FXOp96A13, &FXOp97,
	 &FXOp98A13, &FXOp99A13, &FXOp9AA13, &FXOp9BA13, &FXOp9CA13, &FXOp9DA13, &FXOp9E,    &FXOp9FA13,
	 &FXOpA0A13, &FXOpA1A13, &FXOpA2A13, &FXOpA3A13, &FXOpA4A13, &FXOpA5A13, &FXOpA6A13, &FXOpA7A13,
	 &FXOpA8A13, &FXOpA9A13, &FXOpAAA13, &FXOpABA13, &FXOpACA13, &FXOpADA13, &FXOpAEA13, &FXOpAFA13,
	 &FXOpB0,    &FXOpB1,    &FXOpB2,    &FXOpB3,    &FXOpB4,    &FXOpB5,    &FXOpB6,    &FXOpB7,
	 &FXOpB8,    &FXOpB9,    &FXOpBA,    &FXOpBB,    &FXOpBC,    &FXOpBD,    &FXOpBE,    &FXOpBF,
	 &FXOpC0,    &FXOpC1A3,  &FXOpC2A3,  &FXOpC3A3,  &FXOpC4A3,  &FXOpC5A3,  &FXOpC6A3,  &FXOpC7A3,
	 &FXOpC8A3,  &FXOpC9A3,  &FXOpCAA3,  &FXOpCBA3,  &FXOpCCA3,  &FXOpCDA3,  &FXOpCEA3,  &FXOpCFA3,
	 &FXOpD0,    &FXOpD1,    &FXOpD2,    &FXOpD3,    &FXOpD4,    &FXOpD5,    &FXOpD6,    &FXOpD7,
	 &FXOpD8,    &FXOpD9,    &FXOpDA,    &FXOpDB,    &FXOpDC,    &FXOpDD,    &FXOpDE,    &FXOpDFA3,
	 &FXOpE0,    &FXOpE1,    &FXOpE2,    &FXOpE3,    &FXOpE4,    &FXOpE5,    &FXOpE6,    &FXOpE7,
	 &FXOpE8,    &FXOpE9,    &FXOpEA,    &FXOpEB,    &FXOpEC,    &FXOpED,    &FXOpEE,    &FXOpEFA3,
	 &FXOpF0A13, &FXOpF1A13, &FXOpF2A13, &FXOpF3A13, &FXOpF4A13, &FXOpF5A13, &FXOpF6A13, &FXOpF7A13,
	 &FXOpF8A13, &FXOpF9A13, &FXOpFAA13, &FXOpFBA13, &FXOpFCA13, &FXOpFDA13, &FXOpFEA13, &FXOpFFA13};

	static const SOpcode* opcodes[] = {FXOpcodesA0, FXOpcodesA1, FXOpcodesA2, FXOpcodesA3};

	FX.Opcodes = opcodes[alt];
}

void FXRun(uint32_t nInstructions) /* GSU execution */
{
	while ((FX.StatusReg & FLG_G) && (nInstructions-- > 0))
	{
		/* Execute instruction from the pipe, and fetch next byte to the pipe */
		uint32_t opcode = (uint32_t) FX.Pipe;
		FX.Pipe = FX.ProgramBank[FX.R[15]];
		FX.Opcodes[opcode]();

		if (opcode == 0) /* FXOp00 opcode, all alternatives */
			return;
	}
}
