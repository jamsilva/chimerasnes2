static inline void PRE(PushB)(uint8_t b)
{
	PRE(SetByte)(b, NAME.Registers.S.W--);
}

static inline void PRE(PushBE)(uint8_t b)
{
	PRE(SetByte)(b, NAME.Registers.S.W);
	NAME.Registers.SL--;
}

static inline void PRE(PushW)(uint16_t w)
{
	PRE(SetWord)(w, NAME.Registers.S.W - 1, WRAP_BANK, WRITE_10);
	NAME.Registers.S.W -= 2;
}

static inline void PRE(PushWE)(uint16_t w)
{
	NAME.Registers.SL--;
	PRE(SetWord)(w, NAME.Registers.S.W, WRAP_PAGE, WRITE_10);
	NAME.Registers.SL--;
}

static inline uint8_t PRE(PullB)()
{
	return PRE(GetByte)(++NAME.Registers.S.W);
}

static inline uint8_t PRE(PullBE)()
{
	NAME.Registers.SL++;
	return PRE(GetByte)(NAME.Registers.S.W);
}

static inline uint16_t PRE(PullW)()
{
	uint16_t w = PRE(GetWord)(NAME.Registers.S.W + 1, WRAP_BANK);
	NAME.Registers.S.W += 2;
	return w;
}

static inline uint16_t PRE(PullWE)()
{
	NAME.Registers.SL++;
	uint16_t w = PRE(GetWord)(NAME.Registers.S.W, WRAP_PAGE);
	NAME.Registers.SL++;
	return w;
}

static inline void PRE(SetZN16)(uint16_t Work16)
{
	NAME.Zero = (bool) Work16;
	NAME.Negative = (uint8_t) (Work16 >> 8);
}

static inline void PRE(SetZN8)(uint8_t Work8)
{
	NAME.Zero = (bool) Work8;
	NAME.Negative = Work8;
}

static inline void PRE(ADC16)(uint16_t Work16)
{
	if (PRE(CheckDecimal)())
	{
		uint16_t A1 = NAME.Registers.A.W & 0x000F;
		uint16_t A2 = NAME.Registers.A.W & 0x00F0;
		uint16_t A3 = NAME.Registers.A.W & 0x0F00;
		uint32_t A4 = NAME.Registers.A.W & 0xF000;
		uint16_t W1 = Work16 & 0x000F;
		uint16_t W2 = Work16 & 0x00F0;
		uint16_t W3 = Work16 & 0x0F00;
		uint16_t W4 = Work16 & 0xF000;
		A1 += W1 + PRE(CheckCarry)();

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
			PRE(SetCarry)();
		}
		else
			PRE(ClearCarry)();

		uint16_t Ans16 = A4 | A3 | A2 | A1;

		if (~(NAME.Registers.A.W ^ Work16) & (Work16 ^ Ans16) & 0x8000)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.A.W = Ans16;
	}
	else
	{
		uint32_t Ans32 = NAME.Registers.A.W + Work16 + PRE(CheckCarry)();
		NAME.Carry = (Ans32 > 0xffff);

		if (~(NAME.Registers.A.W ^ Work16) & (Work16 ^ (uint16_t) Ans32) & 0x8000)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.A.W = (uint16_t) Ans32;
	}

	PRE(SetZN16)(NAME.Registers.A.W);
}

static inline void PRE(ADC8)(uint8_t Work8)
{
	if (PRE(CheckDecimal)())
	{
		uint8_t A1 = NAME.Registers.A.W & 0x0F;
		uint16_t A2 = NAME.Registers.A.W & 0xF0;
		uint8_t W1 = Work8 & 0x0F;
		uint8_t W2 = Work8 & 0xF0;
		A1 += W1 + PRE(CheckCarry)();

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
			PRE(SetCarry)();
		}
		else
			PRE(ClearCarry)();

		uint8_t Ans8 = A2 | A1;

		if (~(NAME.Registers.AL ^ Work8) & (Work8 ^ Ans8) & 0x80)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.AL = Ans8;
	}
	else
	{
		uint16_t Ans16 = NAME.Registers.AL + Work8 + PRE(CheckCarry)();
		NAME.Carry = (Ans16 > 0xff);

		if (~(NAME.Registers.AL ^ Work8) & (Work8 ^ (uint8_t) Ans16) & 0x80)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.AL = (uint8_t) Ans16;
	}

	PRE(SetZN8)(NAME.Registers.AL);
}

static inline void PRE(AND16)(uint16_t Work16)
{
	NAME.Registers.A.W &= Work16;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static inline void PRE(AND8)(uint8_t Work8)
{
	NAME.Registers.AL &= Work8;
	PRE(SetZN8)(NAME.Registers.AL);
}

static inline void PRE(ASL16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = PRE(GetWord)(OpAddress, w);
	NAME.Carry = (bool) (Work16 & 0x8000);
	Work16 <<= 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	PRE(SetZN16)(Work16);
}

static inline void PRE(ASL8)(uint32_t OpAddress)
{
	uint8_t Work8 = PRE(GetByte)(OpAddress);
	NAME.Carry = (bool) (Work8 & 0x80);
	Work8 <<= 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	PRE(SetZN8)(Work8);
}

static inline void PRE(BIT16)(uint16_t Work16)
{
	NAME.Overflow = (bool) (Work16 & 0x4000);
	NAME.Negative = (uint8_t) (Work16 >> 8);
	NAME.Zero = (bool) (Work16 & NAME.Registers.A.W);
}

static inline void PRE(BIT8)(uint8_t Work8)
{
	NAME.Overflow = (bool) (Work8 & 0x40);
	NAME.Negative = Work8;
	NAME.Zero = Work8 & NAME.Registers.AL;
}

static inline void PRE(CMP16)(uint16_t val)
{
	int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) val;
	NAME.Carry = (Int32 >= 0);
	PRE(SetZN16)((uint16_t) Int32);
}

static inline void PRE(CMP8)(uint8_t val)
{
	int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) val;
	NAME.Carry = (Int16 >= 0);
	PRE(SetZN8)((uint8_t) Int16);
}

static inline void PRE(CPX16)(uint16_t val)
{
	int32_t Int32 = (int32_t) NAME.Registers.X.W - (int32_t) val;
	NAME.Carry = (Int32 >= 0);
	PRE(SetZN16)((uint16_t) Int32);
}

static inline void PRE(CPX8)(uint8_t val)
{
	int16_t Int16 = (int16_t) NAME.Registers.XL - (int16_t) val;
	NAME.Carry = (Int16 >= 0);
	PRE(SetZN8)((uint8_t) Int16);
}

static inline void PRE(CPY16)(uint16_t val)
{
	int32_t Int32 = (int32_t) NAME.Registers.Y.W - (int32_t) val;
	NAME.Carry = (Int32 >= 0);
	PRE(SetZN16)((uint16_t) Int32);
}

static inline void PRE(CPY8)(uint8_t val)
{
	int16_t Int16 = (int16_t) NAME.Registers.YL - (int16_t) val;
	NAME.Carry = (Int16 >= 0);
	PRE(SetZN8)((uint8_t) Int16);
}

static inline void PRE(DEC16)(uint32_t OpAddress, wrap_t w)
{
	PRE(ResetWait)();
	uint16_t Work16 = PRE(GetWord)(OpAddress, w) - 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	PRE(SetZN16)(Work16);
}

static inline void PRE(DEC8)(uint32_t OpAddress)
{
	PRE(ResetWait)();
	uint8_t Work8 = PRE(GetByte)(OpAddress) - 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	PRE(SetZN8)(Work8);
}

static inline void PRE(EOR16)(uint16_t val)
{
	NAME.Registers.A.W ^= val;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static inline void PRE(EOR8)(uint8_t val)
{
	NAME.Registers.AL ^= val;
	PRE(SetZN8)(NAME.Registers.AL);
}

static inline void PRE(INC16)(uint32_t OpAddress, wrap_t w)
{
	PRE(ResetWait)();
	uint16_t Work16 = PRE(GetWord)(OpAddress, w) + 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	PRE(SetZN16)(Work16);
}

static inline void PRE(INC8)(uint32_t OpAddress)
{
	PRE(ResetWait)();
	uint8_t Work8 = PRE(GetByte)(OpAddress) + 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	PRE(SetZN8)(Work8);
}

static inline void PRE(LDA16)(uint16_t val)
{
	NAME.Registers.A.W = val;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static inline void PRE(LDA8)(uint8_t val)
{
	NAME.Registers.AL = val;
	PRE(SetZN8)(NAME.Registers.AL);
}

static inline void PRE(LDX16)(uint16_t val)
{
	NAME.Registers.X.W = val;
	PRE(SetZN16)(NAME.Registers.X.W);
}

static inline void PRE(LDX8)(uint8_t val)
{
	NAME.Registers.XL = val;
	PRE(SetZN8)(NAME.Registers.XL);
}

static inline void PRE(LDY16)(uint16_t val)
{
	NAME.Registers.Y.W = val;
	PRE(SetZN16)(NAME.Registers.Y.W);
}

static inline void PRE(LDY8)(uint8_t val)
{
	NAME.Registers.YL = val;
	PRE(SetZN8)(NAME.Registers.YL);
}

static inline void PRE(LSR16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = PRE(GetWord)(OpAddress, w);
	NAME.Carry = Work16 & 1;
	Work16 >>= 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	PRE(SetZN16)(Work16);
}

static inline void PRE(LSR8)(uint32_t OpAddress)
{
	uint8_t Work8 = PRE(GetByte)(OpAddress);
	NAME.Carry = Work8 & 1;
	Work8 >>= 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	PRE(SetZN8)(Work8);
}

static inline void PRE(ORA16)(uint16_t val)
{
	NAME.Registers.A.W |= val;
	PRE(SetZN16)(NAME.Registers.A.W);
}

static inline void PRE(ORA8)(uint8_t val)
{
	NAME.Registers.AL |= val;
	PRE(SetZN8)(NAME.Registers.AL);
}

static inline void PRE(ROL16)(uint32_t OpAddress, wrap_t w)
{
	uint32_t Work32 = (((uint32_t) PRE(GetWord)(OpAddress, w)) << 1) | PRE(CheckCarry)();
	NAME.Carry = (Work32 > 0xffff);
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)((uint16_t) Work32, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work32 & 0xff;
	PRE(SetZN16)((uint16_t) Work32);
}

static inline void PRE(ROL8)(uint32_t OpAddress)
{
	uint16_t Work16 = (((uint16_t) PRE(GetByte)(OpAddress)) << 1) | PRE(CheckCarry)();
	NAME.Carry = (Work16 > 0xff);
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)((uint8_t) Work16, OpAddress);
	NAME.OpenBus = Work16 & 0xff;
	PRE(SetZN8)((uint8_t) Work16);
}

static inline void PRE(ROR16)(uint32_t OpAddress, wrap_t w)
{
	uint32_t Work32 = ((uint32_t) PRE(GetWord)(OpAddress, w)) | (((uint32_t) PRE(CheckCarry)()) << 16);
	NAME.Carry = Work32 & 1;
	Work32 >>= 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)((uint16_t) Work32, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work32 & 0xff;
	PRE(SetZN16)((uint16_t) Work32);
}

static inline void PRE(ROR8)(uint32_t OpAddress)
{
	uint16_t Work16 = ((uint16_t) PRE(GetByte)(OpAddress)) | (((uint16_t) PRE(CheckCarry)()) << 8);
	NAME.Carry = (bool) (Work16 & 1);
	Work16 >>= 1;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)((uint8_t) Work16, OpAddress);
	NAME.OpenBus = Work16 & 0xff;
	PRE(SetZN8)((uint8_t) Work16);
}

static inline void PRE(SBC16)(uint16_t Work16)
{
	if (PRE(CheckDecimal)())
	{
		uint16_t A1 = NAME.Registers.A.W & 0x000F;
		uint16_t A2 = NAME.Registers.A.W & 0x00F0;
		uint16_t A3 = NAME.Registers.A.W & 0x0F00;
		uint32_t A4 = NAME.Registers.A.W & 0xF000;
		uint16_t W1 = Work16 & 0x000F;
		uint16_t W2 = Work16 & 0x00F0;
		uint16_t W3 = Work16 & 0x0F00;
		uint16_t W4 = Work16 & 0xF000;
		A1 -= W1 + !PRE(CheckCarry)();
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
			PRE(ClearCarry)();
		}
		else
			PRE(SetCarry)();

		uint16_t Ans16 = A4 | A3 | A2 | A1;

		if ((NAME.Registers.A.W ^ Work16) & (NAME.Registers.A.W ^ Ans16) & 0x8000)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.A.W = Ans16;
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) Work16 + (int32_t) PRE(CheckCarry)() - 1;
		NAME.Carry = (Int32 >= 0);

		if ((NAME.Registers.A.W ^ Work16) & (NAME.Registers.A.W ^ (uint16_t) Int32) & 0x8000)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.A.W = (uint16_t) Int32;
	}

	PRE(SetZN16)(NAME.Registers.A.W);
}

static inline void PRE(SBC8)(uint8_t Work8)
{
	if (PRE(CheckDecimal)())
	{
		uint8_t A1 = NAME.Registers.A.W & 0x0F;
		uint16_t A2 = NAME.Registers.A.W & 0xF0;
		uint8_t W1 = Work8 & 0x0F;
		uint8_t W2 = Work8 & 0xF0;
		A1 -= W1 + !PRE(CheckCarry)();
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
			PRE(ClearCarry)();
		}
		else
			PRE(SetCarry)();

		uint8_t Ans8 = A2 | A1;

		if ((NAME.Registers.AL ^ Work8) & (NAME.Registers.AL ^ Ans8) & 0x80)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.AL = Ans8;
	}
	else
	{
		int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) Work8 + (int16_t) PRE(CheckCarry)() - 1;
		NAME.Carry = (Int16 >= 0);

		if ((NAME.Registers.AL ^ Work8) & (NAME.Registers.AL ^ (uint8_t) Int16) & 0x80)
			PRE(SetOverflow)();
		else
			PRE(ClearOverflow)();

		NAME.Registers.AL = (uint8_t) Int16;
	}

	PRE(SetZN8)(NAME.Registers.AL);
}

static inline void PRE(STA16)(uint32_t OpAddress, wrap_t w)
{
	PRE(SetWord)(NAME.Registers.A.W, OpAddress, w, WRITE_01);
	NAME.OpenBus = NAME.Registers.AH;
}

static inline void PRE(STA8)(uint32_t OpAddress)
{
	PRE(SetByte)(NAME.Registers.AL, OpAddress);
	NAME.OpenBus = NAME.Registers.AL;
}

static inline void PRE(STX16)(uint32_t OpAddress, wrap_t w)
{
	PRE(SetWord)(NAME.Registers.X.W, OpAddress, w, WRITE_01);
	NAME.OpenBus = NAME.Registers.XH;
}

static inline void PRE(STX8)(uint32_t OpAddress)
{
	PRE(SetByte)(NAME.Registers.XL, OpAddress);
	NAME.OpenBus = NAME.Registers.XL;
}

static inline void PRE(STY16)(uint32_t OpAddress, wrap_t w)
{
	PRE(SetWord)(NAME.Registers.Y.W, OpAddress, w, WRITE_01);
	NAME.OpenBus = NAME.Registers.YH;
}

static inline void PRE(STY8)(uint32_t OpAddress)
{
	PRE(SetByte)(NAME.Registers.YL, OpAddress);
	NAME.OpenBus = NAME.Registers.YL;
}

static inline void PRE(STZ16)(uint32_t OpAddress, wrap_t w)
{
	PRE(SetWord)(0, OpAddress, w, WRITE_01);
	NAME.OpenBus = 0;
}

static inline void PRE(STZ8)(uint32_t OpAddress)
{
	PRE(SetByte)(0, OpAddress);
	NAME.OpenBus = 0;
}

static inline void PRE(TSB16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = PRE(GetWord)(OpAddress, w);
	NAME.Zero = (bool) (Work16 & NAME.Registers.A.W);
	Work16 |= NAME.Registers.A.W;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
}

static inline void PRE(TSB8)(uint32_t OpAddress)
{
	uint8_t Work8 = PRE(GetByte)(OpAddress);
	NAME.Zero = (bool) (Work8 & NAME.Registers.AL);
	Work8 |= NAME.Registers.AL;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
}

static inline void PRE(TRB16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = PRE(GetWord)(OpAddress, w);
	NAME.Zero = (bool) (Work16 & NAME.Registers.A.W);
	Work16 &= ~NAME.Registers.A.W;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
}

static inline void PRE(TRB8)(uint32_t OpAddress)
{
	uint8_t Work8 = PRE(GetByte)(OpAddress);
	NAME.Zero = Work8 & NAME.Registers.AL;
	Work8 &= ~NAME.Registers.AL;
	PRE(AddCycles)(Timings.OneCycle);
	PRE(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
}
