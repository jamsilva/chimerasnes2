#include "new/cpu.h"
#include "new/config.h"

#include "apu.h"
#include "memmap.h"

static inline void CPUForceShutdown(void)
{
	CPU.WaitAddress = 0xffffffff;

	if (CPUExtra.Cycles >= CPUExtra.NextEvent)
		return;

	CPUExtra.Cycles = CPUExtra.NextEvent;
	CPU.Executing = false;
	APUMainLoop();
	CPU.Executing = true;
}

static inline void CPUShutdown(void)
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
		CPUExtra.PrevCycles = CPUExtra.Cycles;
		CPU.WaitCounter = 0;
		return;
	}

	/* Only skip cycles without a pending NMI or IRQ - could cause delayed
	 * interrupt. Interrupts are delayed for a few cycles already, but
	 * the delay could allow the shutdown code to cycle skip again.
	 * Was causing screen flashing on Top Gear 3000. */
	if (CPU.Flags & (IRQ_FLAG | NMI_FLAG))
		return;

	CPUForceShutdown();
}

static inline bool CPUBranchCheck(uint16_t opAddress)
{
	if (!CPUExtra.BranchSkip)
		return false;

	CPUExtra.BranchSkip = false;
	return (CPU.Registers.PCw > opAddress);
}

static inline void CPUSetWaitCounter(void)
{
	CPU.WaitCounter = 1;
}

static inline void CPUOpcodeIRQExtra(bool emulation)
{
	if (Settings.Chip == SA_1 && (Memory->FillRAM[0x2209] & 0x40))
	{
		CPU.OpenBus = Memory->FillRAM[0x220f];
		CPUAddCycles(Timings.OneCycle << 1);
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
		CPUAddCycles(Timings.OneCycle << 1);
		CPUSetPCBase(Memory->FillRAM[0x220c] | (Memory->FillRAM[0x220d] << 8));
	}
	else
	{
		uint16_t addr = CPUGetWord(emulation ? 0xFFFA : 0xFFEA, WRAP_NONE);
		CPU.OpenBus = addr >> 8;
		CPUSetPCBase(addr);
	}
}

static inline void CPUOp4CExtra(void)
{
}

static inline void CPUOpCBExtra(void)
{
	if (CPU.Flags & (IRQ_FLAG | NMI_FLAG))
	{
		CPUAddCycles(Timings.TwoCycles);
		return;
	}

	if (CPUExtra.Cycles >= CPUExtra.NextEvent)
		return;

	CPUExtra.Cycles = CPUExtra.NextEvent - ((CPUExtra.NextEvent - CPUExtra.Cycles) % CPUExtra.MemSpeed);
	CPU.Executing = false;
	APUMainLoop();
	CPU.Executing = true;
}

#define NAME CPU
#include "../65c816/opcodes.i"
