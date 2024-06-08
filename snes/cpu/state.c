#include "new/cpu.h"

#include "utils/state.h"

#include "new/config.h"

#include "chisnes.h"

void (*CPUMainLoop)(void);

void CPUReset(bool full)
{
	CPUExtra.Cycles = 182; /* This is the cycle count just after the jump to the Reset Vector. */
	CPUExtra.PrevCycles = -1;
	CPUExtra.VCounter = 0;
	CPU.Flags = 0;
	CPU.PCBase = NULL;
	CPU.IRQActive = false;
	CPUExtra.IRQPending = 0;
	CPUExtra.FastROMSpeed = Timings.SlowOneCycle;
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
	CPUExtra.SRAMModified  = false;
	CPU.PBPCAtOpcodeStart = 0xffffffff;
	CPUExtra.BranchSkip = false;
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
	Timings.InterlaceField = false;
	Timings.HMax = SNES_CYCLES_PER_SCANLINE;
	Timings.VMax = Timings.VMaxMaster;
	Timings.NMITriggerPos = 0xffff;
	Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC;
	CPUSetPCBase(CPU.Registers.PCw);
	CPU.Opcodes = CPUOpcodesE1;
	CPU.OpLengths = OpLengthsM1X1;
	CPU.Executing = true;
	CPUUnpackStatus();
}

size_t CPUSaveSize(void)
{
	return offsetof(SCPU, OpLengths) + sizeof(SCPUExtra);
}

void CPUSave(uint8_t** buffer)
{
	CPUPackStatus();
	SaveToBuffer(buffer, &CPU,      offsetof(SCPU, OpLengths));
	SaveToBuffer(buffer, &CPUExtra, sizeof(SCPUExtra));
}

void CPULoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &CPUExtra, sizeof(SCPUExtra));
	LoadFromBuffer(buffer, &CPU,      offsetof(SCPU, OpLengths));
	CPUUnpackStatus();
	CPUFixCycles();
	CPUSetPCBase(CPU.Registers.PBPC);
}
