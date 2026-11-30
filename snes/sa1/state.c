#include "utils/state.h"

#include "new/sa1.h"
#include "new/config.h"

void (*SA1MainLoop)(uint8_t i);

void SA1Init(void)
{
	SA1.IRQActive = 0;
	SA1.WaitingForInterrupt = false;
	SA1Extra.Waiting = false;
	SA1.Flags = 0;
	SA1Extra.Executing = false;
	SA1.WaitCounter = 0;
	SA1.ModeChanged = false;
	memset(Memory->FillRAM + 0x2200, 0, 0x200);
	Memory->FillRAM[0x2200] = 0x20;
	Memory->FillRAM[0x2220] = 0x00;
	Memory->FillRAM[0x2221] = 0x01;
	Memory->FillRAM[0x2222] = 0x02;
	Memory->FillRAM[0x2223] = 0x03;
	Memory->FillRAM[0x2228] = 0x0f;
	SA1Extra.Op1 = SA1Extra.Op2 = 0;
	SA1Extra.ArithmeticOp = 0;
	SA1Extra.CumulativeSum = 0;
	SA1Extra.CumulativeOverflow = false;
	SA1MainLoop = NULL;
	SA1Extra.InCharDMA = false;
}

void SA1Reset(void)
{
	SA1.Registers.PBPC = Read16u(Memory->FillRAM + 0x2203);
	SA1.Registers.D.W = 0;
	SA1.Registers.DB = 0;
	SA1.Registers.SH = 1;
	SA1.Registers.SL = 0xff;
	SA1.Registers.XH = 0;
	SA1.Registers.YH = 0;
	SA1.Registers.P.W = 0;
	SA1.ShiftedPB = 0;
	SA1.ShiftedDB = 0;
	SA1SetFlags(MEMORY | INDEX | IRQ | EMULATION);
	SA1ClearFlags(DECIMAL);
	SA1.WaitingForInterrupt = false;
	SA1SetPCBase(SA1.Registers.PBPC);
	SA1SetMainLoop();
	SA1UnpackStatus();
	SA1Extra.Executing = true;
	SA1.WaitCounter = 0;
	SA1Extra.BWRAM = Memory->SRAM;
	Memory->FillRAM[0x2225] = 0;
}

size_t SA1SaveSize(void)
{
	return offsetof(SCPU, PCBase) + offsetof(SSA1Extra, BWRAM);
}

void SA1Save(uint8_t** buffer)
{
	SA1PackStatus();
	SaveToBuffer(buffer, &SA1,      offsetof(SCPU,      PCBase));
	SaveToBuffer(buffer, &SA1Extra, offsetof(SSA1Extra, BWRAM));
}

void SA1Load(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &SA1,      offsetof(SCPU,      PCBase));
	LoadFromBuffer(buffer, &SA1Extra, offsetof(SSA1Extra, BWRAM));
	SA1UnpackStatus();
	SA1MapBWRAM(Memory->FillRAM[0x2225]);
	SA1SetPCBase(SA1.Registers.PBPC);
	SA1FixCycles();
}
