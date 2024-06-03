#include "apu.h"
#include "chisnes.h"
#include "spc700.h"
#include "memmap.h"
#include "apumem.h"

/* SPC700/Sound DSP chips have a 24.57MHz crystal on their PCB. */

#define bOp(op, rel, cond, len)        \
	static void Apu##op()              \
	{                                  \
		if (cond)                      \
		{                              \
			IAPU.Registers.PC = rel(); \
			smp_add_clocks(2);         \
		}                              \
		else                           \
			IAPU.Registers.PC += len;  \
	}

static inline uint8_t Op1()
{
	return APUGetByte(IAPU.Registers.PC + 1);
}

static inline uint8_t Op2()
{
	return APUGetByte(IAPU.Registers.PC + 2);
}

static inline void Push(uint8_t b)
{
	APUSetByte(b, 0x100 + IAPU.Registers.S);
	IAPU.Registers.S--;
}

static inline uint8_t Pop()
{
	IAPU.Registers.S++;
	return APUGetByte(0x100 + IAPU.Registers.S);
}

static inline void PushW(uint16_t w)
{
	Push(w >> 8);
	Push(w);
}

static inline uint16_t PopW()
{
	uint16_t r = Pop();
	return r | (Pop() << 8);
}

static inline void APUSetZN8(uint8_t b)
{
	IAPU.Zero = b;
}

static inline void APUSetZN16(uint16_t w)
{
	IAPU.Zero = (!!w) | (w >> 8);
}

static inline void TCALL(int32_t n)
{
	PushW(IAPU.Registers.PC + 1);
	IAPU.Registers.PC  = APUGetByte(0xffde - (n << 1));
	IAPU.Registers.PC |= APUGetByte(0xffde - (n << 1) + 1) << 8;
}

static inline uint8_t ADC(uint8_t a, uint8_t b)
{
	int32_t r = a + b + APUCheckCarry();

	if (~(a ^ b) & (a ^ r) & 0x80)
		APUSetOverflow();
	else
		APUClearOverflow();

	if ((a ^ b ^ r) & 0x10)
		APUSetHalfCarry();
	else
		APUClearHalfCarry();

	IAPU.Carry = (r > 0xff);
	APUSetZN8(r);
	return r;
}

static inline uint16_t ADDW(uint16_t a, uint16_t b)
{
	uint16_t r;
	APUClearCarry();
	r = ADC(a, b);
	r |= ADC(a >> 8, b >> 8) << 8;
	APUSetZN16(r);
	return r;
}

static inline uint8_t SBC(uint8_t a, uint8_t b)
{
	int32_t r = a - b - !APUCheckCarry();

	if ((a ^ b) & (a ^ r) & 0x80)
		APUSetOverflow();
	else
		APUClearOverflow();

	if (!((a ^ b ^ r) & 0x10))
		APUSetHalfCarry();
	else
		APUClearHalfCarry();

	IAPU.Carry = (r >= 0);
	APUSetZN8(r);
	return r;
}

static inline uint16_t SUBW(uint16_t a, uint16_t b)
{
	uint16_t r;
	APUSetCarry();
	r = SBC(a, b);
	r |= SBC(a >> 8, b >> 8) << 8;
	APUSetZN16(r);
	return r;
}

static inline void CMP(uint8_t a, uint8_t b)
{
	int32_t r = a - b;
	IAPU.Carry = (r >= 0);
	APUSetZN8(r);
}

static inline void CMPW(uint16_t a, uint16_t b)
{
	int32_t r = a - b;
	IAPU.Carry = (r >= 0);
	APUSetZN16(r);
}

static inline uint8_t ASL(uint8_t b)
{
	IAPU.Carry = !!(b & 0x80);
	b <<= 1;
	APUSetZN8(b);
	return b;
}

static inline uint8_t LSR(uint8_t b)
{
	IAPU.Carry = !!(b & 1);
	b >>= 1;
	APUSetZN8(b);
	return b;
}

static inline uint8_t ROL(uint8_t b)
{
	uint32_t carry = (uint32_t) APUCheckCarry();
	IAPU.Carry = !!(b & 0x80);
	b = (b << 1) | carry;
	APUSetZN8(b);
	return b;
}

static inline uint8_t ROR(uint8_t b)
{
	uint32_t carry = (uint32_t) APUCheckCarry() << 7;
	IAPU.Carry = !!(b & 0x01);
	b = carry | (b >> 1);
	APUSetZN8(b);
	return b;
}

static inline uint16_t Relative()
{
	int8_t a = Op1();
	return (int32_t) (IAPU.Registers.PC + 2) + a;
}

static inline uint16_t Relative2()
{
	int8_t a = Op2();
	return (int32_t) (IAPU.Registers.PC + 3) + a;
}

static inline uint16_t IndexedXIndirect()
{
	uint8_t a = Op1() + IAPU.Registers.X;
	uint16_t r = APUGetByteDP(a);
	return r | (APUGetByteDP(a + 1) << 8);
}

static inline uint16_t IndirectIndexedY()
{
	uint8_t a = Op1();
	uint16_t r = APUGetByteDP(a);
	return (r | (APUGetByteDP(a + 1) << 8)) + IAPU.Registers.YA.B.Y;
}

static inline uint16_t Absolute()
{
	uint16_t r = APUGetByte(IAPU.Registers.PC + 1);
	return r | (APUGetByte(IAPU.Registers.PC + 2) << 8);
}

static inline uint16_t AbsoluteX()
{
	uint16_t r = APUGetByte(IAPU.Registers.PC + 1);
	return (r | (APUGetByte(IAPU.Registers.PC + 2) << 8)) + IAPU.Registers.X;
}

static inline uint16_t AbsoluteY()
{
	uint16_t r = APUGetByte(IAPU.Registers.PC + 1);
	return (r | (APUGetByte(IAPU.Registers.PC + 2) << 8)) + IAPU.Registers.YA.B.Y;
}

static inline void MemBit(uint16_t* a, uint8_t* b)
{
	uint16_t tmp = APUGetByte(IAPU.Registers.PC + 1);
	tmp |= APUGetByte(IAPU.Registers.PC + 2) << 8;
	*b = tmp >> 13;
	*a = tmp & 0x1fff;
}

static void Apu00() /* NOP */
{
	IAPU.Registers.PC++;
}

static void Apu01()
{
	TCALL(0);
}

static void Apu11()
{
	TCALL(1);
}

static void Apu21()
{
	TCALL(2);
}

static void Apu31()
{
	TCALL(3);
}

static void Apu41()
{
	TCALL(4);
}

static void Apu51()
{
	TCALL(5);
}

static void Apu61()
{
	TCALL(6);
}

static void Apu71()
{
	TCALL(7);
}

static void Apu81()
{
	TCALL(8);
}

static void Apu91()
{
	TCALL(9);
}

static void ApuA1()
{
	TCALL(10);
}

static void ApuB1()
{
	TCALL(11);
}

static void ApuC1()
{
	TCALL(12);
}

static void ApuD1()
{
	TCALL(13);
}

static void ApuE1()
{
	TCALL(14);
}

static void ApuF1()
{
	TCALL(15);
}

static void Apu3F() /* CALL absolute */
{
	PushW(IAPU.Registers.PC + 3);
	IAPU.Registers.PC = Absolute();
}

static void Apu4F() /* PCALL $XX */
{
	PushW(IAPU.Registers.PC + 2);
	IAPU.Registers.PC = 0xff00 + Op1();
}

static inline void SET(int32_t b)
{
	uint8_t a = Op1();
	APUSetByteDP(APUGetByteDP(a) | (1 << b), a);
	IAPU.Registers.PC += 2;
}

static void Apu02()
{
	SET(0);
}

static void Apu22()
{
	SET(1);
}

static void Apu42()
{
	SET(2);
}

static void Apu62()
{
	SET(3);
}

static void Apu82()
{
	SET(4);
}

static void ApuA2()
{
	SET(5);
}

static void ApuC2()
{
	SET(6);
}

static void ApuE2()
{
	SET(7);
}

static inline void CLR(int32_t b)
{
	uint8_t a = Op1();
	APUSetByteDP(APUGetByteDP(a) & ~(1 << b), a);
	IAPU.Registers.PC += 2;
}

static void Apu12()
{
	CLR(0);
}

static void Apu32()
{
	CLR(1);
}

static void Apu52()
{
	CLR(2);
}

static void Apu72()
{
	CLR(3);
}

static void Apu92()
{
	CLR(4);
}

static void ApuB2()
{
	CLR(5);
}

static void ApuD2()
{
	CLR(6);
}

static void ApuF2()
{
	CLR(7);
}

/* BBS */
bOp(03, Relative2, APUGetByteDP(Op1()) & (1 << 0), 3);
bOp(23, Relative2, APUGetByteDP(Op1()) & (1 << 1), 3);
bOp(43, Relative2, APUGetByteDP(Op1()) & (1 << 2), 3);
bOp(63, Relative2, APUGetByteDP(Op1()) & (1 << 3), 3);
bOp(83, Relative2, APUGetByteDP(Op1()) & (1 << 4), 3);
bOp(A3, Relative2, APUGetByteDP(Op1()) & (1 << 5), 3);
bOp(C3, Relative2, APUGetByteDP(Op1()) & (1 << 6), 3);
bOp(E3, Relative2, APUGetByteDP(Op1()) & (1 << 7), 3);

/* BBC */
bOp(13, Relative2, !(APUGetByteDP(Op1()) & (1 << 0)), 3);
bOp(33, Relative2, !(APUGetByteDP(Op1()) & (1 << 1)), 3);
bOp(53, Relative2, !(APUGetByteDP(Op1()) & (1 << 2)), 3);
bOp(73, Relative2, !(APUGetByteDP(Op1()) & (1 << 3)), 3);
bOp(93, Relative2, !(APUGetByteDP(Op1()) & (1 << 4)), 3);
bOp(B3, Relative2, !(APUGetByteDP(Op1()) & (1 << 5)), 3);
bOp(D3, Relative2, !(APUGetByteDP(Op1()) & (1 << 6)), 3);
bOp(F3, Relative2, !(APUGetByteDP(Op1()) & (1 << 7)), 3);

static void Apu04() /* OR A,dp */
{
	IAPU.Registers.YA.B.A |= APUGetByteDP(Op1());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu05() /* OR A,abs */
{
	IAPU.Registers.YA.B.A |= APUGetByte(Absolute());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu06() /* OR A,(X) */
{
	IAPU.Registers.YA.B.A |= APUGetByteDP(IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu07() /* OR A,(dp+X) */
{
	IAPU.Registers.YA.B.A |= APUGetByte(IndexedXIndirect());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu08() /* OR A,#00 */
{
	IAPU.Registers.YA.B.A |= Op1();
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu09() /* OR dp(dest),dp(src) */
{
	uint8_t v = APUGetByteDP(Op1());
	uint8_t a = Op2();
	v |= APUGetByteDP(a);
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void Apu14() /* OR A,dp+X */
{
	IAPU.Registers.YA.B.A |= APUGetByteDP(Op1() + IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu15() /* OR A,abs+X */
{
	IAPU.Registers.YA.B.A |= APUGetByte(AbsoluteX());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu16() /* OR A,abs+Y */
{
	IAPU.Registers.YA.B.A |= APUGetByte(AbsoluteY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu17() /* OR A,(dp)+Y */
{
	IAPU.Registers.YA.B.A |= APUGetByte(IndirectIndexedY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu18() /* OR dp,#00 */
{
	uint8_t v = Op1();
	uint8_t a = Op2();
	v |= APUGetByteDP(a);
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void Apu19() /* OR (X),(Y) */
{
	uint8_t v = APUGetByteDP(IAPU.Registers.X);
	v |= APUGetByteDP(IAPU.Registers.YA.B.Y);
	APUSetZN8(v);
	APUSetByteDP(v, IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void Apu0A() /* OR1 C,membit */
{
	if (!APUCheckCarry())
	{
		uint16_t a;
		uint8_t  b;
		MemBit(&a, &b);

		if (APUGetByte(a) & (1 << b))
			APUSetCarry();
	}

	IAPU.Registers.PC += 3;
}

static void Apu2A() /* OR1 C,not membit */
{
	if (!APUCheckCarry())
	{
		uint16_t a;
		uint8_t  b;
		MemBit(&a, &b);

		if (!(APUGetByte(a) & (1 << b)))
			APUSetCarry();
	}

	IAPU.Registers.PC += 3;
}

static void Apu4A() /* AND1 C,membit */
{
	if (APUCheckCarry())
	{
		uint16_t a;
		uint8_t  b;
		MemBit(&a, &b);

		if (!(APUGetByte(a) & (1 << b)))
			APUClearCarry();
	}

	IAPU.Registers.PC += 3;
}

static void Apu6A() /* AND1 C, not membit */
{
	if (APUCheckCarry())
	{
		uint16_t a;
		uint8_t  b;
		MemBit(&a, &b);

		if ((APUGetByte(a) & (1 << b)))
			APUClearCarry();
	}

	IAPU.Registers.PC += 3;
}

static void Apu8A() /* EOR1 C, membit */
{
	uint16_t a;
	uint8_t  b;
	MemBit(&a, &b);

	if (APUGetByte(a) & (1 << b))
	{
		if (APUCheckCarry())
			APUClearCarry();
		else
			APUSetCarry();
	}

	IAPU.Registers.PC += 3;
}

static void ApuAA() /* MOV1 C,membit */
{
	uint16_t a;
	uint8_t  b;
	MemBit(&a, &b);

	if (APUGetByte(a) & (1 << b))
		APUSetCarry();
	else
		APUClearCarry();

	IAPU.Registers.PC += 3;
}

static void ApuCA() /* MOV1 membit,C */
{
	uint16_t a;
	uint8_t  b;
	MemBit(&a, &b);

	if (APUCheckCarry())
		APUSetByte(APUGetByte(a) | (1 << b), a);
	else
		APUSetByte(APUGetByte(a) & ~(1 << b), a);

	IAPU.Registers.PC += 3;
}

static void ApuEA() /* NOT1 membit */
{
	uint16_t a;
	uint8_t  b;
	MemBit(&a, &b);
	APUSetByte(APUGetByte(a) ^ (1 << b), a);
	IAPU.Registers.PC += 3;
}

static void Apu0B() /* ASL dp */
{
	uint8_t a = Op1();
	uint8_t v = ASL(APUGetByteDP(a));
	APUSetByteDP(v, a);
	IAPU.Registers.PC += 2;
}

static void Apu0C() /* ASL abs */
{
	uint16_t a = Absolute();
	uint8_t  v = ASL(APUGetByte(a));
	APUSetByte(v, a);
	IAPU.Registers.PC += 3;
}

static void Apu1B() /* ASL dp+X */
{
	uint8_t a = Op1();
	uint8_t v = ASL(APUGetByteDP(a + IAPU.Registers.X));
	APUSetByteDP(v, a + IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void Apu1C() /* ASL A */
{
	IAPU.Registers.YA.B.A = ASL(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu0D() /* PUSH PSW */
{
	APUPackStatus();
	Push(IAPU.Registers.P);
	IAPU.Registers.PC++;
}

static void Apu2D() /* PUSH A */
{
	Push(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu4D() /* PUSH X */
{
	Push(IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void Apu6D() /* PUSH Y */
{
	Push(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC++;
}

static void Apu8E() /* POP PSW */
{
	IAPU.Registers.P = Pop();
	APUUnpackStatus();
	IAPU.Registers.PC++;
}

static void ApuAE() /* POP A */
{
	IAPU.Registers.YA.B.A = Pop();
	IAPU.Registers.PC++;
}

static void ApuCE() /* POP X */
{
	IAPU.Registers.X = Pop();
	IAPU.Registers.PC++;
}

static void ApuEE() /* POP Y */
{
	IAPU.Registers.YA.B.Y = Pop();
	IAPU.Registers.PC++;
}

static void Apu0E() /* TSET1 abs */
{
	uint16_t a = Absolute();
	uint8_t  v = APUGetByte(a);
	APUSetByte(v | IAPU.Registers.YA.B.A, a);
	APUSetZN8(IAPU.Registers.YA.B.A - v);
	IAPU.Registers.PC += 3;
}

static void Apu4E() /* TCLR1 abs */
{
	uint16_t a = Absolute();
	uint8_t  v = APUGetByte(a);
	APUSetByte(v & ~IAPU.Registers.YA.B.A, a);
	APUSetZN8(IAPU.Registers.YA.B.A - v);
	IAPU.Registers.PC += 3;
}

static void Apu0F() /* BRK */
{
	PushW(IAPU.Registers.PC + 1);
	APUPackStatus();
	Push(IAPU.Registers.P);
	APUSetBreak();
	APUClearInterrupt();
	IAPU.Registers.PC  = APUGetByte(0xffde);
	IAPU.Registers.PC |= APUGetByte(0xffdf) << 8;
}

static void ApuEF_FF() /* SLEEP / STOP */
{
}

bOp(10, Relative, !APUCheckNegative(), 2); /* BPL */
bOp(30, Relative,  APUCheckNegative(), 2); /* BMI */
bOp(90, Relative, !APUCheckCarry(),    2); /* BCC */
bOp(B0, Relative,  APUCheckCarry(),    2); /* BCS */
bOp(D0, Relative, !APUCheckZero(),     2); /* BNE */
bOp(F0, Relative,  APUCheckZero(),     2); /* BEQ */
bOp(50, Relative, !APUCheckOverflow(), 2); /* BVC */
bOp(70, Relative,  APUCheckOverflow(), 2); /* BVS */
bOp(2F, Relative,  true,               2); /* BRA */

static void Apu80() /* SETC */
{
	APUSetCarry();
	IAPU.Registers.PC++;
}

static void ApuED() /* NOTC */
{
	IAPU.Carry = !IAPU.Carry;
	IAPU.Registers.PC++;
}

static void Apu40() /* SETP */
{
	APUSetDirectPage();
	IAPU.Registers.PC++;
}

static void Apu1A() /* DECW dp */
{
	uint8_t  a = Op1();
	uint16_t v = APUGetByteDP(a);
	v += (APUGetByteDP(a + 1) << 8) - 1;
	APUSetByteDP((uint8_t) v, a);
	APUSetByteDP(v >> 8, a + 1);
	APUSetZN16(v);
	IAPU.Registers.PC += 2;
}

static void Apu5A() /* CMPW YA,dp */
{
	uint8_t  a = Op1();
	uint16_t v = APUGetByteDP(a);
	v += APUGetByteDP(a + 1) << 8;
	CMPW(IAPU.Registers.YA.W, v);
	IAPU.Registers.PC += 2;
}

static void Apu3A() /* INCW dp */
{
	uint8_t  a = Op1();
	uint16_t v = APUGetByteDP(a);
	v += (APUGetByteDP(a + 1) << 8) + 1;
	APUSetByteDP((uint8_t) v, a);
	APUSetByteDP(v >> 8, a + 1);
	APUSetZN16(v);
	IAPU.Registers.PC += 2;
}

static void Apu7A() /* ADDW YA,dp */
{
	uint8_t a = Op1();
	uint8_t v = APUGetByteDP(a);
	IAPU.Registers.YA.W = ADDW(IAPU.Registers.YA.W, v + (APUGetByteDP(a + 1) << 8));
	IAPU.Registers.PC += 2;
}

static void Apu9A() /* SUBW YA,dp */
{
	uint8_t a = Op1();
	uint8_t v = APUGetByteDP(a);
	IAPU.Registers.YA.W = SUBW(IAPU.Registers.YA.W, v + (APUGetByteDP(a + 1) << 8));
	IAPU.Registers.PC += 2;
}

static void ApuBA() /* MOVW YA,dp */
{
	uint8_t a             = Op1();
	IAPU.Registers.YA.B.A = APUGetByteDP(a);
	IAPU.Registers.YA.B.Y = APUGetByteDP(a + 1);
	APUSetZN16(IAPU.Registers.YA.W);
	IAPU.Registers.PC += 2;
}

static void ApuDA() /* MOVW dp,YA */
{
	uint8_t a = Op1();
	APUSetByteDP(IAPU.Registers.YA.B.A, a);
	APUSetByteDP(IAPU.Registers.YA.B.Y, a + 1);
	IAPU.Registers.PC += 2;
}

static void Apu64() /* CMP A,dp */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByteDP(Op1()));
	IAPU.Registers.PC += 2;
}

static void Apu65() /* CMP A,abs */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByte(Absolute()));
	IAPU.Registers.PC += 3;
}

static void Apu66() /* CMP A,(X) */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByteDP(IAPU.Registers.X));
	IAPU.Registers.PC++;
}

static void Apu67() /* CMP A,(dp+X) */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByte(IndexedXIndirect()));
	IAPU.Registers.PC += 2;
}

static void Apu68() /* CMP A,#00 */
{
	CMP(IAPU.Registers.YA.B.A, Op1());
	IAPU.Registers.PC += 2;
}

static void Apu69() /* CMP dp(dest), dp(src) */
{
	uint8_t v0 = APUGetByteDP(Op1());
	uint8_t v1 = APUGetByteDP(Op2());
	CMP(v1, v0);
	IAPU.Registers.PC += 3;
}

static void Apu74() /* CMP A, dp+X */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByteDP(Op1() + IAPU.Registers.X));
	IAPU.Registers.PC += 2;
}

static void Apu75() /* CMP A,abs+X */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByte(AbsoluteX()));
	IAPU.Registers.PC += 3;
}

static void Apu76() /* CMP A, abs+Y */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByte(AbsoluteY()));
	IAPU.Registers.PC += 3;
}

static void Apu77() /* CMP A,(dp)+Y */
{
	CMP(IAPU.Registers.YA.B.A, APUGetByte(IndirectIndexedY()));
	IAPU.Registers.PC += 2;
}

static void Apu78() /* CMP dp,#00 */
{
	uint8_t v0 = Op1();
	uint8_t v1 = APUGetByteDP(Op2());
	CMP(v1, v0);
	IAPU.Registers.PC += 3;
}

static void Apu79() /* CMP (X),(Y) */
{
	uint8_t x = APUGetByteDP(IAPU.Registers.X);
	CMP(x, APUGetByteDP(IAPU.Registers.YA.B.Y));
	IAPU.Registers.PC++;
}

static void Apu1E() /* CMP X,abs */
{
	CMP(IAPU.Registers.X, APUGetByte(Absolute()));
	IAPU.Registers.PC += 3;
}

static void Apu3E() /* CMP X,dp */
{
	CMP(IAPU.Registers.X, APUGetByteDP(Op1()));
	IAPU.Registers.PC += 2;
}

static void ApuC8() /* CMP X,#00 */
{
	CMP(IAPU.Registers.X, Op1());
	IAPU.Registers.PC += 2;
}

static void Apu5E() /* CMP Y,abs */
{
	CMP(IAPU.Registers.YA.B.Y, APUGetByte(Absolute()));
	IAPU.Registers.PC += 3;
}

static void Apu7E() /* CMP Y,dp */
{
	CMP(IAPU.Registers.YA.B.Y, APUGetByteDP(Op1()));
	IAPU.Registers.PC += 2;
}

static void ApuAD() /* CMP Y,#00 */
{
	CMP(IAPU.Registers.YA.B.Y, Op1());
	IAPU.Registers.PC += 2;
}

static void Apu1F() /* JMP (abs+X) */
{
	uint16_t a         = Absolute();
	IAPU.Registers.PC  = APUGetByte(a + IAPU.Registers.X);
	IAPU.Registers.PC |= APUGetByte(a + IAPU.Registers.X + 1) << 8;
}

static void Apu5F() /* JMP abs */
{
	IAPU.Registers.PC = Absolute();
}

static void Apu20() /* CLRP */
{
	APUClearDirectPage();
	IAPU.Registers.PC++;
}

static void Apu60() /* CLRC */
{
	APUClearCarry();
	IAPU.Registers.PC++;
}

static void ApuE0() /* CLRV */
{
	APUClearHalfCarry();
	APUClearOverflow();
	IAPU.Registers.PC++;
}

static void Apu24() /* AND A,dp */
{
	IAPU.Registers.YA.B.A &= APUGetByteDP(Op1());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu25() /* AND A,abs */
{
	IAPU.Registers.YA.B.A &= APUGetByte(Absolute());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu26() /* AND A,(X) */
{
	IAPU.Registers.YA.B.A &= APUGetByteDP(IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu27() /* AND A,(dp+X) */
{
	IAPU.Registers.YA.B.A &= APUGetByte(IndexedXIndirect());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu28() /* AND A,#00 */
{
	IAPU.Registers.YA.B.A &= Op1();
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu29() /* AND dp(dest),dp(src) */
{
	uint8_t v = APUGetByteDP(Op1());
	uint8_t a = Op2();
	v &= APUGetByteDP(a);
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void Apu34() /* AND A,dp+X */
{
	IAPU.Registers.YA.B.A &= APUGetByteDP(Op1() + IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu35() /* AND A,abs+X */
{
	IAPU.Registers.YA.B.A &= APUGetByte(AbsoluteX());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu36() /* AND A,abs+Y */
{
	IAPU.Registers.YA.B.A &= APUGetByte(AbsoluteY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu37() /* AND A,(dp)+Y */
{
	IAPU.Registers.YA.B.A &= APUGetByte(IndirectIndexedY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu38() /* AND dp,#00 */
{
	uint8_t v = Op1();
	uint8_t a = Op2();
	v &= APUGetByteDP(a);
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void Apu39() /* AND (X),(Y) */
{
	uint8_t v = APUGetByteDP(IAPU.Registers.X) & APUGetByteDP(IAPU.Registers.YA.B.Y);
	APUSetZN8(v);
	APUSetByteDP(v, IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void Apu2B() /* ROL dp */
{
	uint8_t a = Op1();
	uint8_t v = ROL(APUGetByteDP(a));
	APUSetByteDP(v, a);
	IAPU.Registers.PC += 2;
}

static void Apu2C() /* ROL abs */
{
	uint16_t a = Absolute();
	uint8_t  v = ROL(APUGetByte(a));
	APUSetByte(v, a);
	IAPU.Registers.PC += 3;
}

static void Apu3B() /* ROL dp+X */
{
	uint8_t a = Op1();
	uint8_t v = ROL(APUGetByteDP(a + IAPU.Registers.X));
	APUSetByteDP(v, a + IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void Apu3C() /* ROL A */
{
	IAPU.Registers.YA.B.A = ROL(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu2E() /* CBNE dp,rel */
{
	if (APUGetByteDP(Op1()) != IAPU.Registers.YA.B.A)
	{
		IAPU.Registers.PC = Relative2();
		smp_add_clocks(2);
	}
	else
		IAPU.Registers.PC += 3;
}

static void ApuDE() /* CBNE dp+X,rel */
{
	if (APUGetByteDP(Op1() + IAPU.Registers.X) != IAPU.Registers.YA.B.A)
	{
		IAPU.Registers.PC = Relative2();
		smp_add_clocks(2);
	}
	else
		IAPU.Registers.PC += 3;
}

static void Apu3D() /* INC X */
{
	IAPU.Registers.X++;
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void ApuFC() /* INC Y */
{
	IAPU.Registers.YA.B.Y++;
	APUSetZN8(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC++;
}

static void Apu1D() /* DEC X */
{
	IAPU.Registers.X--;
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void ApuDC() /* DEC Y */
{
	IAPU.Registers.YA.B.Y--;
	APUSetZN8(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC++;
}

static void ApuAB() /* INC dp */
{
	uint8_t a = Op1();
	uint8_t v = APUGetByteDP(a) + 1;
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 2;
}

static void ApuAC() /* INC abs */
{
	uint16_t a = Absolute();
	uint8_t  v = APUGetByte(a) + 1;
	APUSetByte(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void ApuBB() /* INC dp+X */
{
	uint8_t a = Op1();
	uint8_t v = APUGetByteDP(a + IAPU.Registers.X) + 1;
	APUSetByteDP(v, a + IAPU.Registers.X);
	APUSetZN8(v);
	IAPU.Registers.PC += 2;
}

static void ApuBC() /* INC A */
{
	IAPU.Registers.YA.B.A++;
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu8B() /* DEC dp */
{
	uint8_t a = Op1();
	uint8_t v = APUGetByteDP(a) - 1;
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 2;
}

static void Apu8C() /* DEC abs */
{
	uint16_t a = Absolute();
	uint8_t  v = APUGetByte(a) - 1;
	APUSetByte(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void Apu9B() /* DEC dp+X */
{
	uint8_t a = Op1();
	uint8_t v = APUGetByteDP(a + IAPU.Registers.X) - 1;
	APUSetByteDP(v, a + IAPU.Registers.X);
	APUSetZN8(v);
	IAPU.Registers.PC += 2;
}

static void Apu9C() /* DEC A */
{
	IAPU.Registers.YA.B.A--;
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu44() /* EOR A,dp */
{
	IAPU.Registers.YA.B.A ^= APUGetByteDP(Op1());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu45() /* EOR A,abs */
{
	IAPU.Registers.YA.B.A ^= APUGetByte(Absolute());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu46() /* EOR A,(X) */
{
	IAPU.Registers.YA.B.A ^= APUGetByteDP(IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu47() /* EOR A,(dp+X) */
{
	IAPU.Registers.YA.B.A ^= APUGetByte(IndexedXIndirect());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu48() /* EOR A,#00 */
{
	IAPU.Registers.YA.B.A ^= Op1();
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu49() /* EOR dp(dest),dp(src) */
{
	uint8_t v = APUGetByteDP(Op1());
	uint8_t a = Op2();
	v ^= APUGetByteDP(a);
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void Apu54() /* EOR A,dp+X */
{
	IAPU.Registers.YA.B.A ^= APUGetByteDP(Op1() + IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu55() /* EOR A,abs+X */
{
	IAPU.Registers.YA.B.A ^= APUGetByte(AbsoluteX());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu56() /* EOR A,abs+Y */
{
	IAPU.Registers.YA.B.A ^= APUGetByte(AbsoluteY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void Apu57() /* EOR A,(dp)+Y */
{
	IAPU.Registers.YA.B.A ^= APUGetByte(IndirectIndexedY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void Apu58() /* EOR dp,#00 */
{
	uint8_t v = Op1();
	uint8_t a = Op2();
	v ^= APUGetByteDP(a);
	APUSetByteDP(v, a);
	APUSetZN8(v);
	IAPU.Registers.PC += 3;
}

static void Apu59() /* EOR (X),(Y) */
{
	uint8_t v = APUGetByteDP(IAPU.Registers.X);
	v ^= APUGetByteDP(IAPU.Registers.YA.B.Y);
	APUSetZN8(v);
	APUSetByteDP(v, IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void Apu4B() /* LSR dp */
{
	uint8_t a = Op1();
	uint8_t v = LSR(APUGetByteDP(a));
	APUSetByteDP(v, a);
	IAPU.Registers.PC += 2;
}

static void Apu4C() /* LSR abs */
{
	uint16_t a = Absolute();
	uint8_t  v = LSR(APUGetByte(a));
	APUSetByte(v, a);
	IAPU.Registers.PC += 3;
}

static void Apu5B() /* LSR dp+X */
{
	uint8_t a = Op1();
	uint8_t v = LSR(APUGetByteDP(a + IAPU.Registers.X));
	APUSetByteDP(v, a + IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void Apu5C() /* LSR A */
{
	IAPU.Registers.YA.B.A = LSR(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu7D() /* MOV A,X */
{
	IAPU.Registers.YA.B.A = IAPU.Registers.X;
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void ApuDD() /* MOV A,Y */
{
	IAPU.Registers.YA.B.A = IAPU.Registers.YA.B.Y;
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu5D() /* MOV X,A */
{
	IAPU.Registers.X = IAPU.Registers.YA.B.A;
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void ApuFD() /* MOV Y,A */
{
	IAPU.Registers.YA.B.Y = IAPU.Registers.YA.B.A;
	APUSetZN8(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC++;
}

static void Apu9D() /* MOV X,SP */
{
	IAPU.Registers.X = IAPU.Registers.S;
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void ApuBD() /* MOV SP,X */
{
	IAPU.Registers.S = IAPU.Registers.X;
	IAPU.Registers.PC++;
}

static void Apu6B() /* ROR dp */
{
	uint8_t a = Op1();
	uint8_t v = ROR(APUGetByteDP(a));
	APUSetByteDP(v, a);
	IAPU.Registers.PC += 2;
}

static void Apu6C() /* ROR abs */
{
	uint16_t a = Absolute();
	uint8_t  v = ROR(APUGetByte(a));
	APUSetByte(v, a);
	IAPU.Registers.PC += 3;
}

static void Apu7B() /* ROR dp+X */
{
	uint8_t a = Op1();
	uint8_t v = ROR(APUGetByteDP(a + IAPU.Registers.X));
	APUSetByteDP(v, a + IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void Apu7C() /* ROR A */
{
	IAPU.Registers.YA.B.A = ROR(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu6E() /* DBNZ dp,rel */
{
	uint8_t a = Op1();
	uint8_t v = APUGetByteDP(a) - 1;
	APUSetByteDP(v, a);

	if (v != 0)
	{
		IAPU.Registers.PC = Relative2();
		smp_add_clocks(2);
	}
	else
		IAPU.Registers.PC += 3;
}

static void ApuFE() /* DBNZ Y,rel */
{
	IAPU.Registers.YA.B.Y--;

	if (IAPU.Registers.YA.B.Y != 0)
	{
		IAPU.Registers.PC = Relative();
		smp_add_clocks(2);
	}
	else
		IAPU.Registers.PC += 2;
}

static void Apu6F() /* RET */
{
	IAPU.Registers.PC = PopW();
}

static void Apu7F() /* RETI */
{
	IAPU.Registers.P = Pop();
	APUUnpackStatus();
	IAPU.Registers.PC = PopW();
}

static void Apu84() /* ADC A,dp */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByteDP(Op1()));
	IAPU.Registers.PC += 2;
}

static void Apu85() /* ADC A, abs */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByte(Absolute()));
	IAPU.Registers.PC += 3;
}

static void Apu86() /* ADC A,(X) */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByteDP(IAPU.Registers.X));
	IAPU.Registers.PC++;
}

static void Apu87() /* ADC A,(dp+X) */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByte(IndexedXIndirect()));
	IAPU.Registers.PC += 2;
}

static void Apu88() /* ADC A,#00 */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, Op1());
	IAPU.Registers.PC += 2;
}

static void Apu89() /* ADC dp(dest),dp(src) */
{
	uint8_t v0 = APUGetByteDP(Op1());
	uint8_t a  = Op2();
	uint8_t v1 = ADC(APUGetByteDP(a), v0);
	APUSetByteDP(v1, a);
	IAPU.Registers.PC += 3;
}

static void Apu94() /* ADC A,dp+X */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByteDP(Op1() + IAPU.Registers.X));
	IAPU.Registers.PC += 2;
}

static void Apu95() /* ADC A, abs+X */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByte(AbsoluteX()));
	IAPU.Registers.PC += 3;
}

static void Apu96() /* ADC A, abs+Y */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByte(AbsoluteY()));
	IAPU.Registers.PC += 3;
}

static void Apu97() /* ADC A, (dp)+Y */
{
	IAPU.Registers.YA.B.A = ADC(IAPU.Registers.YA.B.A, APUGetByte(IndirectIndexedY()));
	IAPU.Registers.PC += 2;
}

static void Apu98() /* ADC dp,#00 */
{
	uint8_t v0 = Op1();
	uint8_t a  = Op2();
	uint8_t v1 = ADC(APUGetByteDP(a), v0);
	APUSetByteDP(v1, a);
	IAPU.Registers.PC += 3;
}

static void Apu99() /* ADC (X),(Y) */
{
	uint8_t x = APUGetByteDP(IAPU.Registers.X);
	uint8_t v = ADC(x, APUGetByteDP(IAPU.Registers.YA.B.Y));
	APUSetByteDP(v, IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void Apu8D() /* MOV Y,#00 */
{
	IAPU.Registers.YA.B.Y = Op1();
	APUSetZN8(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC += 2;
}

static void Apu8F() /* MOV dp,#00 */
{
	uint8_t a = Op1();
	APUSetByteDP(a, Op2());
	IAPU.Registers.PC += 3;
}

static void Apu9E() /* DIV YA,X */
{
	uint16_t ya = IAPU.Registers.YA.W;

	if (IAPU.Registers.YA.B.Y >= IAPU.Registers.X)
		APUSetOverflow();
	else
		APUClearOverflow();

	if ((IAPU.Registers.YA.B.Y & 15) >= (IAPU.Registers.X & 15))
		APUSetHalfCarry();
	else
		APUClearHalfCarry();

	if (IAPU.Registers.YA.B.Y < (IAPU.Registers.X << 1))
	{
		IAPU.Registers.YA.B.A = ya / IAPU.Registers.X;
		IAPU.Registers.YA.B.Y = ya % IAPU.Registers.X;
	}
	else
	{
		IAPU.Registers.YA.B.A = 255 - (ya - (IAPU.Registers.X << 9)) / (256 - IAPU.Registers.X);
		IAPU.Registers.YA.B.Y = IAPU.Registers.X + (ya - (IAPU.Registers.X << 9)) % (256 - IAPU.Registers.X);
	}

	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void Apu9F() /* XCN A */
{
	IAPU.Registers.YA.B.A = (IAPU.Registers.YA.B.A >> 4) | (IAPU.Registers.YA.B.A << 4);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void ApuA4() /* SBC A, dp */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByteDP(Op1()));
	IAPU.Registers.PC += 2;
}

static void ApuA5() /* SBC A, abs */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByte(Absolute()));
	IAPU.Registers.PC += 3;
}

static void ApuA6() /* SBC A, (X) */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByteDP(IAPU.Registers.X));
	IAPU.Registers.PC++;
}

static void ApuA7() /* SBC A,(dp+X) */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByte(IndexedXIndirect()));
	IAPU.Registers.PC += 2;
}

static void ApuA8() /* SBC A,#00 */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, Op1());
	IAPU.Registers.PC += 2;
}

static void ApuA9() /* SBC dp(dest), dp(src) */
{
	uint8_t v0 = APUGetByteDP(Op1());
	uint8_t a  = Op2();
	uint8_t v1 = SBC(APUGetByteDP(a), v0);
	APUSetByteDP(v1, a);
	IAPU.Registers.PC += 3;
}

static void ApuB4() /* SBC A, dp+X */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByteDP(Op1() + IAPU.Registers.X));
	IAPU.Registers.PC += 2;
}

static void ApuB5() /* SBC A,abs+X */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByte(AbsoluteX()));
	IAPU.Registers.PC += 3;
}

static void ApuB6() /* SBC A,abs+Y */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByte(AbsoluteY()));
	IAPU.Registers.PC += 3;
}

static void ApuB7() /* SBC A,(dp)+Y */
{
	IAPU.Registers.YA.B.A = SBC(IAPU.Registers.YA.B.A, APUGetByte(IndirectIndexedY()));
	IAPU.Registers.PC += 2;
}

static void ApuB8() /* SBC dp,#00 */
{
	uint8_t v0 = Op1();
	uint8_t a  = Op2();
	uint8_t v1 = SBC(APUGetByteDP(a), v0);
	APUSetByteDP(v1, a);
	IAPU.Registers.PC += 3;
}

static void ApuB9() /* SBC (X),(Y) */
{
	uint8_t x = APUGetByteDP(IAPU.Registers.X);
	uint8_t v = SBC(x, APUGetByteDP(IAPU.Registers.YA.B.Y));
	APUSetByteDP(v, IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void ApuAF() /* MOV (X)+, A */
{
	APUSetByteDP(IAPU.Registers.YA.B.A, IAPU.Registers.X++);
	IAPU.Registers.PC++;
}

static void ApuBE() /* DAS */
{
	if (!APUCheckCarry() || IAPU.Registers.YA.B.A > 0x99)
	{
		IAPU.Registers.YA.B.A -= 0x60;
		APUClearCarry();
	}

	if (!APUCheckHalfCarry() || (IAPU.Registers.YA.B.A & 15) > 0x09)
		IAPU.Registers.YA.B.A -= 0x06;

	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void ApuBF() /* MOV A,(X)+ */
{
	IAPU.Registers.YA.B.A = APUGetByteDP(IAPU.Registers.X++);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void ApuC0() /* DI */
{
	APUClearInterrupt();
	IAPU.Registers.PC++;
}

static void ApuA0() /* EI */
{
	APUSetInterrupt();
	IAPU.Registers.PC++;
}

static void ApuC4() /* MOV dp,A */
{
	APUSetByteDP(IAPU.Registers.YA.B.A, Op1());
	IAPU.Registers.PC += 2;
}

static void ApuC5() /* MOV abs,A */
{
	APUSetByte(IAPU.Registers.YA.B.A, Absolute());
	IAPU.Registers.PC += 3;
}

static void ApuC6() /* MOV (X), A */
{
	APUSetByteDP(IAPU.Registers.YA.B.A, IAPU.Registers.X);
	IAPU.Registers.PC++;
}

static void ApuC7() /* MOV (dp+X),A */
{
	APUSetByte(IAPU.Registers.YA.B.A, IndexedXIndirect());
	IAPU.Registers.PC += 2;
}

static void ApuC9() /* MOV abs,X */
{
	APUSetByte(IAPU.Registers.X, Absolute());
	IAPU.Registers.PC += 3;
}

static void ApuCB() /* MOV dp,Y */
{
	APUSetByteDP(IAPU.Registers.YA.B.Y, Op1());
	IAPU.Registers.PC += 2;
}

static void ApuCC() /* MOV abs,Y */
{
	APUSetByte(IAPU.Registers.YA.B.Y, Absolute());
	IAPU.Registers.PC += 3;
}

static void ApuCD() /* MOV X,#00 */
{
	IAPU.Registers.X = Op1();
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void ApuCF() /* MUL YA */
{
	IAPU.Registers.YA.W = (uint16_t) IAPU.Registers.YA.B.Y * IAPU.Registers.YA.B.A;
	APUSetZN8(IAPU.Registers.YA.B.Y); /* result is set based on y (high-byte) only */
	IAPU.Registers.PC++;
}

static void ApuD4() /* MOV dp+X, A */
{
	APUSetByteDP(IAPU.Registers.YA.B.A, Op1() + IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void ApuD5() /* MOV abs+X,A */
{
	APUSetByte(IAPU.Registers.YA.B.A, AbsoluteX());
	IAPU.Registers.PC += 3;
}

static void ApuD6() /* MOV abs+Y,A */
{
	APUSetByte(IAPU.Registers.YA.B.A, AbsoluteY());
	IAPU.Registers.PC += 3;
}

static void ApuD7() /* MOV (dp)+Y,A */
{
	APUSetByte(IAPU.Registers.YA.B.A, IndirectIndexedY());
	IAPU.Registers.PC += 2;
}

static void ApuD8() /* MOV dp,X */
{
	APUSetByteDP(IAPU.Registers.X, Op1());
	IAPU.Registers.PC += 2;
}

static void ApuD9() /* MOV dp+Y,X */
{
	APUSetByteDP(IAPU.Registers.X, Op1() + IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC += 2;
}

static void ApuDB() /* MOV dp+X,Y */
{
	APUSetByteDP(IAPU.Registers.YA.B.Y, Op1() + IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void ApuDF() /* DAA */
{
	if (APUCheckCarry() || IAPU.Registers.YA.B.A > 0x99)
	{
		IAPU.Registers.YA.B.A += 0x60;
		APUSetCarry();
	}

	if (APUCheckHalfCarry() || (IAPU.Registers.YA.B.A & 15) > 0x09)
		IAPU.Registers.YA.B.A += 0x06;

	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void ApuE4() /* MOV A, dp */
{
	IAPU.Registers.YA.B.A = APUGetByteDP(Op1());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void ApuE5() /* MOV A,abs */
{
	IAPU.Registers.YA.B.A = APUGetByte(Absolute());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void ApuE6() /* MOV A,(X) */
{
	IAPU.Registers.YA.B.A = APUGetByteDP(IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC++;
}

static void ApuE7() /* MOV A,(dp+X) */
{
	IAPU.Registers.YA.B.A = APUGetByte(IndexedXIndirect());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void ApuE8() /* MOV A,#00 */
{
	IAPU.Registers.YA.B.A = Op1();
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void ApuE9() /* MOV X, abs */
{
	IAPU.Registers.X = APUGetByte(Absolute());
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC += 3;
}

static void ApuEB() /* MOV Y,dp */
{
	IAPU.Registers.YA.B.Y = APUGetByteDP(Op1());
	APUSetZN8(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC += 2;
}

static void ApuEC() /* MOV Y,abs */
{
	IAPU.Registers.YA.B.Y = APUGetByte(Absolute());
	APUSetZN8(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC += 3;
}

static void ApuF4() /* MOV A, dp+X */
{
	IAPU.Registers.YA.B.A = APUGetByteDP(Op1() + IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void ApuF5() /* MOV A, abs+X */
{
	IAPU.Registers.YA.B.A = APUGetByte(AbsoluteX());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void ApuF6() /* MOV A, abs+Y */
{
	IAPU.Registers.YA.B.A = APUGetByte(AbsoluteY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 3;
}

static void ApuF7() /* MOV A, (dp)+Y */
{
	IAPU.Registers.YA.B.A = APUGetByte(IndirectIndexedY());
	APUSetZN8(IAPU.Registers.YA.B.A);
	IAPU.Registers.PC += 2;
}

static void ApuF8() /* MOV X,dp */
{
	IAPU.Registers.X = APUGetByteDP(Op1());
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void ApuF9() /* MOV X,dp+Y */
{
	IAPU.Registers.X = APUGetByteDP(Op1() + IAPU.Registers.YA.B.Y);
	APUSetZN8(IAPU.Registers.X);
	IAPU.Registers.PC += 2;
}

static void ApuFA() /* MOV dp(dest),dp(src) */
{
	uint8_t a = APUGetByteDP(Op1());
	APUSetByteDP(a, Op2());
	IAPU.Registers.PC += 3;
}

static void ApuFB() /* MOV Y,dp+X */
{
	IAPU.Registers.YA.B.Y = APUGetByteDP(Op1() + IAPU.Registers.X);
	APUSetZN8(IAPU.Registers.YA.B.Y);
	IAPU.Registers.PC += 2;
}

void (*ApuOpcodes[256])() =
{
	Apu00, Apu01, Apu02, Apu03, Apu04, Apu05, Apu06, Apu07, Apu08, Apu09, Apu0A, Apu0B, Apu0C, Apu0D, Apu0E, Apu0F,
	Apu10, Apu11, Apu12, Apu13, Apu14, Apu15, Apu16, Apu17, Apu18, Apu19, Apu1A, Apu1B, Apu1C, Apu1D, Apu1E, Apu1F,
	Apu20, Apu21, Apu22, Apu23, Apu24, Apu25, Apu26, Apu27, Apu28, Apu29, Apu2A, Apu2B, Apu2C, Apu2D, Apu2E, Apu2F,
	Apu30, Apu31, Apu32, Apu33, Apu34, Apu35, Apu36, Apu37, Apu38, Apu39, Apu3A, Apu3B, Apu3C, Apu3D, Apu3E, Apu3F,
	Apu40, Apu41, Apu42, Apu43, Apu44, Apu45, Apu46, Apu47, Apu48, Apu49, Apu4A, Apu4B, Apu4C, Apu4D, Apu4E, Apu4F,
	Apu50, Apu51, Apu52, Apu53, Apu54, Apu55, Apu56, Apu57, Apu58, Apu59, Apu5A, Apu5B, Apu5C, Apu5D, Apu5E, Apu5F,
	Apu60, Apu61, Apu62, Apu63, Apu64, Apu65, Apu66, Apu67, Apu68, Apu69, Apu6A, Apu6B, Apu6C, Apu6D, Apu6E, Apu6F,
	Apu70, Apu71, Apu72, Apu73, Apu74, Apu75, Apu76, Apu77, Apu78, Apu79, Apu7A, Apu7B, Apu7C, Apu7D, Apu7E, Apu7F,
	Apu80, Apu81, Apu82, Apu83, Apu84, Apu85, Apu86, Apu87, Apu88, Apu89, Apu8A, Apu8B, Apu8C, Apu8D, Apu8E, Apu8F,
	Apu90, Apu91, Apu92, Apu93, Apu94, Apu95, Apu96, Apu97, Apu98, Apu99, Apu9A, Apu9B, Apu9C, Apu9D, Apu9E, Apu9F,
	ApuA0, ApuA1, ApuA2, ApuA3, ApuA4, ApuA5, ApuA6, ApuA7, ApuA8, ApuA9, ApuAA, ApuAB, ApuAC, ApuAD, ApuAE, ApuAF,
	ApuB0, ApuB1, ApuB2, ApuB3, ApuB4, ApuB5, ApuB6, ApuB7, ApuB8, ApuB9, ApuBA, ApuBB, ApuBC, ApuBD, ApuBE, ApuBF,
	ApuC0, ApuC1, ApuC2, ApuC3, ApuC4, ApuC5, ApuC6, ApuC7, ApuC8, ApuC9, ApuCA, ApuCB, ApuCC, ApuCD, ApuCE, ApuCF,
	ApuD0, ApuD1, ApuD2, ApuD3, ApuD4, ApuD5, ApuD6, ApuD7, ApuD8, ApuD9, ApuDA, ApuDB, ApuDC, ApuDD, ApuDE, ApuDF,
	ApuE0, ApuE1, ApuE2, ApuE3, ApuE4, ApuE5, ApuE6, ApuE7, ApuE8, ApuE9, ApuEA, ApuEB, ApuEC, ApuED, ApuEE, ApuEF_FF,
	ApuF0, ApuF1, ApuF2, ApuF3, ApuF4, ApuF5, ApuF6, ApuF7, ApuF8, ApuF9, ApuFA, ApuFB, ApuFC, ApuFD, ApuFE, ApuEF_FF
};
