#define LOCAL_CONCAT_(a, b) a##b
#define LOCAL_CONCAT(a, b)  LOCAL_CONCAT_(a, b)

static void CONCAT(SA1MainLoop, TAB)(uint8_t i)
{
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

	if (unlikely(!SA1Extra.Executing))
		return;

	uint8_t limit = (i == 0 && CPU.WaitAddress != 0) ? 24 : 6;

	for (; i < limit; i++)
	{
		SA1.PBPCAtOpcodeStart = SA1.Registers.PBPC;

		if (likely(SA1.PCBase != NULL))
		{
			SA1Op = SA1.PCBase[SA1.Registers.PCw];
			SA1.OpenBus = SA1Op;

			if (unlikely((SA1.Registers.PCw & MEMMAP_MASK) + CONCAT(OpLengths, TAB)[SA1Op] >= MEMMAP_BLOCK_SIZE))
			{
				SA1SetPCBase(SA1.Registers.PBPC);
				goto dispatch_slow;
			}

			SA1.Registers.PCw++;
			CONCAT(SA1Dispatch, TAB)(SA1Op);
		}
		else
		{
			SA1Op = SA1GetByte(SA1.Registers.PBPC);

			if (unlikely((SA1.Registers.PCw & MEMMAP_MASK) + CONCAT(OpLengths, TAB)[SA1Op] >= MEMMAP_BLOCK_SIZE))
				SA1SetPCBase(SA1.Registers.PBPC);

		dispatch_slow:
			SA1.Registers.PCw++;
			SA1DispatchSlow(SA1Op);
		}

		if (unlikely(SA1.ModeChanged))
		{
			SA1.ModeChanged = false;

			if (i + 1 < limit && SA1Extra.Executing)
				SA1MainLoop(i + 1);

			return;
		}

		if (unlikely(!SA1Extra.Executing))
			return;
	}
}
