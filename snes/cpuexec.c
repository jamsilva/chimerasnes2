#include "chisnes.h"
#include "memmap.h"
#include "dma.h"
#include "apu.h"
#include "snesapu.h"
#include "fxemu.h"
#include "sa1.h"

static bool8 exit_loop;

void OpcodeNMI();
void OpcodeIRQ();

//"HIOUDEN" "ZAN3 SFC"
void scpu_sync()
{
	if (APU.Cycles - CPU.Cycles <= ONE_CYCLE)
		return;

	APU.scpu_sync = true;
	MainLoop();
	APU.scpu_sync = false;
}

void MainLoop()
{
	for (;;)
	{
		bool8 exec_int = false;

		if (CPU.Flags)
		{
			if (CPU.Flags & SCAN_KEYS_FLAG)
			{
				CPU.Flags &= ~SCAN_KEYS_FLAG;

				if (APU.scpu_sync)
					exit_loop = true;
				else
					break;
			}

			if (CPU.Flags & NMI_FLAG)
			{
				if (Timings.NMITriggerPos <= CPU.Cycles)
				{
					CPU.Flags &= ~NMI_FLAG;
					Timings.NMITriggerPos = 0xffff;

					if (CPU.WaitingForInterrupt)
					{
						CPU.WaitingForInterrupt = false;
						ICPU.Registers.PCw++;
					}

					OpcodeNMI();
					exec_int = true;
				}
			}

			if (CPU.Flags & IRQ_FLAG)
			{
				if (CPU.IRQPending == 0)
				{
					if (CPU.WaitingForInterrupt)
					{
						CPU.WaitingForInterrupt = false;
						ICPU.Registers.PCw++;
					}

					if (CPU.IRQActive)
					{
						if (!CheckIRQ())
						{
							OpcodeIRQ();
							exec_int = true;
						}
					}
					else
						CPU.Flags &= ~IRQ_FLAG;
				}
				else if (--CPU.IRQPending == 0 && CheckIRQ())
				{
					CPU.IRQPending = 1;
				}
			}
		}

		if (!exec_int && CPU.Cycles <= APU.Cycles)
		{
			CPU.PBPCAtOpcodeStart = ICPU.Registers.PBPC;
			uint8_t Op;
			SOpcodes* Opcodes;

			CPU.PrevCycles = CPU.Cycles;

			if (CPU.PCBase)
			{
				Op = CPU.PCBase[ICPU.Registers.PCw];
				CPU.Cycles += CPU.MemSpeed;
				Opcodes = ICPU.Opcodes;
			}
			else
			{
				Op = GetByte(ICPU.Registers.PBPC);
				ICPU.OpenBus = Op;
				Opcodes = OpcodesSlow;
			}

			if ((ICPU.Registers.PCw & MEMMAP_MASK) + ICPU.OpLengths[Op] >= MEMMAP_BLOCK_SIZE)
			{
				uint8_t* oldPCBase = CPU.PCBase;

				CPU.PCBase = GetBasePointer(ICPU.ShiftedPB + ((uint16_t) (ICPU.Registers.PCw + 4)));
				if (oldPCBase != CPU.PCBase || (ICPU.Registers.PCw & ~MEMMAP_MASK) == (0xffff & ~MEMMAP_MASK))
					Opcodes = OpcodesSlow;
			}

			ICPU.Registers.PCw++;
			(*Opcodes[Op].Opcode)();
		}

		if (SA1.Executing)
			SA1MainLoop();

		if (CPU.Cycles >= CPU.NextEvent)
			DoHEventProcessing();

		if (APU.scpu_sync)
			return;

		APUMainLoop();

		if (exit_loop)
		{
			exit_loop = false;
			break;
		}
	} // for (;;)
}
