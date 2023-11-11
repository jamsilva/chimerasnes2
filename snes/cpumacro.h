#ifndef CHISNES_CPUMACRO_H_
#define CHISNES_CPUMACRO_H_

static inline void SetZN16(uint16_t Work16)
{
	ICPU.Zero = (bool) Work16;
	ICPU.Negative = (uint8_t) (Work16 >> 8);
}

static inline void SetZN8(uint8_t Work8)
{
	ICPU.Zero = (bool) Work8;
	ICPU.Negative = Work8;
}

static inline void ADC16(uint16_t Work16)
{
	if (CheckDecimal())
	{
		uint16_t A1 = ICPU.Registers.A.W & 0x000F;
		uint16_t A2 = ICPU.Registers.A.W & 0x00F0;
		uint16_t A3 = ICPU.Registers.A.W & 0x0F00;
		uint32_t A4 = ICPU.Registers.A.W & 0xF000;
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

		if (~(ICPU.Registers.A.W ^ Work16) & (Work16 ^ Ans16) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.A.W = Ans16;
	}
	else
	{
		uint32_t Ans32 = ICPU.Registers.A.W + Work16 + CheckCarry();
		ICPU.Carry = (Ans32 > 0xffff);

		if (~(ICPU.Registers.A.W ^ Work16) & (Work16 ^ (uint16_t) Ans32) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.A.W = (uint16_t) Ans32;
	}

	SetZN16(ICPU.Registers.A.W);
}

static inline void ADC8(uint8_t Work8)
{
	if (CheckDecimal())
	{
		uint8_t  A1 = ICPU.Registers.A.W & 0x0F;
		uint16_t A2 = ICPU.Registers.A.W & 0xF0;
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

		if (~(ICPU.Registers.AL ^ Work8) & (Work8 ^ Ans8) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.AL = Ans8;
	}
	else
	{
		uint16_t Ans16 = ICPU.Registers.AL + Work8 + CheckCarry();
		ICPU.Carry = (Ans16 > 0xff);

		if (~(ICPU.Registers.AL ^ Work8) & (Work8 ^ (uint8_t) Ans16) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.AL = (uint8_t) Ans16;
	}

	SetZN8(ICPU.Registers.AL);
}

static inline void AND16(uint16_t Work16)
{
	ICPU.Registers.A.W &= Work16;
	SetZN16(ICPU.Registers.A.W);
}

static inline void AND8(uint8_t Work8)
{
	ICPU.Registers.AL &= Work8;
	SetZN8(ICPU.Registers.AL);
}

static inline void ASL16(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Carry = (bool) (Work16 & 0x8000);
	Work16 <<= 1;
	AddCycles(Timings.OneCycle);
	SetWord(Work16, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void ASL8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Carry = (bool) (Work8 & 0x80);
	Work8 <<= 1;
	AddCycles(Timings.OneCycle);
	SetByte(Work8, OpAddress);
	CPU.OpenBus = Work8;
	SetZN8(Work8);
}

static inline void BIT16(uint16_t Work16)
{
	ICPU.Overflow = (bool) (Work16 & 0x4000);
	ICPU.Negative = (uint8_t) (Work16 >> 8);
	ICPU.Zero = (bool) (Work16 & ICPU.Registers.A.W);
}

static inline void BIT8(uint8_t Work8)
{
	ICPU.Overflow = (bool) (Work8 & 0x40);
	ICPU.Negative = Work8;
	ICPU.Zero = Work8 & ICPU.Registers.AL;
}

static inline void CMP16(uint16_t val)
{
	int32_t Int32 = (int32_t) ICPU.Registers.A.W - (int32_t) val;
	ICPU.Carry = (Int32 >= 0);
	SetZN16((uint16_t) Int32);
}

static inline void CMP8(uint8_t val)
{
	int16_t Int16 = (int16_t) ICPU.Registers.AL - (int16_t) val;
	ICPU.Carry = (Int16 >= 0);
	SetZN8((uint8_t) Int16);
}

static inline void CPX16(uint16_t val)
{
	int32_t Int32 = (int32_t) ICPU.Registers.X.W - (int32_t) val;
	ICPU.Carry = (Int32 >= 0);
	SetZN16((uint16_t) Int32);
}

static inline void CPX8(uint8_t val)
{
	int16_t Int16 = (int16_t) ICPU.Registers.XL - (int16_t) val;
	ICPU.Carry = (Int16 >= 0);
	SetZN8((uint8_t) Int16);
}

static inline void CPY16(uint16_t val)
{
	int32_t Int32 = (int32_t) ICPU.Registers.Y.W - (int32_t) val;
	ICPU.Carry = (Int32 >= 0);
	SetZN16((uint16_t) Int32);
}

static inline void CPY8(uint8_t val)
{
	int16_t Int16 = (int16_t) ICPU.Registers.YL - (int16_t) val;
	ICPU.Carry = (Int16 >= 0);
	SetZN8((uint8_t) Int16);
}

static inline void DEC16(uint32_t OpAddress, wrap_t w)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint16_t Work16 = GetWord(OpAddress, w) - 1;
	AddCycles(Timings.OneCycle);
	SetWord(Work16, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void DEC8(uint32_t OpAddress)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint8_t Work8 = GetByte(OpAddress) - 1;
	AddCycles(Timings.OneCycle);
	SetByte(Work8, OpAddress);
	CPU.OpenBus = Work8;
	SetZN8(Work8);
}

static inline void EOR16(uint16_t val)
{
	ICPU.Registers.A.W ^= val;
	SetZN16(ICPU.Registers.A.W);
}

static inline void EOR8(uint8_t val)
{
	ICPU.Registers.AL ^= val;
	SetZN8(ICPU.Registers.AL);
}

static inline void INC16(uint32_t OpAddress, wrap_t w)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint16_t Work16 = GetWord(OpAddress, w) + 1;
	AddCycles(Timings.OneCycle);
	SetWord(Work16, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void INC8(uint32_t OpAddress)
{
#ifndef SA1_OPCODES
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
#endif
	uint8_t Work8 = GetByte(OpAddress) + 1;
	AddCycles(Timings.OneCycle);
	SetByte(Work8, OpAddress);
	CPU.OpenBus = Work8;
	SetZN8(Work8);
}

static inline void LDA16(uint16_t val)
{
	ICPU.Registers.A.W = val;
	SetZN16(ICPU.Registers.A.W);
}

static inline void LDA8(uint8_t val)
{
	ICPU.Registers.AL = val;
	SetZN8(ICPU.Registers.AL);
}

static inline void LDX16(uint16_t val)
{
	ICPU.Registers.X.W = val;
	SetZN16(ICPU.Registers.X.W);
}

static inline void LDX8(uint8_t val)
{
	ICPU.Registers.XL = val;
	SetZN8(ICPU.Registers.XL);
}

static inline void LDY16(uint16_t val)
{
	ICPU.Registers.Y.W = val;
	SetZN16(ICPU.Registers.Y.W);
}

static inline void LDY8(uint8_t val)
{
	ICPU.Registers.YL = val;
	SetZN8(ICPU.Registers.YL);
}

static inline void LSR16(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Carry = Work16 & 1;
	Work16 >>= 1;
	AddCycles(Timings.OneCycle);
	SetWord(Work16, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work16 & 0xff;
	SetZN16(Work16);
}

static inline void LSR8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Carry = Work8 & 1;
	Work8 >>= 1;
	AddCycles(Timings.OneCycle);
	SetByte(Work8, OpAddress);
	CPU.OpenBus = Work8;
	SetZN8(Work8);
}

static inline void ORA16(uint16_t val)
{
	ICPU.Registers.A.W |= val;
	SetZN16(ICPU.Registers.A.W);
}

static inline void ORA8(uint8_t val)
{
	ICPU.Registers.AL |= val;
	SetZN8(ICPU.Registers.AL);
}

static inline void ROL16(uint32_t OpAddress, wrap_t w)
{
	uint32_t Work32 = (((uint32_t) GetWord(OpAddress, w)) << 1) | CheckCarry();
	ICPU.Carry = (Work32 > 0xffff);
	AddCycles(Timings.OneCycle);
	SetWord((uint16_t) Work32, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work32 & 0xff;
	SetZN16((uint16_t) Work32);
}

static inline void ROL8(uint32_t OpAddress)
{
	uint16_t Work16 = (((uint16_t) GetByte(OpAddress)) << 1) | CheckCarry();
	ICPU.Carry = (Work16 > 0xff);
	AddCycles(Timings.OneCycle);
	SetByte((uint8_t) Work16, OpAddress);
	CPU.OpenBus = Work16 & 0xff;
	SetZN8((uint8_t) Work16);
}

static inline void ROR16(uint32_t OpAddress, wrap_t w)
{
	uint32_t Work32 = ((uint32_t) GetWord(OpAddress, w)) | (((uint32_t) CheckCarry()) << 16);
	ICPU.Carry = Work32 & 1;
	Work32 >>= 1;
	AddCycles(Timings.OneCycle);
	SetWord((uint16_t) Work32, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work32 & 0xff;
	SetZN16((uint16_t) Work32);
}

static inline void ROR8(uint32_t OpAddress)
{
	uint16_t Work16 = ((uint16_t) GetByte(OpAddress)) | (((uint16_t) CheckCarry()) << 8);
	ICPU.Carry = (bool) (Work16 & 1);
	Work16 >>= 1;
	AddCycles(Timings.OneCycle);
	SetByte((uint8_t) Work16, OpAddress);
	CPU.OpenBus = Work16 & 0xff;
	SetZN8((uint8_t) Work16);
}

static inline void SBC16(uint16_t Work16)
{
	if (CheckDecimal())
	{
		uint16_t A1 = ICPU.Registers.A.W & 0x000F;
		uint16_t A2 = ICPU.Registers.A.W & 0x00F0;
		uint16_t A3 = ICPU.Registers.A.W & 0x0F00;
		uint32_t A4 = ICPU.Registers.A.W & 0xF000;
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

		if ((ICPU.Registers.A.W ^ Work16) & (ICPU.Registers.A.W ^ Ans16) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.A.W = Ans16;
	}
	else
	{
		int32_t Int32 = (int32_t) ICPU.Registers.A.W - (int32_t) Work16 + (int32_t) CheckCarry() - 1;
		ICPU.Carry = (Int32 >= 0);

		if ((ICPU.Registers.A.W ^ Work16) & (ICPU.Registers.A.W ^ (uint16_t) Int32) & 0x8000)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.A.W = (uint16_t) Int32;
	}

	SetZN16(ICPU.Registers.A.W);
}

static inline void SBC8(uint8_t Work8)
{
	if (CheckDecimal())
	{
		uint8_t  A1 = ICPU.Registers.A.W & 0x0F;
		uint16_t A2 = ICPU.Registers.A.W & 0xF0;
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

		if ((ICPU.Registers.AL ^ Work8) & (ICPU.Registers.AL ^ Ans8) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.AL = Ans8;
	}
	else
	{
		int16_t Int16 = (int16_t) ICPU.Registers.AL - (int16_t) Work8 + (int16_t) CheckCarry() - 1;
		ICPU.Carry = (Int16 >= 0);

		if ((ICPU.Registers.AL ^ Work8) & (ICPU.Registers.AL ^ (uint8_t) Int16) & 0x80)
			SetOverflow();
		else
			ClearOverflow();

		ICPU.Registers.AL = (uint8_t) Int16;
	}

	SetZN8(ICPU.Registers.AL);
}

static inline void STA16(uint32_t OpAddress, wrap_t w)
{
	SetWord(ICPU.Registers.A.W, OpAddress, w, WRITE_01);
	CPU.OpenBus = ICPU.Registers.AH;
}

static inline void STA8(uint32_t OpAddress)
{
	SetByte(ICPU.Registers.AL, OpAddress);
	CPU.OpenBus = ICPU.Registers.AL;
}

static inline void STX16(uint32_t OpAddress, wrap_t w)
{
	SetWord(ICPU.Registers.X.W, OpAddress, w, WRITE_01);
	CPU.OpenBus = ICPU.Registers.XH;
}

static inline void STX8(uint32_t OpAddress)
{
	SetByte(ICPU.Registers.XL, OpAddress);
	CPU.OpenBus = ICPU.Registers.XL;
}

static inline void STY16(uint32_t OpAddress, wrap_t w)
{
	SetWord(ICPU.Registers.Y.W, OpAddress, w, WRITE_01);
	CPU.OpenBus = ICPU.Registers.YH;
}

static inline void STY8(uint32_t OpAddress)
{
	SetByte(ICPU.Registers.YL, OpAddress);
	CPU.OpenBus = ICPU.Registers.YL;
}

static inline void STZ16(uint32_t OpAddress, wrap_t w)
{
	SetWord(0, OpAddress, w, WRITE_01);
	CPU.OpenBus = 0;
}

static inline void STZ8(uint32_t OpAddress)
{
	SetByte(0, OpAddress);
	CPU.OpenBus = 0;
}

static inline void TSB16(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Zero = (bool) (Work16 & ICPU.Registers.A.W);
	Work16 |= ICPU.Registers.A.W;
	AddCycles(Timings.OneCycle);
	SetWord(Work16, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work16 & 0xff;
}

static inline void TSB8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Zero = (bool) (Work8 & ICPU.Registers.AL);
	Work8 |= ICPU.Registers.AL;
	AddCycles(Timings.OneCycle);
	SetByte(Work8, OpAddress);
	CPU.OpenBus = Work8;
}

static inline void TRB16(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = GetWord(OpAddress, w);
	ICPU.Zero = (bool) (Work16 & ICPU.Registers.A.W);
	Work16 &= ~ICPU.Registers.A.W;
	AddCycles(Timings.OneCycle);
	SetWord(Work16, OpAddress, w, WRITE_10);
	CPU.OpenBus = Work16 & 0xff;
}

static inline void TRB8(uint32_t OpAddress)
{
	uint8_t Work8 = GetByte(OpAddress);
	ICPU.Zero = Work8 & ICPU.Registers.AL;
	Work8 &= ~ICPU.Registers.AL;
	AddCycles(Timings.OneCycle);
	SetByte(Work8, OpAddress);
	CPU.OpenBus = Work8;
}
#endif
