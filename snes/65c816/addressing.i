typedef enum
{
	NONE   = 0,
	READ   = 1,
	WRITE  = 2,
	MODIFY = WRITE | READ,
	JUMP   = 4     | READ,
	JSR    = 8
} AccessMode;

static inline uint8_t PRE(Immediate8Slow)(AccessMode a)
{
	uint8_t val = PRE(GetByte)(NAME.Registers.PBPC);

	if (a & READ)
		NAME.OpenBus = val;

	NAME.Registers.PCw++;
	return val;
}

static inline uint8_t PRE(Immediate8)(AccessMode a)
{
	uint8_t val = NAME.PCBase[NAME.Registers.PCw];

	if (a & READ)
		NAME.OpenBus = val;

	PRE(AddCycles)(CPU.MemSpeed);
	NAME.Registers.PCw++;
	return val;
}

static inline uint16_t PRE(Immediate16Slow)(AccessMode a)
{
	uint16_t val = PRE(GetWord)(NAME.Registers.PBPC, WRAP_BANK);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (val >> 8);

	NAME.Registers.PCw += 2;
	return val;
}

static inline uint16_t PRE(Immediate16)(AccessMode a)
{
	uint16_t val = Read16u(NAME.PCBase + NAME.Registers.PCw);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (val >> 8);

	PRE(AddCycles)(CPU.MemSpeedx2);
	NAME.Registers.PCw += 2;
	return val;
}

static inline uint32_t PRE(RelativeSlow)(AccessMode a) /* branch $xx */
{
	int8_t offset = PRE(Immediate8Slow)(a);
	return ((int16_t) NAME.Registers.PCw + offset) & 0xffff;
}

static inline uint32_t PRE(Relative)(AccessMode a) /* branch $xx */
{
	int8_t offset = PRE(Immediate8)(a);
	return ((int16_t) NAME.Registers.PCw + offset) & 0xffff;
}

static inline uint32_t PRE(RelativeLongSlow)(AccessMode a) /* BRL $xxxx */
{
	int16_t offset = PRE(Immediate16Slow)(a);
	return ((int32_t) NAME.Registers.PCw + offset) & 0xffff;
}

static inline uint32_t PRE(RelativeLong)(AccessMode a) /* BRL $xxxx */
{
	int16_t offset = PRE(Immediate16)(a);
	return ((int32_t) NAME.Registers.PCw + offset) & 0xffff;
}

static inline uint32_t PRE(AbsoluteIndexedIndirectSlow)(AccessMode a) /* (a,X) */
{
	uint16_t addr, addr2;

	if (a & JSR)
	{
		/* JSR (a,X) pushes the old address in the middle of loading the new.
		 * OpenBus needs to be set to account for this. */
		addr = PRE(Immediate8Slow)(READ);

		if (a == JSR)
			NAME.OpenBus = NAME.Registers.PCl;

		addr |= PRE(Immediate8Slow)(READ) << 8;
	}
	else
		addr = PRE(Immediate16Slow)(READ);

	PRE(AddCycles)(Timings.OneCycle);
	addr += NAME.Registers.X.W;
	addr2 = PRE(GetWord)(NAME.ShiftedPB | addr, WRAP_BANK); /* Address load wraps within the bank */
	NAME.OpenBus = addr2 >> 8;
	return addr2;
}

static inline uint32_t PRE(AbsoluteIndexedIndirect)(AccessMode a) /* (a,X) */
{
	uint16_t addr = PRE(Immediate16Slow)(READ);
	uint16_t addr2;
	addr += NAME.Registers.X.W;
	addr2 = PRE(GetWord)(NAME.ShiftedPB | addr, WRAP_BANK); /* Address load wraps within the bank */
	NAME.OpenBus = addr2 >> 8;
	return addr2;
}

static inline uint32_t PRE(AbsoluteIndirectLongSlow)(AccessMode a) /* [a] */
{
	uint16_t addr = PRE(Immediate16Slow)(READ);
	uint32_t addr2 = PRE(GetWord)(addr, WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = PRE(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint32_t PRE(AbsoluteIndirectLong)(AccessMode a) /* [a] */
{
	uint16_t addr = PRE(Immediate16)(READ);
	uint32_t addr2 = PRE(GetWord)(addr, WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = PRE(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint32_t PRE(AbsoluteIndirectSlow)(AccessMode a) /* (a) */
{
	uint16_t addr2 = PRE(GetWord)(PRE(Immediate16Slow)(READ), WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	NAME.OpenBus = addr2 >> 8;
	return addr2;
}

static inline uint32_t PRE(AbsoluteIndirect)(AccessMode a) /* (a) */
{
	uint16_t addr2 = PRE(GetWord)(PRE(Immediate16)(READ), WRAP_NONE); /* No info on wrapping, but it doesn't matter anyway due to mirroring */
	NAME.OpenBus = addr2 >> 8;
	return addr2;
}

static inline uint32_t PRE(AbsoluteSlow)(AccessMode a) /* a */
{
	return NAME.ShiftedDB | PRE(Immediate16Slow)(a);
}

static inline uint32_t PRE(Absolute)(AccessMode a) /* a */
{
	return NAME.ShiftedDB | PRE(Immediate16)(a);
}

static inline uint32_t PRE(AbsoluteLongSlow)(AccessMode a) /* l */
{
	uint32_t addr = PRE(Immediate16Slow)(READ);

	/* JSR l pushes the old bank in the middle of loading the new.
	 * OpenBus needs to be set to account for this. */
	if (a == JSR)
		NAME.OpenBus = NAME.Registers.PB;

	addr |= PRE(Immediate8Slow)(a) << 16;
	return addr;
}

static inline uint32_t PRE(AbsoluteLong)(AccessMode a) /* l */
{
	uint32_t addr = Read24u(NAME.PCBase + NAME.Registers.PCw);
	PRE(AddCycles)(CPU.MemSpeedx2 + CPU.MemSpeed);

	if (a & READ)
		NAME.OpenBus = addr >> 16;

	NAME.Registers.PCw += 3;
	return addr;
}

static inline uint32_t PRE(DirectSlow)(AccessMode a) /* d */
{
	uint16_t addr = PRE(Immediate8Slow)(a) + NAME.Registers.D.W;

	if (NAME.Registers.DL)
		PRE(AddCycles)(Timings.OneCycle);

	return addr;
}

static inline uint32_t PRE(Direct)(AccessMode a) /* d */
{
	uint16_t addr = PRE(Immediate8)(a) + NAME.Registers.D.W;

	if (NAME.Registers.DL)
		PRE(AddCycles)(Timings.OneCycle);

	return addr;
}

static inline uint32_t PRE(DirectIndirectSlow)(AccessMode a) /* (d) */
{
	uint32_t addr = PRE(GetWord)(PRE(DirectSlow)(READ), (!PRE(CheckEmulation)() || NAME.Registers.DL) ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return addr | NAME.ShiftedDB;
}

static inline uint32_t PRE(DirectIndirectE0)(AccessMode a) /* (d) */
{
	uint32_t addr = PRE(GetWord)(PRE(Direct)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return addr | NAME.ShiftedDB;
}

static inline uint32_t PRE(DirectIndirectE1)(AccessMode a) /* (d) */
{
	uint32_t addr = PRE(GetWord)(PRE(DirectSlow)(READ), NAME.Registers.DL ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return addr | NAME.ShiftedDB;
}

static inline uint32_t PRE(DirectIndirectIndexedSlow)(AccessMode a) /* (d),Y */
{
	uint32_t addr = PRE(DirectIndirectSlow)(a);

	if ((a & WRITE) || !PRE(CheckIndex)() || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		PRE(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t PRE(DirectIndirectIndexedE0X0)(AccessMode a) /* (d),Y */
{
	uint32_t addr = PRE(DirectIndirectE0)(a);
	PRE(AddCycles)(Timings.OneCycle);
	return addr + NAME.Registers.Y.W;
}

static inline uint32_t PRE(DirectIndirectIndexedE0X1)(AccessMode a) /* (d),Y */
{
	uint32_t addr = PRE(DirectIndirectE0)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		PRE(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t PRE(DirectIndirectIndexedE1)(AccessMode a) /* (d),Y */
{
	uint32_t addr = PRE(DirectIndirectE1)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		PRE(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t PRE(DirectIndirectLongSlow)(AccessMode a) /* [d] */
{
	uint16_t addr = PRE(DirectSlow)(READ);
	uint32_t addr2 = PRE(GetWord)(addr, WRAP_NONE);
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = PRE(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint32_t PRE(DirectIndirectLong)(AccessMode a) /* [d] */
{
	uint16_t addr = PRE(Direct)(READ);
	uint32_t addr2 = PRE(GetWord)(addr, WRAP_NONE);
	NAME.OpenBus = addr2 >> 8; /* this is necessary, the next GetByte may return it */
	NAME.OpenBus = PRE(GetByte)(addr + 2);
	return addr2 | (NAME.OpenBus << 16);
}

static inline uint32_t PRE(DirectIndirectIndexedLongSlow)(AccessMode a) /* [d],Y */
{
	return PRE(DirectIndirectLongSlow)(a) + NAME.Registers.Y.W;
}

static inline uint32_t PRE(DirectIndirectIndexedLong)(AccessMode a) /* [d],Y */
{
	return PRE(DirectIndirectLong)(a) + NAME.Registers.Y.W;
}

static inline uint32_t PRE(DirectIndexedXSlow)(AccessMode a) /* d,X */
{
	pair addr;
	addr.W = PRE(DirectSlow)(a);

	if (!PRE(CheckEmulation)() || NAME.Registers.DL)
		addr.W += NAME.Registers.X.W;
	else
		addr.B.l += NAME.Registers.XL;

	PRE(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint32_t PRE(DirectIndexedXE0)(AccessMode a) /* d,X */
{
	uint16_t addr = PRE(Direct)(a) + NAME.Registers.X.W;
	PRE(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t PRE(DirectIndexedXE1)(AccessMode a) /* d,X */
{
	pair addr;

	if (NAME.Registers.DL)
		return PRE(DirectIndexedXE0)(a);

	addr.W = PRE(Direct)(a);
	addr.B.l += NAME.Registers.XL;
	PRE(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint32_t PRE(DirectIndexedYSlow)(AccessMode a) /* d,Y */
{
	pair addr;
	addr.W = PRE(DirectSlow)(a);

	if (!PRE(CheckEmulation)() || NAME.Registers.DL)
		addr.W += NAME.Registers.Y.W;
	else
		addr.B.l += NAME.Registers.YL;

	PRE(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint32_t PRE(DirectIndexedYE0)(AccessMode a) /* d,Y */
{
	uint16_t addr = PRE(Direct)(a) + NAME.Registers.Y.W;
	PRE(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t PRE(DirectIndexedYE1)(AccessMode a) /* d,Y */
{
	pair addr;

	if (NAME.Registers.DL)
		return PRE(DirectIndexedYE0)(a);

	addr.W = PRE(Direct)(a);
	addr.B.l += NAME.Registers.YL;
	PRE(AddCycles)(Timings.OneCycle);
	return addr.W;
}

static inline uint32_t PRE(DirectIndexedIndirectSlow)(AccessMode a) /* (d,X) */
{
	uint32_t addr = PRE(GetWord)(PRE(DirectIndexedXSlow)(READ), (!PRE(CheckEmulation)() || NAME.Registers.DL) ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return NAME.ShiftedDB | addr;
}

static inline uint32_t PRE(DirectIndexedIndirectE0)(AccessMode a) /* (d,X) */
{
	uint32_t addr = PRE(GetWord)(PRE(DirectIndexedXE0)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return NAME.ShiftedDB | addr;
}

static inline uint32_t PRE(DirectIndexedIndirectE1)(AccessMode a) /* (d,X) */
{
	uint32_t addr = PRE(GetWord)(PRE(DirectIndexedXE1)(READ), NAME.Registers.DL ? WRAP_BANK : WRAP_PAGE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	return NAME.ShiftedDB | addr;
}

static inline uint32_t PRE(AbsoluteIndexedXSlow)(AccessMode a) /* a,X */
{
	uint32_t addr = PRE(AbsoluteSlow)(a);

	if ((a & WRITE) || !PRE(CheckIndex)() || (addr & 0xff) + NAME.Registers.XL >= 0x100)
		PRE(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.X.W;
}

static inline uint32_t PRE(AbsoluteIndexedXX0)(AccessMode a) /* a,X */
{
	uint32_t addr = PRE(Absolute)(a);
	PRE(AddCycles)(Timings.OneCycle);
	return addr + NAME.Registers.X.W;
}

static inline uint32_t PRE(AbsoluteIndexedXX1)(AccessMode a) /* a,X */
{
	uint32_t addr = PRE(Absolute)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.XL >= 0x100)
		PRE(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.X.W;
}

static inline uint32_t PRE(AbsoluteIndexedYSlow)(AccessMode a) /* a,Y */
{
	uint32_t addr = PRE(AbsoluteSlow)(a);

	if ((a & WRITE) || !PRE(CheckIndex)() || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		PRE(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t PRE(AbsoluteIndexedYX0)(AccessMode a) /* a,Y */
{
	uint32_t addr = PRE(Absolute)(a);
	PRE(AddCycles)(Timings.OneCycle);
	return addr + NAME.Registers.Y.W;
}

static inline uint32_t PRE(AbsoluteIndexedYX1)(AccessMode a) /* a,Y */
{
	uint32_t addr = PRE(Absolute)(a);

	if ((a & WRITE) || (addr & 0xff) + NAME.Registers.YL >= 0x100)
		PRE(AddCycles)(Timings.OneCycle);

	return addr + NAME.Registers.Y.W;
}

static inline uint32_t PRE(AbsoluteLongIndexedXSlow)(AccessMode a) /* l,X */
{
	return PRE(AbsoluteLongSlow)(a) + NAME.Registers.X.W;
}

static inline uint32_t PRE(AbsoluteLongIndexedX)(AccessMode a) /* l,X */
{
	return PRE(AbsoluteLong)(a) + NAME.Registers.X.W;
}

static inline uint32_t PRE(StackRelativeSlow)(AccessMode a) /* d,S */
{
	uint16_t addr = PRE(Immediate8Slow)(a) + NAME.Registers.S.W;
	PRE(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t PRE(StackRelative)(AccessMode a) /* d,S */
{
	uint16_t addr = PRE(Immediate8)(a) + NAME.Registers.S.W;
	PRE(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t PRE(StackRelativeIndirectIndexedSlow)(AccessMode a) /* (d,S),Y */
{
	uint32_t addr = PRE(GetWord)(PRE(StackRelativeSlow)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	addr = (addr + NAME.Registers.Y.W + NAME.ShiftedDB) & 0xffffff;
	PRE(AddCycles)(Timings.OneCycle);
	return addr;
}

static inline uint32_t PRE(StackRelativeIndirectIndexed)(AccessMode a) /* (d,S),Y */
{
	uint32_t addr = PRE(GetWord)(PRE(StackRelative)(READ), WRAP_NONE);

	if (a & READ)
		NAME.OpenBus = (uint8_t) (addr >> 8);

	addr = (addr + NAME.Registers.Y.W + NAME.ShiftedDB) & 0xffffff;
	PRE(AddCycles)(Timings.OneCycle);
	return addr;
}
