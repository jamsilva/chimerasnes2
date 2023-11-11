#include "snes9x.h"
#include "memmap.h"
#include "xband.h"

extern FILE *trace;

uint8 GetXBAND(uint32 Address)
{
	uint8 Byte = Memory.SRAM[Address & 0xFFFF];
	switch((Address & 0xF0FFFF)) {
		case 0xF0C1B2:
			//Byte == 0x00
			//Byte = Memory.SRAM[(Address & xband_addr_mask)];
			Byte = 0x46;
			break;

		case 0xF0C1B6:
			Byte &= 0x7F;
			break;

		case 0xF0C1BA:
			Byte &= 0x7F;
			break;

		case 0xF0C1BE:
			Byte &= 0xFE;
			break;
	}

	return Byte;
}

void SetXBAND(uint8 Byte, uint32 Address)
{
	switch((Address & 0xF0FFFF)) {
		case 0xF0FC02:
			break;

		case 0xF0FE00:
			break;

		default:
			Memory.SRAM[Address & 0xFFFF] = Byte;
			break;
	}
}

uint8 *GetBasePointerXBAND(uint32 Address)
{
	return Memory.SRAM;
}

uint8 *GetMemPointerXBAND(uint32 Address)
{
	return (Memory.SRAM + (Address & 0xFFFF));
}

void ResetXBAND(bool8 full)
{
	return;
}

