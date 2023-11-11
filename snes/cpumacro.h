#ifndef CHISNES_CPUMACRO_H_
#define CHISNES_CPUMACRO_H_

#define rOP8(OP, ADDR, WRAP, FUNC)                    \
	static void Op##OP()                          \
	{                                                 \
		uint8_t val = OpenBus = GetByte(ADDR(READ)); \
		FUNC##8(val);                                 \
	}

#define rOP16(OP, ADDR, WRAP, FUNC)                \
	static void Op##OP()                       \
	{                                              \
		uint16_t val = GetWord(ADDR(READ), WRAP); \
		OpenBus    = (uint8_t) (val >> 8);           \
		FUNC##16(val);                             \
	}

#define rOPC(OP, COND, ADDR, WRAP, FUNC)                  \
	static void Op##OP()                              \
	{                                                     \
		if (Check##COND())                                \
		{                                                 \
			uint8_t val = OpenBus = GetByte(ADDR(READ)); \
			FUNC##16(val);                                \
		}                                                 \
		else                                              \
		{                                                 \
			uint16_t val = GetWord(ADDR(READ), WRAP);    \
			OpenBus    = (uint8_t) (val >> 8);              \
			FUNC##8(val);                                 \
		}                                                 \
	}

#define rOPM(OP, ADDR, WRAP, FUNC) rOPC(OP, Memory, ADDR, WRAP, FUNC)

#define rOPX(OP, ADDR, WRAP, FUNC) rOPC(OP, Index, ADDR, WRAP, FUNC)

#define wOP8(OP, ADDR, WRAP, FUNC) \
	static void Op##OP()       \
	{                              \
		FUNC##8(ADDR(WRITE));      \
	}

#define wOP16(OP, ADDR, WRAP, FUNC)  \
	static void Op##OP()         \
	{                                \
		FUNC##16(ADDR(WRITE), WRAP); \
	}

#define wOPC(OP, COND, ADDR, WRAP, FUNC) \
	static void Op##OP()             \
	{                                    \
		if (Check##COND())               \
			FUNC##8(ADDR(WRITE));        \
		else                             \
			FUNC##16(ADDR(WRITE), WRAP); \
	}

#define wOPM(OP, ADDR, WRAP, FUNC) wOPC(OP, Memory, ADDR, WRAP, FUNC)

#define wOPX(OP, ADDR, WRAP, FUNC) wOPC(OP, Index, ADDR, WRAP, FUNC)

#define mOP8(OP, ADDR, WRAP, FUNC) \
	static void Op##OP()       \
	{                              \
		FUNC##8(ADDR(MODIFY));     \
	}

#define mOP16(OP, ADDR, WRAP, FUNC)   \
	static void Op##OP()          \
	{                                 \
		FUNC##16(ADDR(MODIFY), WRAP); \
	}

#define mOPC(OP, COND, ADDR, WRAP, FUNC)  \
	static void Op##OP()              \
	{                                     \
		if (Check##COND())                \
			FUNC##8(ADDR(MODIFY));        \
		else                              \
			FUNC##16(ADDR(MODIFY), WRAP); \
	}

#define mOPM(OP, ADDR, WRAP, FUNC) mOPC(OP, Memory, ADDR, WRAP, FUNC)

#ifdef SA1_OPCODES
	#define bOPElse
#else
	#define bOPElse else CPU.WaitCounter = 1;
#endif

#define bOP(OP, REL, COND, CHK, E, BC)                                      \
	static void Op##OP()                                                \
	{                                                                       \
		pair newPC;                                                         \
		newPC.W = REL(JUMP);                                                \
		BC();                                                               \
		if (COND)                                                           \
		{                                                                   \
			AddCycles(ONE_CYCLE);                                           \
			if (E && Registers.PCh != newPC.B.h)                            \
				AddCycles(ONE_CYCLE);                                       \
			if ((Registers.PCw & ~MEMMAP_MASK) != (newPC.W & ~MEMMAP_MASK)) \
				SetPCBase(ICPU.ShiftedPB + newPC.W);                     \
			else                                                            \
				Registers.PCw = newPC.W;                                    \
			CPUShutdown();                                                  \
		}                                                                   \
		bOPElse                                                             \
	}

static inline void SetZN16(uint16_t Work16)
{
	ICPU.Zero     = Work16 != 0;
	ICPU.Negative = (uint8_t) (Work16 >> 8);
}

static inline void SetZN8(uint8_t Work8)
{
	ICPU.Zero     = Work8;
	ICPU.Negative = Work8;
}

static inline void ADC16(uint16_t Work16)
{
	if (CheckDecimal())
	{
		uint16_t A1 = Registers.A.W & 0x000F;
		uint16_t A2 = Registers.A.W & 0x00F0;
		uint16_t A3 = Registers.A.W & 0x0F00;
		uint32_t A4 = Registers.A.W & 0xF000;
		uint16_t W1 = Work16 & 0x000F;
		uint16_t W2 = Work16 & 0x00F0;
		uint16_t W3 = Work16 & 0x0F00;
		uint16_t W4 = Work16 & 0xF000;

		A1 += W1 + CheckCarry();
		if (A1 > 0x0009)
		{
			A1 -= 0x000A;
			A1 &= 0x000F;
			A2 += 0x0010;
		}

		A2 += W2;
		if (A2 > 0x0090)
		{
			A2 -= 0x00A0;
			A2 &= 0x00F0;
			A3 += 0x0100;
		}

		A3 += W3;
		if (A3 > 0x0900)
		{
			A3 -= 0x0A00;
			A3 &= 0x0F00;
			A4 += 0x1000;
		}

		A4 += W4;
		if (A4 > 0x9000)
		{
			A4 -= 0xA000;
			A4 &= 0xF000;
			SetCarry();
		}
		else
			ClearCarry();

		uint16_t Ans16 = A4 | A3 | A2 | A1;

		if (~(Registers.A.W ^ Work16) & (Work16 ^ Ans16) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		Registers.A.W = Ans16;
		SetZN16(Registers.A.W);
	}
	else
	{
		uint32_t Ans32 = Registers.A.W + Work16 + CheckCarry();

		ICPU.Carry = Ans32 >= 0x10000;

		if (~(Registers.A.W ^ Work16) & (Work16 ^ (uint16_t) Ans32) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		Registers.A.W = (uint16_t) Ans32;
		SetZN16(Registers.A.W);
	}
}

static inline void ADC8(uint8_t Work8)
{
	if (CheckDecimal())
	{
		uint8_t  A1 = Registers.A.W & 0x0F;
		uint16_t A2 = Registers.A.W & 0xF0;
		uint8_t  W1 = Work8 & 0x0F;
		uint8_t  W2 = Work8 & 0xF0;

		A1 += W1 + CheckCarry();
		if (A1 > 0x09)
		{
			A1 -= 0x0A;
			A1 &= 0x0F;
			A2 += 0x10;
		}

		A2 += W2;
		if (A2 > 0x90)
		{
			A2 -= 0xA0;
			A2 &= 0xF0;
			SetCarry();
		}
		else
			ClearCarry();

		uint8_t Ans8 = A2 | A1;

		if (~(Registers.AL ^ Work8) & (Work8 ^ Ans8) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		Registers.AL = Ans8;
		SetZN8(Registers.AL);
	}
	else
	{
		uint16_t Ans16 = Registers.AL + Work8 + CheckCarry();

		ICPU.Carry = Ans16 >= 0x100;

		if (~(Registers.AL ^ Work8) & (Work8 ^ (uint8_t) Ans16) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		Registers.AL = (uint8_t) Ans16;
		SetZN8(Registers.AL);
	}
}

static inline void AND16(uint16_t Work16)
{
	Registers.A.W &= Work16;
	SetZN16(Registers.A.W);
}

static inline void AND8(uint8_t Work8)
{
	Registers.AL &= Work8;
	SetZN8(Registers.AL);
}

static inline void ASL16(uint32_t OpAddress, s9xwrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Carry   = (Work16 & 0x8000) != 0;
	Work16 <<= 1;
	AddCycles(ONE_CYCLE);
	SetWord(Work16, OpAddress, w, WRITE_10);
	OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void ASL8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Carry = (Work8 & 0x80) != 0;
	Work8 <<= 1;
	AddCycles(ONE_CYCLE);
	SetByte(Work8, OpAddress);
	OpenBus = Work8;
	SetZN8(Work8);
}

static inline void BIT16(uint16_t Work16)
{
	ICPU.Overflow = (Work16 & 0x4000) != 0;
	ICPU.Negative = (uint8_t) (Work16 >> 8);
	ICPU.Zero     = (Work16 & Registers.A.W) != 0;
}

static inline void BIT8(uint8_t Work8)
{
	ICPU.Overflow = (Work8 & 0x40) != 0;
	ICPU.Negative = Work8;
	ICPU.Zero     = Work8 & Registers.AL;
}

static inline void CMP16(uint16_t val)
{
	int32_t Int32 = (int32_t) Registers.A.W - (int32_t) val;
	ICPU.Carry = Int32 >= 0;
	SetZN16((uint16_t) Int32);
}

static inline void CMP8(uint8_t val)
{
	int16_t Int16 = (int16_t) Registers.AL - (int16_t) val;
	ICPU.Carry = Int16 >= 0;
	SetZN8((uint8_t) Int16);
}

static inline void CPX16(uint16_t val)
{
	int32_t Int32 = (int32_t) Registers.X.W - (int32_t) val;
	ICPU.Carry = Int32 >= 0;
	SetZN16((uint16_t) Int32);
}

static inline void CPX8(uint8_t val)
{
	int16_t Int16 = (int16_t) Registers.XL - (int16_t) val;
	ICPU.Carry = Int16 >= 0;
	SetZN8((uint8_t) Int16);
}

static inline void CPY16(uint16_t val)
{
	int32_t Int32 = (int32_t) Registers.Y.W - (int32_t) val;
	ICPU.Carry = Int32 >= 0;
	SetZN16((uint16_t) Int32);
}

static inline void CPY8(uint8_t val)
{
	int16_t Int16 = (int16_t) Registers.YL - (int16_t) val;
	ICPU.Carry = Int16 >= 0;
	SetZN8((uint8_t) Int16);
}

static inline void DEC16(uint32_t OpAddress, s9xwrap_t w)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint16_t Work16 = GetWord(OpAddress, w) - 1;
	AddCycles(ONE_CYCLE);
	SetWord(Work16, OpAddress, w, WRITE_10);
	OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void DEC8(uint32_t OpAddress)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint8_t Work8 = GetByte(OpAddress) - 1;
	AddCycles(ONE_CYCLE);
	SetByte(Work8, OpAddress);
	OpenBus = Work8;
	SetZN8(Work8);
}

static inline void EOR16(uint16_t val)
{
	Registers.A.W ^= val;
	SetZN16(Registers.A.W);
}

static inline void EOR8(uint8_t val)
{
	Registers.AL ^= val;
	SetZN8(Registers.AL);
}

static inline void INC16(uint32_t OpAddress, s9xwrap_t w)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint16_t Work16 = GetWord(OpAddress, w) + 1;
	AddCycles(ONE_CYCLE);
	SetWord(Work16, OpAddress, w, WRITE_10);
	OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void INC8(uint32_t OpAddress)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint8_t Work8 = GetByte(OpAddress) + 1;
	AddCycles(ONE_CYCLE);
	SetByte(Work8, OpAddress);
	OpenBus = Work8;
	SetZN8(Work8);
}

static inline void LDA16(uint16_t val)
{
	Registers.A.W = val;
	SetZN16(Registers.A.W);
}

static inline void LDA8(uint8_t val)
{
	Registers.AL = val;
	SetZN8(Registers.AL);
}

static inline void LDX16(uint16_t val)
{
	Registers.X.W = val;
	SetZN16(Registers.X.W);
}

static inline void LDX8(uint8_t val)
{
	Registers.XL = val;
	SetZN8(Registers.XL);
}

static inline void LDY16(uint16_t val)
{
	Registers.Y.W = val;
	SetZN16(Registers.Y.W);
}

static inline void LDY8(uint8_t val)
{
	Registers.YL = val;
	SetZN8(Registers.YL);
}

static inline void LSR16(uint32_t OpAddress, s9xwrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Carry   = Work16 & 1;
	Work16 >>= 1;
	AddCycles(ONE_CYCLE);
	SetWord(Work16, OpAddress, w, WRITE_10);
	OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void LSR8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Carry = Work8 & 1;
	Work8 >>= 1;
	AddCycles(ONE_CYCLE);
	SetByte(Work8, OpAddress);
	OpenBus = Work8;
	SetZN8(Work8);
}

static inline void ORA16(uint16_t val)
{
	Registers.A.W |= val;
	SetZN16(Registers.A.W);
}

static inline void ORA8(uint8_t val)
{
	Registers.AL |= val;
	SetZN8(Registers.AL);
}

static inline void ROL16(uint32_t OpAddress, s9xwrap_t w)
{
	uint32_t Work32 = (((uint32_t) GetWord(OpAddress, w)) << 1) | CheckCarry();
	ICPU.Carry   = Work32 >= 0x10000;
	AddCycles(ONE_CYCLE);
	SetWord((uint16_t) Work32, OpAddress, w, WRITE_10);
	OpenBus = Work32 & 0xff;
	SetZN16((uint16_t) Work32);
}

static inline void ROL8(uint32_t OpAddress)
{
	uint16_t Work16 = (((uint16_t) GetByte(OpAddress)) << 1) | CheckCarry();
	ICPU.Carry   = Work16 >= 0x100;
	AddCycles(ONE_CYCLE);
	SetByte((uint8_t) Work16, OpAddress);
	OpenBus = Work16 & 0xff;
	SetZN8((uint8_t) Work16);
}

static inline void ROR16(uint32_t OpAddress, s9xwrap_t w)
{
	uint32_t Work32 = ((uint32_t) GetWord(OpAddress, w)) | (((uint32_t) CheckCarry()) << 16);
	ICPU.Carry   = Work32 & 1;
	Work32 >>= 1;
	AddCycles(ONE_CYCLE);
	SetWord((uint16_t) Work32, OpAddress, w, WRITE_10);
	OpenBus = Work32 & 0xff;
	SetZN16((uint16_t) Work32);
}

static inline void ROR8(uint32_t OpAddress)
{
	uint16_t Work16 = ((uint16_t) GetByte(OpAddress)) | (((uint16_t) CheckCarry()) << 8);
	ICPU.Carry   = Work16 & 1;
	Work16 >>= 1;
	AddCycles(ONE_CYCLE);
	SetByte((uint8_t) Work16, OpAddress);
	OpenBus = Work16 & 0xff;
	SetZN8((uint8_t) Work16);
}

static inline void SBC16(uint16_t Work16)
{
	if (CheckDecimal())
	{
		uint16_t A1 = Registers.A.W & 0x000F;
		uint16_t A2 = Registers.A.W & 0x00F0;
		uint16_t A3 = Registers.A.W & 0x0F00;
		uint32_t A4 = Registers.A.W & 0xF000;
		uint16_t W1 = Work16 & 0x000F;
		uint16_t W2 = Work16 & 0x00F0;
		uint16_t W3 = Work16 & 0x0F00;
		uint16_t W4 = Work16 & 0xF000;

		A1 -= W1 + !CheckCarry();
		A2 -= W2;
		A3 -= W3;
		A4 -= W4;

		if (A1 > 0x000F)
		{
			A1 += 0x000A;
			A1 &= 0x000F;
			A2 -= 0x0010;
		}

		if (A2 > 0x00F0)
		{
			A2 += 0x00A0;
			A2 &= 0x00F0;
			A3 -= 0x0100;
		}

		if (A3 > 0x0F00)
		{
			A3 += 0x0A00;
			A3 &= 0x0F00;
			A4 -= 0x1000;
		}

		if (A4 > 0xF000)
		{
			A4 += 0xA000;
			A4 &= 0xF000;
			ClearCarry();
		}
		else
			SetCarry();

		uint16_t Ans16 = A4 | A3 | A2 | A1;

		if ((Registers.A.W ^ Work16) & (Registers.A.W ^ Ans16) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		Registers.A.W = Ans16;
		SetZN16(Registers.A.W);
	}
	else
	{
		int32_t Int32 = (int32_t) Registers.A.W - (int32_t) Work16 + (int32_t) CheckCarry() - 1;

		ICPU.Carry = Int32 >= 0;

		if ((Registers.A.W ^ Work16) & (Registers.A.W ^ (uint16_t) Int32) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		Registers.A.W = (uint16_t) Int32;
		SetZN16(Registers.A.W);
	}
}

static inline void SBC8(uint8_t Work8)
{
	if (CheckDecimal())
	{
		uint8_t  A1 = Registers.A.W & 0x0F;
		uint16_t A2 = Registers.A.W & 0xF0;
		uint8_t  W1 = Work8 & 0x0F;
		uint8_t  W2 = Work8 & 0xF0;

		A1 -= W1 + !CheckCarry();
		A2 -= W2;

		if (A1 > 0x0F)
		{
			A1 += 0x0A;
			A1 &= 0x0F;
			A2 -= 0x10;
		}

		if (A2 > 0xF0)
		{
			A2 += 0xA0;
			A2 &= 0xF0;
			ClearCarry();
		}
		else
			SetCarry();

		uint8_t Ans8 = A2 | A1;

		if ((Registers.AL ^ Work8) & (Registers.AL ^ Ans8) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		Registers.AL = Ans8;
		SetZN8(Registers.AL);
	}
	else
	{
		int16_t Int16 = (int16_t) Registers.AL - (int16_t) Work8 + (int16_t) CheckCarry() - 1;

		ICPU.Carry = Int16 >= 0;

		if ((Registers.AL ^ Work8) & (Registers.AL ^ (uint8_t) Int16) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		Registers.AL = (uint8_t) Int16;
		SetZN8(Registers.AL);
	}
}

static inline void STA16(uint32_t OpAddress, s9xwrap_t w)
{
	SetWord(Registers.A.W, OpAddress, w, WRITE_01);
	OpenBus = Registers.AH;
}

static inline void STA8(uint32_t OpAddress)
{
	SetByte(Registers.AL, OpAddress);
	OpenBus = Registers.AL;
}

static inline void STX16(uint32_t OpAddress, s9xwrap_t w)
{
	SetWord(Registers.X.W, OpAddress, w, WRITE_01);
	OpenBus = Registers.XH;
}

static inline void STX8(uint32_t OpAddress)
{
	SetByte(Registers.XL, OpAddress);
	OpenBus = Registers.XL;
}

static inline void STY16(uint32_t OpAddress, s9xwrap_t w)
{
	SetWord(Registers.Y.W, OpAddress, w, WRITE_01);
	OpenBus = Registers.YH;
}

static inline void STY8(uint32_t OpAddress)
{
	SetByte(Registers.YL, OpAddress);
	OpenBus = Registers.YL;
}

static inline void STZ16(uint32_t OpAddress, s9xwrap_t w)
{
	SetWord(0, OpAddress, w, WRITE_01);
	OpenBus = 0;
}

static inline void STZ8(uint32_t OpAddress)
{
	SetByte(0, OpAddress);
	OpenBus = 0;
}

static inline void TSB16(uint32_t OpAddress, s9xwrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Zero    = (Work16 & Registers.A.W) != 0;
	Work16 |= Registers.A.W;
	AddCycles(ONE_CYCLE);
	SetWord(Work16, OpAddress, w, WRITE_10);
	OpenBus = Work16 & 0xff;
}

static inline void TSB8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Zero  = Work8 & Registers.AL;
	Work8 |= Registers.AL;
	AddCycles(ONE_CYCLE);
	SetByte(Work8, OpAddress);
	OpenBus = Work8;
}

static inline void TRB16(uint32_t OpAddress, s9xwrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Zero    = (Work16 & Registers.A.W) != 0;
	Work16 &= ~Registers.A.W;
	AddCycles(ONE_CYCLE);
	SetWord(Work16, OpAddress, w, WRITE_10);
	OpenBus = Work16 & 0xff;
}

static inline void TRB8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Zero  = Work8 & Registers.AL;
	Work8 &= ~Registers.AL;
	AddCycles(ONE_CYCLE);
	SetByte(Work8, OpAddress);
	OpenBus = Work8;
}

#endif
