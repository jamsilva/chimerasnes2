static void CONCAT(CPUMainLoop, SUFFIX)(void)
{
	do
	{
		do
		{
			uint8_t CPUOp;
			const SOpcode* CPUOpcodes;

			if (CPU.Flags)
			{
				if (CPU.Flags & NMI_FLAG)
				{
					if (Timings.NMITriggerPos <= CPUExtra.Cycles)
					{
						CPU.Flags &= ~NMI_FLAG;
						Timings.NMITriggerPos = -1;

						if (CPU.WaitingForInterrupt)
						{
							CPU.WaitingForInterrupt = false;
							CPU.Registers.PCw++;
						}

						CPUOpcodeNMI();
					}
				}

				if (CPU.Flags & IRQ_FLAG)
				{
					if (!CPUExtra.IRQPending)
					{
						if (CPU.WaitingForInterrupt)
						{
							CPU.WaitingForInterrupt = false;
							CPU.Registers.PCw++;
						}

						if (!CPU.IRQActive)
							CPU.Flags &= ~IRQ_FLAG;
						else if (!CPUCheckIRQ())
							CPUOpcodeIRQ();
					}
					else
						CPUExtra.IRQPending--;
				}

				if (CPU.Flags & SCAN_KEYS_FLAG)
					break;
			}

			CPU.PBPCAtOpcodeStart = CPU.Registers.PBPC;
			CPUExtra.PrevCycles = CPUExtra.Cycles;

			if (CPU.PCBase)
			{
				CPUOp = CPU.PCBase[CPU.Registers.PCw];
				CPUAddCycles(CPUExtra.MemSpeed);
				CPUOpcodes = CPU.Opcodes;
			}
			else
			{
				CPUOp = CPUGetByte(CPU.Registers.PBPC);
				CPU.OpenBus = CPUOp;
				CPUOpcodes = CPUOpcodesSlow;
			}

			if ((CPU.Registers.PCw & MEMMAP_MASK) + CPU.OpLengths[CPUOp] >= MEMMAP_BLOCK_SIZE)
			{
				uint8_t* oldPCBase = CPU.PCBase;
				CPU.PCBase = GetBasePointer(CPU.ShiftedPB + ((uint16_t) (CPU.Registers.PCw + 4)));

				if (oldPCBase != CPU.PCBase || (CPU.Registers.PCw & ~MEMMAP_MASK) == (0xffff & ~MEMMAP_MASK))
					CPUOpcodes = CPUOpcodesSlow;
			}

			CPU.Registers.PCw++;
			CPUOpcodes[CPUOp]();
			RUN_SA1

			while (CPUExtra.Cycles >= CPUExtra.NextEvent)
				HEVENT_PROCESSING

			APUMainLoop();
		
			if (IPPU.FinishedFrame)
				break;
		} while (true);

		if (IPPU.FinishedFrame)
		{
			IPPU.FinishedFrame = false;
			break;
		}

		CPUPackStatus();

		if (!(CPU.Flags & SCAN_KEYS_FLAG))
			continue;

		CPU.Flags &= ~SCAN_KEYS_FLAG;
	} while (true);
}
