#include "new/xband.h"

#include "memmap.h"

uint8_t XBANDGet(uint32_t address)
{
	uint8_t bank = (address >> 16) & 0xff;
	uint16_t offset = address & 0xffff;

	if (bank != 0xfb || offset < 0xc000)
		return Memory->SRAM[offset];

	if ((offset >= 0xca00 && offset < 0xfa00) || offset >= 0xfc00)
		return 0xff;

	switch (address & 0x1ff)
	{
		case 0x108: /* CARD! bit 0: XBAND Card check */
			return 0x01;
		case 0x192:
		case 0x1b0: /* ?? */
			return 0xff;
		case 0x196: /* d53896: DIAL-UP! */
			return 0x80;
		case 0x1b2: /* For running XBAND */
			return 0x46;
		case 0x1bc:
			return 0x08;
		default:
			return 0x00;
	}
}

void XBANDSet(uint8_t byte, uint32_t address)
{
	uint8_t bank = (address >> 16) & 0xff;
	uint16_t offset = address & 0xffff;

	if (bank >= 0xe0 && bank <= 0xfa)
		Memory->SRAM[offset] = byte;
}
