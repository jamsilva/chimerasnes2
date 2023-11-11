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
void CPUSync()
{
	if (APU.Cycles - CPU.Cycles <= Timings.OneCycle)
		return;

	APU.CPUSync = true;
	MainLoop();
	APU.CPUSync = false;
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

				if (APU.CPUSync)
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
			SOpcode* Opcodes;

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
				CPU.OpenBus = Op;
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
			Opcodes[Op]();
		}

		if (SA1.Executing)
			SA1MainLoop();

		if (CPU.Cycles >= CPU.NextEvent)
			DoHEventProcessing();

		if (APU.CPUSync)
			return;

		APUMainLoop();

		if (exit_loop)
		{
			exit_loop = false;
			break;
		}
	} // for (;;)
}
