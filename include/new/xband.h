#pragma once

uint8_t XBandGet(uint32_t Address);
void    XBandSet(uint8_t Byte, uint32_t Address);

static inline uint8_t* XBandGetBasePointer(uint32_t Address)
{
	(void) Address;
	return Memory->SRAM;
}

static inline uint8_t* XBandGetMemPointer(uint32_t Address)
{
	return Memory->SRAM + (Address & 0xFFFF);
}
