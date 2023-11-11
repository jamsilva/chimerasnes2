#include "cpuexec.h"
#include "chisnes.h"
#include "memmap.h"
#include "dma.h"
#include "apu.h"
#include "snesapu.h"
#include "fxemu.h"
#include "sa1.h"
#include "config.h"

static bool8 exit_loop;

void CPUOpcodeNMI();
void CPUOpcodeIRQ();

//"HIOUDEN" "ZAN3 SFC"
void CPUSync()
{
	if (APU.Cycles - CPUExtra.Cycles <= Timings.OneCycle)
		return;

	APU.CPUSync = true;
	CPUMainLoop();
	APU.CPUSync = false;
}

void CPUMainLoop()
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
					exec_int = true;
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
							exec_int = true;
						}
					}
					else
						CPU.Flags &= ~IRQ_FLAG;
				}
				else if (--CPUExtra.IRQPending == 0 && CPUCheckIRQ())
				{
					CPUExtra.IRQPending = 1;
				}
			}
		}

		if (!exec_int && CPUExtra.Cycles <= APU.Cycles)
		{
			CPU.PBPCAtOpcodeStart = CPU.Registers.PBPC;
			uint8_t Op;
			SOpcode* Opcodes;

			CPUExtra.PrevCycles = CPUExtra.Cycles;

			if (CPU.PCBase)
			{
				Op = CPU.PCBase[CPU.Registers.PCw];
				CPUExtra.Cycles += CPUExtra.MemSpeed;
				Opcodes = CPU.Opcodes;
			}
			else
			{
				Op = CPUGetByte(CPU.Registers.PBPC);
				CPU.OpenBus = Op;
				Opcodes = CPUOpcodesSlow;
			}

			if ((CPU.Registers.PCw & MEMMAP_MASK) + CPU.OpLengths[Op] >= MEMMAP_BLOCK_SIZE)
			{
				uint8_t* oldPCBase = CPU.PCBase;

				CPU.PCBase = GetBasePointer(CPU.ShiftedPB + ((uint16_t) (CPU.Registers.PCw + 4)));
				if (oldPCBase != CPU.PCBase || (CPU.Registers.PCw & ~MEMMAP_MASK) == (0xffff & ~MEMMAP_MASK))
					Opcodes = CPUOpcodesSlow;
			}

			CPU.Registers.PCw++;
			Opcodes[Op]();
		}

		if (SA1.Executing)
			SA1MainLoop();

		if (CPUExtra.Cycles >= CPUExtra.NextEvent)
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
