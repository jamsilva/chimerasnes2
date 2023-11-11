#include "getset.h"
#include "cpuexec.h"
#include "dsp.h"
#include "sa1.h"
#include "spc7110.h"
#include "cx4.h"
#include "obc1.h"
#include "seta.h"
#include "bsx.h"
#include "xband/getset.h"
#include "basedefs.h"

uint8_t* GetBasePointer(uint32_t address)
{
	int32_t block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* getAddress = Memory->Map[block];

	if (getAddress >= (uint8_t*) MAP_LAST)
		return getAddress;

	switch ((intptr_t) getAddress)
	{
		case MAP_LOROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				return NULL;

			return Memory->SRAM + ((((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask) - (address & 0xffff);
		case MAP_HIROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				return NULL;

			return Memory->SRAM + (((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask) - (address & 0xffff);
		case MAP_BWRAM:
			return Memory->BWRAM - 0x6000 - (address & 0x8000);
		case MAP_SA1RAM:
			return Memory->SRAM;
		case MAP_SPC7110_ROM:
			return GetBasePointerSPC7110(address);
		case MAP_CX4:
			return GetBasePointerCX4(address & 0xffff);
		case MAP_OBC_RAM:
			return GetBasePointerOBC1(address & 0xffff);
		case MAP_BSX:
			return GetBasePointerBSX(address);
		case MAP_XBAND:
			return XBandGetBasePointer(address);
		default:
			return NULL;
	}
}

uint8_t* GetMemPointer(uint32_t Address)
{
	uint8_t* GetAddress = Memory->Map[(Address & 0xffffff) >> MEMMAP_SHIFT];

	if (GetAddress >= (uint8_t*) MAP_LAST)
		return GetAddress + (Address & 0xffff);

	switch ((intptr_t) GetAddress)
	{
	case MAP_LOROM_SRAM:
		if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			return NULL;

		return Memory->SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory->SRAMMask);
	case MAP_HIROM_SRAM:
		if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			return NULL;

		return Memory->SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory->SRAMMask);
	case MAP_BWRAM:
		return Memory->BWRAM - 0x6000 + (Address & 0x7fff);
	case MAP_SA1RAM:
		return Memory->SRAM + (Address & 0xffff);
	case MAP_SPC7110_ROM:
		return GetBasePointerSPC7110(Address) + (Address & 0xffff);
	case MAP_CX4:
		return GetMemPointerCX4(Address & 0xffff);
	case MAP_OBC_RAM:
		return GetMemPointerOBC1(Address & 0xffff);
	case MAP_XBAND:
		return XBandGetMemPointer(Address);
	default:
		return NULL;
	}
}
