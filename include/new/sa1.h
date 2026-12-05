#pragma once

#include "utils/base.h"

#include "memmap.h"

typedef struct
{
	BIT(     CumulativeOverflow);
	BIT(     Executing);
	BIT(     HasRAMRead);
	BIT(     UseVirtualBitmapFormat2);
	BIT(     Waiting);
	BITS(3,  InCharDMA);      /* At most 7 */
	BITS(2,  LastReadIdx);    /* At most 3 */
	BITS(4,  VariableBitPos); /* At most 15 */
	int16_t  Op1;
	int16_t  Op2;
	int32_t  ArithmeticOp;
	int64_t  CumulativeSum;
	uint8_t* BWRAM;
	uint8_t* WaitByteAddress[4];
	uint8_t* LastReadAddr[4];
	uint8_t* Map[MEMMAP_NUM_BLOCKS];
} SSA1Extra;

extern void (*SA1MainLoop)(uint8_t i);

/* getset.c */
void SA1SetPCBase(uint32_t address);

/* memmap.c */
void SA1Map     (int32_t which1, uint8_t map);
void SA1MapBWRAM(uint8_t val);

/* state.c */
void   SA1Reset   (void);
void   SA1Init    (void);
size_t SA1SaveSize(void);
void   SA1Save    (uint8_t** buffer);
void   SA1Load    (const uint8_t** buffer);

static inline void SA1SetIRQSourceExtra(void) {}

#define NAME SA1
#include "65c816/defs.i"
#undef NAME
