#include "utils/state.h"

#include "fxemu.h"
#include "fxinst.h"
#include "memmap.h"

size_t FXSaveSize(void)
{
	return offsetof(SFX, RegMemory);
}

void FXSave(uint8_t** buffer)
{
	SaveToBuffer(buffer, &FX, offsetof(SFX, RegMemory));
}

void FXLoad(const uint8_t** buffer)
{
	static const uint32_t heights[]     = {128, 160, 192, 256};
	static const uint32_t multipliers[] = {16, 32, 32, 64};
	LoadFromBuffer(buffer, &FX, offsetof(SFX, RegMemory));
	FX.RAMBank = FX.RAMBanks[FX.RAMBankReg & 3];
	FX.ROMBank = FX.ROMBanks[FX.ROMBankReg];
	FX.ProgramBank = FX.ROMBanks[FX.ProgramBankReg];
	FX.ScreenBase = Memory->SRAM + (((uint8_t) FX.RegMemory[GSU_SCBR]) << 10);
	int32_t i = (int32_t) (!!(FX.RegMemory[GSU_SCMR] & 0x04));
	i |= ((int32_t) (!!(FX.RegMemory[GSU_SCMR] & 0x20))) << 1;
	FX.ScreenHeight = FX.ScreenRealHeight = heights[i];
	FX.Mode = FX.RegMemory[GSU_SCMR] & 0x03;

	if (i == 3)
		FX.ScreenSize = 32768;
	else
		FX.ScreenSize = FX.ScreenHeight * multipliers[FX.Mode] << 2;

	if (FX.PlotOptionReg & 0x10)
		FX.ScreenHeight = 256;

	if (FX.ScreenBase + FX.ScreenSize > Memory->SRAM + (FX_RAM_BANKS << 16))
		FX.ScreenBase = Memory->SRAM + (FX_RAM_BANKS << 16) - FX.ScreenSize;

	FXComputeScreenPointers();
}
