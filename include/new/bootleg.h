#pragma once

#include "utils/base.h"

enum
{
	BOOTLEG_NONE,
	BOOTLEG_FIXED,
	BOOTLEG_BITSWAP,
	BOOTLEG_ALU
};

typedef struct SBootlegProtection
{
	BITS(2, type);

	union
	{
		uint8_t      bitswapLatch;
		BIT_ARRAY(8, aluState);
	};

	uint8_t (*get)(const struct SBootlegProtection* bp, uint32_t address);
	void    (*set)(struct SBootlegProtection* bp, uint8_t byte, uint32_t address);
} SBootlegProtection;

/* getset.c */
SBootlegProtection* BootlegProtection(void);
uint8_t             BootlegGet       (uint32_t address);
void                BootlegSet       (uint8_t byte, uint32_t address);
void                SetBootlegType   (uint8_t type);

/* state.c */
size_t BootlegSaveSize(void);
void   BootlegSave    (uint8_t** buffer);
void   BootlegLoad    (const uint8_t** buffer);
