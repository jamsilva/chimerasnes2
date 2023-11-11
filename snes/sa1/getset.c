#include "controls.h"
#include "cpuexec.h"
#include "dma.h"
#include "ppu.h"
#include "sdd1.h"
#include "spc7110.h"

uint8_t GetSA1(uint16_t address)
{
	uint8_t byte;

	switch (address)
	{
		case 0x2300:
			return (uint8_t) ((Memory->FillRAM[0x2209] & 0x5f) | (CPU.IRQActive & (SA1_IRQ_SOURCE | SA1_DMA_IRQ_SOURCE)));
		case 0x2301:
			return (Memory->FillRAM[0x2200] & 0xf) | (Memory->FillRAM[0x2301] & 0xf0);
		case 0x2306:
			return (uint8_t)  SA1.Sum;
		case 0x2307:
			return (uint8_t) (SA1.Sum >> 8);
		case 0x2308:
			return (uint8_t) (SA1.Sum >> 16);
		case 0x2309:
			return (uint8_t) (SA1.Sum >> 24);
		case 0x230a:
			return (uint8_t) (SA1.Sum >> 32);
		case 0x230b:
			return SA1.CumulativeOverflow ? 0x80 : 0;
		case 0x230c:
			return Memory->FillRAM[0x230c];
		case 0x230d:
			byte = Memory->FillRAM[0x230d];

			if (Memory->FillRAM[0x2258] & 0x80)
				SA1ReadVariableLengthData(true, false);

			return byte;
		case 0x230e: /* version code register */
			return 0x23;
		default:
			return Memory->FillRAM[address];
	}
}

void SetSA1(uint8_t byte, uint16_t address)
{
	if (address < 0x2200 || address > 0x22ff)
		return;

	switch (address)
	{
		case 0x2200:
			SA1.Waiting = (bool) (byte & 0x60);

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
					SA1.Executing = !SA1.Waiting && SA1.Opcodes;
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
				SA1.IRQActive |= TIMER_IRQ_SOURCE;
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
				SA1.IRQActive &= ~TIMER_IRQ_SOURCE;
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
			SetSA1MemMap(address & ~0x2220, byte);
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
				SA1.InCharDMA = false;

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

			SA1.InCharDMA = true;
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
			SA1.VirtualBitmapFormat = (byte & 0x80) ? 2 : 4;
			Memory->FillRAM[address] = byte;
			return;
		case 0x224f:
			Memory->FillRAM[address] = byte;

			if ((Memory->FillRAM[0x2230] & 0xb0) != 0xa0) /* Char conversion 2 DMA disabled */
				return;

			memmove(Memory->ROM + MAX_ROM_SIZE - 0x10000 + SA1.InCharDMA * 16, Memory->FillRAM + 0x2240, 16);
			SA1.InCharDMA = (SA1.InCharDMA + 1) & 7;

			if ((SA1.InCharDMA & 3) == 0)
				SA1CharConv2();

			return;
		case 0x2250:
			if (byte & 2)
				SA1.Sum = 0;

			SA1.ArithmeticOp = byte & 3;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2251:
			SA1.Op1 = (SA1.Op1 & 0xff00) | byte;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2252:
			SA1.Op1 = (SA1.Op1 & 0xff) | (byte << 8);
			Memory->FillRAM[address] = byte;
			return;
		case 0x2253:
			SA1.Op2 = (SA1.Op2 & 0xff00) | byte;
			Memory->FillRAM[address] = byte;
			return;
		case 0x2254:
			SA1.Op2 = (SA1.Op2 & 0xff) | (byte << 8);

			switch (SA1.ArithmeticOp)
			{
				case 0: /* multiply */
					SA1.Sum = (int16_t) SA1.Op1 * (int16_t) SA1.Op2;
					SA1.Op2 = 0;
					break;
				case 1: /* divide */
					if (SA1.Op2 != 0)
					{
						int16_t  dividend = (int16_t) SA1.Op1;
						uint16_t divisor = (uint16_t) SA1.Op2;
						uint32_t dividend_ext = dividend + (uint32_t) divisor * 65536;
						uint16_t remainder = dividend_ext % divisor;
						uint16_t quotient = dividend_ext / divisor;
						SA1.Sum = (remainder << 16) | quotient;
					}
					else
						SA1.Sum = 0;

					SA1.Op1 = 0;
					SA1.Op2 = 0;
					break;
				case 2: /* cumulative sum */
				default:
					SA1.Sum += (int16_t) SA1.Op1 * (int16_t) SA1.Op2;
					SA1.CumulativeOverflow = (SA1.Sum >= (((int64_t) 1) << 40));
					SA1.Sum &= (((uint64_t) 1) << 40) - 1;
					SA1.Op2 = 0;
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
			SA1.variable_bit_pos = 0;
			SA1ReadVariableLengthData(false, true);
			return;
		default:
			Memory->FillRAM[address] = byte;
			return;
	}
}
