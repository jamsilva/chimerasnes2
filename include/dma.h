#pragma once

#include "utils/base.h"

typedef struct
{
	BIT(     ReverseTransfer);              /* new */
	BIT(     HDMAIndirectAddressing);
	BIT(     UnusedBit43x0);                /* new */
	BIT(     AAddressFixed);
	BIT(     AAddressDecrement);
	BITS(3,  TransferMode);                 /* At most 7. */
	BIT(     Repeat);
	BIT(     DoTransfer);                   /* new */
	uint8_t  BAddress;
	uint8_t  ABank;
	uint8_t  IndirectBank;
	uint8_t  LineCount;
	uint8_t  UnknownByte;                   /* new */
	uint16_t AAddress;
	uint16_t DMACountOrHDMAIndirectAddress; /* new */
	uint16_t Address;
} SDMA;

extern SDMA     DMA[8];
extern uint8_t* HDMAMemPointers[8];

/* dma.c */
void    StartHDMA(void);
uint8_t DoHDMA   (uint8_t byte);
void    ResetDMA (void);
bool    DoDMA    (uint8_t Channel);

/* state.c */
size_t DMASaveSize(void);
void   DMASave    (uint8_t** buffer);
void   DMALoad    (const uint8_t** buffer);
