#pragma once

#include "utils/base.h"

static inline void SaveToBuffer(uint8_t** dst, const void* src, size_t size)
{
	memcpy(*dst, src, size);
	*dst += size; /* Saves happen left-to-right */
}

static inline void LoadFromBuffer(const uint8_t** src, void* dst, size_t size)
{
	*src -= size; /* Loads happen right-to-left */
	memcpy(dst, *src, size);
}
