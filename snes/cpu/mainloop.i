#define LOCAL_CONCAT_(a, b) a##b
#define LOCAL_CONCAT(a, b)  LOCAL_CONCAT_(a, b)

static bool CONCAT(CONCAT(CPUMainLoop, TAB), SUFFIX)(void)
{
	LOCAL_CONCAT(OPCODE_TAB_, TAB);

	do
	{
		do
		{
			uint8_t CPUOp;

			if (CPU.Flags)
			{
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

						UpdateHVTimerPosition();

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

				if ((CPU.Registers.PCw & MEMMAP_MASK) + CONCAT(OpLengths, TAB)[CPUOp] >= MEMMAP_BLOCK_SIZE)
				{
					const uint8_t* oldPCBase = CPU.PCBase;
					CPU.PCBase = GetBasePointer(CPU.ShiftedPB + ((uint16_t) (CPU.Registers.PCw + 4)));

					if (oldPCBase != CPU.PCBase || (CPU.Registers.PCw & ~MEMMAP_MASK) == (0xffff & ~MEMMAP_MASK))
					{
						CPU.Registers.PCw++;
						CPUOpcodesSlow[CPUOp]();
						goto sa1;
					}
				}
			}
			else
			{
				CPUOp = CPUGetByte(CPU.Registers.PBPC);
				CPU.OpenBus = CPUOp;

				if ((CPU.Registers.PCw & MEMMAP_MASK) + CONCAT(OpLengths, TAB)[CPUOp] >= MEMMAP_BLOCK_SIZE)
					CPU.PCBase = GetBasePointer(CPU.ShiftedPB + ((uint16_t) (CPU.Registers.PCw + 4)));

				CPU.Registers.PCw++;
				CPUOpcodesSlow[CPUOp]();
				goto sa1;
			}

			CPU.Registers.PCw++;
			CPUOpcodes[CPUOp]();
			/* UpdateHVTimerPosition(); */

		sa1:
			RUN_SA1

			if (CPUExtra.Cycles >= CPUExtra.NextEvent)
				HEVENT_PROCESSING

			switch (CPUOp)
			{
				case 0x28:
				case 0x40:
				case 0xC2:
				case 0xE2:
				case 0xFB:
					CONCAT(CPUFixCycles, SUFFIX)();

					if (!IPPU.FinishedFrame)
						return true;

					IPPU.FinishedFrame = false;
					return false;
				default:
					if (!IPPU.FinishedFrame)
						continue;

					IPPU.FinishedFrame = false;
					return false;
			}
		} while (true);

		CPUPackStatus();
		CPU.Flags &= ~SCAN_KEYS_FLAG;
	} while (true);
}
