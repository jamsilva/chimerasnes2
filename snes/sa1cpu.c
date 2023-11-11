#include "chisnes.h"
#include "memmap.h"
#include "sa1.h"

extern SOpcode SA1OpcodesSlow[256];

void SA1OpcodeIRQ();
void SA1OpcodeNMI();

void SA1MainLoop()
{
	int32_t i;
	uint8_t Op;
	SOpcode* Opcodes;

	for (i = 0; i < 3 && SA1.Executing; i++)
	{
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
			SA1.OpenBus = Op = SA1.PCBase[SA1.Registers.PCw];
			Opcodes = SA1.Opcodes;
		}
		else
		{
			Op = SA1GetByte(SA1.Registers.PBPC);
			Opcodes = SA1OpcodesSlow;
		}

		if ((SA1.Registers.PCw & MEMMAP_MASK) + SA1.OpLengths[Op] >= MEMMAP_BLOCK_SIZE)
		{
			uint32_t oldPC = SA1.Registers.PBPC;
			SA1SetPCBase(SA1.Registers.PBPC);
			SA1.Registers.PBPC = oldPC;
			Opcodes = SA1OpcodesSlow;
		}

		SA1.Registers.PCw++;
		Opcodes[Op]();
	}
}
