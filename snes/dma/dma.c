#include "chisnes.h"
#include "memmap.h"
#include "cpuexec.h"
#include "dma.h"
#include "sdd1.h"
#include "spc7110.h"
#include "spc7110dec.h"
#include "getset.h"

#include "new/config.h"
#include "new/ppu.h"
#include "new/sa1.h"

enum
{
	NMI_DMA_DELAY = 24
};

static const int32_t HDMAModeByteCounts[8] = {1, 2, 2, 4, 4, 4, 2, 4};
static uint8_t SDD1DecodeBuffer[0x10000];
uint8_t* HDMAMemPointers[8];

SDMA DMA[8];

static inline void HEventProcessingLoop(void)
{
	if (Settings.Chip == GSU)
	{
		while (CPUExtra.Cycles >= CPUExtra.NextEvent)
			DoHEventProcessingFX();
	}
	else
	{
		while (CPUExtra.Cycles >= CPUExtra.NextEvent)
			DoHEventProcessingNoFX();
	}
}

static inline bool AddCyclesInDMA(uint8_t dmaChannel)
{
	/* Add 8 cycles per byte, sync APU, and do HC related events.
	 * If HDMA was done in HEventProcessingLoop(), check if it used the same channel as DMA. */
	CPUAddCycles(SLOW_ONE_CYCLE);
	HEventProcessingLoop();
	bool ret = !(CPUExtra.HDMARanInDMA & BIT_AT(dmaChannel));
	CPUExtra.HDMARanInDMA = 0;
	return ret;
}

static uint8_t DMAGetByteFromCPU(const SDMA* d, const uint8_t* base, uint16_t p)
{
	(void) base;
	return CPUGetByte((d->ABank << 16) + p);
}

static uint8_t DMAGetByteFromBase(const SDMA* d, const uint8_t* base, uint16_t p)
{
	(void) d;
	return base[p];
}

static uint8_t (*const GetByteFunc[2])(const SDMA*, const uint8_t*, uint16_t) =
{&DMAGetByteFromCPU, &DMAGetByteFromBase};

static uint16_t Next026(uint8_t* bp)
{
	(void) bp;
	return 0;
}

static uint16_t Next15(uint8_t* bp)
{
	*bp ^= 1;
	return *bp;
}

static uint16_t Next37(uint8_t* bp)
{
	*bp = (*bp + 1) & ~BIT_AT(2);
	return *bp >> 1;
}

static uint16_t Next4(uint8_t* bp)
{
	*bp = (*bp + 1) & ~BIT_AT(2);
	return *bp;
}

static inline void SelectNext(uint16_t (**next)(uint8_t*), uint8_t transferMode)
{
	switch (transferMode)
	{
		case 0:
		case 2:
		case 6:
			*next = &Next026;
			break;
		case 1:
		case 5:
			*next = &Next15;
			break;
		case 3:
		case 7:
			*next = &Next37;
			break;
		case 4:
			*next = &Next4;
			break;
	}
}

static inline bool UpdateCounters(uint8_t channel, int32_t inc)
{
	SDMA* d = DMA + channel;
	d->DMACountOrHDMAIndirectAddress--;
	d->AAddress += inc;

	if (AddCyclesInDMA(channel))
		return true;

	CPUExtra.InDMA = false;
	CPUExtra.InDMAorHDMA = false;
	CPUExtra.InWRAMDMAorHDMA = false;
	CPUExtra.CurrentDMAorHDMAChannel = -1;
	return false;
}

static inline bool DMAFromCPUToPPU(uint16_t (*next)(uint8_t*), uint8_t (*getByte)(const SDMA*, const uint8_t*, uint16_t), uint8_t channel, int32_t inc, uint32_t count, uint8_t* bp, uint16_t* pp, const uint8_t* base)
{
	SDMA* d = DMA + channel;
	uint16_t p = *pp;
	uint16_t address = 0x2100 | *bp;

	while (count)
	{
		uint8_t work = getByte(d, base, p);
		SetPPU(work, address + d->BAddress);

		if (!UpdateCounters(channel, inc))
			return false;

		p += inc;
		address = 0x2100 | next(bp);
		count--;
	}

	*pp = p;
	return true;
}

static inline bool DMAFromCPUToPPURegister(void (*registerCall)(uint8_t), uint8_t channel, int32_t inc, uint32_t count, uint16_t* pp, const uint8_t* base)
{
	uint16_t p = *pp;

	do
	{
		uint8_t work = base[p];
		registerCall(work);

		if (!UpdateCounters(channel, inc))
			return false;

		p += inc;
	} while (--count > 0);

	*pp = p;
	return true;
}

static inline void SetInWRAMDMAorHDMA(const SDMA* d)
{
	CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
}

static inline void SetNothing(const SDMA* d)
{
	(void) d;
}

static inline bool DMAFromPPUToCPU(uint16_t (*next)(uint8_t*), void (*setter)(const SDMA*), uint8_t channel, int32_t inc, uint32_t count, uint8_t* bp)
{
	SDMA* d = DMA + channel;
	uint16_t address = 0x2100 | *bp;

	do
	{
		setter(d);
		CPUSetByte(GetPPU(address + d->BAddress), (d->ABank << 16) + d->AAddress);

		if (!UpdateCounters(channel, inc))
			return false;

		address = 0x2100 | next(bp);
	} while (--count > 0);

	return true;
}

bool DoDMA(uint8_t channel)
{
	int32_t inc;
	uint32_t count;
	SDMA* d = DMA + channel;
	uint8_t* inSDD1DMA = NULL;
	uint8_t* spc7110DMA = NULL;
	bool inSA1DMA = false;
	uint8_t b = 0;
	uint16_t (*next)(uint8_t*);
	CPUExtra.InDMA = true;
	CPUExtra.InDMAorHDMA = true;
	CPUExtra.CurrentDMAorHDMAChannel = channel;

	if ((d->ABank == 0x7E || d->ABank == 0x7F) && d->BAddress == 0x80 && !d->ReverseTransfer) /* Check invalid DMA first */
	{
		/* Attempting a DMA from WRAM to $2180 will not work, WRAM will not be written.
		 * Attempting a DMA from $2180 to WRAM will similarly not work,
		 * the value written is (initially) the CPU.OpenBus value.
		 * In either case, the address in $2181-3 is not incremented.
		 * Also, does an invalid DMA actually take time?
		 * I'd say yes, since 'invalid' is probably just the WRAM chip
		 * not being able to read and write itself at the same time
		 * And no, PPU.WRAM should not be updated. */
		bool ret = true;
		int32_t c = d->DMACountOrHDMAIndirectAddress;

		if (c == 0) /* Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0. */
			c = 0x10000;

		CPUAddCycles(SLOW_ONE_CYCLE); /* 8 cycles per channel */

		while (c) /* 8 cycles per byte */
		{
			d->DMACountOrHDMAIndirectAddress--;
			d->AAddress++;
			c--;

			if (AddCyclesInDMA(channel))
				continue;

			ret = false;
			break;
		}

		CPUExtra.InDMA = false;
		CPUExtra.InDMAorHDMA = false;
		CPUExtra.CurrentDMAorHDMAChannel = -1;
		return ret;
	}

	if (IPPU.RenderThisFrame && (d->BAddress == 0x18 || d->BAddress == 0x19)) /* Prepare for accessing $2118-2119 */
		FlushRedraw();

	inc = d->AAddressFixed ? 0 : (!d->AAddressDecrement ? 1 : -1);
	count = d->DMACountOrHDMAIndirectAddress;

	if (count == 0) /* Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0. */
		count = 0x10000;

	/* Prepare for custom chip DMA */
	if (Settings.Chip == S_DD1)
	{
		if (d->AAddressFixed && Memory->FillRAM[0x4801] > 0)
		{
			uint8_t* in_ptr = GetBasePointer(((d->ABank << 16) | d->AAddress));

			/* XXX: Should probably verify that we're DMAing from ROM?
			 * And somewhere we should make sure we're not running across a mapping boundary too. */
			inc = !d->AAddressDecrement ? 1 : -1;

			if (in_ptr)
			{
				in_ptr += d->AAddress;
				SDD1_decompress(SDD1DecodeBuffer, in_ptr, d->DMACountOrHDMAIndirectAddress);
			}

			inSDD1DMA = SDD1DecodeBuffer;
		}

		Memory->FillRAM[0x4801] = 0;
	}
	else if ((Settings.Chip & SPC7110) == SPC7110)
	{
		if (d->AAddress == 0x4800 || d->ABank == 0x50)
		{
			int32_t i, icount;
			spc7110DMA = (uint8_t*) malloc(sizeof(uint8_t) * d->DMACountOrHDMAIndirectAddress);

			for (i = 0; i < d->DMACountOrHDMAIndirectAddress; i++)
				spc7110DMA[i] = spc7110dec_read();

			icount = Read16u(s7r.reg48 + 0x09) - d->DMACountOrHDMAIndirectAddress;
			Write16s(s7r.reg48 + 0x09, icount);
			inc = 1;
			d->AAddress -= count;
		}
	}
	else if (Settings.Chip == SA_1)
	{
		if (SA1Extra.InCharDMA && d->BAddress == 0x18 && (d->ABank & 0xf0) == 0x40)
		{
			/* Perform packed bitmap to PPU character format conversion on the data
			 * before transmitting it to V-RAM via-DMA. */
			uint32_t i, j, k, l;
			uint32_t numChars = BIT_AT((Memory->FillRAM[0x2231] >> 2) & 7);
			uint32_t depthShift = (Memory->FillRAM[0x2231] & 3) == 0 ? 3 : (Memory->FillRAM[0x2231] & 3) == 1 ? 2 : 1;
			uint32_t depth = BIT_AT(depthShift);
			uint32_t bytesPerCharShift = depthShift + 3;
			uint32_t bytesPerLine = numChars << depthShift;
			uint32_t charLineBytes = numChars << bytesPerCharShift;
			uint32_t addr = QDIV(uint32_t, d->AAddress, charLineBytes) * charLineBytes;
			uint8_t* base = GetBasePointer((d->ABank << 16) + addr);
			uint8_t* buffer = Memory->ROM + MAX_ROM_SIZE - 0x10000;
			uint8_t* p = buffer;
			uint32_t addr_quotient = QDIV(uint32_t, d->AAddress, charLineBytes);
			uint32_t addr_remainder = d->AAddress - addr_quotient * charLineBytes;
			uint32_t incSA1 = charLineBytes - addr_remainder;
			uint32_t charCount = incSA1 >> bytesPerCharShift;
			uint8_t mask = 0;
			inSA1DMA = true;

			if (!base)
				base = Memory->ROM;

			base += addr;

			switch (depth)
			{
				case 2:
					mask = 1;
					break;
				case 4:
					mask = 17;
					break;
				case 8:
					mask = 49;
					break;
			}

			for (i = 0; i < count; i += incSA1, base += charLineBytes, incSA1 = charLineBytes, charCount = numChars)
			{
				uint8_t* line = base + (numChars - charCount) * depth;

				for (j = 0; j < charCount && p - buffer < count; j++, line += depth, p += mask & ~1)
				{
					uint8_t* q = line;

					for (k = 0; k < 8; k++, q += bytesPerLine, p += 2)
					{
						for (l = 0; l < depth; l++)
						{
							uint8_t r    =  q[l];
							p[0]         = (p[0]         << 1) | ((r >> 0) & 1);
							p[1]         = (p[1]         << 1) | ((r >> 1) & 1);
							p[16 & mask] = (p[16 & mask] << 1) | ((r >> 2) & 1);
							p[17 & mask] = (p[17 & mask] << 1) | ((r >> 3) & 1);
							p[32 & mask] = (p[32 & mask] << 1) | ((r >> 4) & 1);
							p[33 & mask] = (p[33 & mask] << 1) | ((r >> 5) & 1);
							p[48 & mask] = (p[48 & mask] << 1) | ((r >> 6) & 1);
							p[49 & mask] = (p[49 & mask] << 1) | ((r >> 7) & 1);
						}
					}
				}
			}
		}
	}

	/* Do Transfer */
	CPUAddCycles(SLOW_ONE_CYCLE); /* 8 cycles per channel */
	SelectNext(&next, d->TransferMode);

	if (!d->ReverseTransfer) /* CPU -> PPU */
	{
		const uint8_t* base;
		uint16_t p;
		bool inWRAM_DMA;
		uint32_t rem = count;
		bool result = true;
		void (*const *registerCalls)(uint8_t);
		uint8_t (*getByte)(const SDMA*, const uint8_t*, uint16_t);

		if (inSA1DMA) /* Settings for custom chip DMA */
		{
			base = Memory->ROM + (MAX_ROM_SIZE - 0x10000);
			p = 0;
			count = rem;
		}
		else if (inSDD1DMA)
		{
			base = inSDD1DMA;
			p = 0;
			count = rem;
		}
		else if (spc7110DMA)
		{
			base = spc7110DMA;
			p = 0;
			count = rem;
		}
		else
		{
			base = GetBasePointer((d->ABank << 16) + d->AAddress);
			p = d->AAddress;
			count = d->AAddressFixed ? rem : (uint32_t) (d->AAddressDecrement ? ((p & MEMMAP_MASK) + 1) : (MEMMAP_BLOCK_SIZE - (p & MEMMAP_MASK))); /* Transfer per block if d->AAdressFixed is false */
		}

		static void (*const RegisterFuncs[2][2])(uint8_t) =
		{{&Register2118Tile,   &Register2119Tile},
		 {&Register2118Linear, &Register2119Linear}};

		registerCalls = RegisterFuncs[!PPU.VMA.FullGraphicCount];
		inWRAM_DMA = ((!inSA1DMA && !inSDD1DMA && !spc7110DMA) && (d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));

		while (true)
		{
			if (count > rem)
				count = rem;

			rem -= count;
			CPUExtra.InWRAMDMAorHDMA = inWRAM_DMA;
			getByte = GetByteFunc[!!base];

			if (base && (d->TransferMode == 0 || d->TransferMode == 2 || d->TransferMode == 6))
			{
				switch (d->BAddress)
				{
					case 0x04: /* OAMDATA */
						result &= DMAFromCPUToPPURegister(Register2104, channel, inc, count, &p, base);
						break;
					case 0x18: /* VMDATAL */
					case 0x19: /* VMDATAH */
						result &= DMAFromCPUToPPURegister(registerCalls[d->BAddress & 1], channel, inc, count, &p, base);
						break;
					case 0x22: /* CGDATA */
						result &= DMAFromCPUToPPURegister(&Register2122, channel, inc, count, &p, base);
						break;
					case 0x80: /* WMDATA */
						if (CPUExtra.InWRAMDMAorHDMA)
						{
							do
							{
								if (!UpdateCounters(channel, inc))
								{
									result = false;
									break;
								}

								p += inc;
							} while (--count > 0);
						}
						else
							result &= DMAFromCPUToPPURegister(&Register2180, channel, inc, count, &p, base);

						break;
					default:
						result = DMAFromCPUToPPU(next, getByte, channel, inc, count, &b, &p, base);
						break;
				}
			}
			else if (base && d->BAddress == 0x18 && (d->TransferMode == 1 || d->TransferMode == 5))
			{
				if (!PPU.VMA.FullGraphicCount)
				{
					do
					{
						CPU.OpenBus = base[p];

						if (!b)
							Register2118Linear(CPU.OpenBus);
						else
							Register2119Linear(CPU.OpenBus);

						if (!UpdateCounters(channel, inc))
						{
							result = false;
							break;
						}

						p += inc;
						b ^= 1;
					} while (--count > 0);
				}
				else
				{
					do
					{
						CPU.OpenBus = base[p];

						if (!b)
							Register2118Tile(CPU.OpenBus);
						else
							Register2119Tile(CPU.OpenBus);

						if (!UpdateCounters(channel, inc))
						{
							result = false;
							break;
						}

						p += inc;
						b ^= 1;
					} while (--count > 0);
				}
			}
			else
				result = DMAFromCPUToPPU(next, getByte, channel, inc, count, &b, &p, base);

			if (!result)
			{
				if ((Settings.Chip & SPC7110) == SPC7110 && spc7110DMA)
					free(spc7110DMA);

				return false;
			}

			if (rem == 0)
				break;

			base = GetBasePointer((d->ABank << 16) + d->AAddress);
			count = MEMMAP_BLOCK_SIZE;
			inWRAM_DMA = ((!inSA1DMA && !inSDD1DMA && !spc7110DMA) && (d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));
		}
	}
	else /* PPU -> CPU */
	{
		void (*setter)(const SDMA*);

		if (d->BAddress > 0x80 - 4 && d->BAddress <= 0x83 && !(d->ABank & 0x40)) /* Reverse-DMA - really slow path */
		{
			setter = &SetInWRAMDMAorHDMA;
		}
		else /* Reverse-DMA - faster path */
		{
			setter = &SetNothing;
			CPUExtra.InWRAMDMAorHDMA = (d->ABank == 0x7e || d->ABank == 0x7f);
		}

		if (!DMAFromPPUToCPU(next, setter, channel, inc, count, &b))
			return false;
	}

	if (!(CPU.Flags & NMI_FLAG) || Timings.NMITriggerPos == 0xffff)
	{
		Timings.NMITriggerPos = CPUExtra.Cycles + NMI_DMA_DELAY;

		if (Timings.NMITriggerPos >= Timings.HMax)
			Timings.NMITriggerPos -= Timings.HMax;
	}

	if ((Settings.Chip & SPC7110) == SPC7110 && spc7110DMA) /* Release the memory used in SPC7110 DMA */
		free(spc7110DMA);

	CPUExtra.InDMA = false;
	CPUExtra.InDMAorHDMA = false;
	CPUExtra.InWRAMDMAorHDMA = false;
	CPUExtra.CurrentDMAorHDMAChannel = -1;
	return true;
}

static inline bool HDMAReadLineCount(int32_t d)
{
	/* CPUExtra.InDMA is set, so GetXXX() / SetXXX() incur no charges. */
	uint8_t line = CPUGetByte((DMA[d].ABank << 16) + DMA[d].Address);
	CPUAddCycles(SLOW_ONE_CYCLE);

	if (!line)
	{
		DMA[d].Repeat = false;
		DMA[d].LineCount = 128;

		if (DMA[d].HDMAIndirectAddressing)
		{
			if (PPU.HDMA & (0xfe << d))
			{
				DMA[d].Address++;
				CPUAddCycles(SLOW_ONE_CYCLE << 1);
			}
			else
				CPUAddCycles(SLOW_ONE_CYCLE);

			DMA[d].DMACountOrHDMAIndirectAddress = CPUGetWord((DMA[d].ABank << 16) + DMA[d].Address, WRAP_NONE);
			DMA[d].Address++;
		}

		DMA[d].Address++;
		HDMAMemPointers[d] = NULL;
		return false;
	}

	if (line == 0x80)
	{
		DMA[d].Repeat = true;
		DMA[d].LineCount = 128;
	}
	else
	{
		DMA[d].Repeat = !(line & 0x80);
		DMA[d].LineCount = line & 0x7f;
	}

	DMA[d].Address++;
	DMA[d].DoTransfer = true;

	if (!DMA[d].HDMAIndirectAddressing)
	{
		HDMAMemPointers[d] = GetMemPointer((DMA[d].ABank << 16) + DMA[d].Address);
		return true;
	}

	CPUAddCycles(SLOW_ONE_CYCLE << 1);
	DMA[d].DMACountOrHDMAIndirectAddress = CPUGetWord((DMA[d].ABank << 16) + DMA[d].Address, WRAP_NONE);
	DMA[d].Address += 2;
	HDMAMemPointers[d] = GetMemPointer((DMA[d].IndirectBank << 16) + DMA[d].DMACountOrHDMAIndirectAddress);
	return true;
}

void StartHDMA(void)
{
	int32_t tmpch = CPUExtra.CurrentDMAorHDMAChannel;
	PPU.HDMA = Memory->FillRAM[0x420c];
	PPU.HDMAEnded = 0;
	CPUExtra.InHDMA = true;
	CPUExtra.InDMAorHDMA = true;

	if (PPU.HDMA)
		CPUAddCycles(DMA_CPU_SYNC); /* XXX: Not quite right... */

	for (uint8_t i = 0; i < 8; i++)
	{
		if (!(PPU.HDMA & BIT_AT(i)))
		{
			DMA[i].DoTransfer = false;
			continue;
		}

		CPUExtra.CurrentDMAorHDMAChannel = i;
		DMA[i].Address = DMA[i].AAddress;

		if (HDMAReadLineCount(i))
			continue;

		PPU.HDMA &= ~BIT_AT(i);
		PPU.HDMAEnded |= BIT_AT(i);
	}

	CPUExtra.InHDMA = false;
	CPUExtra.InDMAorHDMA = CPUExtra.InDMA;
	CPUExtra.HDMARanInDMA = CPUExtra.InDMA ? PPU.HDMA : 0;
	CPUExtra.CurrentDMAorHDMAChannel = tmpch;
}

static void DoByteFromPPUToCPU(uint32_t shiftedIBank, uint16_t addr, uint8_t bAddress)
{
	CPUExtra.InWRAMDMAorHDMA = (shiftedIBank == 0x7e0000 || shiftedIBank == 0x7f0000 || (!(shiftedIBank & 0x400000) && addr < 0x2000));
	CPUSetByte(GetPPU(0x2100 | bAddress), shiftedIBank + addr);
}

static void DoByteFromCPUToPPU(uint32_t shiftedIBank, uint16_t addr, uint8_t bAddress)
{
	CPUExtra.InWRAMDMAorHDMA = (shiftedIBank == 0x7e0000 || shiftedIBank == 0x7f0000 || (!(shiftedIBank & 0x400000) && addr < 0x2000));
	SetPPU(CPUGetByte(shiftedIBank | addr), 0x2100 | bAddress);
}

static uint8_t HDMAGetByteFromCPU(uint32_t addr, uint32_t d, uint8_t i)
{
	(void) d;
	return CPUGetByte(addr + i);
}

static uint8_t HDMAGetByteFromMemPointer(uint32_t addr, uint32_t d, uint8_t i)
{
	(void) addr;
	return HDMAMemPointers[d][i];
}

uint8_t DoHDMA(uint8_t byte)
{
	SDMA* p;
	uint8_t i, mask;
	uint32_t shiftedIBank, d;
	uint16_t iAddr;
	bool temp = CPUExtra.InWRAMDMAorHDMA;
	int32_t tmpch = CPUExtra.CurrentDMAorHDMAChannel;
	CPUExtra.InHDMA = true;
	CPUExtra.InDMAorHDMA = true;
	CPUExtra.HDMARanInDMA = CPUExtra.InDMA ? byte : 0;
	CPUAddCycles(DMA_CPU_SYNC); /* XXX: Not quite right... */

	for (mask = 1, p = DMA, d = 0; mask; mask <<= 1, p++, d++)
	{
		if (!(byte & mask))
			continue;

		CPUExtra.InWRAMDMAorHDMA = false;
		CPUExtra.CurrentDMAorHDMAChannel = d;

		if (p->HDMAIndirectAddressing)
		{
			shiftedIBank = (p->IndirectBank << 16);
			iAddr = p->DMACountOrHDMAIndirectAddress;
		}
		else
		{
			shiftedIBank = (p->ABank << 16);
			iAddr = p->Address;
		}

		if (!HDMAMemPointers[d])
			HDMAMemPointers[d] = GetMemPointer(shiftedIBank + iAddr);

		if (p->DoTransfer)
		{
			uint16_t (*next)(uint8_t*);
			SelectNext(&next, p->TransferMode);
			uint8_t b = 0;
			uint8_t loops = HDMAModeByteCounts[p->TransferMode];

			if (p->BAddress == 0x04 && (PPU.OAMAddr + (!PPU.OAMFlip) * 12) == 0x10c && CPUExtra.VCounter < PPU.ScreenHeight) /* Uniracers hack */
			{
				PPU.OAMAddr = 0x10c;
				PPU.OAMFlip = 0;
			}

			if ((iAddr & MEMMAP_MASK) + HDMAModeByteCounts[p->TransferMode] >= MEMMAP_BLOCK_SIZE || p->ReverseTransfer) /* HDMA/Reverse HDMA really slow path */
			{
				void (*doByte)(uint32_t, uint16_t, uint8_t);
				uint8_t address = p->BAddress;

				if (p->ReverseTransfer)
					doByte = &DoByteFromPPUToCPU;
				else
					doByte = &DoByteFromCPUToPPU;

				HDMAMemPointers[d] = NULL;

				for (i = 0; i < loops; i++)
				{
					doByte(shiftedIBank, iAddr + i, address);
					address = p->BAddress + next(&b);
					CPUAddCycles(SLOW_ONE_CYCLE);
				}
			}
			else
			{
				uint8_t increment;
				uint8_t (*getByte)(uint32_t, uint32_t, uint8_t);
				uint32_t addr = shiftedIBank + iAddr;
				uint16_t dstAddr = p->BAddress + 0x2100;
				CPUExtra.InWRAMDMAorHDMA = (shiftedIBank == 0x7e0000 || shiftedIBank == 0x7f0000 || (!(shiftedIBank & 0x400000) && iAddr < 0x2000));

				if (HDMAMemPointers[d]) /* HDMA fast path */
				{
					increment = loops;
					getByte = &HDMAGetByteFromMemPointer;
				}
				else /* HDMA slow path */
				{
					increment = 0;
					getByte = &HDMAGetByteFromCPU;
				}

				for (i = 0; i < loops; i++)
				{
					SetPPU(getByte(addr, d, i), dstAddr);
					dstAddr = p->BAddress + (0x2100 | next(&b));
					CPUAddCycles(SLOW_ONE_CYCLE);
				}

				HDMAMemPointers[d] += increment;
			}

			if (p->HDMAIndirectAddressing)
				p->DMACountOrHDMAIndirectAddress += HDMAModeByteCounts[p->TransferMode];
			else
				p->Address += HDMAModeByteCounts[p->TransferMode];
		}

		p->DoTransfer = !p->Repeat;

		if (--p->LineCount)
		{
			CPUAddCycles(SLOW_ONE_CYCLE);
			continue;
		}

		if (HDMAReadLineCount(d))
			continue;

		byte &= ~mask;
		PPU.HDMAEnded |= mask;
		p->DoTransfer = false;
	}

	CPUExtra.InHDMA = false;
	CPUExtra.InDMAorHDMA = CPUExtra.InDMA;
	CPUExtra.InWRAMDMAorHDMA = temp;
	CPUExtra.CurrentDMAorHDMAChannel = tmpch;
	return byte;
}

void ResetDMA(void)
{
	int16_t d;
	DMA[0].ReverseTransfer = true;
	DMA[0].HDMAIndirectAddressing = true;
	DMA[0].AAddressFixed = true;
	DMA[0].AAddressDecrement = true;
	DMA[0].TransferMode = 7;
	DMA[0].AAddress = 0xffff;
	DMA[0].BAddress = 0xff;
	DMA[0].ABank = 0xff;
	DMA[0].DMACountOrHDMAIndirectAddress = 0xffff;
	DMA[0].IndirectBank = 0xff;
	DMA[0].Address = 0xffff;
	DMA[0].Repeat = false;
	DMA[0].LineCount = 0x7f;
	DMA[0].UnknownByte = 0xff;
	DMA[0].DoTransfer = false;
	DMA[0].UnusedBit43x0 = 1;

	for (d = 1; d < 8; d++)
		DMA[d] = DMA[0];
}
