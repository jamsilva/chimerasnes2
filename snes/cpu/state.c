#include "utils/state.h"

#include "new/cpu.h"
#include "new/config.h"

#include "chisnes.h"
#include "getset.h"

void CPUReset(bool full)
{
	CPUExtra.Cycles = 182; /* This is the cycle count just after the jump to the Reset Vector. */
	CPUExtra.PrevCycles = -1;
	CPUExtra.VCounter = 0;
	CPU.Flags = 0;
	CPU.PCBase = NULL;
	CPU.IRQActive = 0;
	CPU.ModeChanged = false;
	CPUExtra.IRQPending = 0;
	CPUExtra.FastROMSpeed = SLOW_ONE_CYCLE;
	CPUExtra.InDMA = false;
	CPUExtra.InHDMA = false;
	CPUExtra.InDMAorHDMA = false;
	CPUExtra.InWRAMDMAorHDMA = false;
	CPUExtra.HDMARanInDMA = 0;
	CPUExtra.CurrentDMAorHDMAChannel = -1;
	CPUExtra.WhichEvent = HC_RENDER_EVENT;
	CPUExtra.NextEvent = SNES_RENDER_START_HC;
	CPU.WaitingForInterrupt = false;
	CPUResetWait();
	CPU.PBPCAtOpcodeStart = 0;
	CPU.WaitAddress = 0;
	CPU.WaitCounter = 1;
	CPU.Registers.PBPC = CPUGetWord(0xfffc, WRAP_NONE);
	CPU.OpenBus = CPU.Registers.PCh;

	if (full)
	{
		CPU.Registers.P.W = 0;
		CPU.Registers.A.W = 0;
		CPU.Registers.X.W = 0;
		CPU.Registers.Y.W = 0;
		CPU.Registers.SL = 0xff;
	}
	else
	{
		CPU.Registers.XH = 0;
		CPU.Registers.YH = 0;
		CPU.Registers.SL -= 3;
	}

	CPU.Registers.D.W = 0;
	CPU.Registers.DB = 0;
	CPU.Registers.SH = 1;
	CPU.ShiftedPB = 0;
	CPU.ShiftedDB = 0;
	CPUSetFlags(MEMORY | INDEX | IRQ | EMULATION);
	CPUClearFlags(DECIMAL);
	Timings.HMax = SNES_CYCLES_PER_SCANLINE;
	Timings.VMax &= ~1;
	Timings.InterlaceField = false;
	Timings.NMITriggerPos = 0xffff;
	CPUSetPCBase(CPU.Registers.PBPC);
	CPUSetMainLoop();
	CPUUnpackStatus();
}

size_t CPUSaveSize(void)
{
	return offsetof(SCPU, PCBase) + sizeof(SCPUExtra);
}

void CPUSave(uint8_t** buffer)
{
	CPUPackStatus();
	SaveToBuffer(buffer, &CPU,      offsetof(SCPU, PCBase));
	SaveToBuffer(buffer, &CPUExtra, sizeof(SCPUExtra));
}

void CPULoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &CPU,      offsetof(SCPU, PCBase));
	LoadFromBuffer(buffer, &CPUExtra, sizeof(SCPUExtra));
	CPUUnpackStatus();
	CPUSetPCBase(CPU.Registers.PBPC);
	CPUFixCycles();
}
