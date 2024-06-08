#pragma once

#include "utils/base.h"

#include "memmap.h"

static inline uint8_t* XBANDGetBasePointer(uint32_t address)
{
	(void) address;
	return Memory->SRAM;
}

static inline uint8_t* XBANDGetMemPointer(uint32_t address)
{
	return Memory->SRAM + (address & 0xFFFF);
}

/* getset.c */
uint8_t XBANDGet(uint32_t address);
void    XBANDSet(uint8_t byte, uint32_t address);
