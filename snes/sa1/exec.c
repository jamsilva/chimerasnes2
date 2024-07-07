#include "new/sa1.h"

void SA1MainLoop(void)
{
	int32_t i;

	for (i = 0; i < 3 && SA1.Executing; i++)
	{
		uint8_t SA1Op;
		const SOpcode* SA1Opcodes;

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

		SA1.PBPCAtOpcodeStart = SA1.Registers.PBPC;

		if (SA1.PCBase)
		{
			SA1.OpenBus = SA1Op = SA1.PCBase[SA1.Registers.PCw];
			SA1Opcodes = SA1.Opcodes;
		}
		else
		{
			SA1Op = SA1GetByte(SA1.Registers.PBPC);
			SA1Opcodes = SA1OpcodesSlow;
		}

		if ((SA1.Registers.PCw & MEMMAP_MASK) + SA1.OpLengths[SA1Op] >= MEMMAP_BLOCK_SIZE)
		{
			uint32_t oldPC = SA1.Registers.PBPC;
			SA1SetPCBase(SA1.Registers.PBPC);
			SA1.Registers.PBPC = oldPC;
			SA1Opcodes = SA1OpcodesSlow;
		}

		SA1.Registers.PCw++;
		SA1Opcodes[SA1Op]();
	}
}
