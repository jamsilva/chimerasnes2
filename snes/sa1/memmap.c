#include "new/sa1.h"

void SA1Map(int32_t which1, uint8_t map)
{
	int32_t c, i;
	int32_t start = which1 * 0x100 + 0xc00;
	int32_t start2 = which1 * 0x200;

	if (which1 >= 2)
		start2 += 0x400;

	for (c = 0; c < 0x100; c += 16)
	{
		uint8_t* block = Memory->ROM + (map & 7) * 0x100000 + (c << 12);

		for (i = c; i < c + 16; i++)
			Memory->Map[start + i] = SA1Extra.Map[start + i] = block;
	}

	if (map & 0x80)
		which1 = map;

	which1 &= 7;

	for (c = 0; c < 0x200; c += 16)
	{
		uint8_t* block = Memory->ROM + which1 * 0x100000 + (c << 11) - 0x8000;

		for (i = c + 8; i < c + 16; i++)
			Memory->Map[start2 + i] = SA1Extra.Map[start2 + i] = block;
	}
}

void SA1MapBWRAM(uint8_t val)
{
	if (val & 0x80)
	{
		for (int32_t c = 0; c < 0x400; c += 16)
		{
			SA1Extra.Map     [c + 6] = SA1Extra.Map     [c + 0x806] = (uint8_t*) MAP_BWRAM_BITMAP2;
			SA1Extra.Map     [c + 7] = SA1Extra.Map     [c + 0x807] = (uint8_t*) MAP_BWRAM_BITMAP2;
			SA1Extra.WriteMap[c + 6] = SA1Extra.WriteMap[c + 0x806] = (uint8_t*) MAP_BWRAM_BITMAP2;
			SA1Extra.WriteMap[c + 7] = SA1Extra.WriteMap[c + 0x807] = (uint8_t*) MAP_BWRAM_BITMAP2;
		}

		SA1Extra.BWRAM = Memory->SRAM + (val & 0x7f) * 0x2000 / 4;
		return;
	}

	for (int32_t c = 0; c < 0x400; c += 16)
	{
		SA1Extra.Map     [c + 6] = SA1Extra.Map     [c + 0x806] = (uint8_t*) MAP_BWRAM;
		SA1Extra.Map     [c + 7] = SA1Extra.Map     [c + 0x807] = (uint8_t*) MAP_BWRAM;
		SA1Extra.WriteMap[c + 6] = SA1Extra.WriteMap[c + 0x806] = (uint8_t*) MAP_BWRAM;
		SA1Extra.WriteMap[c + 7] = SA1Extra.WriteMap[c + 0x807] = (uint8_t*) MAP_BWRAM;
	}

	SA1Extra.BWRAM = Memory->SRAM + (val & 0x1f) * 0x2000;
}
