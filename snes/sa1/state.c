#include "utils/state.h"

#include "new/sa1.h"
#include "new/config.h"

void (*SA1MainLoop)(uint8_t i);

static void SA1CleanWaitState(void)
{
	SA1.WaitAddress = 0;
	SA1.WaitCounter = 0;
	SA1Extra.LastReadIdx = 0;
	memset(SA1Extra.LastReadAddr, 0, sizeof(SA1Extra.LastReadAddr));
	memset(SA1Extra.WaitByteAddress, 0, sizeof(SA1Extra.WaitByteAddress));
}

void SA1Init(void)
{
	uint32_t v = ENDIAN_CONST(0x03020100);
	SA1.IRQActive = 0;
	SA1.WaitingForInterrupt = false;
	SA1.Flags = 0;
	SA1.ModeChanged = false;
	memset(Memory->FillRAM + 0x2200, 0, 0x200);
	memcpy(Memory->FillRAM + 0x2220, &v, sizeof(v));
	Memory->FillRAM[0x2200] = 0x20;
	Memory->FillRAM[0x2228] = 0x0f;
	SA1Extra.Op1 = SA1Extra.Op2 = 0;
	SA1Extra.ArithmeticOp = 0;
	SA1Extra.CumulativeSum = 0;
	SA1Extra.CumulativeOverflow = false;
	SA1Extra.InCharDMA = false;
	SA1MainLoop = NULL;
	SA1CleanWaitState();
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
	SA1Extra.BWRAM = Memory->SRAM;
	Memory->FillRAM[0x2225] = 0;
	SA1CleanWaitState();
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
	SA1CleanWaitState();
}
