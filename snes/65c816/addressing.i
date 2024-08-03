static inline uint8_t NAMED(Immediate8Slow)(AccessMode a)
{
	uint8_t val = NAMED(GetByte)(NAME.Registers.PBPC);

	if (a & READ)
		NAME.OpenBus = val;

	NAME.Registers.PCw++;
	return val;
}

static inline uint8_t NAMED(Immediate8)(AccessMode a)
{
	uint8_t val = NAME.PCBase[NAME.Registers.PCw];

	if (a & READ)
		NAME.OpenBus = val;

	NAMED(AddCycles)(CPUExtra.MemSpeed);
	NAME.Registers.PCw++;
	return val;
}

static inline uint16_t NAMED(Immediate16Slow)(AccessMode a)
{
	uint16_t val = NAMED(GetWord)(NAME.Registers.PBPC, WRAP_BANK);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (val >> 8);

	NAME.Registers.PCw += 2;
	return val;
}

static inline uint16_t NAMED(Immediate16)(AccessMode a)
{
	uint16_t val = Read16u(NAME.PCBase + NAME.Registers.PCw);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (val >> 8);

	NAMED(AddCycles)(CPUExtra.MemSpeedX2);
	NAME.Registers.PCw += 2;
	return val;
}

static inline uint16_t NAMED(RelativeSlow)(AccessMode a) /* branch $xx */
{
	int8_t offset = (int8_t) NAMED(Immediate8Slow)(a);
	return (uint16_t) ((int16_t) NAME.Registers.PCw + offset);
}

static inline uint16_t NAMED(Relative)(AccessMode a) /* branch $xx */
{
	int8_t offset = (int8_t) NAMED(Immediate8)(a);
	return (uint16_t) ((int16_t) NAME.Registers.PCw + offset);
}

static inline uint16_t NAMED(RelativeLongSlow)(AccessMode a) /* BRL $xxxx */
{
	int16_t offset = (int16_t) NAMED(Immediate16Slow)(a);
	return (uint16_t) ((int32_t) NAME.Registers.PCw + offset);
}

static inline uint16_t NAMED(RelativeLong)(AccessMode a) /* BRL $xxxx */
{
	int16_t offset = (int16_t) NAMED(Immediate16)(a);
	return (uint16_t) ((int32_t) NAME.Registers.PCw + offset);
}

static inline uint16_t NAMED(AbsoluteIndexedIndirectSlow)(AccessMode a) /* (a,X) */
{
	uint16_t addr, addr2;

	if (a & JSR)
	{
		/* JSR (a,X) pushes the old address in the middle of loading the new.
		 * OpenBus needs to be set to account for this. */
		addr = NAMED(Immediate8Slow)(READ);

		if (a == JSR)
			NAME.OpenBus = NAME.Registers.PCl;

		addr |= NAMED(Immediate8Slow)(READ) << 8;
	}
	else
		addr = NAMED(Immediate16Slow)(READ);

	NAMED(AddCycles)(Timings.OneCycle);
	addr += NAME.Registers.X.W;
	addr2 = NAMED(GetWord)(NAME.ShiftedPB | addr, WRAP_BANK); /* Address load wraps within the bank */
	NAME.OpenBus = addr2 >> 8;
	return addr2;
}

static inline uint16_t NAMED(AbsoluteIndexedIndirect)(AccessMode a) /* (a,X) */
{
	uint16_t addr = NAMED(Immediate16Slow)(READ);
	uint16_t addr2;
	(void) a;
	NAMED(AddCycles)(Timings.OneCycle);
	addr += NAME.Registers.X.W;
	addr2 = NAMED(GetWord)(NAME.ShiftedPB | addr, WRAP_BANK); /* Address load wraps within the bank */
	NAME.OpenBus = addr2 >> 8;
	return addr2;
}

static inline uint32_t NAMED(AbsoluteIndirectLongSlow)(AccessMode a) /* [a] */
{
	uint16_t addr = NAMED(Immediate16Slow)(READ);
	uint32_t addr2 = NAMED(GetWord)(addr, WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	(void) a;
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = NAMED(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint32_t NAMED(AbsoluteIndirectLong)(AccessMode a) /* [a] */
{
	uint16_t addr = NAMED(Immediate16)(READ);
	uint32_t addr2 = NAMED(GetWord)(addr, WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	(void) a;
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = NAMED(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint16_t NAMED(AbsoluteIndirectSlow)(AccessMode a) /* (a) */
{
	uint16_t addr = NAMED(GetWord)(NAMED(Immediate16Slow)(READ), WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	(void) a;
	NAME.OpenBus = addr >> 8;
	return addr;
}

static inline uint16_t NAMED(AbsoluteIndirect)(AccessMode a) /* (a) */
{
	uint16_t addr = NAMED(GetWord)(NAMED(Immediate16)(READ), WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	(void) a;
	NAME.OpenBus = addr >> 8;
	return addr;
}

static inline uint32_t NAMED(AbsoluteSlow)(AccessMode a) /* a */
{
	return NAME.ShiftedDB | NAMED(Immediate16Slow)(a);
}

static inline uint32_t NAMED(Absolute)(AccessMode a) /* a */
{
	return NAME.ShiftedDB | NAMED(Immediate16)(a);
}

static inline uint32_t NAMED(AbsoluteLongSlow)(AccessMode a) /* l */
{
	uint32_t addr = NAMED(Immediate16Slow)(READ);

	/* JSR l pushes the old bank in the middle of loading the new.
	 * OpenBus needs to be set to account for this. */
	if (a == JSR)
		NAME.OpenBus = NAME.Registers.PB;

	addr |= NAMED(Immediate8Slow)(a) << 16;
	return addr;
}

static inline uint32_t NAMED(AbsoluteLong)(AccessMode a) /* l */
{
	uint32_t addr = Read24u(NAME.PCBase + NAME.Registers.PCw);
	NAMED(AddCycles)(CPUExtra.MemSpeedX2 + CPUExtra.MemSpeed);

	if (a & READ)
		NAME.OpenBus = addr >> 16;

	NAME.Registers.PCw += 3;
	return addr;
}

static inline uint16_t NAMED(DirectSlow)(AccessMode a) /* d */
{
	uint16_t addr = NAMED(Immediate8Slow)(a) + NAME.Registers.D.W;

	if (NAME.Registers.DL)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr;
}

static inline uint16_t NAMED(Direct)(AccessMode a) /* d */
{
	uint16_t addr = NAMED(Immediate8)(a) + NAME.Registers.D.W;

	if (NAME.Registers.DL)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr;
}

static inline uint32_t NAMED(DirectIndirectSlow)(AccessMode a) /* (d) */
{
	uint32_t addr = NAMED(GetWord)(NAMED(DirectSlow)(READ), (!NAMED(CheckEmulation)() || NAME.Registers.DL) ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return addr | NAME.ShiftedDB;
}

static inline uint32_t NAMED(DirectIndirectE0)(AccessMode a) /* (d) */
{
	uint32_t addr = NAMED(GetWord)(NAMED(Direct)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return addr | NAME.ShiftedDB;
}

static inline uint32_t NAMED(DirectIndirectE1)(AccessMode a) /* (d) */
{
	uint32_t addr = NAMED(GetWord)(NAMED(DirectSlow)(READ), NAME.Registers.DL ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return addr | NAME.ShiftedDB;
}

static inline uint32_t NAMED(DirectIndirectIndexedSlow)(AccessMode a) /* (d),Y */
{
	uint32_t addr = NAMED(DirectIndirectSlow)(a);

	if ((a & WRITE) || !NAMED(CheckIndex)() || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(DirectIndirectIndexedE0X0)(AccessMode a) /* (d),Y */
{
	uint32_t addr = NAMED(DirectIndirectE0)(a);

	if ((addr & 0xff) + NAME.Registers.YL >= 0x100) /* We should always add a cycle here but that breaks Aero the Acro-bat, using this if as a workaround */
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(DirectIndirectIndexedE0X1)(AccessMode a) /* (d),Y */
{
	uint32_t addr = NAMED(DirectIndirectE0)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(DirectIndirectIndexedE1)(AccessMode a) /* (d),Y */
{
	uint32_t addr = NAMED(DirectIndirectE1)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(DirectIndirectLongSlow)(AccessMode a) /* [d] */
{
	uint16_t addr = NAMED(DirectSlow)(READ);
	uint32_t addr2 = NAMED(GetWord)(addr, WRAP_NONE);
	(void) a;
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = NAMED(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint32_t NAMED(DirectIndirectLong)(AccessMode a) /* [d] */
{
	uint16_t addr = NAMED(Direct)(READ);
	uint32_t addr2 = NAMED(GetWord)(addr, WRAP_NONE);
	(void) a;
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = NAMED(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint32_t NAMED(DirectIndirectIndexedLongSlow)(AccessMode a) /* [d],Y */
{
	return NAMED(DirectIndirectLongSlow)(a) + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(DirectIndirectIndexedLong)(AccessMode a) /* [d],Y */
{
	return NAMED(DirectIndirectLong)(a) + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(DirectIndexedXSlow)(AccessMode a) /* d,X */
{
	pair addr;
	addr.W = NAMED(DirectSlow)(a);

	if (!NAMED(CheckEmulation)() || NAME.Registers.DL)
		addr.W += NAME.Registers.X.W;
	else
		addr.B.l += NAME.Registers.XL;

	NAMED(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint16_t NAMED(DirectIndexedXE0)(AccessMode a) /* d,X */
{
	uint16_t addr = NAMED(Direct)(a) + NAME.Registers.X.W;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t NAMED(DirectIndexedXE1)(AccessMode a) /* d,X */
{
	pair addr;

	if (NAME.Registers.DL)
		return NAMED(DirectIndexedXE0)(a);

	addr.W = NAMED(Direct)(a);
	addr.B.l += NAME.Registers.XL;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint32_t NAMED(DirectIndexedYSlow)(AccessMode a) /* d,Y */
{
	pair addr;
	addr.W = NAMED(DirectSlow)(a);

	if (!NAMED(CheckEmulation)() || NAME.Registers.DL)
		addr.W += NAME.Registers.Y.W;
	else
		addr.B.l += NAME.Registers.YL;

	NAMED(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint16_t NAMED(DirectIndexedYE0)(AccessMode a) /* d,Y */
{
	uint16_t addr = NAMED(Direct)(a) + NAME.Registers.Y.W;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t NAMED(DirectIndexedYE1)(AccessMode a) /* d,Y */
{
	pair addr;

	if (NAME.Registers.DL)
		return NAMED(DirectIndexedYE0)(a);

	addr.W = NAMED(Direct)(a);
	addr.B.l += NAME.Registers.YL;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint32_t NAMED(DirectIndexedIndirectSlow)(AccessMode a) /* (d,X) */
{
	uint32_t addr = NAMED(GetWord)(NAMED(DirectIndexedXSlow)(READ), (!NAMED(CheckEmulation)() || NAME.Registers.DL) ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return NAME.ShiftedDB | addr;
}

static inline uint32_t NAMED(DirectIndexedIndirectE0)(AccessMode a) /* (d,X) */
{
	uint32_t addr = NAMED(GetWord)(NAMED(DirectIndexedXE0)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return NAME.ShiftedDB | addr;
}

static inline uint32_t NAMED(DirectIndexedIndirectE1)(AccessMode a) /* (d,X) */
{
	uint32_t addr = NAMED(GetWord)(NAMED(DirectIndexedXE1)(READ), NAME.Registers.DL ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return NAME.ShiftedDB | addr;
}

static inline uint32_t NAMED(AbsoluteIndexedXSlow)(AccessMode a) /* a,X */
{
	uint32_t addr = NAMED(AbsoluteSlow)(a);

	if ((a & WRITE) || !NAMED(CheckIndex)() || (addr & 0xff) + NAME.Registers.XL >= 0x100)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.X.W;
}

static inline uint32_t NAMED(AbsoluteIndexedXX0)(AccessMode a) /* a,X */
{
	uint32_t addr = NAMED(Absolute)(a);
	NAMED(AddCycles)(Timings.OneCycle);
	return addr + NAME.Registers.X.W;
}

static inline uint32_t NAMED(AbsoluteIndexedXX1)(AccessMode a) /* a,X */
{
	uint32_t addr = NAMED(Absolute)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.XL >= 0x100)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.X.W;
}

static inline uint32_t NAMED(AbsoluteIndexedYSlow)(AccessMode a) /* a,Y */
{
	uint32_t addr = NAMED(AbsoluteSlow)(a);

	if ((a & WRITE) || !NAMED(CheckIndex)() || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(AbsoluteIndexedYX0)(AccessMode a) /* a,Y */
{
	uint32_t addr = NAMED(Absolute)(a);
	NAMED(AddCycles)(Timings.OneCycle);
	return addr + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(AbsoluteIndexedYX1)(AccessMode a) /* a,Y */
{
	uint32_t addr = NAMED(Absolute)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		NAMED(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t NAMED(AbsoluteLongIndexedXSlow)(AccessMode a) /* l,X */
{
	return NAMED(AbsoluteLongSlow)(a) + NAME.Registers.X.W;
}

static inline uint32_t NAMED(AbsoluteLongIndexedX)(AccessMode a) /* l,X */
{
	return NAMED(AbsoluteLong)(a) + NAME.Registers.X.W;
}

static inline uint16_t NAMED(StackRelativeSlow)(AccessMode a) /* d,S */
{
	uint16_t addr = NAMED(Immediate8Slow)(a) + NAME.Registers.S.W;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint16_t NAMED(StackRelative)(AccessMode a) /* d,S */
{
	uint16_t addr = NAMED(Immediate8)(a) + NAME.Registers.S.W;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t NAMED(StackRelativeIndirectIndexedSlow)(AccessMode a) /* (d,S),Y */
{
	uint32_t addr = NAMED(GetWord)(NAMED(StackRelativeSlow)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	addr = (addr + NAME.Registers.Y.W + NAME.ShiftedDB) & 0xffffff;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t NAMED(StackRelativeIndirectIndexed)(AccessMode a) /* (d,S),Y */
{
	uint32_t addr = NAMED(GetWord)(NAMED(StackRelative)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	addr = (addr + NAME.Registers.Y.W + NAME.ShiftedDB) & 0xffffff;
	NAMED(AddCycles)(Timings.OneCycle);
	return addr;
}
