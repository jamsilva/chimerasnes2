#include "basedefs.h"
#include "chisnes.h"
#include "apu.h"
#include "memmap.h"
#include "cpuexec.h"
#include "sa1.h"

static inline void CPUAddCycles(int32_t cycles)
{
	CPU.Cycles += cycles;
}

static inline void CPUShutdown()
{
	if (CPU.Registers.PBPC != CPU.WaitAddress)
		return;

	if (CPU.WaitCounter >= 2)
	{
		CPU.WaitCounter = 1;
		return;
	}

	if (CPU.WaitCounter == 1)
	{
		CPU.PrevCycles = CPU.Cycles;
		CPU.WaitCounter = 0;
		return;
	}

	/* Only skip cycles without a pending NMI or IRQ - could cause delayed
	 * interrupt. Interrupts are delayed for a few cycles already, but
	 * the delay could allow the shutdown code to cycle skip again.
	 * Was causing screen flashing on Top Gear 3000. */
	if (CPU.Flags & (IRQ_FLAG | NMI_FLAG))
		return;


	CPU.WaitAddress = 0xffffffff;

	if (CPU.Cycles < CPU.NextEvent)
	{
		CPU.Cycles = CPU.NextEvent;
		CPU.Executing = false;
		APUMainLoop();
		CPU.Executing = true;
		CPU.WaitCounter = 1; /* This might be unnecessary. */
	}
}

static inline bool CPUBranchCheck(uint16_t opAddress)
{
	if (!CPU.BranchSkip)
		return false;

	CPU.BranchSkip = false;
	return (CPU.Registers.PCw > opAddress);
}

static inline void CPUSetWaitCounter()
{
	CPU.WaitCounter = 1;
}

static inline void CPUResetWait()
{
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
}

static inline void CPUOpcodeIRQExtra(bool emulation)
{
	if (Settings.Chip == SA_1 && (Memory->FillRAM[0x2209] & 0x40))
	{
		CPU.OpenBus = Memory->FillRAM[0x220f];
		CPUAddCycles(Timings.SlowOneCycle << 1);
		CPUSetPCBase(Memory->FillRAM[0x220e] | (Memory->FillRAM[0x220f] << 8));
	}
	else
	{
		uint16_t addr = CPUGetWord(emulation ? 0xFFFE : 0xFFEE, WRAP_NONE);
		CPU.OpenBus = addr >> 8;
		CPUSetPCBase(addr);
	}
}

static inline void CPUOpcodeNMIExtra(bool emulation)
{
	if (Settings.Chip == SA_1 && (Memory->FillRAM[0x2209] & 0x10))
	{
		CPU.OpenBus = Memory->FillRAM[0x220d];
		CPUAddCycles(Timings.SlowOneCycle << 1);
		CPUSetPCBase(Memory->FillRAM[0x220c] | (Memory->FillRAM[0x220d] << 8));
	}
	else
	{
		uint16_t addr = CPUGetWord(emulation ? 0xFFFA : 0xFFEA, WRAP_NONE);
		CPU.OpenBus = addr >> 8;
		CPUSetPCBase(addr);
	}
}

static inline void CPUOp4CExtra()
{
}

static inline void CPUOpCBExtra()
{
	if (CPU.Flags & (IRQ_FLAG | NMI_FLAG))
	{
		CPUAddCycles(Timings.TwoCycles);
		return;
	}

	if (CPU.Cycles >= CPU.NextEvent)
		return;

	CPU.Cycles = CPU.NextEvent - ((CPU.NextEvent - CPU.Cycles) % CPU.MemSpeed);
	CPU.Executing = false;
	APUMainLoop();
	CPU.Executing = true;
}

#define NAME CPU
#include "../65c816/opcodes.i"
