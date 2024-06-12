#ifndef CHISNES_GETSET_H_
#define CHISNES_GETSET_H_

#include <stdint.h>

#include "memmap.h"

uint8_t  CPUGetByte(uint32_t Address);
uint16_t CPUGetWord(uint32_t Address, wrap_t w);
void     CPUSetByte(uint8_t Byte, uint32_t Address);
void     CPUSetWord(uint16_t Word, uint32_t Address, wrap_t w, writeorder_t o);
void     CPUSetPCBase(uint32_t Address);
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
#endif
