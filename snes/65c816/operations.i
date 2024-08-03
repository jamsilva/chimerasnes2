static inline void NAMED(PushB)(uint8_t b)
{
	NAMED(SetByte)(b, NAME.Registers.S.W--);
}

static inline void NAMED(PushBE)(uint8_t b)
{
	NAMED(SetByte)(b, NAME.Registers.S.W);
	NAME.Registers.SL--;
}

static inline void NAMED(PushW)(uint16_t w)
{
	NAMED(SetWord)(w, NAME.Registers.S.W - 1, WRAP_BANK, WRITE_10);
	NAME.Registers.S.W -= 2;
}

static inline void NAMED(PushWE)(uint16_t w)
{
	NAME.Registers.SL--;
	NAMED(SetWord)(w, NAME.Registers.S.W, WRAP_PAGE, WRITE_10);
	NAME.Registers.SL--;
}

static inline uint8_t NAMED(PullB)(void)
{
	return NAMED(GetByte)(++NAME.Registers.S.W);
}

static inline uint8_t NAMED(PullBE)(void)
{
	NAME.Registers.SL++;
	return NAMED(GetByte)(NAME.Registers.S.W);
}

static inline uint16_t NAMED(PullW)(void)
{
	uint16_t w = NAMED(GetWord)(NAME.Registers.S.W + 1, WRAP_BANK);
	NAME.Registers.S.W += 2;
	return w;
}

static inline uint16_t NAMED(PullWE)(void)
{
	NAME.Registers.SL++;
	uint16_t w = NAMED(GetWord)(NAME.Registers.S.W, WRAP_PAGE);
	NAME.Registers.SL++;
	return w;
}

static inline void NAMED(SetZN16)(uint16_t Work16)
{
	NAME.Zero = !!Work16;
	NAME.Negative = (uint8_t) (Work16 >> 8);
}

static inline void NAMED(SetZN8)(uint8_t Work8)
{
	NAME.Zero = !!Work8;
	NAME.Negative = Work8;
}

static inline void NAMED(ADC16)(uint16_t Work16)
{
	if (NAMED(CheckDecimal)())
	{
		uint32_t carry = NAMED(CheckCarry)();
		uint32_t result = (NAME.Registers.A.W & 0x000f) + (Work16 & 0x000f) + carry;

		if (result > 0x0009)
			result += 0x0006;

		carry = (result > 0x000f);
		result = (NAME.Registers.A.W & 0x00f0) + (Work16 & 0x00f0) + (result & 0x000f) + (carry << 4);

		if (result > 0x009f)
			result += 0x0060;

		carry = (result > 0x00ff);
		result = (NAME.Registers.A.W & 0x0f00) + (Work16 & 0x0f00) + (result & 0x00ff) + (carry << 8);

		if (result > 0x09ff)
			result += 0x0600;

		carry = (result > 0x0fff);
		result = (NAME.Registers.A.W & 0xf000) + (Work16 & 0xf000) + (result & 0x0fff) + (carry << 12);

		if ((NAME.Registers.A.W & 0x8000) == (Work16 & 0x8000) && (NAME.Registers.A.W & 0x8000) != (result & 0x8000))
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		if (result > 0x9fff)
			result += 0x6000;

		if (result > 0xffff)
			NAMED(SetCarry)();
		else
			NAMED(ClearCarry)();

		NAME.Registers.A.W = result & 0xffff;
	}
	else
	{
		uint32_t Ans32 = NAME.Registers.A.W + Work16 + NAMED(CheckCarry)();
		NAME.Carry = (Ans32 > 0xffff);

		if (~(NAME.Registers.A.W ^ Work16) & (Work16 ^ (uint16_t) Ans32) & 0x8000)
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		NAME.Registers.A.W = (uint16_t) Ans32;
	}

	NAMED(SetZN16)(NAME.Registers.A.W);
}

static inline void NAMED(ADC8)(uint8_t Work8)
{
	if (NAMED(CheckDecimal)())
	{
		uint16_t carry = NAMED(CheckCarry)();
		uint16_t result = (NAME.Registers.AL & 0x0f) + (Work8 & 0x0f) + carry;

		if (result > 0x09)
			result += 0x06;

		carry = (result > 0x0f);
		result = (NAME.Registers.AL & 0xf0) + (Work8 & 0xf0) + (result & 0x0f) + (carry << 4);

		if ((NAME.Registers.AL & 0x80) == (Work8 & 0x80) && (NAME.Registers.AL & 0x80) != (result & 0x80))
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		if (result > 0x9f)
			result += 0x60;

		if (result > 0xff)
			NAMED(SetCarry)();
		else
			NAMED(ClearCarry)();

		NAME.Registers.AL = result & 0xff;
	}
	else
	{
		uint16_t Ans16 = NAME.Registers.AL + Work8 + NAMED(CheckCarry)();
		NAME.Carry = (Ans16 > 0xff);

		if (~(NAME.Registers.AL ^ Work8) & (Work8 ^ (uint8_t) Ans16) & 0x80)
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		NAME.Registers.AL = (uint8_t) Ans16;
	}

	NAMED(SetZN8)(NAME.Registers.AL);
}

static inline void NAMED(AND16)(uint16_t Work16)
{
	NAME.Registers.A.W &= Work16;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static inline void NAMED(AND8)(uint8_t Work8)
{
	NAME.Registers.AL &= Work8;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static inline void NAMED(ASL16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = NAMED(GetWord)(OpAddress, w);
	NAME.Carry = !!(Work16 & 0x8000);
	Work16 <<= 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	NAMED(SetZN16)(Work16);
}

static inline void NAMED(ASL8)(uint32_t OpAddress)
{
	uint8_t Work8 = NAMED(GetByte)(OpAddress);
	NAME.Carry = !!(Work8 & 0x80);
	Work8 <<= 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	NAMED(SetZN8)(Work8);
}

static inline void NAMED(BIT16)(uint16_t Work16)
{
	NAME.Overflow = !!(Work16 & 0x4000);
	NAME.Negative = (uint8_t) (Work16 >> 8);
	NAME.Zero = !!(Work16 & NAME.Registers.A.W);
}

static inline void NAMED(BIT8)(uint8_t Work8)
{
	NAME.Overflow = !!(Work8 & 0x40);
	NAME.Negative = Work8;
	NAME.Zero = Work8 & NAME.Registers.AL;
}

static inline void NAMED(CMP16)(uint16_t val)
{
	int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) val;
	NAME.Carry = (Int32 >= 0);
	NAMED(SetZN16)((uint16_t) Int32);
}

static inline void NAMED(CMP8)(uint8_t val)
{
	int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) val;
	NAME.Carry = (Int16 >= 0);
	NAMED(SetZN8)((uint8_t) Int16);
}

static inline void NAMED(CPX16)(uint16_t val)
{
	int32_t Int32 = (int32_t) NAME.Registers.X.W - (int32_t) val;
	NAME.Carry = (Int32 >= 0);
	NAMED(SetZN16)((uint16_t) Int32);
}

static inline void NAMED(CPX8)(uint8_t val)
{
	int16_t Int16 = (int16_t) NAME.Registers.XL - (int16_t) val;
	NAME.Carry = (Int16 >= 0);
	NAMED(SetZN8)((uint8_t) Int16);
}

static inline void NAMED(CPY16)(uint16_t val)
{
	int32_t Int32 = (int32_t) NAME.Registers.Y.W - (int32_t) val;
	NAME.Carry = (Int32 >= 0);
	NAMED(SetZN16)((uint16_t) Int32);
}

static inline void NAMED(CPY8)(uint8_t val)
{
	int16_t Int16 = (int16_t) NAME.Registers.YL - (int16_t) val;
	NAME.Carry = (Int16 >= 0);
	NAMED(SetZN8)((uint8_t) Int16);
}

static inline void NAMED(DEC16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16;
	NAMED(ResetWait)();
	Work16 = NAMED(GetWord)(OpAddress, w) - 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	NAMED(SetZN16)(Work16);
}

static inline void NAMED(DEC8)(uint32_t OpAddress)
{
	uint8_t Work8;
	NAMED(ResetWait)();
	Work8 = NAMED(GetByte)(OpAddress) - 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	NAMED(SetZN8)(Work8);
}

static inline void NAMED(EOR16)(uint16_t val)
{
	NAME.Registers.A.W ^= val;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static inline void NAMED(EOR8)(uint8_t val)
{
	NAME.Registers.AL ^= val;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static inline void NAMED(INC16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16;
	NAMED(ResetWait)();
	Work16 = NAMED(GetWord)(OpAddress, w) + 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	NAMED(SetZN16)(Work16);
}

static inline void NAMED(INC8)(uint32_t OpAddress)
{
	uint8_t Work8;
	NAMED(ResetWait)();
	Work8 = NAMED(GetByte)(OpAddress) + 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	NAMED(SetZN8)(Work8);
}

static inline void NAMED(LDA16)(uint16_t val)
{
	NAME.Registers.A.W = val;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static inline void NAMED(LDA8)(uint8_t val)
{
	NAME.Registers.AL = val;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static inline void NAMED(LDX16)(uint16_t val)
{
	NAME.Registers.X.W = val;
	NAMED(SetZN16)(NAME.Registers.X.W);
}

static inline void NAMED(LDX8)(uint8_t val)
{
	NAME.Registers.XL = val;
	NAMED(SetZN8)(NAME.Registers.XL);
}

static inline void NAMED(LDY16)(uint16_t val)
{
	NAME.Registers.Y.W = val;
	NAMED(SetZN16)(NAME.Registers.Y.W);
}

static inline void NAMED(LDY8)(uint8_t val)
{
	NAME.Registers.YL = val;
	NAMED(SetZN8)(NAME.Registers.YL);
}

static inline void NAMED(LSR16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = NAMED(GetWord)(OpAddress, w);
	NAME.Carry = Work16 & 1;
	Work16 >>= 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
	NAMED(SetZN16)(Work16);
}

static inline void NAMED(LSR8)(uint32_t OpAddress)
{
	uint8_t Work8 = NAMED(GetByte)(OpAddress);
	NAME.Carry = Work8 & 1;
	Work8 >>= 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
	NAMED(SetZN8)(Work8);
}

static inline void NAMED(ORA16)(uint16_t val)
{
	NAME.Registers.A.W |= val;
	NAMED(SetZN16)(NAME.Registers.A.W);
}

static inline void NAMED(ORA8)(uint8_t val)
{
	NAME.Registers.AL |= val;
	NAMED(SetZN8)(NAME.Registers.AL);
}

static inline void NAMED(ROL16)(uint32_t OpAddress, wrap_t w)
{
	uint32_t Work32 = ((uint32_t) (NAMED(GetWord)(OpAddress, w)) << 1) | (uint32_t) (NAMED(CheckCarry)());
	NAME.Carry = (Work32 > 0xffff);
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)((uint16_t) Work32, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work32 & 0xff;
	NAMED(SetZN16)((uint16_t) Work32);
}

static inline void NAMED(ROL8)(uint32_t OpAddress)
{
	uint16_t Work16 = ((uint16_t) (NAMED(GetByte)(OpAddress)) << 1) | (uint16_t) (NAMED(CheckCarry)());
	NAME.Carry = (Work16 > 0xff);
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)((uint8_t) Work16, OpAddress);
	NAME.OpenBus = Work16 & 0xff;
	NAMED(SetZN8)((uint8_t) Work16);
}

static inline void NAMED(ROR16)(uint32_t OpAddress, wrap_t w)
{
	uint32_t Work32 = (uint32_t) (NAMED(GetWord)(OpAddress, w)) | ((uint32_t) (NAMED(CheckCarry)()) << 16);
	NAME.Carry = Work32 & 1;
	Work32 >>= 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)((uint16_t) Work32, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work32 & 0xff;
	NAMED(SetZN16)((uint16_t) Work32);
}

static inline void NAMED(ROR8)(uint32_t OpAddress)
{
	uint16_t Work16 = (uint16_t) (NAMED(GetByte)(OpAddress)) | ((uint16_t) (NAMED(CheckCarry)()) << 8);
	NAME.Carry = !!(Work16 & 1);
	Work16 >>= 1;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)((uint8_t) Work16, OpAddress);
	NAME.OpenBus = Work16 & 0xff;
	NAMED(SetZN8)((uint8_t) Work16);
}

static inline void NAMED(SBC16)(uint16_t Work16)
{
	if (NAMED(CheckDecimal)())
	{
		int32_t carry = NAMED(CheckCarry)();
		int32_t result;
		Work16 ^= 0xffff;
		result = (NAME.Registers.A.W & 0x000f) + (Work16 & 0x000f) + carry;

		if (result < 0x0010)
			result -= 0x0006;

		carry = (result > 0x000f);
		result = (NAME.Registers.A.W & 0x00f0) + (Work16 & 0x00f0) + (result & 0x000f) + (carry << 4);

		if (result < 0x0100)
			result -= 0x0060;

		carry = (result > 0x00ff);
		result = (NAME.Registers.A.W & 0x0f00) + (Work16 & 0x0f00) + (result & 0x00ff) + (carry << 8);

		if (result < 0x1000)
			result -= 0x0600;

		carry = (result > 0x0fff);
		result = (NAME.Registers.A.W & 0xf000) + (Work16 & 0xf000) + (result & 0x0fff) + (carry << 12);

		if (!((NAME.Registers.A.W ^ Work16) & 0x8000) && ((NAME.Registers.A.W ^ result) & 0x8000))
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		if (result < 0x10000)
			result -= 0x6000;

		if (result > 0xffff)
			NAMED(SetCarry)();
		else
			NAMED(ClearCarry)();

		NAME.Registers.A.W = result & 0xffff;
	}
	else
	{
		int32_t Int32 = (int32_t) NAME.Registers.A.W - (int32_t) Work16 + (int32_t) NAMED(CheckCarry)() - 1;
		NAME.Carry = (Int32 >= 0);

		if ((NAME.Registers.A.W ^ Work16) & (NAME.Registers.A.W ^ (uint16_t) Int32) & 0x8000)
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		NAME.Registers.A.W = (uint16_t) Int32;
	}

	NAMED(SetZN16)(NAME.Registers.A.W);
}

static inline void NAMED(SBC8)(uint8_t Work8)
{
	if (NAMED(CheckDecimal)())
	{
		int16_t carry = NAMED(CheckCarry)();
		int16_t result;
		Work8 ^= 0xff;
		result = (NAME.Registers.AL & 0x0f) + (Work8 & 0x0f) + carry;

		if (result < 0x10)
			result -= 0x06;

		carry = (result > 0x0f);
		result = (NAME.Registers.AL & 0xf0) + (Work8 & 0xf0) + (result & 0x0f) + (carry << 4);

		if ((NAME.Registers.AL & 0x80) == (Work8 & 0x80) && (NAME.Registers.AL & 0x80) != (result & 0x80))
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		if (result < 0x100)
			result -= 0x60;

		if (result > 0xff)
			NAMED(SetCarry)();
		else
			NAMED(ClearCarry)();

		NAME.Registers.AL = result & 0xff;
	}
	else
	{
		int16_t Int16 = (int16_t) NAME.Registers.AL - (int16_t) Work8 + (int16_t) NAMED(CheckCarry)() - 1;
		NAME.Carry = (Int16 >= 0);

		if ((NAME.Registers.AL ^ Work8) & (NAME.Registers.AL ^ (uint8_t) Int16) & 0x80)
			NAMED(SetOverflow)();
		else
			NAMED(ClearOverflow)();

		NAME.Registers.AL = (uint8_t) Int16;
	}

	NAMED(SetZN8)(NAME.Registers.AL);
}

static inline void NAMED(STA16)(uint32_t OpAddress, wrap_t w)
{
	NAMED(SetWord)(NAME.Registers.A.W, OpAddress, w, WRITE_01);
	NAME.OpenBus = NAME.Registers.AH;
}

static inline void NAMED(STA8)(uint32_t OpAddress)
{
	NAMED(SetByte)(NAME.Registers.AL, OpAddress);
	NAME.OpenBus = NAME.Registers.AL;
}

static inline void NAMED(STX16)(uint32_t OpAddress, wrap_t w)
{
	NAMED(SetWord)(NAME.Registers.X.W, OpAddress, w, WRITE_01);
	NAME.OpenBus = NAME.Registers.XH;
}

static inline void NAMED(STX8)(uint32_t OpAddress)
{
	NAMED(SetByte)(NAME.Registers.XL, OpAddress);
	NAME.OpenBus = NAME.Registers.XL;
}

static inline void NAMED(STY16)(uint32_t OpAddress, wrap_t w)
{
	NAMED(SetWord)(NAME.Registers.Y.W, OpAddress, w, WRITE_01);
	NAME.OpenBus = NAME.Registers.YH;
}

static inline void NAMED(STY8)(uint32_t OpAddress)
{
	NAMED(SetByte)(NAME.Registers.YL, OpAddress);
	NAME.OpenBus = NAME.Registers.YL;
}

static inline void NAMED(STZ16)(uint32_t OpAddress, wrap_t w)
{
	NAMED(SetWord)(0, OpAddress, w, WRITE_01);
	NAME.OpenBus = 0;
}

static inline void NAMED(STZ8)(uint32_t OpAddress)
{
	NAMED(SetByte)(0, OpAddress);
	NAME.OpenBus = 0;
}

static inline void NAMED(TSB16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = NAMED(GetWord)(OpAddress, w);
	NAME.Zero = !!(Work16 & NAME.Registers.A.W);
	Work16 |= NAME.Registers.A.W;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
}

static inline void NAMED(TSB8)(uint32_t OpAddress)
{
	uint8_t Work8 = NAMED(GetByte)(OpAddress);
	NAME.Zero = !!(Work8 & NAME.Registers.AL);
	Work8 |= NAME.Registers.AL;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
}

static inline void NAMED(TRB16)(uint32_t OpAddress, wrap_t w)
{
	uint16_t Work16 = NAMED(GetWord)(OpAddress, w);
	NAME.Zero = !!(Work16 & NAME.Registers.A.W);
	Work16 &= ~NAME.Registers.A.W;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetWord)(Work16, OpAddress, w, WRITE_10);
	NAME.OpenBus = Work16 & 0xff;
}

static inline void NAMED(TRB8)(uint32_t OpAddress)
{
	uint8_t Work8 = NAMED(GetByte)(OpAddress);
	NAME.Zero = Work8 & NAME.Registers.AL;
	Work8 &= ~NAME.Registers.AL;
	NAMED(AddCycles)(Timings.OneCycle);
	NAMED(SetByte)(Work8, OpAddress);
	NAME.OpenBus = Work8;
}
