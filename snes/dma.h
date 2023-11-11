#ifndef CHISNES_DMA_H_
#define CHISNES_DMA_H_

struct SDMA
{
	bool8  ReverseTransfer; // new
	bool8  HDMAIndirectAddressing;
	bool8  UnusedBit43x0; // new
	bool8  AAddressFixed;
	bool8  AAddressDecrement;
	uint8  TransferMode;
	uint8  BAddress;
	uint16 AAddress;
	uint8  ABank;
	uint16 DMACount_Or_HDMAIndirectAddress; // new
	uint8  IndirectBank;
	uint16 Address;
	uint8  Repeat;
	uint8  LineCount;
	uint8  UnknownByte; // new
	uint8  DoTransfer;  // new

	bool8  TransferDirection; // old
	uint16 TransferBytes;     // old
	uint16 IndirectAddress;   // old
	uint8  FirstLine;         // old
};

#define TransferBytes   DMACount_Or_HDMAIndirectAddress
#define IndirectAddress DMACount_Or_HDMAIndirectAddress

extern struct SDMA DMA[8];

bool8 S9xDoDMA(uint8);
void  S9xStartHDMA(void);
uint8 S9xDoHDMA(uint8);
void  S9xResetDMA(void);

#endif
