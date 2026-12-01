#include "utils/state.h"

#include "new/config.h"

#include "chisnes.h"
#include "fxinst.h"
#include "memmap.h"

static inline size_t SRAMSaveSize(void)
{
	return (Settings.Chip == GSU) ? (FX_RAM_BANKS << 16) : GetSRAMSize();
}

size_t MemorySaveSize(void)
{
	return VRAM_SIZE + RAM_SIZE + SRAMSaveSize() + FILLRAM_SIZE;
}

void MemorySave(uint8_t** buffer)
{
	SaveToBuffer(buffer, Memory->VRAM,    VRAM_SIZE);
	SaveToBuffer(buffer, Memory->RAM,     RAM_SIZE);
	SaveToBuffer(buffer, Memory->SRAM,    SRAMSaveSize());
	SaveToBuffer(buffer, Memory->FillRAM, FILLRAM_SIZE);
}

void MemoryLoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, Memory->VRAM,    VRAM_SIZE);
	LoadFromBuffer(buffer, Memory->RAM,     RAM_SIZE);
	LoadFromBuffer(buffer, Memory->SRAM,    SRAMSaveSize());
	LoadFromBuffer(buffer, Memory->FillRAM, FILLRAM_SIZE);
}
