static inline void CPUForceShutdown(void)
{
	CPU.WaitAddress = 0;
	CPUExtra.Cycles = CPUExtra.NextEvent;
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

static inline void CPUOpcodeIRQExtra(bool emulation)
{
	if (Settings.Chip == SA_1 && (Memory->FillRAM[0x2209] & 0x40))
	{
		CPU.OpenBus = Memory->FillRAM[0x220f];
		CPUAddCycles(TWO_CYCLES);
		CPUSetPCBase(Read16u(Memory->FillRAM + 0x220e));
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
		CPUAddCycles(TWO_CYCLES);
		CPUSetPCBase(Read16u(Memory->FillRAM + 0x220c));
	}
	else
	{
		uint16_t addr = CPUGetWord(emulation ? 0xFFFA : 0xFFEA, WRAP_NONE);
		CPU.OpenBus = addr >> 8;
		CPUSetPCBase(addr);
	}
}

static inline void CPUOp4CExtra(void) {}

static inline void CPUOp58Extra(void)
{
	if (Settings.ClearIRQActiveOnCLIHack)
		CPU.IRQActive = 0;
}

static inline void CPUOpCBExtra(void)
{
	if (CPU.Flags & (IRQ_FLAG | NMI_FLAG))
		CPUAddCycles(ONE_CYCLE);
	else
		CPUExtra.Cycles = CPUExtra.NextEvent;
}

#define NAME CPU
#include "../65c816/opcodes.i"
