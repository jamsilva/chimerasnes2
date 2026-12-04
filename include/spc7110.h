#pragma once

#include "utils/base.h"

#include <time.h>

enum
{
	DECOMP_BUFFER_SIZE = 0x10000
};

uint8_t  GetSPC7110           (uint16_t Address);
uint8_t  GetSPC7110Byte       (uint32_t Address);
uint8_t* GetBasePointerSPC7110(uint32_t Address);
void     SetSPC7110           (uint8_t data, uint16_t Address);
void     UpdateRTC            (void);
int32_t  RTCDaysInMonth       (int32_t month, int32_t year);
void     InitSPC7110          (void);
void     ResetSPC7110         (void);
void     DeinitSPC7110        (void);
size_t   SPC7110SaveSize      (void);
void     SPC7110Save          (uint8_t** buffer);
void     SPC7110Load          (const uint8_t** buffer);

typedef struct
{
	BIT(    init);
	BITS(4, control);
	int8_t  index;
	uint8_t reg[16];
	time_t  last_used;
} S7RTC;

typedef struct
{
	uint8_t  AlignBy;
	uint8_t  written;
	uint8_t  offset_add;
	uint8_t  reg48[0x43];
	uint8_t  bank50[DECOMP_BUFFER_SIZE];
	uint32_t DataRomSize;
} SPC7110Regs;

extern SPC7110Regs s7r;
extern S7RTC       rtc_f9;
