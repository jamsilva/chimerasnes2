#include "chisnes.h"
#include "memmap.h"
#include "cpuexec.h"
#include "dma.h"
#include "apu.h"
#include "sdd1.h"
#include "spc7110.h"
#include "spc7110dec.h"

#include "new/config.h"
#include "new/ppu.h"
#include "new/sa1.h"

enum
{
	NMI_DMA_DELAY = 24
};

extern int32_t HDMA_ModeByteCounts[8];

static uint8_t sdd1_decode_buffer[0x10000];

static inline void HEventProcessingLoop(void)
{
	if (Settings.Chip == GSU)
	{
		while (CPUExtra.Cycles >= CPUExtra.NextEvent)
			DoHEventProcessingSFX();
	}
	else
	{
		while (CPUExtra.Cycles >= CPUExtra.NextEvent)
			DoHEventProcessingNoSFX();
	}
}

static inline bool addCyclesInDMA(uint8_t dma_channel)
{
	// Add 8 cycles per byte, sync APU, and do HC related events.
	// If HDMA was done in HEventProcessingLoop(), check if it used the same channel as DMA.
	CPUAddCycles(Timings.SlowOneCycle);
	HEventProcessingLoop();
	APUMainLoop();

	// Isn't it sad when stopping on the way?
	if (CPUExtra.HDMARanInDMA & (1 << dma_channel))
	{
		CPUExtra.HDMARanInDMA = 0;
		// If HDMA triggers in the middle of DMA transfer and it uses the same channel,
		// it kills the DMA transfer immediately. $43x2 and $43x5 stop updating.
		return false;
	}

	CPUExtra.HDMARanInDMA = 0;
	return true;
}

static inline void CheckDMANMI()
{
	if (!(CPU.Flags & NMI_FLAG) || Timings.NMITriggerPos == 0xffff)
		return;

	Timings.NMITriggerPos = CPUExtra.Cycles + NMI_DMA_DELAY;

	if (Timings.NMITriggerPos >= Timings.HMax)
		Timings.NMITriggerPos -= Timings.HMax;
}

static inline uint8_t getByteFromCPU(SDMA* d, uint8_t* base, uint16_t p)
{
	(void) base;
	return CPUGetByte((d->ABank << 16) + p);
}

static inline uint8_t getByteFromBase(SDMA* d, uint8_t* base, uint16_t p)
{
	(void) d;
	return base[p];
}

static inline uint16_t next0_2_6(uint8_t* bp)
{
	(void) bp;
	return 0x2100;
}

static inline uint16_t next1_5(uint8_t* bp)
{
	*bp ^= 1;
	return 0x2100 | *bp;
}

static inline uint16_t next3_7(uint8_t* bp)
{
	*bp = (*bp + 1) & ~BIT_AT(2);
	return 0x2100 | (*bp >> 1);
}

static inline uint16_t next4(uint8_t* bp)
{
	*bp = (*bp + 1) & ~BIT_AT(2);
	return 0x2100 | *bp;
}

static inline bool updateCounters(uint8_t channel, int32_t inc)
{
	SDMA* d = &DMA[channel];
	d->DMACountOrHDMAIndirectAddress--;
	d->AAddress += inc;

	if (addCyclesInDMA(channel))
		return true;

	CheckDMANMI();
	CPUExtra.InDMA = CPUExtra.InDMAorHDMA = CPUExtra.InWRAMDMAorHDMA = false;
	CPUExtra.CurrentDMAorHDMAChannel = -1;
	return false;
}

static inline bool dmaCPUToPPU(uint16_t (*next)(uint8_t*), uint8_t (*getByte)(SDMA*, uint8_t*, uint16_t), uint8_t channel, int32_t inc, int32_t count, uint8_t* bp, uint16_t* pp, uint8_t* base)
{
	SDMA* d = &DMA[channel];
	uint16_t p = *pp;
	uint16_t address = 0x2100 | *bp;

	while (count)
	{
		uint8_t work = getByte(d, base, p);
		SetPPU(work, address + d->BAddress);

		if (!updateCounters(channel, inc))
			return false;

		p += inc;
		address = next(bp);
		count--;
	}

	*pp = p;
	return true;
}

static inline void dmaCPUToPPURegister(void (*registerCall)(uint8_t), uint8_t channel, int32_t inc, int32_t count, uint16_t* pp, uint8_t* base)
{
	uint16_t p = *pp;

	do
	{
		uint8_t work = base[p];
		registerCall(work);
		updateCounters(channel, inc);
		p += inc;
	} while (--count > 0);

	*pp = p;
}

static inline void setInWRAMDMAorHDMA(SDMA* d)
{
	CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
}

static inline void setNothing(SDMA* d)
{
	(void) d;
}

static inline void dmaPPUToCPU(uint16_t (*next)(uint8_t*), void (*setter)(SDMA*), uint8_t channel, int32_t inc, int32_t count, uint8_t* bp)
{
	SDMA* d = &DMA[channel];
	uint16_t address = 0x2100 | *bp;

	do
	{
		setter(d);
		CPUSetByte(GetPPU(address + d->BAddress), (d->ABank << 16) + d->AAddress);
		updateCounters(channel, inc);
		address = next(bp);
	} while (--count > 0);
}

bool DoDMA(uint8_t Channel)
{
	int32_t inc, count;
	SDMA* d = &DMA[Channel];
	CPUExtra.InDMA = true;
	CPUExtra.InDMAorHDMA = true;
	CPUExtra.CurrentDMAorHDMAChannel = Channel;

	// Check invalid DMA first
	if ((d->ABank == 0x7E || d->ABank == 0x7F) && d->BAddress == 0x80 && !d->ReverseTransfer)
	{
		// Attempting a DMA from WRAM to $2180 will not work, WRAM will not be written.
		// Attempting a DMA from $2180 to WRAM will similarly not work,
		// the value written is (initially) the CPU.OpenBus value.
		// In either case, the address in $2181-3 is not incremented.

		// Does an invalid DMA actually take time?
		// I'd say yes, since 'invalid' is probably just the WRAM chip
		// not being able to read and write itself at the same time
		// And no, PPU.WRAM should not be updated.

		bool ret = true;
		int32_t c = d->DMACountOrHDMAIndirectAddress;

		// Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0.
		if (c == 0)
			c = 0x10000;

		// 8 cycles per channel
		CPUAddCycles(Timings.SlowOneCycle);

		// 8 cycles per byte
		while (c)
		{
			d->DMACountOrHDMAIndirectAddress--;
			d->AAddress++;
			c--;

			if (!addCyclesInDMA(Channel))
			{
				ret = false;
				break;
			}
		}

		CheckDMANMI();
		CPUExtra.InDMA = false;
		CPUExtra.InDMAorHDMA = false;
		CPUExtra.CurrentDMAorHDMAChannel = -1;
		return ret;
	}

	// Prepare for accessing $2118-2119
	if (IPPU.RenderThisFrame && (d->BAddress == 0x18 || d->BAddress == 0x19))
		FlushRedraw();

	inc = d->AAddressFixed ? 0 : (!d->AAddressDecrement ? 1 : -1);
	count = d->DMACountOrHDMAIndirectAddress;

	// Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0.
	if (count == 0)
		count = 0x10000;

	// Prepare for custom chip DMA

	uint8_t* in_sdd1_dma = NULL;
	uint8_t* spc7110_dma = NULL;
	bool in_sa1_dma = false;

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
				SDD1_decompress(sdd1_decode_buffer, in_ptr, d->DMACountOrHDMAIndirectAddress);
			}

			in_sdd1_dma = sdd1_decode_buffer;
		}

		Memory->FillRAM[0x4801] = 0;
	}
	else if ((Settings.Chip & SPC7110) == SPC7110)
	{
		if (d->AAddress == 0x4800 || d->ABank == 0x50)
		{
			spc7110_dma = (uint8_t*) malloc(sizeof(uint8_t) * d->DMACountOrHDMAIndirectAddress);

			for (int32_t i = 0; i < d->DMACountOrHDMAIndirectAddress; i++)
				spc7110_dma[i] = spc7110dec_read();

			int32_t icount = s7r.reg4809 | (s7r.reg480A << 8);
			icount -= d->DMACountOrHDMAIndirectAddress;
			s7r.reg4809 = icount & 0x00ff;
			s7r.reg480A = (icount & 0xff00) >> 8;
			inc = 1;
			d->AAddress -= count;
		}
	}
	else if (Settings.Chip == SA_1)
	{
		if (SA1Extra.InCharDMA && d->BAddress == 0x18 && (d->ABank & 0xf0) == 0x40)
		{
			// Perform packed bitmap to PPU character format conversion on the data
			// before transmitting it to V-RAM via-DMA.
			int32_t num_chars = 1 << ((Memory->FillRAM[0x2231] >> 2) & 7);
			int32_t depth = (Memory->FillRAM[0x2231] & 3) == 0 ? 8 : (Memory->FillRAM[0x2231] & 3) == 1 ? 4 : 2;
			int32_t bytes_per_char = 8 * depth;
			int32_t bytes_per_line = depth * num_chars;
			int32_t char_line_bytes = bytes_per_char * num_chars;
			uint32_t addr = (d->AAddress / char_line_bytes) * char_line_bytes;
			uint8_t* base = GetBasePointer((d->ABank << 16) + addr);

			if (!base)
				base = Memory->ROM;

			base += addr;

			uint8_t* buffer = &Memory->ROM[MAX_ROM_SIZE - 0x10000];
			uint8_t* p = buffer;
			uint32_t inc_sa1 = char_line_bytes - (d->AAddress % char_line_bytes);
			uint32_t char_count = inc_sa1 / bytes_per_char;
			uint8_t mask = 0;
			in_sa1_dma = true;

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

			for (int32_t i = 0; i < count; i += inc_sa1, base += char_line_bytes, inc_sa1 = char_line_bytes, char_count = num_chars)
			{
				uint8_t* line = base + (num_chars - char_count) * 8;

				for (uint32_t j = 0; j < char_count && p - buffer < count; j++, line += 8)
				{
					uint8_t* q = line;

					for (int32_t l = 0; l < 8; l++, q += bytes_per_line)
					{
						for (int32_t b = 0; b < 8; b++)
						{
							uint8_t r = q[b];
							p[0]         = (p[0]         << 1) | ((r >> 0) & 1);
							p[1]         = (p[1]         << 1) | ((r >> 1) & 1);
							p[16 & mask] = (p[16 & mask] << 1) | ((r >> 2) & 1);
							p[17 & mask] = (p[17 & mask] << 1) | ((r >> 3) & 1);
							p[32 & mask] = (p[32 & mask] << 1) | ((r >> 4) & 1);
							p[33 & mask] = (p[33 & mask] << 1) | ((r >> 5) & 1);
							p[48 & mask] = (p[48 & mask] << 1) | ((r >> 6) & 1);
							p[49 & mask] = (p[49 & mask] << 1) | ((r >> 7) & 1);
						}

						p += 2;
					}

					p += mask & ~1;
				}
			}
		}
	}

	// Do Transfer

	// 8 cycles per channel
	CPUAddCycles(Timings.SlowOneCycle);
	uint8_t b = 0;
	uint16_t (*next)(uint8_t*);

	switch (d->TransferMode)
	{
		case 0:
		case 2:
		case 6:
			next = &next0_2_6;
			break;
		case 1:
		case 5:
			next = &next1_5;
			break;
		case 3:
		case 7:
			next = &next3_7;
			break;
		case 4:
			next = &next4;
			break;
	}

	if (!d->ReverseTransfer) /* CPU -> PPU */
	{
		uint16_t p = d->AAddress;
		uint8_t* base = GetBasePointer((d->ABank << 16) + d->AAddress);
		bool inWRAM_DMA;
		int32_t rem = count;
		bool result = true;
		void (*registerCalls[2])(uint8_t);
		uint8_t (*getByte)(SDMA*, uint8_t*, uint16_t);

		// Transfer per block if d->AAdressFixed is false
		count = d->AAddressFixed ? rem : (d->AAddressDecrement ? ((p & MEMMAP_MASK) + 1) : (MEMMAP_BLOCK_SIZE - (p & MEMMAP_MASK)));

		// Settings for custom chip DMA
		if (in_sa1_dma)
		{
			base = Memory->ROM + (MAX_ROM_SIZE - 0x10000);
			p = 0;
			count = rem;
		}
		else if (in_sdd1_dma)
		{
			base = in_sdd1_dma;
			p = 0;
			count = rem;
		}
		else if (spc7110_dma)
		{
			base = spc7110_dma;
			p = 0;
			count = rem;
		}

		inWRAM_DMA = ((!in_sa1_dma && !in_sdd1_dma && !spc7110_dma) && (d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));

		while (true)
		{
			if (count > rem)
				count = rem;

			rem -= count;
			CPUExtra.InWRAMDMAorHDMA = inWRAM_DMA;

			if (base) /* DMA fast path */
			{
				getByte = &getByteFromBase;

				if (!PPU.VMA.FullGraphicCount)
				{
					registerCalls[0] = &Register2118Linear;
					registerCalls[1] = &Register2119Linear;
				}
				else
				{
					registerCalls[0] = &Register2118Tile;
					registerCalls[1] = &Register2119Tile;
				}
			}
			else /* DMA slow path */
				getByte = &getByteFromCPU;
			
			if (base && (d->TransferMode == 0 || d->TransferMode == 2 || d->TransferMode == 6))
			{
				switch (d->BAddress)
				{
					case 0x04: /* OAMDATA */
						dmaCPUToPPURegister(Register2104, Channel, inc, count, &p, base);
						break;
					case 0x18: /* VMDATAL */
					case 0x19: /* VMDATAH */
						dmaCPUToPPURegister(registerCalls[d->BAddress & 1], Channel, inc, count, &p, base);
						break;
					case 0x22: /* CGDATA */
						dmaCPUToPPURegister(&Register2122, Channel, inc, count, &p, base);
						break;
					case 0x80: /* WMDATA */
						if (CPUExtra.InWRAMDMAorHDMA)
						{
							do
							{
								updateCounters(Channel, inc);
								p += inc;
							} while (--count > 0);
						}
						else
							dmaCPUToPPURegister(&Register2180, Channel, inc, count, &p, base);

						break;
					default:
						result = dmaCPUToPPU(next, getByte, Channel, inc, count, &b, &p, base);
						break;
				}
			}
			else if (base && d->BAddress == 0x18 && (d->TransferMode == 1 || d->TransferMode == 5))
			{
				do
				{
					CPU.OpenBus = base[p];
					registerCalls[b](CPU.OpenBus);
					updateCounters(Channel, inc);
					p += inc;
					b ^= 1;
				} while (--count > 0);
			}
			else
				result = dmaCPUToPPU(next, getByte, Channel, inc, count, &b, &p, base);

			if (!result)
			{
				if ((Settings.Chip & SPC7110) == SPC7110 && spc7110_dma)
					free(spc7110_dma);

				return false;
			}

			if (rem <= 0)
				break;

			base = GetBasePointer((d->ABank << 16) + d->AAddress);
			count = MEMMAP_BLOCK_SIZE;
			inWRAM_DMA = ((!in_sa1_dma && !in_sdd1_dma && !spc7110_dma) && (d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));
		}
	}
	else /* PPU -> CPU */
	{
		void (*setter)(SDMA*);

		if (d->BAddress > 0x80 - 4 && d->BAddress <= 0x83 && !(d->ABank & 0x40)) /* Reverse-DMA - really slow path */
		{
			setter = &setInWRAMDMAorHDMA;
		}
		else /* Reverse-DMA - faster path */
		{
			setter = &setNothing;
			CPUExtra.InWRAMDMAorHDMA = (d->ABank == 0x7e || d->ABank == 0x7f);
		}

		dmaPPUToCPU(next, setter, Channel, inc, count, &b);
	}

	CheckDMANMI();

	// Release the memory used in SPC7110 DMA
	if ((Settings.Chip & SPC7110) == SPC7110 && spc7110_dma)
		free(spc7110_dma);

	CPUExtra.InDMA = false;
	CPUExtra.InDMAorHDMA = false;
	CPUExtra.InWRAMDMAorHDMA = false;
	CPUExtra.CurrentDMAorHDMAChannel = -1;
	return true;
}

static inline bool HDMAReadLineCount(int32_t d)
{
	// CPUExtra.InDMA is set, so GetXXX() / SetXXX() incur no charges.

	uint8_t line = CPUGetByte((DMA[d].ABank << 16) + DMA[d].Address);
	CPUAddCycles(Timings.SlowOneCycle);

	if (!line)
	{
		DMA[d].Repeat = false;
		DMA[d].LineCount = 128;

		if (DMA[d].HDMAIndirectAddressing)
		{
			if (PPU.HDMA & (0xfe << d))
			{
				DMA[d].Address++;
				CPUAddCycles(Timings.SlowOneCycle << 1);
			}
			else
				CPUAddCycles(Timings.SlowOneCycle);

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

	CPUAddCycles(Timings.SlowOneCycle << 1);
	DMA[d].DMACountOrHDMAIndirectAddress = CPUGetWord((DMA[d].ABank << 16) + DMA[d].Address, WRAP_NONE);
	DMA[d].Address += 2;
	HDMAMemPointers[d] = GetMemPointer((DMA[d].IndirectBank << 16) + DMA[d].DMACountOrHDMAIndirectAddress);
	return true;
}

void StartHDMA()
{
	int32_t tmpch;
	PPU.HDMA = Memory->FillRAM[0x420c];
	PPU.HDMAEnded = 0;
	CPUExtra.InHDMA = true;
	CPUExtra.InDMAorHDMA = true;
	tmpch = CPUExtra.CurrentDMAorHDMAChannel;

	// XXX: Not quite right...
	if (PPU.HDMA != 0)
		CPUAddCycles(Timings.DMACPUSync);

	for (uint8_t i = 0; i < 8; i++)
	{
		if (!(PPU.HDMA & (1 << i)))
		{
			DMA[i].DoTransfer = false;
			continue;
		}

		CPUExtra.CurrentDMAorHDMAChannel = i;
		DMA[i].Address = DMA[i].AAddress;

		if (!HDMAReadLineCount(i))
		{
			PPU.HDMA &= ~(1 << i);
			PPU.HDMAEnded |= (1 << i);
		}
	}

	CPUExtra.InHDMA = false;
	CPUExtra.InDMAorHDMA = CPUExtra.InDMA;
	CPUExtra.HDMARanInDMA = CPUExtra.InDMA ? PPU.HDMA : 0;
	CPUExtra.CurrentDMAorHDMAChannel = tmpch;
}

uint8_t DoHDMA(uint8_t byte)
{
	SDMA* p = &DMA[0];
	uint8_t i;
	uint32_t ShiftedIBank;
	uint16_t IAddr;
	bool temp;
	int32_t tmpch;
	int32_t d = 0;
	CPUExtra.InHDMA = true;
	CPUExtra.InDMAorHDMA = true;
	CPUExtra.HDMARanInDMA = CPUExtra.InDMA ? byte : 0;
	temp = CPUExtra.InWRAMDMAorHDMA;
	tmpch = CPUExtra.CurrentDMAorHDMAChannel;

	// XXX: Not quite right...
	CPUAddCycles(Timings.DMACPUSync);

	for (uint8_t mask = 1; mask; mask <<= 1, p++, d++)
	{
		if (!(byte & mask))
			continue;

		CPUExtra.InWRAMDMAorHDMA = false;
		CPUExtra.CurrentDMAorHDMAChannel = d;

		if (p->HDMAIndirectAddressing)
		{
			ShiftedIBank = (p->IndirectBank << 16);
			IAddr = p->DMACountOrHDMAIndirectAddress;
		}
		else
		{
			ShiftedIBank = (p->ABank << 16);
			IAddr = p->Address;
		}

		if (!HDMAMemPointers[d])
			HDMAMemPointers[d] = GetMemPointer(ShiftedIBank + IAddr);

		if (p->DoTransfer)
		{
			if (!p->ReverseTransfer)
			{
				if ((IAddr & MEMMAP_MASK) + HDMA_ModeByteCounts[p->TransferMode] >= MEMMAP_BLOCK_SIZE) /* HDMA really slow path */
				{
					HDMAMemPointers[d] = NULL;

#define DOBYTE(Addr, RegOff) \
{ \
CPUExtra.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 || (!(ShiftedIBank & 0x400000) && ((uint16_t) (Addr)) < 0x2000)); \
SetPPU(CPUGetByte(ShiftedIBank + ((uint16_t) (Addr))), 0x2100 + p->BAddress + (RegOff)); \
}

					switch (p->TransferMode)
					{
						case 0:
							DOBYTE(IAddr, 0);
							CPUAddCycles(Timings.SlowOneCycle);
							break;
						case 5:
							for (i = 0; i < 4; i++)
							{
								DOBYTE(IAddr + i, i & 1);
								CPUAddCycles(Timings.SlowOneCycle);
							}

							break;
						case 1:
							for (i = 0; i < 2; i++)
							{
								DOBYTE(IAddr + i, i);
								CPUAddCycles(Timings.SlowOneCycle);
							}

							break;
						case 2:
						case 6:
							for (i = 0; i < 2; i++)
							{
								DOBYTE(IAddr + i, 0);
								CPUAddCycles(Timings.SlowOneCycle);
							}

							break;
						case 3:
						case 7:
							for (i = 0; i < 4; i++)
							{
								DOBYTE(IAddr + i, i >> 1);
								CPUAddCycles(Timings.SlowOneCycle);
							}

							break;
						case 4:
							for (i = 0; i < 4; i++)
							{
								DOBYTE(IAddr + i, i);
								CPUAddCycles(Timings.SlowOneCycle);
							}

							break;
					}
#undef DOBYTE
				}
				else
				{
					CPUExtra.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 || (!(ShiftedIBank & 0x400000) && IAddr < 0x2000));

					if (!HDMAMemPointers[d]) /* HDMA slow path */
					{
						uint32_t Addr = ShiftedIBank + IAddr;

						switch (p->TransferMode)
						{
							case 0:
								SetPPU(CPUGetByte(Addr), 0x2100 + p->BAddress);
								CPUAddCycles(Timings.SlowOneCycle);
								break;
							case 5:
								for (i = 0; i < 4; i++)
								{
									SetPPU(CPUGetByte(Addr + i), (0x2100 | (i & 1)) + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								break;
							case 1:
								for (i = 0; i < 2; i++)
								{
									SetPPU(CPUGetByte(Addr + i), (0x2100 | i) + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								break;
							case 2:
							case 6:
								for (i = 0; i < 2; i++)
								{
									SetPPU(CPUGetByte(Addr + i), 0x2100 + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								break;
							case 3:
							case 7:
								for (i = 0; i < 4; i++)
								{
									SetPPU(CPUGetByte(Addr + i), (0x2100 | (i >> 1)) + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								break;
							case 4:
								for (i = 0; i < 4; i++)
								{
									SetPPU(CPUGetByte(Addr + i), (0x2100 | i) + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								break;
						}
					}
					else /* HDMA fast path */
					{
						switch (p->TransferMode)
						{
							case 0:
								SetPPU(*HDMAMemPointers[d]++, 0x2100 + p->BAddress);
								CPUAddCycles(Timings.SlowOneCycle);
								break;
							case 5:
								for (i = 0; i < 4; i++)
								{
									SetPPU(HDMAMemPointers[d][i], (0x2100 | (i & 1)) + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								HDMAMemPointers[d] += 4;
								break;
							case 1:
								SetPPU(HDMAMemPointers[d][0], 0x2100 + p->BAddress);
								CPUAddCycles(Timings.SlowOneCycle);
								CPU.OpenBus = HDMAMemPointers[d][1]; /* Speedy Gonzales fix */
								SetPPU(HDMAMemPointers[d][1], 0x2101 + p->BAddress);
								CPUAddCycles(Timings.SlowOneCycle);
								HDMAMemPointers[d] += 2;
								break;
							case 2:
							case 6:
								for (i = 0; i < 2; i++)
								{
									SetPPU(HDMAMemPointers[d][i], 0x2100 + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								HDMAMemPointers[d] += 2;
								break;
							case 3:
							case 7:
								for (i = 0; i < 4; i++)
								{
									SetPPU(HDMAMemPointers[d][i], (0x2100 | (i >> 1)) + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								HDMAMemPointers[d] += 4;
								break;
							case 4:
								for (i = 0; i < 4; i++)
								{
									SetPPU(HDMAMemPointers[d][i], (0x2100 | i) + p->BAddress);
									CPUAddCycles(Timings.SlowOneCycle);
								}

								HDMAMemPointers[d] += 4;
								break;
						}
					}
				}
			}
			else /* Reverse HDMA really slow path - apparently never used */
			{
				HDMAMemPointers[d] = NULL;

#define DOBYTE(Addr, RegOff) \
{ \
CPUExtra.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 || (!(ShiftedIBank & 0x400000) && ((uint16_t) (Addr)) < 0x2000)); \
CPUSetByte(GetPPU(0x2100 + p->BAddress + (RegOff)), ShiftedIBank + ((uint16_t) (Addr))); \
}

				switch (p->TransferMode)
				{
					case 0:
						DOBYTE(IAddr, 0);
						CPUAddCycles(Timings.SlowOneCycle);
						break;
					case 5:
						for (i = 0; i < 4; i++)
						{
							DOBYTE(IAddr + i, i & 1);
							CPUAddCycles(Timings.SlowOneCycle);
						}

						break;
					case 1:
						for (i = 0; i < 2; i++)
						{
							DOBYTE(IAddr + i, i);
							CPUAddCycles(Timings.SlowOneCycle);
						}

						break;
					case 2:
					case 6:
						for (i = 0; i < 2; i++)
						{
							DOBYTE(IAddr + i, 0);
							CPUAddCycles(Timings.SlowOneCycle);
						}

						break;
					case 3:
					case 7:
						for (i = 0; i < 4; i++)
						{
							DOBYTE(IAddr + i, i >> 1);
							CPUAddCycles(Timings.SlowOneCycle);
						}

						break;
					case 4:
						for (i = 0; i < 4; i++)
						{
							DOBYTE(IAddr + i, i);
							CPUAddCycles(Timings.SlowOneCycle);
						}

						break;
				}
#undef DOBYTE
			}

			if (p->HDMAIndirectAddressing)
				p->DMACountOrHDMAIndirectAddress += HDMA_ModeByteCounts[p->TransferMode];
			else
				p->Address += HDMA_ModeByteCounts[p->TransferMode];
		}

		p->DoTransfer = !p->Repeat;

		if (--p->LineCount)
		{
			CPUAddCycles(Timings.SlowOneCycle);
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

void ResetDMA()
{
	int16_t d;

	for (d = 0; d < 8; d++)
	{
		DMA[d].ReverseTransfer = true;
		DMA[d].HDMAIndirectAddressing = true;
		DMA[d].AAddressFixed = true;
		DMA[d].AAddressDecrement = true;
		DMA[d].TransferMode = 7;
		DMA[d].AAddress = 0xffff;
		DMA[d].BAddress = 0xff;
		DMA[d].ABank = 0xff;
		DMA[d].DMACountOrHDMAIndirectAddress = 0xffff;
		DMA[d].IndirectBank = 0xff;
		DMA[d].Address = 0xffff;
		DMA[d].Repeat = false;
		DMA[d].LineCount = 0x7f;
		DMA[d].UnknownByte = 0xff;
		DMA[d].DoTransfer = false;
		DMA[d].UnusedBit43x0 = 1;
	}
}
