#ifndef CHISNES_DMA_H_
#define CHISNES_DMA_H_

typedef struct
{
	bool8  ReverseTransfer; // new
	bool8  HDMAIndirectAddressing;
	bool8  UnusedBit43x0; // new
	bool8  AAddressFixed;
	bool8  AAddressDecrement;
	uint8_t  TransferMode;
	uint8_t  BAddress;
	uint16_t AAddress;
	uint8_t  ABank;
	uint16_t DMACount_Or_HDMAIndirectAddress; // new
	uint8_t  IndirectBank;
	uint16_t Address;
	uint8_t  Repeat;
	uint8_t  LineCount;
	uint8_t  UnknownByte; // new
	uint8_t  DoTransfer;  // new
} SDMA;

extern SDMA DMA[8];

void    StartHDMA();
uint8_t DoHDMA(uint8_t byte);
void    ResetDMA();
bool8   DoDMA(uint8_t Channel);

#endif
