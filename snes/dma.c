#include "chisnes.h"
#include "memmap.h"
#include "cpuexec.h"
#include "dma.h"
#include "apu.h"
#include "sa1.h"
#include "sdd1.h"
#include "spc7110.h"
#include "spc7110dec.h"
#include "config.h"

extern int      HDMA_ModeByteCounts[8];

static uint8_t sdd1_decode_buffer[0x10000];

static inline bool8 addCyclesInDMA(uint8_t);
static inline bool8 HDMAReadLineCount(int);

static inline bool8 addCyclesInDMA(uint8_t dma_channel)
{
	// Add 8 cycles per byte, sync APU, and do HC related events.
	// If HDMA was done in DoHEventProcessing(), check if it used the same channel as DMA.
	CPUExtra.Cycles += Timings.SlowOneCycle;

	while (CPUExtra.Cycles >= CPUExtra.NextEvent)
		DoHEventProcessing();

	APUMainLoop();

	// Isn't it sad when stopping on the way?
	if (CPUExtra.HDMARanInDMA & (1 << dma_channel))
	{
		CPUExtra.HDMARanInDMA = 0;
		// If HDMA triggers in the middle of DMA transfer and it uses the same channel,
		// it kills the DMA transfer immediately. $43x2 and $43x5 stop updating.
		return (false);
	}

	CPUExtra.HDMARanInDMA = 0;
	return (true);
}

static inline void CHECK_DMA_NMI()
{
	if ((CPU.Flags & NMI_FLAG) && (Timings.NMITriggerPos != 0xffff))
	{
		Timings.NMITriggerPos = CPUExtra.Cycles + Timings.NMIDMADelay;
		if (Timings.NMITriggerPos >= Timings.HMax)
			Timings.NMITriggerPos -= Timings.HMax;
	}
}

bool8 DoDMA(uint8_t Channel)
{
	CPUExtra.InDMA                   = true;
	CPUExtra.InDMAorHDMA             = true;
	CPUExtra.CurrentDMAorHDMAChannel = Channel;

	SDMA* d = &DMA[Channel];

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

		int32_t c = d->DMACountOrHDMAIndirectAddress;
		// Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0.
		if (c == 0)
			c = 0x10000;

		// 8 cycles per channel
		CPUExtra.Cycles += Timings.SlowOneCycle;

		// 8 cycles per byte
		while (c)
		{
			d->DMACountOrHDMAIndirectAddress--;
			d->AAddress++;
			c--;
			if (!addCyclesInDMA(Channel))
			{
				CHECK_DMA_NMI();
				CPUExtra.InDMA                   = false;
				CPUExtra.InDMAorHDMA             = false;
				CPUExtra.CurrentDMAorHDMAChannel = -1;
				return (false);
			}
		}

		CHECK_DMA_NMI();

		CPUExtra.InDMA                   = false;
		CPUExtra.InDMAorHDMA             = false;
		CPUExtra.CurrentDMAorHDMAChannel = -1;
		return (true);
	}

	// Prepare for accessing $2118-2119
	switch (d->BAddress)
	{
	case 0x18:
	case 0x19:
		if (IPPU.RenderThisFrame)
			FlushRedraw();

		break;
	}

	int32_t inc   = d->AAddressFixed ? 0 : (!d->AAddressDecrement ? 1 : -1);
	int32_t count = d->DMACountOrHDMAIndirectAddress;
	// Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0.
	if (count == 0)
		count = 0x10000;

	// Prepare for custom chip DMA

	// S-DD1

	uint8_t* in_sdd1_dma = NULL;

	if (Settings.Chip == S_DD1)
	{
		if (d->AAddressFixed && Memory->FillRAM[0x4801] > 0)
		{
			// XXX: Should probably verify that we're DMAing from ROM?
			// And somewhere we should make sure we're not running across a mapping boundary too.
			// Hacky support for pre-decompressed S-DD1 data
			inc = !d->AAddressDecrement ? 1 : -1;

			uint8_t* in_ptr = GetBasePointer(((d->ABank << 16) | d->AAddress));
			if (in_ptr)
			{
				in_ptr += d->AAddress;
				SDD1_decompress(sdd1_decode_buffer, in_ptr, d->DMACountOrHDMAIndirectAddress);
			}

			in_sdd1_dma = sdd1_decode_buffer;
		}

		Memory->FillRAM[0x4801] = 0;
	}

	// SPC7110

	uint8_t* spc7110_dma = NULL;

	if ((Settings.Chip & SPC7110) == SPC7110)
	{
		if (d->AAddress == 0x4800 || d->ABank == 0x50)
		{
			spc7110_dma = (uint8_t*) malloc(sizeof(uint8_t) * d->DMACountOrHDMAIndirectAddress);
			for (int i = 0; i < d->DMACountOrHDMAIndirectAddress; i++)
				spc7110_dma[i] = spc7110dec_read();

			int32_t icount = s7r.reg4809 | (s7r.reg480A << 8);
			icount -= d->DMACountOrHDMAIndirectAddress;
			s7r.reg4809 = icount & 0x00ff;
			s7r.reg480A = (icount & 0xff00) >> 8;

			inc = 1;
			d->AAddress -= count;
		}
	}

	// SA-1

	bool8 in_sa1_dma = false;

	if (Settings.Chip == SA_1)
	{
		if (SA1Extra.InCharDMA && d->BAddress == 0x18 && (d->ABank & 0xf0) == 0x40)
		{
			// Perform packed bitmap to PPU character format conversion on the data
			// before transmitting it to V-RAM via-DMA.
			int32_t  num_chars       = 1 << ((Memory->FillRAM[0x2231] >> 2) & 7);
			int32_t  depth           = (Memory->FillRAM[0x2231] & 3) == 0 ? 8 : (Memory->FillRAM[0x2231] & 3) == 1 ? 4 : 2;
			int32_t  bytes_per_char  = 8 * depth;
			int32_t  bytes_per_line  = depth * num_chars;
			int32_t  char_line_bytes = bytes_per_char * num_chars;
			uint32_t addr            = (d->AAddress / char_line_bytes) * char_line_bytes;

			uint8_t* base = GetBasePointer((d->ABank << 16) + addr);

			if (!base)
				base = Memory->ROM;

			base += addr;

			uint8_t* buffer     = &Memory->ROM[MAX_ROM_SIZE - 0x10000];
			uint8_t* p          = buffer;
			uint32_t inc_sa1    = char_line_bytes - (d->AAddress % char_line_bytes);
			uint32_t char_count = inc_sa1 / bytes_per_char;

			in_sa1_dma = true;

			switch (depth)
			{
			case 2:
				for (int32_t i = 0; i < count; i += inc_sa1, base += char_line_bytes, inc_sa1 = char_line_bytes, char_count = num_chars)
				{
					uint8_t* line = base + (num_chars - char_count) * 2;
					for (uint32_t j = 0; j < char_count && p - buffer < count; j++, line += 2)
					{
						uint8_t* q = line;
						for (int32_t l = 0; l < 8; l++, q += bytes_per_line)
						{
							for (int32_t b = 0; b < 2; b++)
							{
								uint8_t r  = *(q + b);
								*(p + 0) = (*(p + 0) << 1) | ((r >> 0) & 1);
								*(p + 1) = (*(p + 1) << 1) | ((r >> 1) & 1);
								*(p + 0) = (*(p + 0) << 1) | ((r >> 2) & 1);
								*(p + 1) = (*(p + 1) << 1) | ((r >> 3) & 1);
								*(p + 0) = (*(p + 0) << 1) | ((r >> 4) & 1);
								*(p + 1) = (*(p + 1) << 1) | ((r >> 5) & 1);
								*(p + 0) = (*(p + 0) << 1) | ((r >> 6) & 1);
								*(p + 1) = (*(p + 1) << 1) | ((r >> 7) & 1);
							}

							p += 2;
						}
					}
				}

				break;

			case 4:
				for (int32_t i = 0; i < count; i += inc_sa1, base += char_line_bytes, inc_sa1 = char_line_bytes, char_count = num_chars)
				{
					uint8_t* line = base + (num_chars - char_count) * 4;
					for (uint32_t j = 0; j < char_count && p - buffer < count; j++, line += 4)
					{
						uint8_t* q = line;
						for (int32_t l = 0; l < 8; l++, q += bytes_per_line)
						{
							for (int32_t b = 0; b < 4; b++)
							{
								uint8_t r   = *(q + b);
								*(p + 0)  = (*(p + 0) << 1) | ((r >> 0) & 1);
								*(p + 1)  = (*(p + 1) << 1) | ((r >> 1) & 1);
								*(p + 16) = (*(p + 16) << 1) | ((r >> 2) & 1);
								*(p + 17) = (*(p + 17) << 1) | ((r >> 3) & 1);
								*(p + 0)  = (*(p + 0) << 1) | ((r >> 4) & 1);
								*(p + 1)  = (*(p + 1) << 1) | ((r >> 5) & 1);
								*(p + 16) = (*(p + 16) << 1) | ((r >> 6) & 1);
								*(p + 17) = (*(p + 17) << 1) | ((r >> 7) & 1);
							}

							p += 2;
						}

						p += 32 - 16;
					}
				}

				break;

			case 8:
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
								uint8_t r   = *(q + b);
								*(p + 0)  = (*(p + 0) << 1) | ((r >> 0) & 1);
								*(p + 1)  = (*(p + 1) << 1) | ((r >> 1) & 1);
								*(p + 16) = (*(p + 16) << 1) | ((r >> 2) & 1);
								*(p + 17) = (*(p + 17) << 1) | ((r >> 3) & 1);
								*(p + 32) = (*(p + 32) << 1) | ((r >> 4) & 1);
								*(p + 33) = (*(p + 33) << 1) | ((r >> 5) & 1);
								*(p + 48) = (*(p + 48) << 1) | ((r >> 6) & 1);
								*(p + 49) = (*(p + 49) << 1) | ((r >> 7) & 1);
							}

							p += 2;
						}

						p += 64 - 16;
					}
				}

				break;
			}
		}
	}

	// Do Transfer

	// 8 cycles per channel
	CPUExtra.Cycles += Timings.SlowOneCycle;

	if (!d->ReverseTransfer)
	{
		// CPU -> PPU
		int32_t  b    = 0;
		uint16_t p    = d->AAddress;
		uint8_t* base = GetBasePointer((d->ABank << 16) + d->AAddress);
		bool8  inWRAM_DMA;

		int32_t rem = count;
		// Transfer per block if d->AAdressFixed is false
		count = d->AAddressFixed ? rem : (d->AAddressDecrement ? ((p & MEMMAP_MASK) + 1) : (MEMMAP_BLOCK_SIZE - (p & MEMMAP_MASK)));

		// Settings for custom chip DMA
		if (in_sa1_dma)
		{
			base  = &Memory->ROM[MAX_ROM_SIZE - 0x10000];
			p     = 0;
			count = rem;
		}
		else if (in_sdd1_dma)
		{
			base  = in_sdd1_dma;
			p     = 0;
			count = rem;
		}
		else if (spc7110_dma)
		{
			base  = spc7110_dma;
			p     = 0;
			count = rem;
		}

		inWRAM_DMA = ((!in_sa1_dma && !in_sdd1_dma && !spc7110_dma) && (d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));

// 8 cycles per byte
#define UPDATE_COUNTERS                           \
	d->DMACountOrHDMAIndirectAddress--;         \
	d->AAddress += inc;                           \
	p += inc;                                     \
	if (!addCyclesInDMA(Channel))                 \
	{                                             \
		CHECK_DMA_NMI();                          \
		if ((Settings.Chip & SPC7110) == SPC7110) \
		{                                         \
			if (spc7110_dma)                      \
				free(spc7110_dma);                \
		}                                         \
		CPUExtra.InDMA                   = false;      \
		CPUExtra.InDMAorHDMA             = false;      \
		CPUExtra.InWRAMDMAorHDMA         = false;      \
		CPUExtra.CurrentDMAorHDMAChannel = -1;         \
		return (false);                           \
	}

		while (1)
		{
			if (count > rem)
				count = rem;
			rem -= count;

			CPUExtra.InWRAMDMAorHDMA = inWRAM_DMA;

			if (!base)
			{
				// DMA SLOW PATH
				if (d->TransferMode == 0 || d->TransferMode == 2 || d->TransferMode == 6)
				{
					do
					{
						CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
						SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
						UPDATE_COUNTERS;
					} while (--count > 0);
				}
				else if (d->TransferMode == 1 || d->TransferMode == 5)
				{
					// This is a variation on Duff's Device. It is legal C/C++.
					switch (b)
					{
					default:
						while (count > 1)
						{
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							count--;

						case 1:
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
							UPDATE_COUNTERS;
							count--;
						}
					}

					if (count == 1)
					{
						CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
						SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
						UPDATE_COUNTERS;
						b = 1;
					}
					else
						b = 0;
				}
				else if (d->TransferMode == 3 || d->TransferMode == 7)
				{
					switch (b)
					{
					default:
						do
						{
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 1;
								break;
							}

						case 1:
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 2;
								break;
							}

						case 2:
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 3;
								break;
							}

						case 3:
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 0;
								break;
							}
						} while (1);
					}
				}
				else if (d->TransferMode == 4)
				{
					switch (b)
					{
					default:
						do
						{
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 1;
								break;
							}

						case 1:
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 2;
								break;
							}

						case 2:
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2102 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 3;
								break;
							}

						case 3:
							CPU.OpenBus = CPUGetByte((d->ABank << 16) + p);
							SetPPU(CPU.OpenBus, 0x2103 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 0;
								break;
							}
						} while (1);
					}
				}
			}
			else
			{
				// DMA FAST PATH
				if (d->TransferMode == 0 || d->TransferMode == 2 || d->TransferMode == 6)
				{
					switch (d->BAddress)
					{
					case 0x04: // OAMDATA
						do
						{
							CPU.OpenBus = *(base + p);
							Register2104(CPU.OpenBus);
							UPDATE_COUNTERS;
						} while (--count > 0);

						break;

					case 0x18: // VMDATAL
						if (!PPU.VMA.FullGraphicCount)
						{
							do
							{
								CPU.OpenBus = *(base + p);
								Register2118Linear(CPU.OpenBus);
								UPDATE_COUNTERS;
							} while (--count > 0);
						}
						else
						{
							do
							{
								CPU.OpenBus = *(base + p);
								Register2118Tile(CPU.OpenBus);
								UPDATE_COUNTERS;
							} while (--count > 0);
						}

						break;

					case 0x19: // VMDATAH
						if (!PPU.VMA.FullGraphicCount)
						{
							do
							{
								CPU.OpenBus = *(base + p);
								Register2119Linear(CPU.OpenBus);
								UPDATE_COUNTERS;
							} while (--count > 0);
						}
						else
						{
							do
							{
								CPU.OpenBus = *(base + p);
								Register2119Tile(CPU.OpenBus);
								UPDATE_COUNTERS;
							} while (--count > 0);
						}

						break;

					case 0x22: // CGDATA
						do
						{
							CPU.OpenBus = *(base + p);
							Register2122(CPU.OpenBus);
							UPDATE_COUNTERS;
						} while (--count > 0);

						break;

					case 0x80: // WMDATA
						if (!CPUExtra.InWRAMDMAorHDMA)
						{
							do
							{
								CPU.OpenBus = *(base + p);
								Register2180(CPU.OpenBus);
								UPDATE_COUNTERS;
							} while (--count > 0);
						}
						else
						{
							do
							{
								UPDATE_COUNTERS;
							} while (--count > 0);
						}

						break;

					default:
						do
						{
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
						} while (--count > 0);

						break;
					}
				}
				else if (d->TransferMode == 1 || d->TransferMode == 5)
				{
					if (d->BAddress == 0x18)
					{
						// VMDATAL
						if (!PPU.VMA.FullGraphicCount)
						{
							switch (b)
							{
							default:
								while (count > 1)
								{
									CPU.OpenBus = *(base + p);
									Register2118Linear(CPU.OpenBus);
									UPDATE_COUNTERS;
									count--;

								case 1:
									CPU.OpenBus = *(base + p);
									Register2119Linear(CPU.OpenBus);
									UPDATE_COUNTERS;
									count--;
								}
							}

							if (count == 1)
							{
								CPU.OpenBus = *(base + p);
								Register2118Linear(CPU.OpenBus);
								UPDATE_COUNTERS;
								b = 1;
							}
							else
								b = 0;
						}
						else
						{
							switch (b)
							{
							default:
								while (count > 1)
								{
									CPU.OpenBus = *(base + p);
									Register2118Tile(CPU.OpenBus);
									UPDATE_COUNTERS;
									count--;

								case 1:
									CPU.OpenBus = *(base + p);
									Register2119Tile(CPU.OpenBus);
									UPDATE_COUNTERS;
									count--;
								}
							}

							if (count == 1)
							{
								CPU.OpenBus = *(base + p);
								Register2118Tile(CPU.OpenBus);
								UPDATE_COUNTERS;
								b = 1;
							}
							else
								b = 0;
						}
					}
					else
					{
						// DMA mode 1 general case
						switch (b)
						{
						default:
							while (count > 1)
							{
								CPU.OpenBus = *(base + p);
								SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
								UPDATE_COUNTERS;
								count--;

							case 1:
								CPU.OpenBus = *(base + p);
								SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
								UPDATE_COUNTERS;
								count--;
							}
						}

						if (count == 1)
						{
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							b = 1;
						}
						else
							b = 0;
					}
				}
				else if (d->TransferMode == 3 || d->TransferMode == 7)
				{
					switch (b)
					{
					default:
						do
						{
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 1;
								break;
							}

						case 1:
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 2;
								break;
							}

						case 2:
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 3;
								break;
							}

						case 3:
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 0;
								break;
							}
						} while (1);
					}
				}
				else if (d->TransferMode == 4)
				{
					switch (b)
					{
					default:
						do
						{
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 1;
								break;
							}

						case 1:
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2101 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 2;
								break;
							}

						case 2:
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2102 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 3;
								break;
							}

						case 3:
							CPU.OpenBus = *(base + p);
							SetPPU(CPU.OpenBus, 0x2103 + d->BAddress);
							UPDATE_COUNTERS;
							if (--count <= 0)
							{
								b = 0;
								break;
							}
						} while (1);
					}
				}
			}

			if (rem <= 0)
				break;

			base       = GetBasePointer((d->ABank << 16) + d->AAddress);
			count      = MEMMAP_BLOCK_SIZE;
			inWRAM_DMA = ((!in_sa1_dma && !in_sdd1_dma && !spc7110_dma) && (d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));
		}

#undef UPDATE_COUNTERS
	}
	else
	{
// PPU -> CPU

// 8 cycles per byte
#define UPDATE_COUNTERS                           \
	d->DMACountOrHDMAIndirectAddress--;                           \
	d->AAddress += inc;                           \
	if (!addCyclesInDMA(Channel))                 \
	{                                             \
		CHECK_DMA_NMI();                          \
		if ((Settings.Chip & SPC7110) == SPC7110) \
		{                                         \
			if (spc7110_dma)                      \
				free(spc7110_dma);                \
		}                                         \
		CPUExtra.InDMA                   = false;      \
		CPUExtra.InDMAorHDMA             = false;      \
		CPUExtra.InWRAMDMAorHDMA         = false;      \
		CPUExtra.CurrentDMAorHDMAChannel = -1;         \
		return (false);                           \
	}

		if (d->BAddress > 0x80 - 4 && d->BAddress <= 0x83 && !(d->ABank & 0x40))
		{
			// REVERSE-DMA REALLY-SLOW PATH
			do
			{
				switch (d->TransferMode)
				{
				case 0:
				case 2:
				case 6:
					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				case 1:
				case 5:
					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				case 3:
				case 7:
					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				case 4:
					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2102 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPUExtra.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
					CPU.OpenBus             = GetPPU(0x2103 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				default:
					while (count)
					{
						UPDATE_COUNTERS;
						count--;
					}

					break;
				}
			} while (count);
		}
		else
		{
			// REVERSE-DMA FASTER PATH
			CPUExtra.InWRAMDMAorHDMA = (d->ABank == 0x7e || d->ABank == 0x7f);
			do
			{
				switch (d->TransferMode)
				{
				case 0:
				case 2:
				case 6:
					CPU.OpenBus = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				case 1:
				case 5:
					CPU.OpenBus = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPU.OpenBus = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				case 3:
				case 7:
					CPU.OpenBus = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPU.OpenBus = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPU.OpenBus = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPU.OpenBus = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				case 4:
					CPU.OpenBus = GetPPU(0x2100 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPU.OpenBus = GetPPU(0x2101 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPU.OpenBus = GetPPU(0x2102 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					if (!--count)
						break;

					CPU.OpenBus = GetPPU(0x2103 + d->BAddress);
					CPUSetByte(CPU.OpenBus, (d->ABank << 16) + d->AAddress);
					UPDATE_COUNTERS;
					count--;

					break;

				default:
					while (count)
					{
						UPDATE_COUNTERS;
						count--;
					}

					break;
				}
			} while (count);
		}
	}

	CHECK_DMA_NMI();

	// Release the memory used in SPC7110 DMA
	if ((Settings.Chip & SPC7110) == SPC7110)
	{
		if (spc7110_dma)
			free(spc7110_dma);
	}

	CPUExtra.InDMA                   = false;
	CPUExtra.InDMAorHDMA             = false;
	CPUExtra.InWRAMDMAorHDMA         = false;
	CPUExtra.CurrentDMAorHDMAChannel = -1;

	return (true);
}

static inline bool8 HDMAReadLineCount(int d)
{
	// CPUExtra.InDMA is set, so GetXXX() / SetXXX() incur no charges.

	uint8_t line;

	line = CPUGetByte((DMA[d].ABank << 16) + DMA[d].Address);
	CPUExtra.Cycles += Timings.SlowOneCycle;

	if (!line)
	{
		DMA[d].Repeat    = false;
		DMA[d].LineCount = 128;

		if (DMA[d].HDMAIndirectAddressing)
		{
			if (PPU.HDMA & (0xfe << d))
			{
				DMA[d].Address++;
				CPUExtra.Cycles += Timings.SlowOneCycle * 2;
			}
			else
				CPUExtra.Cycles += Timings.SlowOneCycle;

			DMA[d].DMACountOrHDMAIndirectAddress = CPUGetWord((DMA[d].ABank << 16) + DMA[d].Address, WRAP_NONE);
			DMA[d].Address++;
		}

		DMA[d].Address++;
		HDMAMemPointers[d] = NULL;

		return (false);
	}
	else if (line == 0x80)
	{
		DMA[d].Repeat    = true;
		DMA[d].LineCount = 128;
	}
	else
	{
		DMA[d].Repeat    = !(line & 0x80);
		DMA[d].LineCount = line & 0x7f;
	}

	DMA[d].Address++;
	DMA[d].DoTransfer = true;

	if (DMA[d].HDMAIndirectAddressing)
	{
		CPUExtra.Cycles += Timings.SlowOneCycle << 1;
		DMA[d].DMACountOrHDMAIndirectAddress = CPUGetWord((DMA[d].ABank << 16) + DMA[d].Address, WRAP_NONE);
		DMA[d].Address += 2;
		HDMAMemPointers[d] = GetMemPointer((DMA[d].IndirectBank << 16) + DMA[d].DMACountOrHDMAIndirectAddress);
	}
	else
		HDMAMemPointers[d] = GetMemPointer((DMA[d].ABank << 16) + DMA[d].Address);

	return (true);
}

void StartHDMA()
{
	int32_t tmpch;
	PPU.HDMA = Memory->FillRAM[0x420c];
	PPU.HDMAEnded = 0;

	CPUExtra.InHDMA      = true;
	CPUExtra.InDMAorHDMA = true;
	tmpch           = CPUExtra.CurrentDMAorHDMAChannel;

	// XXX: Not quite right...
	if (PPU.HDMA != 0)
		CPUExtra.Cycles += Timings.DMACPUSync;

	for (uint8_t i = 0; i < 8; i++)
	{
		if (PPU.HDMA & (1 << i))
		{
			CPUExtra.CurrentDMAorHDMAChannel = i;

			DMA[i].Address = DMA[i].AAddress;

			if (!HDMAReadLineCount(i))
			{
				PPU.HDMA &= ~(1 << i);
				PPU.HDMAEnded |= (1 << i);
			}
		}
		else
			DMA[i].DoTransfer = false;
	}

	CPUExtra.InHDMA                  = false;
	CPUExtra.InDMAorHDMA             = CPUExtra.InDMA;
	CPUExtra.HDMARanInDMA            = CPUExtra.InDMA ? PPU.HDMA : 0;
	CPUExtra.CurrentDMAorHDMAChannel = tmpch;
}

uint8_t DoHDMA(uint8_t byte)
{
	SDMA* p = &DMA[0];
	uint32_t ShiftedIBank;
	uint16_t IAddr;
	bool8  temp;
	int32_t  tmpch;
	int    d = 0;
	CPUExtra.InHDMA       = true;
	CPUExtra.InDMAorHDMA  = true;
	CPUExtra.HDMARanInDMA = CPUExtra.InDMA ? byte : 0;
	temp             = CPUExtra.InWRAMDMAorHDMA;
	tmpch            = CPUExtra.CurrentDMAorHDMAChannel;

	// XXX: Not quite right...
	CPUExtra.Cycles += Timings.DMACPUSync;

	for (uint8_t mask = 1; mask; mask <<= 1, p++, d++)
	{
		if (byte & mask)
		{
			CPUExtra.InWRAMDMAorHDMA         = false;
			CPUExtra.CurrentDMAorHDMAChannel = d;

			if (p->HDMAIndirectAddressing)
			{
				ShiftedIBank = (p->IndirectBank << 16);
				IAddr        = p->DMACountOrHDMAIndirectAddress;
			}
			else
			{
				ShiftedIBank = (p->ABank << 16);
				IAddr        = p->Address;
			}

			if (!HDMAMemPointers[d])
				HDMAMemPointers[d] = GetMemPointer(ShiftedIBank + IAddr);

			if (p->DoTransfer)
			{
				if (!p->ReverseTransfer)
				{
					if ((IAddr & MEMMAP_MASK) + HDMA_ModeByteCounts[p->TransferMode] >= MEMMAP_BLOCK_SIZE)
					{
						// HDMA REALLY-SLOW PATH
						HDMAMemPointers[d] = NULL;

#define DOBYTE(Addr, RegOff)                                                                                                                    \
	CPUExtra.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 || (!(ShiftedIBank & 0x400000) && ((uint16_t) (Addr)) < 0x2000)); \
	SetPPU(CPUGetByte(ShiftedIBank + ((uint16_t) (Addr))), 0x2100 + p->BAddress + (RegOff));

						switch (p->TransferMode)
						{
						case 0:
							CPUExtra.Cycles += Timings.SlowOneCycle;
							DOBYTE(IAddr, 0);
							break;

						case 5:
							CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
							DOBYTE(IAddr + 0, 0);
							DOBYTE(IAddr + 1, 1);
							DOBYTE(IAddr + 2, 0);
							DOBYTE(IAddr + 3, 1);
							break;

						case 1:
							CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
							DOBYTE(IAddr + 0, 0);
							DOBYTE(IAddr + 1, 1);
							break;

						case 2:
						case 6:
							CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
							DOBYTE(IAddr + 0, 0);
							DOBYTE(IAddr + 1, 0);
							break;

						case 3:
						case 7:
							CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
							DOBYTE(IAddr + 0, 0);
							DOBYTE(IAddr + 1, 0);
							DOBYTE(IAddr + 2, 1);
							DOBYTE(IAddr + 3, 1);
							break;

						case 4:
							CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
							DOBYTE(IAddr + 0, 0);
							DOBYTE(IAddr + 1, 1);
							DOBYTE(IAddr + 2, 2);
							DOBYTE(IAddr + 3, 3);
							break;
						}

#undef DOBYTE
					}
					else
					{
						CPUExtra.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 || (!(ShiftedIBank & 0x400000) && IAddr < 0x2000));

						if (!HDMAMemPointers[d])
						{
							// HDMA SLOW PATH
							uint32_t Addr = ShiftedIBank + IAddr;

							switch (p->TransferMode)
							{
							case 0:
								CPUExtra.Cycles += Timings.SlowOneCycle;
								SetPPU(CPUGetByte(Addr), 0x2100 + p->BAddress);
								break;

							case 5:
								CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
								SetPPU(CPUGetByte(Addr + 0), 0x2100 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 1), 0x2101 + p->BAddress);
								Addr += 2;
								/* fall through */
							case 1:
								CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
								SetPPU(CPUGetByte(Addr + 0), 0x2100 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 1), 0x2101 + p->BAddress);
								break;

							case 2:
							case 6:
								CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
								SetPPU(CPUGetByte(Addr + 0), 0x2100 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 1), 0x2100 + p->BAddress);
								break;

							case 3:
							case 7:
								CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
								SetPPU(CPUGetByte(Addr + 0), 0x2100 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 1), 0x2100 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 2), 0x2101 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 3), 0x2101 + p->BAddress);
								break;

							case 4:
								CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
								SetPPU(CPUGetByte(Addr + 0), 0x2100 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 1), 0x2101 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 2), 0x2102 + p->BAddress);
								SetPPU(CPUGetByte(Addr + 3), 0x2103 + p->BAddress);
								break;
							}
						}
						else
						{
							// HDMA FAST PATH
							switch (p->TransferMode)
							{
							case 0:
								CPUExtra.Cycles += Timings.SlowOneCycle;
								SetPPU(*HDMAMemPointers[d]++, 0x2100 + p->BAddress);
								break;

							case 5:
								CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
								SetPPU(*(HDMAMemPointers[d] + 0), 0x2100 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 1), 0x2101 + p->BAddress);
								HDMAMemPointers[d] += 2;
								/* fall through */
							case 1:
								CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
								SetPPU(*(HDMAMemPointers[d] + 0), 0x2100 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 1), 0x2101 + p->BAddress);
								HDMAMemPointers[d] += 2;
								break;

							case 2:
							case 6:
								CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
								SetPPU(*(HDMAMemPointers[d] + 0), 0x2100 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 1), 0x2100 + p->BAddress);
								HDMAMemPointers[d] += 2;
								break;

							case 3:
							case 7:
								CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
								SetPPU(*(HDMAMemPointers[d] + 0), 0x2100 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 1), 0x2100 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 2), 0x2101 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 3), 0x2101 + p->BAddress);
								HDMAMemPointers[d] += 4;
								break;

							case 4:
								CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
								SetPPU(*(HDMAMemPointers[d] + 0), 0x2100 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 1), 0x2101 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 2), 0x2102 + p->BAddress);
								SetPPU(*(HDMAMemPointers[d] + 3), 0x2103 + p->BAddress);
								HDMAMemPointers[d] += 4;
								break;
							}
						}
					}
				}
				else
				{
					// REVERSE HDMA REALLY-SLOW PATH
					// anomie says: Since this is apparently never used
					// (otherwise we would have noticed before now), let's not bother with faster paths.
					HDMAMemPointers[d] = NULL;

#define DOBYTE(Addr, RegOff)                                                                                                                    \
	CPUExtra.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 || (!(ShiftedIBank & 0x400000) && ((uint16_t) (Addr)) < 0x2000)); \
	CPUSetByte(GetPPU(0x2100 + p->BAddress + (RegOff)), ShiftedIBank + ((uint16_t) (Addr)));

					switch (p->TransferMode)
					{
					case 0:
						CPUExtra.Cycles += Timings.SlowOneCycle;
						DOBYTE(IAddr, 0);
						break;

					case 5:
						CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
						DOBYTE(IAddr + 0, 0);
						DOBYTE(IAddr + 1, 1);
						DOBYTE(IAddr + 2, 0);
						DOBYTE(IAddr + 3, 1);
						break;

					case 1:
						CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
						DOBYTE(IAddr + 0, 0);
						DOBYTE(IAddr + 1, 1);
						break;

					case 2:
					case 6:
						CPUExtra.Cycles += 2 * Timings.SlowOneCycle;
						DOBYTE(IAddr + 0, 0);
						DOBYTE(IAddr + 1, 0);
						break;

					case 3:
					case 7:
						CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
						DOBYTE(IAddr + 0, 0);
						DOBYTE(IAddr + 1, 0);
						DOBYTE(IAddr + 2, 1);
						DOBYTE(IAddr + 3, 1);
						break;

					case 4:
						CPUExtra.Cycles += 4 * Timings.SlowOneCycle;
						DOBYTE(IAddr + 0, 0);
						DOBYTE(IAddr + 1, 1);
						DOBYTE(IAddr + 2, 2);
						DOBYTE(IAddr + 3, 3);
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

			if (!--p->LineCount)
			{
				if (!HDMAReadLineCount(d))
				{
					byte &= ~mask;
					PPU.HDMAEnded |= mask;
					p->DoTransfer = false;
					continue;
				}
			}
			else
				CPUExtra.Cycles += Timings.SlowOneCycle;
		}
	}

	CPUExtra.InHDMA                  = false;
	CPUExtra.InDMAorHDMA             = CPUExtra.InDMA;
	CPUExtra.InWRAMDMAorHDMA         = temp;
	CPUExtra.CurrentDMAorHDMAChannel = tmpch;

	return (byte);
}

void ResetDMA()
{
	int d;

	for (d = 0; d < 8; d++)
	{
		DMA[d].ReverseTransfer                 = true;
		DMA[d].HDMAIndirectAddressing          = true;
		DMA[d].AAddressFixed                   = true;
		DMA[d].AAddressDecrement               = true;
		DMA[d].TransferMode                    = 7;
		DMA[d].BAddress                        = 0xff;
		DMA[d].AAddress                        = 0xffff;
		DMA[d].ABank                           = 0xff;
		DMA[d].DMACountOrHDMAIndirectAddress = 0xffff;
		DMA[d].IndirectBank                    = 0xff;
		DMA[d].Address                         = 0xffff;
		DMA[d].Repeat                          = false;
		DMA[d].LineCount                       = 0x7f;
		DMA[d].UnknownByte                     = 0xff;
		DMA[d].DoTransfer                      = false;
		DMA[d].UnusedBit43x0                   = 1;
	}

	// old code
	for (int c = 0x4300; c < 0x4380; c += 0x10)
	{
		for (d = c; d < c + 12; d++)
			Memory->FillRAM[d] = 0xff;

		Memory->FillRAM[c + 0xf] = 0xff;
	}
}
