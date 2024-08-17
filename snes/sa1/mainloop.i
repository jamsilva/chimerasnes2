#define LOCAL_CONCAT_(a, b) a##b
#define LOCAL_CONCAT(a, b)  LOCAL_CONCAT_(a, b)

static void CONCAT(SA1MainLoop, TAB)(uint8_t i)
{
	LOCAL_CONCAT(OPCODE_TAB_, TAB);
	uint8_t SA1Op;

	if (i == 0 && SA1.Flags)
	{
		if (SA1.Flags & NMI_FLAG)
		{
			if (Memory->FillRAM[0x2200] & 0x10)
			{
				SA1.Flags &= ~NMI_FLAG;
				Memory->FillRAM[0x2301] |= 0x10;

				if (SA1.WaitingForInterrupt)
				{
					SA1.WaitingForInterrupt = false;
					SA1.Registers.PCw++;
				}

				SA1OpcodeNMI();
			}
		}

		if (SA1.Flags & IRQ_FLAG)
		{
			if (SA1.IRQActive)
			{
				if (SA1.WaitingForInterrupt)
				{
					SA1.WaitingForInterrupt = false;
					SA1.Registers.PCw++;
				}

				if (!SA1CheckIRQ())
					SA1OpcodeIRQ();
			}
			else
				SA1.Flags &= ~IRQ_FLAG;
		}
	}

	for (; i < 3 && SA1Extra.Executing; i++)
	{
		SA1.PBPCAtOpcodeStart = SA1.Registers.PBPC;

		if (SA1.PCBase)
		{
			SA1Op = SA1.PCBase[SA1.Registers.PCw];
			SA1.OpenBus = SA1Op;

			if ((SA1.Registers.PCw & MEMMAP_MASK) + CONCAT(OpLengths, TAB)[SA1Op] >= MEMMAP_BLOCK_SIZE)
			{
				SA1SetPCBase(SA1.Registers.PBPC);
				SA1.Registers.PCw++;
				SA1OpcodesSlow[SA1Op]();
				goto fix_cycles;
			}
		}
		else
		{
			SA1Op = SA1GetByte(SA1.Registers.PBPC);

			if ((SA1.Registers.PCw & MEMMAP_MASK) + CONCAT(OpLengths, TAB)[SA1Op] >= MEMMAP_BLOCK_SIZE)
				SA1SetPCBase(SA1.Registers.PBPC);

			SA1.Registers.PCw++;
			SA1OpcodesSlow[SA1Op]();
			goto fix_cycles;
		}

		SA1.Registers.PCw++;
		SA1Opcodes[SA1Op]();

	fix_cycles:
		switch (SA1Op)
		{
			case 0x28:
			case 0x40:
			case 0xC2:
			case 0xE2:
			case 0xFB:
				SA1FixCycles();

				if (i < 2 && SA1Extra.Executing)
					SA1MainLoop(i + 1);

				return;
			default:
				break;
		}
	}
}
