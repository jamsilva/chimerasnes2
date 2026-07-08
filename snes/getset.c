#include "utils/base.h"

#include "getset.h"
#include "cpuexec.h"
#include "dsp.h"
#include "spc7110.h"
#include "bsx.h"

#include "new/cx4.h"
#include "new/obc1.h"
#include "new/seta.h"
#include "new/xband.h"

uint8_t* GetBasePointerInternal(uint32_t address, bool includeBSX)
{
	uint8_t* getAddress = Memory->Map[(address & 0xffffff) >> MEMMAP_SHIFT];

	switch ((intptr_t) getAddress)
	{
		case MAP_LOROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				return NULL;

			return Memory->SRAM + ((((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask) - (address & 0xffff);
		case MAP_HIROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				return NULL;

			return Memory->SRAM + (((address & 0x7fff) - 0x6000 + ((address & 0x1f0000) >> 3)) & Memory->SRAMMask) - (address & 0xffff);
		case MAP_BWRAM:
			return Memory->BWRAM - 0x6000 - (address & 0x8000);
		case MAP_SA1RAM:
			return Memory->SRAM;
		case MAP_SPC7110_ROM:
			return GetBasePointerSPC7110(address);
		case MAP_CX4:
			return Cx4GetBasePointer(address & 0xffff);
		case MAP_OBC_RAM:
			return OBC1GetBasePointer(address & 0xffff);
		case MAP_XBAND:
			return XBANDGetBasePointer(address);
		case MAP_BSX:
			if (!includeBSX)
				return NULL;

			return GetBasePointerBSX(address);
		default:
			if (getAddress < (uint8_t*) MAP_LAST)
				return NULL;

			return getAddress;
	}
}

uint8_t* GetMemPointer(uint32_t address)
{
	uint8_t* getAddress = Memory->Map[(address & 0xffffff) >> MEMMAP_SHIFT];

	switch ((intptr_t) getAddress)
	{
		case MAP_LOROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				return NULL;

			return Memory->SRAM + ((((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask);
		case MAP_HIROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				return NULL;

			return Memory->SRAM + (((address & 0x7fff) - 0x6000 + ((address & 0x1f0000) >> 3)) & Memory->SRAMMask);
		case MAP_BWRAM:
			return Memory->BWRAM + (address & 0x7fff) - 0x6000;
		case MAP_SA1RAM:
			return Memory->SRAM + (address & 0xffff);
		case MAP_SPC7110_ROM:
			return GetBasePointerSPC7110(address) + (address & 0xffff);
		case MAP_CX4:
			return Cx4GetMemPointer(address & 0xffff);
		case MAP_OBC_RAM:
			return OBC1GetMemPointer(address & 0xffff);
		case MAP_XBAND:
			return XBANDGetMemPointer(address);
		default:
			if (getAddress < (uint8_t*) MAP_LAST)
				return NULL;

			return getAddress + (address & 0xffff);
	}
}
