#ifndef CHISNES_XBAND_H_
#define CHISNES_XBAND_H_

uint8_t GetXBAND(uint32_t Address);
void    SetXBAND(uint8_t Byte, uint32_t Address);

static inline uint8_t* GetBasePointerXBAND(uint32_t Address)
{
	(void) Address;
	return Memory->SRAM;
}

static inline uint8_t* GetMemPointerXBAND(uint32_t Address)
{
	return Memory->SRAM + (Address & 0xFFFF);
}
#endif
