#include "new/sa1.h"

#include "new/config.h"

#include "memmap.h"

static inline void SA1AddCycles(int32_t cycles)
{
	(void) cycles;
}

static inline void SA1ForceShutdown(void)
{
	SA1.Executing = false;
}

static inline void SA1Shutdown(void)
{
	if (SA1.Registers.PBPC != SA1.WaitAddress)
		return;

	if (SA1.WaitCounter >= 1)
		SA1ForceShutdown();
	else
		SA1.WaitCounter++;
}

static inline bool SA1BranchCheck(uint16_t opAddress)
{
	(void) opAddress;
	return false;
}

static inline void SA1SetWaitCounter(void) {}
static inline void SA1ResetWait(void)      {}

static inline void SA1OpcodeIRQExtra(bool emulation)
{
	(void) emulation;
	SA1.OpenBus = Memory->FillRAM[0x2208];
	SA1SetPCBase(Memory->FillRAM[0x2207] | (Memory->FillRAM[0x2208] << 8));
}

static inline void SA1OpcodeNMIExtra(bool emulation)
{
	(void) emulation;
	SA1.OpenBus = Memory->FillRAM[0x2206];
	SA1SetPCBase(Memory->FillRAM[0x2205] | (Memory->FillRAM[0x2206] << 8));
}

static inline void SA1Op4CExtra(void)
{
	SA1Shutdown();
}

static inline void SA1OpCBExtra(void) {}

#define NAME SA1
#include "../65c816/opcodes.i"
