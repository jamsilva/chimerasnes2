#include "new/obc1.h"

uint8_t OBC1Get(uint16_t address)
{
	switch (address)
	{
		case 0x7ff0:
		case 0x7ff1:
		case 0x7ff2:
		case 0x7ff3:
			return OBC1.RAM[OBC1.basePtr + (OBC1.address << 2) + (address & ~0x7ff0)];
		case 0x7ff4:
			return OBC1.RAM[OBC1.basePtr + (OBC1.address >> 2) + 0x200];
	}

	return OBC1.RAM[address & 0x1fff];
}

void OBC1Set(uint8_t Byte, uint16_t address)
{
	switch (address)
	{
		case 0x7ff0:
		case 0x7ff1:
		case 0x7ff2:
		case 0x7ff3:
			OBC1.RAM[OBC1.basePtr + (OBC1.address << 2) + (address & 3)] = Byte;
			break;
		case 0x7ff4:
		{
			uint8_t Temp;
			Temp = OBC1.RAM[OBC1.basePtr + (OBC1.address >> 2) + 0x200];
			Temp = (Temp & ~(3 << OBC1.shift)) | ((Byte & 3) << OBC1.shift);
			OBC1.RAM[OBC1.basePtr + (OBC1.address >> 2) + 0x200] = Temp;
			break;
		}
		case 0x7ff5:
			if (Byte & 1)
				OBC1.basePtr = 0x1800;
			else
				OBC1.basePtr = 0x1c00;

			break;
		case 0x7ff6:
			OBC1.address = Byte & 0x7f;
			OBC1.shift = (Byte & 3) << 1;
			break;
	}

	OBC1.RAM[address & 0x1fff] = Byte;
}

uint8_t* OBC1GetBasePointer(uint16_t address)
{
	if (address >= 0x7ff0 && address <= 0x7ff6)
		return NULL;

	return OBC1.RAM - 0x6000;
}

uint8_t* OBC1GetMemPointer(uint16_t address)
{
	if (address >= 0x7ff0 && address <= 0x7ff6)
		return NULL;

	return OBC1.RAM + address - 0x6000;
}
