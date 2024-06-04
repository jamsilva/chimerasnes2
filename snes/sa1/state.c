#include "utils/state.h"

#include "new/sa1.h"
#include "new/config.h"

void SA1Init(void)
{
	memset(Memory->FillRAM + 0x2200, 0, 0x200);
	Memory->FillRAM[0x2200] = 0x20;
	Memory->FillRAM[0x2220] = 0x00;
	Memory->FillRAM[0x2221] = 0x01;
	Memory->FillRAM[0x2222] = 0x02;
	Memory->FillRAM[0x2223] = 0x03;
	Memory->FillRAM[0x2228] = 0x0f;
	SA1.IRQActive = false;
	SA1.WaitingForInterrupt = false;
	SA1Extra.Waiting = false;
	SA1.Executing = false;
	SA1.Flags = 0;
	SA1.WaitCounter = 0; /* old */
	SA1Extra.Op1 = SA1Extra.Op2 = 0;
	SA1Extra.ArithmeticOp = 0;
	SA1Extra.CumulativeSum = 0;
	SA1Extra.CumulativeOverflow = false;
	SA1.Opcodes = NULL;
	SA1Extra.InCharDMA = false; /* uosnes added */
}

void SA1Reset(void)
{
	SA1.Registers.PBPC = Memory->FillRAM[0x2203] | (Memory->FillRAM[0x2204] << 8);
	SA1.Registers.SL = 0xff;
	SA1.Registers.SH = 1;
	SA1.Registers.D.W = SA1.Registers.P.W = 0;
	SA1.Registers.XH = SA1.Registers.YH = 0;
	SA1.ShiftedPB = SA1.ShiftedDB = SA1.Registers.DB = 0;
	SA1SetFlags(MEMORY | INDEX | IRQ | EMULATION);
	SA1ClearFlags(DECIMAL);
	SA1.WaitingForInterrupt = false;
	SA1SetPCBase(SA1.Registers.PBPC);
	SA1.Opcodes = SA1OpcodesE1;
	SA1.OpLengths = OpLengthsM1X1;
	SA1UnpackStatus();
	SA1FixCycles();
	SA1.Executing = true;
	SA1.WaitCounter = 0; /* old */
	SA1Extra.BWRAM = Memory->SRAM;
	Memory->FillRAM[0x2225] = 0;
}

size_t SA1SaveSize(void)
{
	if (Settings.Chip != SA_1)
		return 0;

	return offsetof(SCPU, OpLengths) + offsetof(SSA1Extra, BWRAM);
}

void SA1Save(uint8_t** buffer)
{
	if (Settings.Chip != SA_1)
		return;

	SA1PackStatus();
	SaveToBuffer(buffer, &SA1,      offsetof(SCPU,      OpLengths));
	SaveToBuffer(buffer, &SA1Extra, offsetof(SSA1Extra, BWRAM));
}

void SA1Load(const uint8_t** buffer)
{
	if (Settings.Chip != SA_1)
		return;

	LoadFromBuffer(buffer, &SA1Extra, offsetof(SSA1Extra, BWRAM));
	LoadFromBuffer(buffer, &SA1,      offsetof(SCPU,      OpLengths));
	SA1UnpackStatus();
	SA1MapBWRAM(Memory->FillRAM[0x2225]);
	SA1FixCycles();
	SA1SetPCBase(SA1.Registers.PBPC);
}
