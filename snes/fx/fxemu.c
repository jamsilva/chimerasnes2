#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fxemu.h"
#include "fxinst.h"
#include "ppu.h"

enum
{
	FX_RAM_SHIFT     = 16,
	FX_RAM_BANK_MASK = FX_RAM_BANKS - 1,
	FX_RAM_SIZE      = FX_RAM_BANKS << FX_RAM_SHIFT
};

/* The FX chip emulator's internal variables */
SFX FX; /* This will be initialized when loading a ROM */

uint8_t FXGet(uint16_t address)
{
	uint8_t byte = Memory->FillRAM[address];

	if (address == 0x3030)
		CPU.WaitAddress = CPU.PBPCAtOpcodeStart;

	if (address == 0x3031)
	{
		CPUClearIRQSource(GSU_IRQ_SOURCE);
		Memory->FillRAM[0x3031] = byte & 0x7f;
	}

	return byte;
}

void FXSet(uint8_t byte, uint16_t address)
{
	uint8_t old = Memory->FillRAM[address];
	Memory->FillRAM[address] = byte;

	switch (address)
	{
		case 0x3030:
			if (!((old ^ byte) & FLG_G)) /* Go flag unchanged */
				return;

			if (old & FLG_G) /* Go flag went from set -> unset */
			{
				FX.CacheBaseReg = 0;
				FX.CacheActive = false;
				return;
			}

			FXExecute(true);
			return;
		case 0x3034:
		case 0x3036:
			Memory->FillRAM[address] &= 0x7f;
			return;
		case 0x3038: /* SCBR write seen.  We need to update our cached screen pointers */
			FX.SCBRDirty = true;
			return;
		case 0x303c: /* Update BankReg and Bank pointer */
			FX.RAMBankReg = byte & FX_RAM_BANK_MASK;
			FX.RAMBank = FX.RAMBanks[FX.RAMBankReg];
			return;
		case 0x301f:
			Memory->FillRAM[0x3000 + GSU_SFR] |= FLG_G;
			FXExecute(true);
			return;
	}
}

static inline void FXReadRegisterSpaceForCheck(void)
{
	FX.R[15] = Read16u(FX.RegMemory + 30);
}

static void FXReadRegisterSpaceForUse(void)
{
	static const uint32_t heights[] = {128, 160, 192, 256};
	static const uint32_t multipliers[] = {16, 32, 32, 64};
	const uint16_t* p = (const uint16_t*) FX.RegMemory;
	int32_t i;

	/* Update R0 - R14 */
	for (i = 0; i < 15; i++)
		Write16u(FX.R + i, *p++);

	/* Update other registers */
	FX.ProgramBankReg = FX.RegMemory[GSU_PBR];
	FX.ROMBankReg     = FX.RegMemory[GSU_ROMBR];
	FX.RAMBankReg     = FX.RegMemory[GSU_RAMBR] & FX_RAM_BANK_MASK;
	FX.StatusReg      = Read16u(FX.RegMemory + GSU_SFR);
	FX.CacheBaseReg   = Read16u(FX.RegMemory + GSU_CBR);

	/* Update status register variables */
	FX.Zero     =  !(FX.StatusReg & FLG_Z);
	FX.Sign     = !!(FX.StatusReg & FLG_S);
	FX.Overflow = !!(FX.StatusReg & FLG_OV);
	FX.Carry    = !!(FX.StatusReg & FLG_CY);

	/* Set bank pointers */
	FX.RAMBank     = FX.RAMBanks[FX.RAMBankReg];
	FX.ROMBank     = FX.ROMBanks[FX.ROMBankReg];
	FX.ProgramBank = FX.ROMBanks[FX.ProgramBankReg];

	/* Set screen pointers */
	FX.ScreenBase = Memory->SRAM + (((uint8_t) FX.RegMemory[GSU_SCBR]) << 10);
	i  =  (int32_t) (!!(FX.RegMemory[GSU_SCMR] & 0x04));
	i |= ((int32_t) (!!(FX.RegMemory[GSU_SCMR] & 0x20))) << 1;
	FX.ScreenHeight = FX.ScreenRealHeight = heights[i];
	FX.Mode = FX.RegMemory[GSU_SCMR] & 0x03;

	if (i == 3)
		FX.ScreenSize = 32768;
	else
		FX.ScreenSize = FX.ScreenHeight * multipliers[FX.Mode] << 2;

	if (FX.PlotOptionReg & 0x10)
		FX.ScreenHeight = 256; /* OBJ Mode (for drawing into sprites) */

	if (FX.ScreenBase + FX.ScreenSize > Memory->SRAM + FX_RAM_SIZE)
		FX.ScreenBase = Memory->SRAM + FX_RAM_SIZE - FX.ScreenSize;

	if (FX.Mode != FX.PrevMode || FX.PrevScreenHeight != FX.ScreenHeight || FX.SCBRDirty)
		FXComputeScreenPointers();
}

static inline void FXWriteRegisterSpaceAfterCheck(void)
{
	Write16u(FX.RegMemory + 30, FX.R[15]);
}

static void FXWriteRegisterSpaceAfterUse(void)
{
	int32_t i;
	uint16_t* p = (uint16_t*) FX.RegMemory;

	for (i = 0; i < 15; i++)
		Write16u(p++, FX.R[i]);

	/* Update status register */
	ASSIGN_BIT(FX.StatusReg, !FX.Zero,     FLG_Z);
	ASSIGN_BIT(FX.StatusReg,  FX.Sign,     FLG_S);
	ASSIGN_BIT(FX.StatusReg,  FX.Overflow, FLG_OV);
	ASSIGN_BIT(FX.StatusReg,  FX.Carry,    FLG_CY);
	FX.RegMemory[GSU_PBR]   = (uint8_t) FX.ProgramBankReg;
	FX.RegMemory[GSU_ROMBR] = (uint8_t) FX.ROMBankReg;
	FX.RegMemory[GSU_RAMBR] = (uint8_t) FX.RAMBankReg;
	Write16u(FX.RegMemory + GSU_SFR, FX.StatusReg);
	Write16u(FX.RegMemory + GSU_CBR, FX.CacheBaseReg);
}

static bool FXCheckStartAddress(void)
{
	/* Check if we start inside the cache */
	if (FX.CacheActive && FX.R[15] >= FX.CacheBaseReg && FX.R[15] < (FX.CacheBaseReg + 512))
		return true;

	if ((FX.ProgramBankReg <= 0x5f || FX.ProgramBankReg >= 0x80) && (FX.RegMemory[GSU_SCMR] & BIT_AT(4)))
		return true;

	if (FX.ProgramBankReg <= 0x7f && (FX.RegMemory[GSU_SCMR] & BIT_AT(3)))
		return true;

	return false;
}

static inline void FXEmulate(uint32_t nInstructions) /* Execute until the next stop instruction */
{
	FXReadRegisterSpaceForCheck(); /* Read registers and initialize GSU session */

	if (!FXCheckStartAddress()) /* Check if the start address is valid */
	{
		FX.StatusReg &= ~FLG_G;
		FXWriteRegisterSpaceAfterCheck();
		return;
	}

	FXReadRegisterSpaceForUse();

	/* Execute GSU session */
	FX.StatusReg &= ~FLG_IRQ;
	FXRun(nInstructions);

	/* Store GSU registers */
	FXWriteRegisterSpaceAfterCheck();
	FXWriteRegisterSpaceAfterUse();
}

void FXExecute(bool setOneLineDone)
{
	uint16_t status;
	uint32_t nInstructions;
	bool oneLineDone = FX.OneLineDone;
	FX.OneLineDone = setOneLineDone;

	if (oneLineDone)
		return;

	if (!(Memory->FillRAM[0x3000 + GSU_SFR] & FLG_G) || (Memory->FillRAM[0x3000 + GSU_SCMR] & 0x18) != 0x18)
	{
		FX.LineCounter = 0;
		return;
	}

	FX.LineCounter++;

	if (!setOneLineDone && !CPU.WaitAddress && FX.LineCounter < 4)
		return;

	nInstructions = ((Memory->FillRAM[0x3000 + GSU_CLSR] & 1) ? (FX.SpeedPerLine << 1) : FX.SpeedPerLine) * FX.LineCounter;
	FX.LineCounter = 0;
	FXEmulate(nInstructions);
	status = Read16u(Memory->FillRAM + 0x3000 + GSU_SFR);

	if ((status & (FLG_G | FLG_IRQ)) == FLG_IRQ)
		CPUSetIRQSource(GSU_IRQ_SOURCE);
}

void FXComputeScreenPointers(void)
{
	int32_t i, condition, mask, result;
	uint32_t increment, mode, xIncrement;
	FX.SCBRDirty = false;

	/* Make a list of pointers to the start of each screen column*/
	mode = FX.Mode;
	condition = mode - 2;
	mask = ShiftRight32s(condition | -condition, 31);
	result = (mode & mask) | (3 & ~mask);
	mode = result + 1;
	FX.X[0] = 0;
	FX.ScreenColumns[0] = FX.ScreenBase;
	increment = mode << 4;

	if (FX.ScreenHeight == 256)
	{
		int32_t j;
		FX.X[16] = mode << 12;
		FX.ScreenColumns[16] = FX.ScreenBase + (mode << 13);
		increment <<= 4;
		xIncrement = mode << 4;

		for (i = 1, j = 17; i < 16; i++, j++)
		{
			FX.X[i] = FX.X[i - 1] + xIncrement;
			FX.ScreenColumns[i] = FX.ScreenColumns[i - 1] + increment;
			FX.X[j] = FX.X[j - 1] + xIncrement;
			FX.ScreenColumns[j] = FX.ScreenColumns[j - 1] + increment;
		}
	}
	else
	{
		xIncrement = (mode * FX.ScreenHeight) << 1;

		for (i = 1; i < 32; i++)
		{
			FX.X[i] = FX.X[i - 1] + xIncrement;
			FX.ScreenColumns[i] = FX.ScreenColumns[i - 1] + increment;
		}
	}

	FX.PrevMode = FX.Mode;
	FX.PrevScreenHeight = FX.ScreenHeight;
}

void FXReset(void) /* Reset the FX chip */
{
	int32_t i;
	uint16_t speed = FX.SpeedPerLine;
	memset(&FX, 0, sizeof(SFX)); /* Clear all internal variables */
	FX.SpeedPerLine = speed;
	FXClearFlags();

	/* Set RAM and ROM pointers */
	FX.RegMemory = Memory->FillRAM + 0x3000;
	FX.NumROMBanks = Memory->CalculatedSize >> 15;
	FX.PrevScreenHeight = ~0;
	FX.PrevMode = 3;

	if (FX.NumROMBanks > 0x20) /* The GSU can't access more than 2mb (16mbits) */
		FX.NumROMBanks = 0x20;

	memset(FX.RegMemory, 0, 0x300); /* Clear FxChip register space */
	FX.RegMemory[GSU_VCR] = 0; /* Set FxChip version Number */

	for (i = 0; i < 256; i++) /* Make ROM bank table */
	{
		uint8_t b = i & 0x7f;

		if (b >= 0x40)
		{
			uint32_t quotient = QDIV(uint32_t, b, FX.NumROMBanks);
			uint32_t remainder = b - quotient * FX.NumROMBanks;
			FX.ROMBanks[i] = Memory->ROM + (remainder << FX_RAM_SHIFT);
		}
		else
		{
			uint32_t divisor = FX.NumROMBanks << 1;
			uint32_t quotient = QDIV(uint32_t, b, divisor);
			uint32_t remainder = b - quotient * divisor;
			FX.ROMBanks[i] = Memory->ROM + (remainder << FX_RAM_SHIFT) + 0x800000;
		}
	}

	for (i = 0; i < 4; i++) /* Make RAM bank table */
	{
		FX.RAMBanks[i] = Memory->SRAM + ((i & FX_RAM_BANK_MASK) << FX_RAM_SHIFT);
		FX.ROMBanks[0x70 + i] = FX.RAMBanks[i];
	}

	FX.Pipe = 0x01; /* Start with a nop in the pipe */
	FXReadRegisterSpaceForCheck();
	FXReadRegisterSpaceForUse();
}
