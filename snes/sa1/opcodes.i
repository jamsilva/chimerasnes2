#include "new/sa1.h"

#include "new/config.h"

#include "memmap.h"

static inline void SA1AddCycles(int32_t cycles)
{
	(void) cycles;
}

static inline void SA1ForceShutdown(void)
{
	SA1Extra.Executing = false;
}

static inline void SA1Shutdown(void)
{
	bool hadRAMRead = SA1Extra.HasRAMRead;
	SA1Extra.HasRAMRead = false;

	if (hadRAMRead && SA1Extra.LastReadAddr[0] != NULL)
	{
		uint32_t dist = SA1.PBPCAtOpcodeStart - SA1.Registers.PBPC;

		if (dist > 0 && dist <= 12)
		{
			if (SA1.Registers.PBPC == SA1.WaitAddress)
			{
				if (++SA1.WaitCounter >= 4)
				{
					memcpy(SA1Extra.WaitByteAddress, SA1Extra.LastReadAddr, sizeof(SA1Extra.WaitByteAddress));
					SA1.WaitCounter = 0;
					SA1ForceShutdown();
				}
			}
			else
			{
				SA1.WaitAddress = SA1.Registers.PBPC;
				SA1.WaitCounter = 1;
			}

			return;
		}
	}

	SA1.WaitAddress = 0;
	SA1.WaitCounter = 0;
}

static inline void SA1ResetWait(void)
{
	SA1.WaitAddress = 0;
	SA1.WaitCounter = 0;
}

static inline void SA1OpcodeIRQExtra(bool emulation)
{
	(void) emulation;
	SA1.OpenBus = Memory->FillRAM[0x2208];
	SA1SetPCBase(Read16u(Memory->FillRAM + 0x2207));
}

static inline void SA1OpcodeNMIExtra(bool emulation)
{
	(void) emulation;
	SA1.OpenBus = Memory->FillRAM[0x2206];
	SA1SetPCBase(Read16u(Memory->FillRAM + 0x2205));
}

static inline void SA1Op4CExtra(void)
{
	SA1Shutdown();
}

static inline void SA1Op58Extra(void) {}

static inline void SA1OpCBExtra(void)
{
	SA1Extra.Executing = false;
}

#define NAME SA1
#include "../65c816/opcodes.i"
