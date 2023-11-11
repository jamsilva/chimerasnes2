#include "chisnes.h"
#include "memmap.h"
#include "sdd1.h"
#include "display.h"

void SetSDD1MemoryMap(uint32_t bank, uint32_t value)
{
	bank  = 0xc00 + bank * 0x100;
	value = value * 1024 * 1024;

	for (int c = 0; c < 0x100; c += 16)
	{
		uint8_t* block = &Memory.ROM[value + (c << 12)];
		for (int i = c; i < c + 16; i++)
			Memory.Map[i + bank] = block;
	}
}

void ResetSDD1()
{
	memset(&Memory.FillRAM[0x4800], 0, 4);
	for (int i = 0; i < 4; i++)
	{
		Memory.FillRAM[0x4804 + i] = i;
		SetSDD1MemoryMap(i, i);
	}
}

void SDD1PostLoadState()
{
	for (int i = 0; i < 4; i++)
		SetSDD1MemoryMap(i, Memory.FillRAM[0x4804 + i]);
}
