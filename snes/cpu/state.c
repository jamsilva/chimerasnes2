#include "utils/state.h"

#include "new/cpu.h"
#include "new/config.h"

#include "chisnes.h"

void CPUReset(void)
{
	CPU.Registers.PBPC = CPUGetWord(0xfffc, WRAP_NONE);
	CPU.Registers.SH = 1;
	CPU.Registers.SL = 0xff;
	CPU.Registers.D.W = CPU.Registers.P.W = CPU.Registers.DB = 0;
	CPU.Registers.XH = CPU.Registers.YH = 0;
	CPU.ShiftedPB = CPU.ShiftedDB = 0;
	CPUSetFlags(MEMORY | INDEX | IRQ | EMULATION);
	CPUClearFlags(DECIMAL);
	CPUUnpackStatus();
	CPU.Flags = 0;
	CPUExtra.HDMARanInDMA = CPUExtra.IRQPending = 0;
	CPU.IRQActive = CPU.WaitingForInterrupt = CPUExtra.BranchSkip = false;
	CPUExtra.InDMA = CPUExtra.InHDMA = CPUExtra.InDMAorHDMA = CPUExtra.InWRAMDMAorHDMA = false;
	CPUExtra.CurrentDMAorHDMAChannel = -1;
	CPU.PCBase = NULL;
	CPU.PBPCAtOpcodeStart = 0xffffffff;
	CPUResetWait();
	CPUExtra.VCounter = 0;
	CPUExtra.Cycles = 182; /* This is the cycle count just after the jump to the Reset Vector. */
	CPUExtra.PrevCycles = -1;
	CPUExtra.WhichEvent = HC_RENDER_EVENT;
	CPUExtra.NextEvent = SNES_RENDER_START_HC;
	CPUExtra.MemSpeed = SLOW_ONE_CYCLE;
	CPUExtra.MemSpeedX2 = SLOW_ONE_CYCLE * 2;
	CPUExtra.FastROMSpeed = SLOW_ONE_CYCLE;
	CPU.Opcodes = CPUOpcodesE1;
	CPU.OpLengths = OpLengthsM1X1;
	CPU.Executing = true;
	CPUSetPCBase(CPU.Registers.PCw);
	CPUExtra.SRAMModified  = false;
	Timings.InterlaceField = false;
	Timings.HMax = SNES_CYCLES_PER_SCANLINE;
	Timings.VMax = Timings.VMaxMaster;
	Timings.NMITriggerPos = 0xffff;
	Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC;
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
