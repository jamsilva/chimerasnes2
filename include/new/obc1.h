#pragma once

#include "utils/base.h"

typedef struct
{
	uint16_t address;
	uint16_t basePtr;
	uint16_t shift;
	uint8_t* RAM;
} SOBC1;

extern SOBC1 OBC1;

/* getset.c */
uint8_t  OBC1Get           (uint16_t address);
void     OBC1Set           (uint8_t byte, uint16_t address);
uint8_t* OBC1GetBasePointer(uint16_t address);
uint8_t* OBC1GetMemPointer (uint16_t address);

/* state.c */
void OBC1Reset(void);
