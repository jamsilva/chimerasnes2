static void CONCAT(CPUMainLoop, SUFFIX)(void)
{
	bool exitLoop = false;

	do
	{
		bool execInterrupt = false;

		if (CPU.Flags)
		{
			if (CPU.Flags & SCAN_KEYS_FLAG)
			{
				CPU.Flags &= ~SCAN_KEYS_FLAG;

				if (APU.CPUSync)
					exitLoop = true;
				else
					return;
			}

			if (CPU.Flags & NMI_FLAG)
			{
				if (Timings.NMITriggerPos <= CPUExtra.Cycles)
				{
					CPU.Flags &= ~NMI_FLAG;
					Timings.NMITriggerPos = 0xffff;

					if (CPU.WaitingForInterrupt)
					{
						CPU.WaitingForInterrupt = false;
						CPU.Registers.PCw++;
					}

					CPUOpcodeNMI();
					execInterrupt = true;
				}
			}

			if (CPU.Flags & IRQ_FLAG)
			{
				if (CPUExtra.IRQPending == 0)
				{
					if (CPU.WaitingForInterrupt)
					{
						CPU.WaitingForInterrupt = false;
						CPU.Registers.PCw++;
					}

					if (CPU.IRQActive)
					{
						if (!CPUCheckIRQ())
						{
							CPUOpcodeIRQ();
							goto noOpcode;
						}
					}
					else
						CPU.Flags &= ~IRQ_FLAG;
				}
				else if (--CPUExtra.IRQPending == 0 && CPUCheckIRQ())
					CPUExtra.IRQPending = 1;
			}

			if (execInterrupt)
				goto noOpcode;
		}

		if (CPUExtra.Cycles <= APU.Cycles)
		{
			uint8_t CPUOp;
			SOpcode* CPUOpcodes;
			CPU.PBPCAtOpcodeStart = CPU.Registers.PBPC;
			CPUExtra.PrevCycles = CPUExtra.Cycles;

			if (CPU.PCBase)
			{
				CPUOp = CPU.PCBase[CPU.Registers.PCw];
				CPUExtra.Cycles += CPUExtra.MemSpeed;
				CPUOpcodes = CPU.Opcodes;
			}
			else
			{
				CPU.OpenBus = CPUOp = CPUGetByte(CPU.Registers.PBPC);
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
		}

	noOpcode:
		RUN_SA1

		if (CPUExtra.Cycles >= CPUExtra.NextEvent)
			HEVENT_PROCESSING

		if (APU.CPUSync)
			return;

		APUMainLoop();
	} while (!exitLoop);
}
