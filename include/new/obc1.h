#pragma once

#include "utils/base.h"

#include "memmap.h"

typedef struct
{
	uint16_t address;
	uint16_t basePtr;
	uint16_t shift;
	uint8_t* RAM;
} SOBC1;

extern SOBC1 OBC1;

/* getset.c */
uint8_t OBC1Get(uint16_t address);
void    OBC1Set(uint8_t byte, uint16_t address);

/* state.c */
void   OBC1Reset   (void);
size_t OBC1SaveSize(void);
void   OBC1Save    (uint8_t** buffer);
void   OBC1Load    (const uint8_t** buffer);

static inline uint8_t* OBC1GetBasePointer(uint16_t address)
{
	if (address >= 0x7ff0 && address <= 0x7ff6)
		return NULL;

	return OBC1.RAM - 0x6000;
}

static inline uint8_t* OBC1GetMemPointer(uint16_t address)
{
	if (address >= 0x7ff0 && address <= 0x7ff6)
		return NULL;

	return OBC1.RAM + address - 0x6000;
}
