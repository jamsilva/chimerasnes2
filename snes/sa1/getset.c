#include "new/sa1.h"

#include "new/config.h"

static inline void SA1CharConv2(void)
{
	int32_t  l, b;
	uint32_t dest = Memory->FillRAM[0x2235] | (Memory->FillRAM[0x2236] << 8);
	uint32_t offset = (SA1Extra.InCharDMA & 7) ? 0 : 1;
	uint8_t* from = Memory->ROM + MAX_ROM_SIZE - 0x10000 + offset * 64;
	uint8_t* to;

	switch (Memory->FillRAM[0x2231] & 3)
	{
		case 0: /* depth = 8, bits = 64, offset shift = 6 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 6);

			for (l = 0; l < 8; l++, from += 8, to += 2)
			{
				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					to[0]  = (to[0]  << 1) | ((r >> 0) & 1);
					to[1]  = (to[1]  << 1) | ((r >> 1) & 1);
					to[16] = (to[16] << 1) | ((r >> 2) & 1);
					to[17] = (to[17] << 1) | ((r >> 3) & 1);
					to[32] = (to[32] << 1) | ((r >> 4) & 1);
					to[33] = (to[33] << 1) | ((r >> 5) & 1);
					to[48] = (to[48] << 1) | ((r >> 6) & 1);
					to[49] = (to[49] << 1) | ((r >> 7) & 1);
				}
			}

			break;
		case 1: /* depth = 4, bits = 32, offset shift = 5 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 5);

			for (l = 0; l < 8; l++, from += 8, to += 2)
			{
				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					to[0]  = (to[0]  << 1) | ((r >> 0) & 1);
					to[1]  = (to[1]  << 1) | ((r >> 1) & 1);
					to[16] = (to[16] << 1) | ((r >> 2) & 1);
					to[17] = (to[17] << 1) | ((r >> 3) & 1);
				}
			}

			break;
		default: /* depth = 2, bits = 16, offset shift = 4 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 4);

			for (l = 0; l < 8; l++, from += 8, to += 2)
			{
				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					to[0] = (to[0] << 1) | ((r >> 0) & 1);
					to[1] = (to[1] << 1) | ((r >> 1) & 1);
				}
			}

			break;
	}
}

static void SA1DMA(void)
{
	uint32_t src = Memory->FillRAM[0x2232] | (Memory->FillRAM[0x2233] << 8) | (Memory->FillRAM[0x2234] << 16);
	uint32_t dst = Memory->FillRAM[0x2235] | (Memory->FillRAM[0x2236] << 8) | (Memory->FillRAM[0x2237] << 16);
	uint32_t len = Memory->FillRAM[0x2238] | (Memory->FillRAM[0x2239] << 8);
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
		default:
		case 2:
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
	{
		SA1.Flags |= IRQ_FLAG;
		SA1.IRQActive |= SA1_DMA_IRQ_SOURCE;
	}
}

static void SA1ReadVariableLengthData(bool inc, bool no_shift)
{
	uint8_t  shift, s;
	uint32_t data;
	uint32_t addr  = Memory->FillRAM[0x2259] | (Memory->FillRAM[0x225a] << 8) | (Memory->FillRAM[0x225b] << 16);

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
	Memory->FillRAM[0x230c] = (uint8_t)  data;
	Memory->FillRAM[0x230d] = (uint8_t) (data >> 8);

	if (!inc)
		return;

	SA1Extra.VariableBitPos = (shift + SA1Extra.VariableBitPos) & 15;
	Memory->FillRAM[0x2259] = (uint8_t)  addr;
	Memory->FillRAM[0x225a] = (uint8_t) (addr >> 8);
	Memory->FillRAM[0x225b] = (uint8_t) (addr >> 16);
}

uint8_t SA1Get(uint16_t address)
{
	uint8_t byte;

	switch (address)
	{
		case 0x2300:
			return (uint8_t) ((Memory->FillRAM[0x2209] & 0x5f) |
			                  (CPU.IRQActive & OTHER_CPU_IRQ_SOURCE ? 0x80 : 0) |
			                  (CPU.IRQActive & SA1_DMA_IRQ_SOURCE   ? 0x20 : 0));
		case 0x2301:
			return (Memory->FillRAM[0x2200] & 0xf) | (Memory->FillRAM[address] & 0xf0);
		case 0x2306:
			return (uint8_t)  SA1Extra.CumulativeSum;
		case 0x2307:
			return (uint8_t) (SA1Extra.CumulativeSum >> 8);
		case 0x2308:
			return (uint8_t) (SA1Extra.CumulativeSum >> 16);
		case 0x2309:
			return (uint8_t) (SA1Extra.CumulativeSum >> 24);
		case 0x230a:
			return (uint8_t) (SA1Extra.CumulativeSum >> 32);
		case 0x230b:
			return SA1Extra.CumulativeOverflow ? 0x80 : 0;
		case 0x230d:
			byte = Memory->FillRAM[address];

			if (Memory->FillRAM[0x2258] & 0x80)
				SA1ReadVariableLengthData(true, false);

			return byte;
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
					SA1.Flags |= IRQ_FLAG;
					SA1.IRQActive |= OTHER_CPU_IRQ_SOURCE;
					SA1.Executing = !SA1Extra.Waiting && SA1.Opcodes;
				}
			}

			if (byte & 0x10) /* SA-1 NMI control */
			{
				Memory->FillRAM[0x2301] |= 0x10;

				if (Memory->FillRAM[0x220a] & 0x10)
					Memory->FillRAM[0x220b] &= ~0x10;
			}

			Memory->FillRAM[address] = byte;
			return;
		case 0x2201: /* S-CPU interrupt enable */
			if (((byte ^ Memory->FillRAM[address]) & 0x80) && (Memory->FillRAM[0x2300] & byte & 0x80)) /* IRQ */
			{
				Memory->FillRAM[0x2202] &= ~0x80;
				SetIRQSource(OTHER_CPU_IRQ_SOURCE);
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x20) && (Memory->FillRAM[0x2300] & byte & 0x20)) /* NMI */
			{
				Memory->FillRAM[0x2202] &= ~0x20;
				SetIRQSource(SA1_DMA_IRQ_SOURCE);
			}

			Memory->FillRAM[address] = byte;
			return;
		case 0x2202: /* S-CPU interrupt clear */
			if (byte & 0x80) /* IRQ */
			{
				Memory->FillRAM[0x2300] &= ~0x80;
				ClearIRQSource(OTHER_CPU_IRQ_SOURCE);
			}

			if (byte & 0x20) /* NMI */
			{
				Memory->FillRAM[0x2300] &= ~0x20;
				ClearIRQSource(SA1_DMA_IRQ_SOURCE);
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
				SetIRQSource(OTHER_CPU_IRQ_SOURCE);
			}

			return;
		case 0x220a: /* SA-1 interrupt enable */
			if (((byte ^ Memory->FillRAM[address]) & 0x80) && (Memory->FillRAM[0x2301] & byte & 0x80)) /* IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x80;
				SA1.Flags |= IRQ_FLAG;
				SA1.IRQActive |= OTHER_CPU_IRQ_SOURCE;
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x40) && (Memory->FillRAM[0x2301] & byte & 0x40)) /* Timer IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x40;
				SA1.Flags |= IRQ_FLAG;
				SA1.IRQActive |= SA1_TIMER_IRQ_SOURCE;
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x20) && (Memory->FillRAM[0x2301] & byte & 0x20)) /* DMA IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x20;
				SA1.Flags |= IRQ_FLAG;
				SA1.IRQActive |= SA1_DMA_IRQ_SOURCE;
			}

			if (((byte ^ Memory->FillRAM[address]) & 0x10) && (Memory->FillRAM[0x2301] & byte & 0x10)) /* NMI */
				Memory->FillRAM[0x220b] &= ~0x10;

			Memory->FillRAM[address] = byte;
			return;
		case 0x220b: /* SA-1 interrupt clear */
			if (byte & 0x80) /* IRQ */
			{
				SA1.IRQActive &= ~OTHER_CPU_IRQ_SOURCE;
				Memory->FillRAM[0x2301] &= ~0x80;
			}

			if (byte & 0x40) /* Timer IRQ */
			{
				SA1.IRQActive &= ~SA1_TIMER_IRQ_SOURCE;
				Memory->FillRAM[0x2301] &= ~0x40;
			}

			if (byte & 0x20) /* DMA IRQ */
			{
				SA1.IRQActive &= ~SA1_DMA_IRQ_SOURCE;
				Memory->FillRAM[0x2301] &= ~0x20;
			}

			if (byte & 0x10) /* NMI */
				Memory->FillRAM[0x2301] &= ~0x10;

			if (!SA1.IRQActive)
				SA1.Flags &= ~IRQ_FLAG;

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
				SetIRQSource(SA1_DMA_IRQ_SOURCE);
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
					SA1Extra.CumulativeSum = (int16_t) SA1Extra.Op1 * (int16_t) SA1Extra.Op2;
					SA1Extra.Op2 = 0;
					break;
				case 1: /* divide */
					if (SA1Extra.Op2 != 0)
					{
						int16_t  dividend = (int16_t) SA1Extra.Op1;
						uint16_t divisor = (uint16_t) SA1Extra.Op2;
						uint32_t dividend_ext = dividend + (uint32_t) divisor * 65536;
						uint16_t remainder = dividend_ext % divisor;
						uint16_t quotient = dividend_ext / divisor;
						SA1Extra.CumulativeSum = (remainder << 16) | quotient;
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

uint8_t SA1GetByte(uint32_t address)
{
	uint8_t* getAddress = SA1Extra.Map[(address & 0xffffff) >> MEMMAP_SHIFT];

	if (getAddress >= (uint8_t*) MAP_LAST)
		return getAddress[address & 0xffff];

	switch ((intptr_t) getAddress)
	{
		case MAP_PPU:
			return SA1Get(address & 0xffff);
		case MAP_LOROM_SRAM:
		case MAP_HIROM_SRAM:
		case MAP_SA1RAM:
			return Memory->SRAM[address & 0x3ffff];
		case MAP_BWRAM:
			return SA1Extra.BWRAM[address & 0x1fff];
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

uint16_t SA1GetWord(uint32_t address, wrap_t w)
{
	PC_t a;
	SA1.OpenBus = SA1GetByte(address);

	switch (w)
	{
		case WRAP_PAGE:
			a.xPBPC = address;
			a.B.xPCl++;
			return SA1.OpenBus | (SA1GetByte(a.xPBPC) << 8);
		case WRAP_BANK:
			a.xPBPC = address;
			a.W.xPC++;
			return SA1.OpenBus | (SA1GetByte(a.xPBPC) << 8);
		case WRAP_NONE:
		default:
			return SA1.OpenBus | (SA1GetByte(address + 1) << 8);
	}
}

void SA1SetByte(uint8_t byte, uint32_t address)
{
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* setAddress;
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;

	if (Memory->BlockMapType[block] == MAP_TYPE_ROM)
		return;

	setAddress = SA1Extra.Map[block];

	if (setAddress >= (uint8_t*) MAP_LAST)
	{
		setAddress[address & 0xffff] = byte;
		return;
	}

	switch ((intptr_t) setAddress)
	{
		case MAP_PPU:
			SA1Set(byte, address & 0xffff);
			return;
		case MAP_LOROM_SRAM:
		case MAP_HIROM_SRAM:
		case MAP_SA1RAM:
			Memory->SRAM[address & 0x3ffff] = byte;
			return;
		case MAP_BWRAM:
			SA1Extra.BWRAM[address & 0x1fff] = byte;
			return;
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
			return;
	}
}

void SA1SetWord(uint16_t word, uint32_t address, wrap_t w, writeorder_t o)
{
	PC_t a;

	if (!o)
		SA1SetByte((uint8_t) word, address);

	switch (w)
	{
		case WRAP_PAGE:
			a.xPBPC = address;
			a.B.xPCl++;
			SA1SetByte(word >> 8, a.xPBPC);
			break;
		case WRAP_BANK:
			a.xPBPC = address;
			a.W.xPC++;
			SA1SetByte(word >> 8, a.xPBPC);
			break;
		case WRAP_NONE:
			SA1SetByte(word >> 8, address + 1);
			break;
	}

	if (o)
		SA1SetByte((uint8_t) word, address);
}

void SA1SetPCBase(uint32_t address)
{
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* getAddress = SA1Extra.Map[block];
	SA1.Registers.PBPC = address & 0xffffff;
	SA1.ShiftedPB = address & 0xff0000;

	if (getAddress >= (uint8_t*) MAP_LAST)
	{
		SA1.PCBase = getAddress;
		return;
	}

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
				SA1.PCBase = Memory->SRAM + (((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask) - (address & 0xffff);

			return;
		case MAP_BWRAM:
			SA1.PCBase = SA1Extra.BWRAM - 0x6000 - (address & 0x8000);
			return;
		case MAP_SA1RAM:
			SA1.PCBase = Memory->SRAM;
			return;
		default:
			SA1.PCBase = NULL;
			return;
	}
}
