#pragma once

#include "utils/base.h"

enum
{
	BOOTLEG_FIXED,
	BOOTLEG_BITSWAP,
	BOOTLEG_ALU
};

/* getset.c */
uint8_t BootlegGet    (uint32_t address);
void    BootlegSet    (uint8_t byte, uint32_t address);
void    SetBootlegType(uint8_t type);

