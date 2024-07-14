#pragma once

#include "utils/base.h"

void   StateInit  (void);
void   StateDeinit(void);
size_t StateSize  (void);
void   StateSave  (uint8_t* buffer);
bool   StateLoad  (const uint8_t* buffer, size_t size);

static inline void SaveToBuffer(uint8_t** dst, const void* src, size_t size)
{
	memcpy(*dst, src, size);
	*dst += size;
}

static inline void LoadFromBuffer(const uint8_t** src, void* dst, size_t size)
{
	memcpy(dst, *src, size);
	*src += size;
}
