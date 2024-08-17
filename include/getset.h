#pragma once

#include <stdint.h>

#include "memmap.h"

uint8_t  CPUGetByte(uint32_t Address);
uint16_t CPUGetWord(uint32_t Address, wrap_t w);
void     CPUSetByte(uint8_t Byte, uint32_t Address);
void     CPUSetWord(uint16_t Word, uint32_t Address, wrap_t w);
uint8_t* GetBasePointerInternal(uint32_t address, bool includeBSX);
uint8_t* GetMemPointer(uint32_t Address);

static inline uint8_t* GetBasePointer(uint32_t address)
{
	return GetBasePointerInternal(address, false);
}

static inline uint8_t* GetPCBasePointer(uint32_t address)
{
	return GetBasePointerInternal(address, true);
}

static inline int32_t MemorySpeed(uint32_t address)
{
	if (address & 0x408000)
	{
		if (address & 0x800000)
			return CPUExtra.FastROMSpeed;

		return SLOW_ONE_CYCLE;
	}

	if ((address + 0x6000) & 0x4000)
		return SLOW_ONE_CYCLE;

	if ((address - 0x4000) & 0x7e00)
		return ONE_CYCLE;

	return TWO_CYCLES;
}

static inline void CPUSetPCBase(uint32_t address)
{
	CPU.Registers.PBPC = address & 0xffffff;
	CPU.ShiftedPB = address & 0xff0000;
	CPUExtra.MemSpeed = MemorySpeed(address);
	CPUExtra.MemSpeedX2 = CPUExtra.MemSpeed << 1;
	CPU.PCBase = GetPCBasePointer(address);
}
