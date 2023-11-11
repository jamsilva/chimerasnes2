#include "chisnes.h"
#include "memmap.h"
#include "sa1.h"
#include "cpuexec.h"

static void SA1SetBWRAMMemMap(uint8_t);
static void SA1SetMemMap(int32_t, uint8_t);
static void SA1CharConv2();
static void SA1DMA();
static void SA1ReadVariableLengthData(bool, bool);

void SA1Init()
{
	memset(Memory->FillRAM + 0x2200, 0, 0x200);
	Memory->FillRAM[0x2200] = 0x20;
	Memory->FillRAM[0x2220] = 0x00;
	Memory->FillRAM[0x2221] = 0x01;
	Memory->FillRAM[0x2222] = 0x02;
	Memory->FillRAM[0x2223] = 0x03;
	Memory->FillRAM[0x2228] = 0x0f;
	SA1.IRQActive = false;
	SA1.WaitingForInterrupt = false;
	SA1Extra.Waiting = false;
	SA1.Flags = 0;
	SA1.Executing = false;
	SA1.WaitCounter = 0; /* old */
	SA1Extra.Op1 = 0;
	SA1Extra.Op2 = 0;
	SA1Extra.ArithmeticOp = 0;
	SA1Extra.CumulativeSum = 0;
	SA1Extra.CumulativeOverflow = false;
	SA1.Opcodes = NULL;
	SA1Extra.InCharDMA = false; /* uosnes added */
}

void SA1Reset(void)
{
	SA1.Registers.PBPC = Memory->FillRAM[0x2203] | (Memory->FillRAM[0x2204] << 8);
	SA1.Registers.SL = 0xff;
	SA1.Registers.SH = 1;
	SA1.Registers.D.W = SA1.Registers.P.W = 0;
	SA1.Registers.XH = SA1.Registers.YH = 0;
	SA1.ShiftedPB = SA1.ShiftedDB = SA1.Registers.DB = 0;
	SA1SetFlags(MEMORY | INDEX | IRQ | EMULATION);
	SA1ClearFlags(DECIMAL);
	SA1.WaitingForInterrupt = false;
	SA1.PCBase = NULL;
	SA1SetPCBase(SA1.Registers.PBPC);
	SA1.Opcodes = SA1OpcodesE1;
	SA1.OpLengths = OpLengthsM1X1;
	SA1UnpackStatus();
	SA1FixCycles();
	SA1.Executing = true;
	SA1.WaitCounter = 0; /* old */
	SA1Extra.BWRAM = Memory->SRAM;
	Memory->FillRAM[0x2225] = 0;
}

static void SA1SetBWRAMMemMap(uint8_t val)
{
	if (val & 0x80)
	{
		for (int c = 0; c < 0x400; c += 16)
		{
			SA1Extra.Map     [c + 6] = SA1Extra.Map     [c + 0x806] = (uint8_t*) MAP_BWRAM_BITMAP2;
			SA1Extra.Map     [c + 7] = SA1Extra.Map     [c + 0x807] = (uint8_t*) MAP_BWRAM_BITMAP2;
			SA1Extra.WriteMap[c + 6] = SA1Extra.WriteMap[c + 0x806] = (uint8_t*) MAP_BWRAM_BITMAP2;
			SA1Extra.WriteMap[c + 7] = SA1Extra.WriteMap[c + 0x807] = (uint8_t*) MAP_BWRAM_BITMAP2;
		}

		SA1Extra.BWRAM = Memory->SRAM + (val & 0x7f) * 0x2000 / 4;
		return;
	}

	for (int c = 0; c < 0x400; c += 16)
	{
		SA1Extra.Map     [c + 6] = SA1Extra.Map     [c + 0x806] = (uint8_t*) MAP_BWRAM;
		SA1Extra.Map     [c + 7] = SA1Extra.Map     [c + 0x807] = (uint8_t*) MAP_BWRAM;
		SA1Extra.WriteMap[c + 6] = SA1Extra.WriteMap[c + 0x806] = (uint8_t*) MAP_BWRAM;
		SA1Extra.WriteMap[c + 7] = SA1Extra.WriteMap[c + 0x807] = (uint8_t*) MAP_BWRAM;
	}

	SA1Extra.BWRAM = Memory->SRAM + (val & 0x1f) * 0x2000;
}

static void SA1SetMemMap(int32_t which1, uint8_t map)
{
	int32_t c, i;
	int32_t start = which1 * 0x100 + 0xc00;
	int32_t start2 = which1 * 0x200;

	if (which1 >= 2)
		start2 += 0x400;

	for (c = 0; c < 0x100; c += 16)
	{
		uint8_t* block = Memory->ROM + (map & 7) * 0x100000 + (c << 12);

		for (i = c; i < c + 16; i++)
			Memory->Map[start + i] = SA1Extra.Map[start + i] = block;
	}

	if (map & 0x80)
		which1 = map;

	which1 &= 7;

	for (c = 0; c < 0x200; c += 16)
	{
		uint8_t* block = Memory->ROM + which1 * 0x100000 + (c << 11) - 0x8000;

		for (i = c + 8 ; i < c + 16 ; i++)
			Memory->Map[start2 + i] = SA1Extra.Map[start2 + i] = block;
	}
}

static void SA1CharConv2()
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

			for (l = 0; l < 8; l++, from += 8)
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

				to += 2;
			}

			break;
		case 1: /* depth = 4, bits = 32, offset shift = 5 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 5);

			for (l = 0; l < 8; l++, from += 8)
			{
				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					to[0]  = (to[0]  << 1) | ((r >> 0) & 1);
					to[1]  = (to[1]  << 1) | ((r >> 1) & 1);
					to[16] = (to[16] << 1) | ((r >> 2) & 1);
					to[17] = (to[17] << 1) | ((r >> 3) & 1);
				}

				to += 2;
			}

			break;
		default: /* depth = 2, bits = 16, offset shift = 4 */
			to = Memory->FillRAM + 0x3000 + (dest & 0x7ff) + (offset << 4);

			for (l = 0; l < 8; l++, from += 8)
			{
				for (b = 0; b < 8; b++)
				{
					uint8_t r = from[b];
					to[0] = (to[0] << 1) | ((r >> 0) & 1);
					to[1] = (to[1] << 1) | ((r >> 1) & 1);
				}

				to += 2;
			}

			break;
	}
}

static void SA1DMA()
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
			return (uint8_t) ((Memory->FillRAM[0x2209] & 0x5f) | (CPU.IRQActive & SA1_IRQ_SOURCE ? 0x80 : 0) | (CPU.IRQActive & SA1_DMA_IRQ_SOURCE ? 0x20 : 0));
		case 0x2301:
			return (Memory->FillRAM[0x2200] & 0xf) | (Memory->FillRAM[0x2301] & 0xf0);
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
		case 0x230c:
			return Memory->FillRAM[0x230c];
		case 0x230d:
			byte = Memory->FillRAM[0x230d];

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
	if (address < 0x2200 || address > 0x22ff)
		return;

	switch (address)
	{
		case 0x2200:
			SA1Extra.Waiting = (bool) (byte & 0x60);

			if (!(byte & 0x20) && (Memory->FillRAM[0x2200] & 0x20))
				SA1Reset();

			if (byte & 0x80) /* SA-1 IRQ control */
			{
				Memory->FillRAM[0x2301] |= 0x80;

				if (Memory->FillRAM[0x220a] & 0x80)
				{
					Memory->FillRAM[0x220b] &= ~0x80;
					SA1.Flags |= IRQ_FLAG;
					SA1.IRQActive |= SNES_IRQ_SOURCE;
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
			if (((byte ^ Memory->FillRAM[0x2201]) & 0x80) && (Memory->FillRAM[0x2300] & byte & 0x80)) /* IRQ */
			{
				Memory->FillRAM[0x2202] &= ~0x80;
				SetIRQSource(SA1_IRQ_SOURCE);
			}

			if (((byte ^ Memory->FillRAM[0x2201]) & 0x20) && (Memory->FillRAM[0x2300] & byte & 0x20)) /* NMI */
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
				ClearIRQSource(SA1_IRQ_SOURCE);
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
				SetIRQSource(SA1_IRQ_SOURCE);
			}

			return;
		case 0x220a: /* SA-1 interrupt enable */
			if (((byte ^ Memory->FillRAM[0x220a]) & 0x80) && (Memory->FillRAM[0x2301] & byte & 0x80)) /* IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x80;
				SA1.Flags |= IRQ_FLAG;
				SA1.IRQActive |= SNES_IRQ_SOURCE;
			}

			if (((byte ^ Memory->FillRAM[0x220a]) & 0x40) && (Memory->FillRAM[0x2301] & byte & 0x40)) /* Timer IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x40;
				SA1.Flags |= IRQ_FLAG;
				SA1.IRQActive |= SA1_TIMER_IRQ_SOURCE;
			}

			if (((byte ^ Memory->FillRAM[0x220a]) & 0x20) && (Memory->FillRAM[0x2301] & byte & 0x20)) /* DMA IRQ */
			{
				Memory->FillRAM[0x220b] &= ~0x20;
				SA1.Flags |= IRQ_FLAG;
				SA1.IRQActive |= SA1_DMA_IRQ_SOURCE;
			}

			if (((byte ^ Memory->FillRAM[0x220a]) & 0x10) && (Memory->FillRAM[0x2301] & byte & 0x10)) /* NMI */
				Memory->FillRAM[0x220b] &= ~0x10;

			Memory->FillRAM[address] = byte;
			return;
		case 0x220b: /* SA-1 interrupt clear */
			if (byte & 0x80) /* IRQ */
			{
				SA1.IRQActive &= ~SNES_IRQ_SOURCE;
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
			SA1SetMemMap(address & ~0x2220, byte);
			Memory->FillRAM[address] = byte;
			return;
		case 0x2224:
			Memory->BWRAM = Memory->SRAM + (byte & 0x1f) * 0x2000;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2225:
			if (byte != Memory->FillRAM[address])
				SA1SetBWRAMMemMap(byte);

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
			SA1Extra.VirtualBitmapFormat = (byte & 0x80) ? 2 : 4;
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
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* getAddress = SA1Extra.Map[block];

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

			if (SA1Extra.VirtualBitmapFormat == 2)
				return (Memory->SRAM[(address >> 2) & 0x3ffff] >> ((address & 3) << 1)) & 3;
			else
				return (Memory->SRAM[(address >> 1) & 0x3ffff] >> ((address & 1) << 2)) & 15;

		case MAP_BWRAM_BITMAP2:
			address = (address & 0xffff) - 0x6000;

			if (SA1Extra.VirtualBitmapFormat == 2)
				return (SA1Extra.BWRAM[(address >> 2) & 0x3ffff] >> ((address & 3) << 1)) & 3;
			else
				return (SA1Extra.BWRAM[(address >> 1) & 0x3ffff] >> ((address & 1) << 2)) & 15;
		case MAP_NONE:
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
	uint8_t* setAddress = SA1Extra.WriteMap[block];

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
			Memory->SRAM[address & 0xffff] = byte;
			return;
		case MAP_BWRAM:
			SA1Extra.BWRAM[address & 0x1fff] = byte;
			return;
		case MAP_BWRAM_BITMAP:
			address -= 0x600000;

			if (SA1Extra.VirtualBitmapFormat == 2)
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

			if (SA1Extra.VirtualBitmapFormat == 2)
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
		case MAP_NONE:
		default:
			return;
	}
}

void SA1SetWord(uint16_t Word, uint32_t address, wrap_t w, writeorder_t o)
{
	PC_t a;

	if (!o)
		SA1SetByte((uint8_t) Word, address);

	switch (w)
	{
		case WRAP_PAGE:
			a.xPBPC = address;
			a.B.xPCl++;
			SA1SetByte(Word >> 8, a.xPBPC);
			break;
		case WRAP_BANK:
			a.xPBPC = address;
			a.W.xPC++;
			SA1SetByte(Word >> 8, a.xPBPC);
			break;
		case WRAP_NONE:
		default:
			SA1SetByte(Word >> 8, address + 1);
			break;
	}

	if (o)
		SA1SetByte((uint8_t) Word, address);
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

void SA1PostLoadState()
{
	SA1.ShiftedPB = (uint32_t) SA1.Registers.PB << 16;
	SA1.ShiftedDB = (uint32_t) SA1.Registers.DB << 16;
	SA1SetPCBase(SA1.Registers.PBPC);
	SA1UnpackStatus();
	SA1FixCycles();
	SA1Extra.VirtualBitmapFormat = (Memory->FillRAM[0x223f] & 0x80) ? 2 : 4;
	Memory->BWRAM = Memory->SRAM + (Memory->FillRAM[0x2224] & 7) * 0x2000;
	SA1SetBWRAMMemMap(Memory->FillRAM[0x2225]);
	SA1Extra.Waiting = (bool) (Memory->FillRAM[0x2200] & 0x60);
	SA1.Executing = !SA1Extra.Waiting;
}
