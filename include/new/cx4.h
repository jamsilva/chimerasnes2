#pragma once

#include "utils/base.h"

typedef struct
{
	int16_t  FXValW;
	int16_t  FYValW;
	int16_t  FZValW;
	int16_t  FX2ValW;
	int16_t  FY2ValW;
	int16_t  FDistW;
	int16_t  FScaleW;
	int16_t  FXVal1;
	int16_t  FYVal1;
	int16_t  FAngleRes1;
	int16_t  FDist1;
	int16_t  FDistVal1;
	int32_t  TanVal;
	int32_t  X;
	int32_t  Y;
	int32_t  Z;
	int32_t  X2;
	int32_t  Y2;
	int32_t  Z2;
	uint8_t* RAM;
} SCx4;

extern SCx4 Cx4;

/* getset.c */
uint8_t  Cx4Get           (uint16_t Address);
void     Cx4Set           (uint8_t byte, uint16_t Address);
uint8_t* Cx4GetBasePointer(uint16_t Address);
uint8_t* Cx4GetMemPointer (uint16_t Address);

/* state.c */
void     Cx4Reset();
