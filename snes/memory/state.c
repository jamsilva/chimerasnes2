#include "utils/state.h"

#include "memmap.h"

size_t MemorySaveSize(void)
{
	return VRAM_SIZE + RAM_SIZE + GetSRAMSize() + FILLRAM_SIZE;
}

void MemorySave(uint8_t** buffer)
{
	SaveToBuffer(buffer, Memory->VRAM,    VRAM_SIZE);
	SaveToBuffer(buffer, Memory->RAM,     RAM_SIZE);
	SaveToBuffer(buffer, Memory->SRAM,    GetSRAMSize());
	SaveToBuffer(buffer, Memory->FillRAM, FILLRAM_SIZE);
}

void MemoryLoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, Memory->VRAM,    VRAM_SIZE);
	LoadFromBuffer(buffer, Memory->RAM,     RAM_SIZE);
	LoadFromBuffer(buffer, Memory->SRAM,    GetSRAMSize());
	LoadFromBuffer(buffer, Memory->FillRAM, FILLRAM_SIZE);
}
