#include "new/sa1.h"

#include "new/config.h"

static inline void SA1CharConv2(void)
{
	int32_t  l, b;
	uint16_t dest = Read16u(Memory->FillRAM + 0x2235);
	uint32_t offset = (SA1Extra.InCharDMA & 7) ? 0 : 1;
	const uint8_t* from = Memory->ROM + MAX_ROM_SIZE - 0x10000 + offset * 64;
	uint8_t* to;

	switch (Memory->FillRAM[0x2231] & 3)
	{
		case 0: /* depth = 8, bits = 64, offset shift = 6 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 6);

			for (l = 0; l < 8; l++, from += 8, to += 2)
			{
				uint8_t p0 = 0, p1 = 0, p2 = 0, p3 = 0, p4 = 0, p5 = 0, p6 = 0, p7 = 0;

				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					p0 = (p0 << 1) | ((r >> 0) & 1);
					p1 = (p1 << 1) | ((r >> 1) & 1);
					p2 = (p2 << 1) | ((r >> 2) & 1);
					p3 = (p3 << 1) | ((r >> 3) & 1);
					p4 = (p4 << 1) | ((r >> 4) & 1);
					p5 = (p5 << 1) | ((r >> 5) & 1);
					p6 = (p6 << 1) | ((r >> 6) & 1);
					p7 = (p7 << 1) | ((r >> 7) & 1);
				}

				to[0]  = p0;
				to[1]  = p1;
				to[16] = p2;
				to[17] = p3;
				to[32] = p4;
				to[33] = p5;
				to[48] = p6;
				to[49] = p7;
			}

			break;
		case 1: /* depth = 4, bits = 32, offset shift = 5 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 5);

			for (l = 0; l < 8; l++, from += 8, to += 2)
			{
				uint8_t p0 = 0, p1 = 0, p2 = 0, p3 = 0;

				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					p0 = (p0 << 1) | ((r >> 0) & 1);
					p1 = (p1 << 1) | ((r >> 1) & 1);
					p2 = (p2 << 1) | ((r >> 2) & 1);
					p3 = (p3 << 1) | ((r >> 3) & 1);
				}

				to[0]  = p0;
				to[1]  = p1;
				to[16] = p2;
				to[17] = p3;
			}

			break;
		default: /* depth = 2, bits = 16, offset shift = 4 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 4);

			for (l = 0; l < 8; l++, from += 8, to += 2)
			{
				uint8_t p0 = 0, p1 = 0;

				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					p0 = (p0 << 1) | ((r >> 0) & 1);
					p1 = (p1 << 1) | ((r >> 1) & 1);
				}

				to[0] = p0; to[1] = p1;
			}

			break;
	}
}

static void SA1DMA(void)
{
	uint32_t src = Read24u(Memory->FillRAM + 0x2232);
	uint32_t dst = Read24u(Memory->FillRAM + 0x2235);
	uint16_t len = Read16u(Memory->FillRAM + 0x2238);
	uint8_t* s;
	uint8_t* d;

	switch (Memory->FillRAM[0x2230] & 3)
	{
		case 0: /* ROM */
			s = SA1Extra.Map[(src & 0xffffff) >> MEMMAP_SHIFT];

			if (s >= (uint8_t*) MAP_LAST)
				s += (src & 0xffff);
			else
				s = Memory->ROM + (src & 0xffff);

			break;
		case 1: /* BW-RAM */
			src &= Memory->SRAMMask;
			len &= Memory->SRAMMask;
			s = Memory->SRAM + src;
			break;
		case 2:
		case 3:
			src &= 0x3ff;
			len &= 0x3ff;
			s = Memory->FillRAM + 0x3000 + src;
			break;
	}

	if (Memory->FillRAM[0x2230] & 4)
	{
		dst &= Memory->SRAMMask;
		len &= Memory->SRAMMask;
		d = Memory->SRAM + dst;
	}
	else
	{
		dst &= 0x3ff;
		len &= 0x3ff;
		d = Memory->FillRAM + 0x3000 + dst;
	}

	memmove(d, s, len);
	Memory->FillRAM[0x2301] |= 0x20;

	if (Memory->FillRAM[0x220a] & 0x20)
		SA1SetIRQSource(SA1_DMA_IRQ_SOURCE);
}

static void SA1ReadVariableLengthData(bool inc, bool no_shift)
{
	uint8_t  shift, s;
	uint32_t data;
	uint32_t addr = Read24u(Memory->FillRAM + 0x2259);

	if (no_shift)
	{
		shift = 0;
	}
	else
	{
		shift = Memory->FillRAM[0x2258] & 15;

		if (shift == 0)
			shift = 16;
	}

	s = shift + SA1Extra.VariableBitPos;

	if (s >= 16)
	{
		addr += (s >> 4) << 1;
		s &= 15;
	}

	data = (SA1GetWord(addr, WRAP_NONE) | (SA1GetWord(addr + 2, WRAP_NONE) << 16)) >> s;
	Write16u(Memory->FillRAM + 0x230c, data);

	if (!inc)
		return;

	SA1Extra.VariableBitPos = (shift + SA1Extra.VariableBitPos) & 15;
	Write24u(Memory->FillRAM + 0x2259, addr);
}

uint8_t SA1Get(uint16_t address)
{
	if (address == 0x2300)
		return (uint8_t) ((Memory->FillRAM[0x2209] & 0x5f) |
		                  (CPUCheckIRQSource(OTHER_CPU_IRQ_SOURCE) ? 0x80 : 0) |
		                  (CPUCheckIRQSource(SA1_DMA_IRQ_SOURCE)   ? 0x20 : 0));

	if (address == 0x2301)
		return (Memory->FillRAM[0x2200] & 0xf) | (Memory->FillRAM[address] & 0xf0);

	if ((uint32_t) (address - 0x2306) <= 4)
		return (uint8_t) (SA1Extra.CumulativeSum >> ((address - 0x2306) << 3));

	switch (address)
	{
		case 0x230b:
			return SA1Extra.CumulativeOverflow ? 0x80 : 0;
		case 0x230d:
		{
			uint8_t byte = Memory->FillRAM[address];

			if (Memory->FillRAM[0x2258] & 0x80)
				SA1ReadVariableLengthData(true, false);

			return byte;
		}
		case 0x230e: /* version code register */
			return SA1_VER;
		default:
			return Memory->FillRAM[address];
	}
}

void SA1Set(uint8_t byte, uint16_t address)
{
	if ((address & 0xff00) != 0x2200)
		return;

	switch (address)
	{
		case 0x2200:
			SA1Extra.Waiting = !!(byte & 0x60);

			if (!(byte & 0x20) && (Memory->FillRAM[address] & 0x20))
				SA1Reset();

			if (byte & 0x80) /* SA-1 IRQ control */
			{
				Memory->FillRAM[0x2301] |= 0x80;

				if (Memory->FillRAM[0x220a] & 0x80)
				{
					Memory->FillRAM[0x220b] &= ~0x80;
					SA1SetIRQSource(OTHER_CPU_IRQ_SOURCE);
					SA1.WaitCounter = 0;
					SA1Extra.Executing = !SA1Extra.Waiting && !!SA1MainLoop;
				}
			}

			if (byte & 0x10) /* SA-1 NMI control */
			{
				Memory->FillRAM[0x2301] |= 0x10;

				if (Memory->FillRAM[0x220a] & 0x10)
				{
					Memory->FillRAM[0x220b] &= ~0x10;
					SA1.WaitCounter = 0;
					SA1Extra.Executing = !SA1Extra.Waiting && !!SA1MainLoop;
				}
			}

			Memory->FillRAM[address] = byte;
			return;
		case 0x2201: /* S-CPU interrupt enable */
			if (((byte ^ Memory->FillRAM[address]) & 0x80) && (Memory->FillRAM[0x2300] & byte & 0x80)) /* IRQ */
			{
				Memory->FillRAM[0x2202] &= ~0x80;
				CPUSetIRQSource(OTHER_CPU_IRQ_SOURCE);
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x20) && (Memory->FillRAM[0x2300] & byte & 0x20)) /* NMI */
			{
				Memory->FillRAM[0x2202] &= ~0x20;
				CPUSetIRQSource(SA1_DMA_IRQ_SOURCE);
			}

			Memory->FillRAM[address] = byte;
			return;
		case 0x2202: /* S-CPU interrupt clear */
			if (byte & 0x80) /* IRQ */
			{
				Memory->FillRAM[0x2300] &= ~0x80;
				CPUClearIRQSource(OTHER_CPU_IRQ_SOURCE);
			}

			if (byte & 0x20) /* NMI */
			{
				Memory->FillRAM[0x2300] &= ~0x20;
				CPUClearIRQSource(SA1_DMA_IRQ_SOURCE);
			}

			Memory->FillRAM[address] = byte;
			return;
		case 0x2209: /* S-CPU control */
			Memory->FillRAM[address] = byte;

			if (!(byte & 0x80)) /* IRQ */
				return;

			Memory->FillRAM[0x2300] |= 0x80;

			if (Memory->FillRAM[0x2201] & 0x80)
			{
				Memory->FillRAM[0x2202] &= ~0x80;
				CPUSetIRQSource(OTHER_CPU_IRQ_SOURCE);
			}

			return;
		case 0x220a: /* SA-1 interrupt enable */
			if (((byte ^ Memory->FillRAM[address]) & 0x80) && (Memory->FillRAM[0x2301] & byte & 0x80)) /* IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x80;
				SA1SetIRQSource(OTHER_CPU_IRQ_SOURCE);
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x40) && (Memory->FillRAM[0x2301] & byte & 0x40)) /* Timer IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x40;
				SA1SetIRQSource(SA1_TIMER_IRQ_SOURCE);
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x20) && (Memory->FillRAM[0x2301] & byte & 0x20)) /* DMA IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x20;
				SA1SetIRQSource(SA1_DMA_IRQ_SOURCE);
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x10) && (Memory->FillRAM[0x2301] & byte & 0x10)) /* NMI */
				Memory->FillRAM[0x220b] &= ~0x10;

			Memory->FillRAM[address] = byte;
			return;
		case 0x220b: /* SA-1 interrupt clear */
			if (byte & 0x80) /* IRQ */
			{
				SA1ClearIRQSource(OTHER_CPU_IRQ_SOURCE);
				Memory->FillRAM[0x2301] &= ~0x80;
			}

			if (byte & 0x40) /* Timer IRQ */
			{
				SA1ClearIRQSource(SA1_TIMER_IRQ_SOURCE);
				Memory->FillRAM[0x2301] &= ~0x40;
			}

			if (byte & 0x20) /* DMA IRQ */
			{
				SA1ClearIRQSource(SA1_DMA_IRQ_SOURCE);
				Memory->FillRAM[0x2301] &= ~0x20;
			}

			if (byte & 0x10) /* NMI */
				Memory->FillRAM[0x2301] &= ~0x10;

			Memory->FillRAM[address] = byte;
			return;
		case 0x2220:
		case 0x2221:
		case 0x2222:
		case 0x2223:
			SA1Map(address & 3, byte);
			Memory->FillRAM[address] = byte;
			return;
		case 0x2224:
			Memory->BWRAM = Memory->SRAM + (byte & 0x1f) * 0x2000;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2225:
			if (byte != Memory->FillRAM[address])
				SA1MapBWRAM(byte);

			Memory->FillRAM[address] = byte;
			return;
		case 0x2231:
			if (byte & 0x80)
				SA1Extra.InCharDMA = false;

			Memory->FillRAM[address] = byte;
			return;
		case 0x2236:
			Memory->FillRAM[address] = byte;

			if ((Memory->FillRAM[0x2230] & 0xa4) == 0x80) /* Normal DMA to I-RAM */
			{
				SA1DMA();
				return;
			}

			if ((Memory->FillRAM[0x2230] & 0xb0) != 0xb0)
				return;

			SA1Extra.InCharDMA = true;
			Memory->FillRAM[0x2300] |= 0x20;

			if (Memory->FillRAM[0x2201] & 0x20)
			{
				Memory->FillRAM[0x2202] &= ~0x20;
				CPUSetIRQSource(SA1_DMA_IRQ_SOURCE);
			}

			return;
		case 0x2237:
			Memory->FillRAM[address] = byte;

			if ((Memory->FillRAM[0x2230] & 0xa4) == 0x84) /* Normal DMA to BW-RAM */
				SA1DMA();

			return;
		case 0x223f:
			SA1Extra.UseVirtualBitmapFormat2 = !!(byte & 0x80);
			Memory->FillRAM[address] = byte;
			return;
		case 0x224f:
			Memory->FillRAM[address] = byte;

			if ((Memory->FillRAM[0x2230] & 0xb0) != 0xa0) /* Char conversion 2 DMA disabled */
				return;

			memmove(Memory->ROM + MAX_ROM_SIZE - 0x10000 + SA1Extra.InCharDMA * 16, Memory->FillRAM + 0x2240, 16);
			SA1Extra.InCharDMA = (SA1Extra.InCharDMA + 1) & 7;

			if ((SA1Extra.InCharDMA & 3) == 0)
				SA1CharConv2();

			return;
		case 0x2250:
			if (byte & 2)
				SA1Extra.CumulativeSum = 0;

			SA1Extra.ArithmeticOp = byte & 3;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2251:
			SA1Extra.Op1 = (SA1Extra.Op1 & 0xff00) | byte;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2252:
			SA1Extra.Op1 = (SA1Extra.Op1 & 0xff) | (byte << 8);
			Memory->FillRAM[address] = byte;
			return;
		case 0x2253:
			SA1Extra.Op2 = (SA1Extra.Op2 & 0xff00) | byte;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2254:
			SA1Extra.Op2 = (SA1Extra.Op2 & 0xff) | (byte << 8);

			switch (SA1Extra.ArithmeticOp)
			{
				case 0: /* multiply */
					SA1Extra.CumulativeSum = (int32_t) ((int16_t) SA1Extra.Op1 * (int16_t) SA1Extra.Op2);
					SA1Extra.Op2 = 0;
					break;
				case 1: /* divide */
					if (SA1Extra.Op2 != 0)
					{
						int16_t dividend = (int16_t) SA1Extra.Op1;
						uint16_t divisor = (uint16_t) SA1Extra.Op2;
						uint32_t dividend_ext = dividend + (uint32_t) divisor * 65536;
						uint32_t quotient = QDIVL(uint32_t, dividend_ext, divisor);
						uint16_t remainder = (uint16_t) (dividend_ext - quotient * divisor);
						SA1Extra.CumulativeSum = (remainder << 16) | (uint16_t) quotient;
					}
					else
						SA1Extra.CumulativeSum = 0;

					SA1Extra.Op1 = 0;
					SA1Extra.Op2 = 0;
					break;
				case 2: /* cumulative sum */
				default:
					SA1Extra.CumulativeSum += (int16_t) SA1Extra.Op1 * (int16_t) SA1Extra.Op2;
					SA1Extra.CumulativeOverflow = (SA1Extra.CumulativeSum >= (((int64_t) 1) << 40));
					SA1Extra.CumulativeSum &= (((uint64_t) 1) << 40) - 1;
					SA1Extra.Op2 = 0;
					break;
			}

			Memory->FillRAM[address] = byte;
			return;
		case 0x2258: /* Variable bit-field length/auto inc/start. */
			Memory->FillRAM[address] = byte;
			SA1ReadVariableLengthData(true, false);
			return;
		case 0x2259: /* Variable bit-field start address */
		case 0x225a:
		case 0x225b:
			Memory->FillRAM[address] = byte;
			SA1Extra.VariableBitPos = 0;
			SA1ReadVariableLengthData(false, true);
			return;
		default:
			Memory->FillRAM[address] = byte;
			return;
	}
}

static inline void SA1RecordRAMRead(uint8_t* ptr)
{
	SA1Extra.HasRAMRead = true;

	if (ptr == SA1Extra.LastReadAddr[0] || ptr == SA1Extra.LastReadAddr[1] ||
		ptr == SA1Extra.LastReadAddr[2] || ptr == SA1Extra.LastReadAddr[3])
		return;

	SA1Extra.LastReadAddr[SA1Extra.LastReadIdx] = ptr;
	SA1Extra.LastReadIdx++;
}

uint8_t SA1GetByte(uint32_t address)
{
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* getAddress = SA1Extra.Map[block];

	if (getAddress >= (uint8_t*) MAP_LAST)
	{
		uint8_t* ptr = getAddress + (address & 0xffff);

		if (unlikely(Memory->BlockMapType[block] != MAP_TYPE_ROM))
			SA1RecordRAMRead(ptr);

		return *ptr;
	}

	switch ((intptr_t) getAddress)
	{
		case MAP_PPU:
			return SA1Get(address & 0xffff);
		case MAP_LOROM_SRAM:
		case MAP_HIROM_SRAM:
		case MAP_SA1RAM:
		{
			uint8_t* ptr = Memory->SRAM + (address & 0x3ffff);
			SA1RecordRAMRead(ptr);
			return *ptr;
		}
		case MAP_BWRAM:
		{
			uint8_t* ptr = SA1Extra.BWRAM + (address & 0x1fff);
			SA1RecordRAMRead(ptr);
			return *ptr;
		}
		case MAP_BWRAM_BITMAP:
			address -= 0x600000;

			if (SA1Extra.UseVirtualBitmapFormat2)
				return (Memory->SRAM[(address >> 2) & 0x3ffff] >> ((address & 3) << 1)) & 3;
			else
				return (Memory->SRAM[(address >> 1) & 0x3ffff] >> ((address & 1) << 2)) & 15;
		case MAP_BWRAM_BITMAP2:
			address = (address & 0xffff) - 0x6000;

			if (SA1Extra.UseVirtualBitmapFormat2)
				return (SA1Extra.BWRAM[(address >> 2) & 0x3ffff] >> ((address & 3) << 1)) & 3;
			else
				return (SA1Extra.BWRAM[(address >> 1) & 0x3ffff] >> ((address & 1) << 2)) & 15;
		default:
			return SA1.OpenBus;
	}
}

static uint16_t SA1GetWordAligned(uint32_t address)
{
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* getAddress = SA1Extra.Map[block];
	uint16_t word;

	if (likely(getAddress >= (uint8_t*) MAP_LAST))
	{
		if (unlikely(Memory->BlockMapType[block] != MAP_TYPE_ROM))
		{
			SA1RecordRAMRead(getAddress + (address & 0xffff));
			SA1RecordRAMRead(getAddress + ((address + 1) & 0xffff));
		}

		word = Read16u(getAddress + (address & 0xffff));
		SA1.OpenBus = (uint8_t) (word >> 8);
		return word;
	}

	switch ((intptr_t) getAddress)
	{
		case MAP_LOROM_SRAM:
		case MAP_HIROM_SRAM:
		case MAP_SA1RAM:
			SA1RecordRAMRead(Memory->SRAM + (address & 0x3ffff));
			SA1RecordRAMRead(Memory->SRAM + ((address + 1) & 0x3ffff));
			word = Read16u(Memory->SRAM + (address & 0x3ffff));
			SA1.OpenBus = (uint8_t) (word >> 8);
			return word;
		case MAP_BWRAM:
			SA1RecordRAMRead(SA1Extra.BWRAM + (address & 0x1fff));
			SA1RecordRAMRead(SA1Extra.BWRAM + ((address + 1) & 0x1fff));
			word = Read16u(SA1Extra.BWRAM + (address & 0x1fff));
			SA1.OpenBus = (uint8_t) (word >> 8);
			return word;
		default:
			SA1.OpenBus = SA1GetByte(address);
			return SA1.OpenBus | (SA1GetByte(address + 1) << 8);
	}
}

uint16_t SA1GetWordNone(uint32_t address)
{
	if (unlikely((address & MEMMAP_MASK) == MEMMAP_MASK))
	{
		SA1.OpenBus = SA1GetByte(address);
		return SA1.OpenBus | (SA1GetByte(address + 1) << 8);
	}

	return SA1GetWordAligned(address);
}

uint16_t SA1GetWordBank(uint32_t address)
{
	if (unlikely((address & MEMMAP_MASK) == MEMMAP_MASK))
	{
		PC_t a;
		SA1.OpenBus = SA1GetByte(address);
		a.xPBPC = address;
		a.W.xPC++;
		return SA1.OpenBus | (SA1GetByte(a.xPBPC) << 8);
	}

	return SA1GetWordAligned(address);
}

uint16_t SA1GetWordPage(uint32_t address)
{
	if (unlikely((address & 0xff) == 0xff))
	{
		PC_t a;
		SA1.OpenBus = SA1GetByte(address);
		a.xPBPC = address;
		a.B.xPCl++;
		return SA1.OpenBus | (SA1GetByte(a.xPBPC) << 8);
	}

	return SA1GetWordAligned(address);
}

void SA1SetByte(uint8_t byte, uint32_t address)
{
	int32_t block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* setAddress = SA1Extra.Map[block];
	SA1.WaitAddress = 0;
	SA1.WaitCounter = 0;

	switch ((intptr_t) setAddress)
	{
		case MAP_PPU:
			SA1Set(byte, address & 0xffff);
			return;
		case MAP_LOROM_SRAM:
		case MAP_HIROM_SRAM:
		case MAP_SA1RAM:
		{
			uint8_t* ptr = Memory->SRAM + (address & 0x3ffff);
			*ptr = byte;
			return;
		}
		case MAP_BWRAM:
		{
			uint8_t* ptr = SA1Extra.BWRAM + (address & 0x1fff);
			*ptr = byte;
			return;
		}
		case MAP_BWRAM_BITMAP:
			address -= 0x600000;

			if (SA1Extra.UseVirtualBitmapFormat2)
			{
				uint8_t* ptr = Memory->SRAM + ((address >> 2) & 0x3ffff);
				*ptr &= ~(3 << ((address & 3) << 1));
				*ptr |= (byte & 3) << ((address & 3) << 1);
			}
			else
			{
				uint8_t* ptr = Memory->SRAM + ((address >> 1) & 0x3ffff);
				*ptr &= ~(15 << ((address & 1) << 2));
				*ptr |= (byte & 15) << ((address & 1) << 2);
			}

			return;
		case MAP_BWRAM_BITMAP2:
			address = (address & 0xffff) - 0x6000;

			if (SA1Extra.UseVirtualBitmapFormat2)
			{
				uint8_t* ptr = SA1Extra.BWRAM + ((address >> 2) & 0x3ffff);
				*ptr &= ~(3 << ((address & 3) << 1));
				*ptr |= (byte & 3) << ((address & 3) << 1);
			}
			else
			{
				uint8_t* ptr = SA1Extra.BWRAM + ((address >> 1) & 0x3ffff);
				*ptr &= ~(15 << ((address & 1) << 2));
				*ptr |= (byte & 15) << ((address & 1) << 2);
			}

			return;
		default:
			if (setAddress >= (uint8_t*) MAP_LAST)
			{
				uint8_t* ptr = setAddress + (address & 0xffff);
				*ptr = byte;
			}

			return;
	}
}

static void SA1SetWordAligned(uint16_t word, uint32_t address)
{
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* setAddress = SA1Extra.Map[block];

	if (likely(setAddress >= (uint8_t*) MAP_LAST))
	{
		if (Memory->BlockMapType[block] != MAP_TYPE_ROM)
		{
			uint8_t* addr = setAddress + (address & 0xffff);
			CPU.WaitAddress = 0;
			CPU.WaitCounter = 0;
			Write16u(addr, word);
		}

		return;
	}

	SA1SetByte((uint8_t) word, address);
	SA1SetByte(word >> 8, address + 1);
}

void SA1SetWordNone(uint16_t word, uint32_t address)
{
	if (unlikely((address & MEMMAP_MASK) == MEMMAP_MASK))
	{
		SA1SetByte((uint8_t) word, address);
		SA1SetByte(word >> 8, address + 1);
		return;
	}

	SA1SetWordAligned(word, address);
}

void SA1SetWordBank(uint16_t word, uint32_t address)
{
	if (unlikely((address & MEMMAP_MASK) == MEMMAP_MASK))
	{
		PC_t a;
		SA1SetByte((uint8_t) word, address);
		a.xPBPC = address;
		a.W.xPC++;
		SA1SetByte(word >> 8, a.xPBPC);
		return;
	}

	SA1SetWordAligned(word, address);
}

void SA1SetWordPage(uint16_t word, uint32_t address)
{
	if (unlikely((address & 0xff) == 0xff))
	{
		PC_t a;
		SA1SetByte((uint8_t) word, address);
		a.xPBPC = address;
		a.B.xPCl++;
		SA1SetByte(word >> 8, a.xPBPC);
		return;
	}

	SA1SetWordAligned(word, address);
}

void SA1SetPCBase(uint32_t address)
{
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* getAddress = SA1Extra.Map[block];
	SA1.Registers.PBPC = address & 0xffffff;
	SA1.ShiftedPB = address & 0xff0000;

	switch ((intptr_t) getAddress)
	{
		case MAP_LOROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				SA1.PCBase = NULL;
			else
				SA1.PCBase = Memory->SRAM + ((((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask) - (address & 0xffff);

			return;
		case MAP_HIROM_SRAM:
			if ((Memory->SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
				SA1.PCBase = NULL;
			else
				SA1.PCBase = Memory->SRAM + (((address & 0x7fff) - 0x6000 + ((address & 0x1f0000) >> 3)) & Memory->SRAMMask) - (address & 0xffff);

			return;
		case MAP_BWRAM:
			SA1.PCBase = SA1Extra.BWRAM - 0x6000 - (address & 0x8000);
			return;
		case MAP_SA1RAM:
			SA1.PCBase = Memory->SRAM;
			return;
		default:
			if (getAddress < (uint8_t*) MAP_LAST)
				SA1.PCBase = NULL;
			else
				SA1.PCBase = getAddress;

			return;
	}
}
