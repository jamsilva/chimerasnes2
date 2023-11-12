/* This source code is must be "Shift-JIS" charset for Japanese cart name */
/* あいうえお */
/* ｽｰﾊﾟｰﾌｧﾐｽﾀ */
#include "memmap.h"

#include <assert.h>
#include <unistd.h>
#include <ctype.h>

#include "chisnes.h"
#include "apu.h"
#include "fxemu.h"
#include "fxinst.h"
#include "dsp.h"
#include "srtc.h"
#include "sdd1.h"
#include "spc7110.h"
#include "seta.h"
#include "bsx.h"
#include "cheats.h"
#include "display.h"
#include "ppu.h"
#include "cpuexec.h"

#include "new/config.h"
#include "new/cpu.h"
#include "new/sa1.h"

static int   retry_count = 0;
static uint8_t bytes0x2000[0x2000];
static int   is_bsx(unsigned char*);
static int   bs_name(unsigned char*);
static bool8 SufamiTurboBIOSSig(uint8_t* file, int32_t size);
static bool8 BSXBIOSSig(uint8_t* file, int32_t size);

extern char* rom_filename;

void DeinterleaveType1(int TotalFileSize, uint8_t* base)
{
	int   i;
	int   nblocks = TotalFileSize >> 16;
	uint8_t blocks[256];
	for (i = 0; i < nblocks; i++)
	{
		blocks[i * 2]     = i + nblocks;
		blocks[i * 2 + 1] = i;
	}
	uint8_t* tmp = (uint8_t*) malloc(0x8000);
	if (tmp)
	{
		for (i = 0; i < nblocks * 2; i++)
		{
			for (int j = i; j < nblocks * 2; j++)
			{
				if (blocks[j] == i)
				{
					memmove(tmp, &base[blocks[j] * 0x8000], 0x8000);
					memmove(&base[blocks[j] * 0x8000], &base[blocks[i] * 0x8000], 0x8000);
					memmove(&base[blocks[i] * 0x8000], tmp, 0x8000);
					uint8_t b   = blocks[j];
					blocks[j] = blocks[i];
					blocks[i] = b;
					break;
				}
			}
		}
		free((char*) tmp);
	}
}

void DeinterleaveGD24(int TotalFileSize, uint8_t* base)
{
	if (TotalFileSize != 0x300000)
		return;

	uint8_t* tmp = (uint8_t*) malloc(0x80000);
	if (tmp)
	{
		memmove(tmp, &base[0x180000], 0x80000);
		memmove(&base[0x180000], &base[0x200000], 0x80000);
		memmove(&base[0x200000], &base[0x280000], 0x80000);
		memmove(&base[0x280000], tmp, 0x80000);
		free((char*) tmp);

		DeinterleaveType1(TotalFileSize, base);
	}
}

bool8 AllASCII(uint8_t* b, int size)
{
	for (int i = 0; i < size; i++)
		if (b[i] < 32 || b[i] > 126)
			return (false);

	return (true);
}

int ScoreHiROM(bool8 skip_header, int32_t romoff)
{
	int score = 0;
	int o     = romoff + 0xff00 + (skip_header ?  0x200 : 0);

	/* Check for extended HiROM expansion used in Mother 2 Deluxe et al.*/
	/* Looks for size byte 13 (8MB) and an actual ROM size greater than 4MB */
	if (Memory->ROM[o + 0xd7] == 13 && Memory->CalculatedSize > 1024 * 1024 * 4)
		score += 5;

	if (Memory->ROM[o + 0xd5] & 0x1)
		score += 2;

	if (Memory->ROM[o + 0xd5] == 0x23) /* Mode 23 is SA-1 */
		score -= 2;

	if (Memory->ROM[o + 0xd4] == 0x20)
		score += 2;

	if ((Memory->ROM[o + 0xdc] + (Memory->ROM[o + 0xdd] << 8) + Memory->ROM[o + 0xde] + (Memory->ROM[o + 0xdf] << 8)) == 0xffff)
	{
		score += 2;

		if (Memory->ROM[o + 0xde] + (Memory->ROM[o + 0xdf] << 8))
			score++;
	}

	if (Memory->ROM[o + 0xda] == 0x33)
		score += 2;

	if ((Memory->ROM[o + 0xd5] & 0xf) < 4)
		score += 2;

	if (!(Memory->ROM[o + 0xfd] & 0x80))
		score -= 6;

	if ((Memory->ROM[o + 0xfc] | (Memory->ROM[o + 0xfd] << 8)) > 0xffb0)
		score -= 2; /* reduced after looking at a scan by Cowering */

	if (Memory->CalculatedSize > 1024 * 1024 * 3)
		score += 4;

	if ((1 << (Memory->ROM[o + 0xd7] - 7)) > 48)
		score -= 1;

	if (!AllASCII(Memory->ROM + o + 0xb0, 6))
		score -= 1;

	if (!AllASCII(Memory->ROM + o + 0xc0, ROM_NAME_LEN - 1))
		score -= 1;

	return score;
}

int ScoreLoROM(bool8 skip_header, int32_t romoff)
{
	int score = 0;
	int o = romoff + 0x7f00 + (skip_header ? 0x200 : 0);

	if (!(Memory->ROM[o + 0xd5] & 0x1))
		score += 3;

	if (Memory->ROM[o + 0xd5] == 0x23) /* Mode23 is SA-1 */
		score += 2;

	if ((Memory->ROM[o + 0xdc] + (Memory->ROM[o + 0xdd] << 8) + Memory->ROM[o + 0xde] + (Memory->ROM[o + 0xdf] << 8)) == 0xffff)
	{
		score += 2;

		if (0 != (Memory->ROM[o + 0xde] + (Memory->ROM[o + 0xdf] << 8)))
			score++;
	}

	if (Memory->ROM[o + 0xda] == 0x33)
		score += 2;

	if ((Memory->ROM[o + 0xd5] & 0xf) < 4)
		score += 2;

	if (!(Memory->ROM[o + 0xfd] & 0x80))
		score -= 6;

	if ((Memory->ROM[o + 0xfc] | (Memory->ROM[o + 0xfd] << 8)) > 0xffb0)
		score -= 2; /* reduced per Cowering suggestion */

	if (Memory->CalculatedSize <= 1024 * 1024 * 16)
		score += 2;

	if ((1 << (Memory->ROM[o + 0xd7] - 7)) > 48)
		score -= 1;

	if (!AllASCII(Memory->ROM + o + 0xb0, 6))
		score -= 1;

	if (!AllASCII(Memory->ROM + o + 0xc0, ROM_NAME_LEN - 1))
		score -= 1;

	return score;
}

uint32_t HeaderRemove(uint32_t size, uint8_t* buf)
{
	uint32_t calc_size = (size / 0x2000) * 0x2000;

	if (size - calc_size == 512)
	{
		uint8_t* NSRTHead = buf + 0x1D0; // NSRT Header Location

		// detect NSRT header
		if (!strncmp("NSRT", (char*) &NSRTHead[24], 4))
		{
			if (NSRTHead[28] == 22)
			{
				uint8_t sum = 0;

				while(NSRTHead != NSRTHead + sizeof(Memory->NSRTHeader))
					sum += *NSRTHead++;

				if (((sum & 0xFF) == NSRTHead[30]) &&
					(NSRTHead[30] + NSRTHead[31] == 255) &&
					((NSRTHead[0] & 0x0F) <= 13) &&
					(((NSRTHead[0] & 0xF0) >> 4) <= 3) &&
					((NSRTHead[0] & 0xF0) >> 4))
					memcpy(Memory->NSRTHeader, NSRTHead, sizeof(Memory->NSRTHeader));
			}
		}

		memmove(buf, buf + 512, calc_size);
		Memory->HeaderCount++;
		size -= 512;
	}

	return (size);
}

char* Safe(const char* s)
{
	static char* safe;
	static int   safe_len = 0;

	if (s == NULL)
	{
		if (safe != NULL)
		{
			free((char*) safe);
			safe = NULL;
		}

		return NULL;
	}

	int len = strlen(s);

	if (!safe || len + 1 > safe_len)
	{
		if (safe)
			free((char*) safe);

		safe = (char*) malloc(safe_len = len + 1);
	}

	for (int i = 0; i < len; i++)
		safe[i] = s[i];

	safe[len] = 0;
	return (safe);
}

/**********************************************************************************************/
/* InitMemory()                                                                                     */
/* This function allocates all the memory needed by the emulator                              */
/**********************************************************************************************/
bool8 InitMemory()
{
	Memory = calloc(1, sizeof(*Memory));

	// Sailor Moon advised for "cep" memory editor.
	if ((Memory->RAM = (uint8_t*) calloc(0x20000 + 0x10, sizeof(uint8_t))))
	{
		memcpy(Memory->RAM, "SNES WRAM:      ", 0x10);
		Memory->RAM += 0x10;
	}

	Memory->SRAM = (uint8_t*) calloc(0x20000, sizeof(uint8_t));
	Memory->VRAM = (uint8_t*) calloc(0x10000, sizeof(uint8_t));
	Memory->ROM  = (uint8_t*) calloc(MAX_ROM_SIZE + 0x200 + 0x8000, sizeof(uint8_t));

	Memory->FillRAM = NULL;

	IPPU.TileCache[TILE_2BIT]      = (uint8_t*) calloc(MAX_2BIT_TILES * 64, sizeof(uint8_t));
	IPPU.TileCache[TILE_4BIT]      = (uint8_t*) calloc(MAX_4BIT_TILES * 64, sizeof(uint8_t));
	IPPU.TileCache[TILE_8BIT]      = (uint8_t*) calloc(MAX_8BIT_TILES * 64, sizeof(uint8_t));
	IPPU.TileCache[TILE_2BIT_EVEN] = (uint8_t*) calloc(MAX_2BIT_TILES * 64, sizeof(uint8_t));
	IPPU.TileCache[TILE_2BIT_ODD]  = (uint8_t*) calloc(MAX_2BIT_TILES * 64, sizeof(uint8_t));
	IPPU.TileCache[TILE_4BIT_EVEN] = (uint8_t*) calloc(MAX_4BIT_TILES * 64, sizeof(uint8_t));
	IPPU.TileCache[TILE_4BIT_ODD]  = (uint8_t*) calloc(MAX_4BIT_TILES * 64, sizeof(uint8_t));

	IPPU.TileCached[TILE_2BIT]      = (uint8_t*) calloc(MAX_2BIT_TILES, sizeof(uint8_t));
	IPPU.TileCached[TILE_4BIT]      = (uint8_t*) calloc(MAX_4BIT_TILES, sizeof(uint8_t));
	IPPU.TileCached[TILE_8BIT]      = (uint8_t*) calloc(MAX_8BIT_TILES, sizeof(uint8_t));
	IPPU.TileCached[TILE_2BIT_EVEN] = (uint8_t*) calloc(MAX_2BIT_TILES, sizeof(uint8_t));
	IPPU.TileCached[TILE_2BIT_ODD]  = (uint8_t*) calloc(MAX_2BIT_TILES, sizeof(uint8_t));
	IPPU.TileCached[TILE_4BIT_EVEN] = (uint8_t*) calloc(MAX_4BIT_TILES, sizeof(uint8_t));
	IPPU.TileCached[TILE_4BIT_ODD]  = (uint8_t*) calloc(MAX_4BIT_TILES, sizeof(uint8_t));

	if (!Memory->RAM || !Memory->SRAM || !Memory->VRAM || !Memory->ROM || !IPPU.TileCache[TILE_2BIT] || !IPPU.TileCache[TILE_4BIT] || !IPPU.TileCache[TILE_8BIT] || !IPPU.TileCache[TILE_2BIT_EVEN] || !IPPU.TileCache[TILE_2BIT_ODD] || !IPPU.TileCache[TILE_4BIT_EVEN] || !IPPU.TileCache[TILE_4BIT_ODD] || !IPPU.TileCached[TILE_2BIT] || !IPPU.TileCached[TILE_4BIT] || !IPPU.TileCached[TILE_8BIT] || !IPPU.TileCached[TILE_2BIT_EVEN] || !IPPU.TileCached[TILE_2BIT_ODD] || !IPPU.TileCached[TILE_4BIT_EVEN] || !IPPU.TileCached[TILE_4BIT_ODD])
	{
		DeinitMemory();
		return (false);
	}

	// FillRAM uses first 32K of ROM image area, otherwise space just
	// wasted. Might be read by the SuperFX code.

	Memory->FillRAM = Memory->ROM;

	// Add 0x8000 to ROM image pointer to stop SuperFX code accessing
	// unallocated memory (can cause crash on some ports).
	Memory->ROM += 0x8000;

	Memory->CX4RAM   = Memory->ROM + 0x400000 + 8192 * 8; // CX4
	Memory->OBC1RAM = Memory->ROM + 0x400000;            // OBC1
	Memory->BIOSROM = Memory->ROM + 0x300000;            // BS
	Memory->BSRAM   = Memory->ROM + 0x400000;            // BS

	SuperFX.pvRegisters = Memory->FillRAM + 0x3000;
	SuperFX.nRamBanks = 2; // Most only use 1.  1=64KB=512Mb, 2=128KB=1024Mb
	SuperFX.pvRam = Memory->SRAM;
	SuperFX.nRomBanks = (2 * 1024 * 1024) / (32 * 1024);
	SuperFX.pvRom = (uint8_t*) Memory->ROM;

	return (true);
}

void DeinitMemory()
{
	if (Memory->RAM)
	{
		Memory->RAM -= 0x10;
		free((char*) Memory->RAM);
		Memory->RAM = NULL;
	}

	if (Memory->SRAM)
	{
		free((char*) Memory->SRAM);
		Memory->SRAM = NULL;
	}

	if (Memory->VRAM)
	{
		free((char*) Memory->VRAM);
		Memory->VRAM = NULL;
	}

	if (Memory->ROM)
	{
		Memory->ROM -= 0x8000;
		free((char*) Memory->ROM);
		Memory->ROM = NULL;
	}

	for (int t = 0; t < 7; t++)
	{
		if (IPPU.TileCache[t])
		{
			free(IPPU.TileCache[t]);
			IPPU.TileCache[t] = NULL;
		}

		if (IPPU.TileCached[t])
		{
			free(IPPU.TileCached[t]);
			IPPU.TileCached[t] = NULL;
		}
	}

	Safe(NULL);
}

/**********************************************************************************************/
/* LoadROM()                                                                                  */
/* This function loads a Snes-Backup image                                                    */
/**********************************************************************************************/

bool8 LoadROM(const char* filename)
{
	int32_t TotalFileSize = 0;
	bool8 Interleaved   = false;
	bool8 Tales         = false;

	uint8_t* RomHeader = Memory->ROM;

	Memory->ExtendedFormat = NOPE;

	Settings.SRAMInitialValue       = 0xAA;

	Settings.RAMInitialValue       = 0x55;

	memset(bytes0x2000, 0, 0x2000);

	Memory->CalculatedSize    = 0;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);
	Memory->calc_ofs          = 0;
	Memory->BSXMemoryPack     = 0;
	Memory->SufamiTurbo       = 0;
	Memory->BSXInitialized    = BSX_NO_INITIALIZED; // for ResetBSX()
	retry_count       = 0;

again:
	TotalFileSize = FileLoader(Memory->ROM, filename, MAX_ROM_SIZE);

	if (!TotalFileSize)
		return false; // it ends here

	// fix hacked games here.
	if ((strncmp("HONKAKUHA IGO GOSEI", (char*) &Memory->ROM[0x7FC0], 19) == 0) && (Memory->ROM[0x7FD5] != 0x31))
	{
		Memory->ROM[0x7FD5] = 0x31;
		Memory->ROM[0x7FD6] = 0x02;
	}

	if ((strncmp("HONKAKUHA IGO GOSEI", (char*) &Memory->ROM[0xFFC0], 19) == 0) && (Memory->ROM[0xFFD5] != 0x31))
	{
		Memory->ROM[0xFFD5] = 0x31;
		Memory->ROM[0xFFD6] = 0x02;
	}

	int orig_hi_score, orig_lo_score;
	int hi_score, lo_score;

	orig_hi_score = hi_score = ScoreHiROM(false, 0);
	orig_lo_score = lo_score = ScoreLoROM(false, 0);

	if (Memory->HeaderCount == 0 && strncmp((char*) &Memory->ROM[0], "BANDAI SFC-ADX", 14) && ((hi_score > lo_score && ScoreHiROM(true, 0) > hi_score) || (hi_score <= lo_score && ScoreLoROM(true, 0) > lo_score)))
	{
		memmove(Memory->ROM, Memory->ROM + 512, TotalFileSize - 512);
		TotalFileSize -= 512;
		// modifying ROM, so we need to rescore
		orig_hi_score = hi_score = ScoreHiROM(false, 0);
		orig_lo_score = lo_score = ScoreLoROM(false, 0);
	}

	Memory->CalculatedSize = (TotalFileSize / 0x2000) * 0x2000;
	memset(Memory->ROM + Memory->CalculatedSize, 0, MAX_ROM_SIZE - Memory->CalculatedSize);

	if (Memory->CalculatedSize > 0x400000 && !(Memory->ROM[0x7FD5] == 0x32 && ((Memory->ROM[0x7FD6] & 0xF0) == 0x40)) && // exclude S-DD1
	    !(Memory->ROM[0xFFD5] == 0x3A && ((Memory->ROM[0xFFD6] & 0xF0) == 0xF0)))                                // exclude SPC7110
		Memory->ExtendedFormat = YEAH; // you might be a Jumbo!

	// If both vectors are invalid, it's type 1 LoROM

	if (Memory->ExtendedFormat == NOPE && ((Memory->ROM[0x7FFC] | (Memory->ROM[0x7FFD] << 8)) < 0x8000) && ((Memory->ROM[0xFFFC] | (Memory->ROM[0xFFFD] << 8)) < 0x8000) && strncmp((char*) &Memory->ROM[0], "BANDAI SFC-ADX", 14))
		DeinterleaveType1(TotalFileSize, Memory->ROM);

	// CalculatedSize is now set, so rescore
	orig_hi_score = hi_score = ScoreHiROM(false, 0);
	orig_lo_score = lo_score = ScoreLoROM(false, 0);

	if (NOPE != Memory->ExtendedFormat)
	{
		int loromscore, hiromscore, swappedlorom, swappedhirom;
		loromscore   = ScoreLoROM(false, 0);
		hiromscore   = ScoreHiROM(false, 0);
		swappedlorom = ScoreLoROM(false, 0x400000);
		swappedhirom = ScoreHiROM(false, 0x400000);

		// set swapped here.

		if (MaxN(swappedlorom, swappedhirom) >= MaxN(loromscore, hiromscore))
		{
			Memory->ExtendedFormat = BIGFIRST;
			hi_score = swappedhirom;
			lo_score = swappedlorom;
			RomHeader = Memory->ROM + 0x400000;
		}
		else
		{
			Memory->ExtendedFormat = SMALLFIRST;
			lo_score = loromscore;
			hi_score = hiromscore;
			RomHeader = Memory->ROM;
		}
	}

	Interleaved = false;

	if (lo_score >= hi_score)
	{
		Memory->LoROM = true;
		Memory->HiROM = false;

		// Ignore map type byte if not 0x2x or 0x3x
		if ((RomHeader[0x7fd5] & 0xf0) == 0x20 || (RomHeader[0x7fd5] & 0xf0) == 0x30)
		{
			switch (RomHeader[0x7fd5] & 0xf)
			{
			case 1:
				Interleaved = true;
				break;
			case 5:
				Interleaved = true;
				Tales       = true;
				break;
			}
		}
	}
	else
	{
		if ((RomHeader[0xffd5] & 0xf0) == 0x20 || (RomHeader[0xffd5] & 0xf0) == 0x30)
		{
			switch (RomHeader[0xffd5] & 0xf)
			{
			case 0:
			case 3:
				Interleaved = true;
				break;
			}
		}

		Memory->LoROM = false;
		Memory->HiROM = true;
	}

	/* スーファミターボ BIOS読み込み*/
	if ((strncmp((char*) &Memory->ROM[0], "BANDAI SFC-ADX", 14) == 0) && !(strncmp((char*) &Memory->ROM[0x10], "SFC-ADX BACKUP", 14) == 0))
	{
		LoadSFTBIOS();

		Memory->LoROM = true;
		Memory->HiROM = false;
		Interleaved = false;
		Tales = false;
	}
	else if (strncmp((char*) &Memory->ROM[0x7fc0], "YUYU NO QUIZ DE GO!GO!", 22) == 0 || strncmp((char*) &Memory->ROM[0x7fc0], "SP MOMOTAROU DENTETSU2", 22) == 0 || strncmp((char*) &Memory->ROM[0x7fc0], "SUPER FORMATION SOCCE", 21) == 0)
	{
		Memory->LoROM = true;
		Memory->HiROM = false;
		Interleaved = false;
	}
	/* BS Zooっと麻雀 ロム認識*/
	else if ((strncmp((char*) &Memory->ROM[0xffc0], "Ｚｏｏっと麻雀！", 16) == 0) || (strncmp((char*) &Memory->ROM[0xffc0], "Zooっと麻雀!IVT", 15) == 0))
	{
		Memory->LoROM = false;
		Memory->HiROM = true;
	}
	/* 再BS探偵倶楽部 ロム認識*/
	else if (strncmp((char*) &Memory->ROM[0xffc0], "再BS探偵倶楽部", 14) == 0)
	{
		Memory->LoROM = false;
		Memory->HiROM = true;
	}
	/* BATMAN--REVENGE JOKER (USA) ロム認識*/
	else if (strncmp((char*) &Memory->ROM[0xffc0], "BATMAN--REVENGE JOKER", 21) == 0)
	{
		Memory->LoROM = true;
		Memory->HiROM = false;
		Interleaved  = true;
	}
	/* THE DUEL: TEST DRIVE ロム認識*/
	else if (strncmp((char*) &Memory->ROM[0x7fc0], "THE DUEL: TEST DRIVE", 20) == 0)
	{
		Memory->LoROM = true;
		Memory->HiROM = false;
		Interleaved  = false;
	}
	/* ポパイ いじわる魔女シーハッグの巻 ロム認識*/
	else if (strncmp((char*) &Memory->ROM[0x7fc0], "POPEYE IJIWARU MAJO", 19) == 0)
	{
		Memory->LoROM = true;
		Memory->HiROM = false;
		Interleaved  = false;
	}
	/* Ｐｏｐ’ｎツインビー サンプル版 ロム認識*/
	else if (strncmp((char*) &Memory->ROM[0x7fc0], "POPN TWINBEE", 12) == 0)
	{
		Memory->LoROM = true;
		Memory->HiROM = false;
		Interleaved  = false;
	}
	/* Mario Early Years: Fun with Numbers ロム認識*/
	else if ((strncmp((char*) &Memory->ROM[0x7fc0], "MEY Fun with Numbers", 20) == 0))
	{
		for (int i = 0x87fc0; i < 0x87fe0; i++)
			Memory->ROM[i] = 0;
	}
	else if (Memory->CalculatedSize == 0x100000 && strncmp((char*) &Memory->ROM[0xffc0], "WWF SUPER WRESTLEMANIA", 22) == 0)
	{
		int cvcount;
		memmove(&Memory->ROM[0x100000], Memory->ROM, 0x100000);

		for (cvcount = 0; cvcount < 16; cvcount++)
		{
			memmove(&Memory->ROM[0x8000 * cvcount], &Memory->ROM[0x10000 * cvcount + 0x100000 + 0x8000], 0x8000);
			memmove(&Memory->ROM[0x8000 * cvcount + 0x80000], &Memory->ROM[0x10000 * cvcount + 0x100000], 0x8000);
		}

		Memory->LoROM = true;
		Memory->HiROM = false;
		memset(Memory->ROM + Memory->CalculatedSize, 0, MAX_ROM_SIZE - Memory->CalculatedSize);
	}

	if (Interleaved)
	{
		if (Tales)
		{
			if (Memory->ExtendedFormat == BIGFIRST)
			{
				DeinterleaveType1(0x400000, Memory->ROM);
				DeinterleaveType1(Memory->CalculatedSize - 0x400000, Memory->ROM + 0x400000);
			}
			else
			{
				DeinterleaveType1(Memory->CalculatedSize - 0x400000, Memory->ROM);
				DeinterleaveType1(0x400000, Memory->ROM + Memory->CalculatedSize - 0x400000);
			}

			Memory->LoROM = false;
			Memory->HiROM = true;
		}
		else
		{
			bool8 t = Memory->LoROM;
			Memory->LoROM = Memory->HiROM;
			Memory->HiROM = t;
			DeinterleaveType1(Memory->CalculatedSize, Memory->ROM);
		}

		hi_score = ScoreHiROM(false, 0);
		lo_score = ScoreLoROM(false, 0);

		if ((Memory->HiROM && (lo_score >= hi_score || hi_score < 0)) || (Memory->LoROM && (hi_score > lo_score || lo_score < 0)))
		{
			if (retry_count == 0)
			{
				retry_count++;
				goto again;
			}
		}
	}

	if (Memory->ExtendedFormat == SMALLFIRST)
		Tales = true;

	InitROM(Tales);
	LoadCheatFile(GetFilename(".cht", CHEAT_DIR));
	InitCheatData();
	ApplyCheats();
	Reset();
	return (true);
}

uint32_t FileLoader(uint8_t* buffer, const char* filename, int32_t maxsize)
{
	// <- ROM size without header
	// ** Memory->HeaderCount
	// ** Memory->ROMFilename

	int32_t totalSize = 0;
	char  fname[PATH_MAX + 1];
	char  drive[_MAX_DRIVE + 1], dir[_MAX_DIR + 1], name[_MAX_FNAME + 1], exts[_MAX_EXT + 1];
	char* ext;
	ext = &exts[0];
	memset(Memory->NSRTHeader, 0, sizeof(Memory->NSRTHeader));
	Memory->HeaderCount = 0;
	_splitpath(filename, drive, dir, name, exts);
	_makepath(fname, drive, dir, name, exts);
	STREAM fp = OPEN_STREAM(fname, "rb");

	if (!fp)
		return (0);

	strcpy(Memory->ROMFilename, fname);
	int    len  = 0;
	uint32_t size = 0;
	bool8  more = false;
	uint8_t* ptr  = buffer;

	do
	{
		size = READ_STREAM(ptr, maxsize + 0x200 - (ptr - buffer), fp);
		CLOSE_STREAM(fp);

		size = HeaderRemove(size, ptr);
		totalSize += size;
		ptr += size;

		// check for multi file roms
		if (ptr - buffer < maxsize + 0x200 && (isdigit(ext[0]) && ext[1] == 0 && ext[0] < '9'))
		{
			more = true;
			ext[0]++;
			_makepath(fname, drive, dir, name, exts);
		}
		else if (ptr - buffer < maxsize + 0x200 && (((len = strlen(name)) == 7 || len == 8) && strncasecmp(name, "sf", 2) == 0 && isdigit(name[2]) && isdigit(name[3]) && isdigit(name[4]) && isdigit(name[5]) && isalpha(name[len - 1])))
		{
			more = true;
			name[len - 1]++;
			_makepath(fname, drive, dir, name, exts);
		}
		else
			more = false;

	} while (more && (fp = OPEN_STREAM(fname, "rb")) != NULL);

	return ((uint32_t) totalSize);
}

void InitROM(bool8 Interleaved)
{
	SuperFX.nRomBanks = Memory->CalculatedSize >> 15;
	Memory->CalculatedChecksum  = 0;
	uint8_t* RomHeader = Memory->ROM + 0x7FB0;

	if (Memory->ExtendedFormat == BIGFIRST)
		RomHeader += 0x400000;

	if (Memory->HiROM)
		RomHeader += 0x8000;

	memset(Memory->BlockIsRAM, 0, MEMMAP_NUM_BLOCKS);
	memset(Memory->BlockIsROM, 0, MEMMAP_NUM_BLOCKS);
	memset(Memory->ROMId, 0, 5);
	memset(Memory->CompanyId, 0, 3);
	InitBSX(); // Set BS header before parsing
	ParseSNESHeader(RomHeader);
	Settings.Chip = NOCHIP;

	//// Detect and initialize chips
	//// detection codes are compatible with NSRT

	// DSP1/2/3/4
	if (Memory->ROMType == 0x03)
	{
		if (Memory->ROMSpeed == 0x30)
			Settings.Chip = DSP_4;
		else
			Settings.Chip = DSP_1;
	}
	else if (Memory->ROMType == 0x05)
	{
		if (Memory->ROMSpeed == 0x20)
			Settings.Chip = DSP_2;
		else if (Memory->ROMSpeed == 0x30 && RomHeader[0x2a] == 0xb2)
			Settings.Chip = DSP_3;
		else
			Settings.Chip = DSP_1;
	}

	switch (Settings.Chip)
	{
	case DSP_1:
		if (Memory->HiROM)
		{
			DSP0.boundary = 0x7000;
			DSP0.maptype  = M_DSP1_HIROM;
		}
		else if (Memory->CalculatedSize > 0x100000)
		{
			DSP0.boundary = 0x4000;
			DSP0.maptype  = M_DSP1_LOROM_L;
		}
		else
		{
			DSP0.boundary = 0xc000;
			DSP0.maptype  = M_DSP1_LOROM_S;
		}

		SetDSP = &DSP1SetByte;
		GetDSP = &DSP1GetByte;
		break;

	case DSP_2:
		DSP0.boundary = 0x10000;
		DSP0.maptype  = M_DSP2_LOROM;
		SetDSP        = &DSP2SetByte;
		GetDSP        = &DSP2GetByte;
		break;

	case DSP_3:
		DSP0.boundary = 0xc000;
		DSP0.maptype  = M_DSP3_LOROM;
		SetDSP        = &DSP3SetByte;
		GetDSP        = &DSP3GetByte;
		break;

	case DSP_4:
		DSP0.boundary = 0xc000;
		DSP0.maptype  = M_DSP4_LOROM;
		SetDSP        = &DSP4SetByte;
		GetDSP        = &DSP4GetByte;
		break;

	default:
		SetDSP = NULL;
		GetDSP = NULL;
		break;
	}

	Map_Initialize();

	if (Memory->HiROM)
	{
		// Enable S-RTC (Real Time Clock) emulation for Dai Kaijyu Monogatari 2
		if (((Memory->ROMType & 0xf0) >> 4) == 5)
		{
			Settings.Chip = S_RTC;
			InitSRTC();
		}

		if (((Memory->ROMSpeed & 0x0F) == 0x0A) && ((Memory->ROMType & 0xF0) == 0xF0))
		{
			if ((Memory->ROMType & 0x0F) == 0x09)
				Settings.Chip = SPC7110RTC;
			else
				Settings.Chip = SPC7110;

			InitSPC7110();
		}
		else if (strncmp(Memory->ROMName, "XBAND JAPANESE MODEM", 20) == 0 || strncmp(Memory->ROMName, "XBAND VIDEOGAME MODEM", 21) == 0)
		{
			Settings.Chip = XBAND;
		}

		if ((Settings.Chip & BS) == BS)
			BSLoROMMap();
		else if ((Settings.Chip & SPC7110) == SPC7110)
			SPC7110HiROMMap();
		else if ((Memory->ROMSpeed & ~0x10) == 0x25)
			TalesROMMap(Interleaved);
		else if (Settings.Chip == XBAND)
			XBANDHiROMMap();
		else
			HiROMMap();
	}
	else
	{
		if (Memory->ROMType == 0x25)
		{
			Settings.Chip = OBC_1;
		}

		if ((Memory->ROMType & 0xf0) == 0x10)
		{
			Settings.Chip = GSU;
			memset((uint8_t*) &FXRegs, 0, sizeof(FXRegs_s));
		}

		// OBC1 hack ROM
		if (strncmp(Memory->ROMName, "METAL COMBAT", 12) == 0 && Memory->ROMType == 0x13 && Memory->ROMSpeed == 0x42)
		{
			Settings.Chip = OBC_1;
			Memory->ROMSpeed = 0x30;
		}

		if ((Memory->ROMType & 0xf0) == 0x40)
			Settings.Chip = S_DD1;

		if (((Memory->ROMType & 0xF0) == 0xF0) & ((Memory->ROMSpeed & 0x0F) != 5))
		{
			Memory->SRAMSize = 2;
			Settings.SRAMInitialValue = 0x00;

			if ((Memory->ROMType & 0x0F) == 6)
			{
				if (Memory->ROM[0x7FD7] == 0x09)
				{
					Settings.Chip = ST_011;
					SetSETA       = &NullSet;
					GetSETA       = &NullGet;
				}
				else
				{
					Settings.Chip = ST_010;
					SetSETA       = &SetST010;
					GetSETA       = &GetST010;
				}
			}
			else
			{
				Settings.Chip = ST_018;
				SetSETA       = &NullSet;
				GetSETA       = &NullGet;
			}
		}

		if ((Memory->ROMType & 0xf0) == 0xf0 && (strncmp(Memory->ROMName, "MEGAMAN X", 9) == 0 || strncmp(Memory->ROMName, "ROCKMAN X", 9) == 0))
			Settings.Chip = CX_4;

		if (Settings.Chip == ST_010 || Settings.Chip == ST_011)
			SetaDSPMap();
		else if ((Settings.Chip & GSU) == GSU)
			SuperFXROMMap();
		else if ((Memory->ROMSpeed & ~0x10) == 0x23 && (Memory->ROMType & 0xf) > 3 && (Memory->ROMType & 0xf0) == 0x30)
		{
			Settings.Chip = SA_1;
			SA1ROMMap();
		}
		else if ((Memory->ROMSpeed & ~0x10) == 0x25)
			TalesROMMap(Interleaved);
		else if (Memory->ExtendedFormat != NOPE)
			JumboLoROMMap(Interleaved);
		else if (strncmp((char*) &Memory->ROM[0x7fc0], "SOUND NOVEL-TCOOL", 17) == 0 || strncmp((char*) &Memory->ROM[0x7fc0], "DERBY STALLION 96", 17) == 0)
		{
			LoROM24MBSMap();
			Settings.Chip = NOCHIP;
		}

		else if (strncmp((char*) &Memory->ROM[0x7fc0], "THOROUGHBRED BREEDER3", 21) == 0 || strncmp((char*) &Memory->ROM[0x7fc0], "RPG-TCOOL 2", 11) == 0)
		{
			SRAM512KLoROMMap();
			Settings.Chip = NOCHIP;
		}
		else if (strncmp((char*) &Memory->ROM[0x7fc0], "DEZAEMON  ", 10) == 0)
		{
			Settings.Chip = NOCHIP;
			SRAM1024KLoROMMap();
		}
		else if (strncmp((char*) &Memory->ROM[0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
		{
			strncpy(Memory->ROMName, (char*) &Memory->ROM[0x100010], ROM_NAME_LEN - 1);
			Settings.Chip = SFT;
			Memory->SRAMSize = 5;
			Map_SufamiTurboPseudoLoROMMap();
		}
		else if ((strncmp((char*) &Memory->ROM[0x7fc0], "ROCKMAN X  ", 11) == 0) || (strncmp((char*) &Memory->ROM[0x7fc0], "MEGAMAN X  ", 11) == 0) || (strncmp((char*) &Memory->ROM[0x7fc0], "demon's blazon", 14) == 0) || (strncmp((char*) &Memory->ROM[0x7fc0], "demon's crest", 13) == 0))
		{
			Settings.Chip = NOCHIP;
			CapcomProtect_LoROMMap();
		}
		else if ((Memory->ROMSpeed & ~0x10) == 0x22 && strncmp(Memory->ROMName, "Super Street Fighter", 20) != 0)
		{
			AlphaROMMap();
		}
		else if (strncmp((char*) &Memory->ROM[0x7fc0], "HITOMI3", 7) == 0)
		{
			LoROMMap();
			Memory->SRAMSize = 3;
		}
		else if ((Settings.Chip & BS) == BS)
		{
			BSLoROMMap();
		}
		else
		{
			LoROMMap();
		}
	}

	if ((Settings.Chip & BS) == BS)
		Memory->ROMRegion = 0;

	int    calc_size = Memory->BSXMemoryPack > 0 ? Memory->BSXMemoryPack : Memory->CalculatedSize;
	uint32_t sum1      = 0;
	uint32_t sum2      = 0;

	if (0 == Memory->CalculatedChecksum)
	{
		int power2 = 0;
		int size   = calc_size;

		while (size >>= 1)
			power2++;

		size             = 1 << power2;
		uint32_t remainder = calc_size - size;

		int i;

		for (i = 0; i < size; i++)
			sum1 += Memory->ROM[Memory->calc_ofs + i];

		for (i = 0; i < (int) remainder; i++)
			sum2 += Memory->ROM[Memory->calc_ofs + size + i];

		int sub = 0;

		if ((Settings.Chip & BS) == BS && Memory->BSXMemoryPack > 0)
		{
			if (Memory->HiROM)
			{
				for (i = 0; i < 48; i++)
					sub += Memory->ROM[Memory->calc_ofs + 0xffb0 + i];
			}
			else if (Memory->LoROM)
			{
				for (i = 0; i < 48; i++)
					sub += Memory->ROM[Memory->calc_ofs + 0x7fb0 + i];
			}

			sum1 -= sub;
		}

		if (remainder)
			sum1 += sum2 * (size / remainder);

		sum1 &= 0xffff;
		Memory->CalculatedChecksum = sum1;
	}

	// Korea refers to South Korea, which uses NTSC
	switch (Memory->ROMRegion)
	{
	case 13:
	case 1:
	case 0:
		Settings.PAL = false;
		break;
	default:
		Settings.PAL = true;
		break;
	}

	if (Settings.PAL)
	{
		Settings.FrameTime        = Settings.FrameTimePAL;
		Memory->ROMFramesPerSecond = 50;
	}
	else
	{
		Settings.FrameTime        = Settings.FrameTimeNTSC;
		Memory->ROMFramesPerSecond = 60;
	}

	Memory->ROMName[ROM_NAME_LEN - 1] = 0;

	if (strlen(Memory->ROMName))
	{
		char* p = Memory->ROMName + strlen(Memory->ROMName) - 1;

		while (p > Memory->ROMName && *(p - 1) == ' ')
			p--;

		*p = 0;
	}

	Memory->SRAMMask = Memory->SRAMSize ? ((1 << (Memory->SRAMSize + 3)) * 128) - 1 : 0;

	//// Initialize emulation

	Timings.HMaxMaster   = SNES_CYCLES_PER_SCANLINE;
	Timings.HMax         = Timings.HMaxMaster;
	Timings.HBlankStart  = SNES_HBLANK_START_HC;
	Timings.HBlankEnd    = SNES_HBLANK_END_HC;
	Timings.HDMAInit     = SNES_HDMA_INIT_HC;
	Timings.HDMAStart    = SNES_HDMA_START_HC;
	Timings.RenderPos    = SNES_RENDER_START_HC;
	Timings.VMaxMaster   = Settings.PAL ? SNES_MAX_PAL_VCOUNTER : SNES_MAX_NTSC_VCOUNTER;
	Timings.VMax         = Timings.VMaxMaster;
	Timings.OneCycle     = ONE_CYCLE;
	Timings.SlowOneCycle = SLOW_ONE_CYCLE;
	Timings.TwoCycles    = TWO_CYCLES;
	/* From byuu: The total delay time for both the initial (H)DMA sync (to the DMA clock),
	   and the end (H)DMA sync (back to the last CPU cycle's mcycle rate (6, 8, or 12)) always takes between 12-24 mcycles.
	   Possible delays: { 12, 14, 16, 18, 20, 22, 24 }
	   XXX: Snes9x can't emulate this timing :( so let's use the average value... */
	Timings.DMACPUSync = 18;
	/* If the CPU is halted (i.e. for DMA) while /NMI goes low, the NMI will trigger
	   after the DMA completes (even if /NMI goes high again before the DMA
	   completes). In this case, there is a 24-30 cycle delay between the end of DMA
	   and the NMI handler, time enough for an instruction or two. */
	// Wild Guns, Mighty Morphin Power Rangers - The Fighting Edition
	Timings.NMIDMADelay  = 24;
	Timings.IRQPendCount = 0;

	Settings.BlockInvalidVRAMAccess = true;

	SetHCycles(Settings.HMaxTimingHack, Settings.HDMATimingHack, false);

	ResetSpeedMap();

	// SA-1 Speedup settings
	SA1.WaitAddress      = 0xffffffff;
	SA1Extra.WaitByteAddress1 = NULL;
	SA1Extra.WaitByteAddress2 = NULL;
	CPUSetMainLoop();
	ApplyROMFixes();
	sprintf(Memory->ROMName, "%s", Safe(Memory->ROMName));
	sprintf(Memory->ROMId, "%s", Safe(Memory->ROMId));
	sprintf(Memory->CompanyId, "%s", Safe(Memory->CompanyId));
}

uint32_t map_mirror(uint32_t size, uint32_t pos)
{
	/* from bsnes */
	uint32_t mask = 1 << 31;

	if (size == 0)
		return 0;

	if (pos < size)
		return pos;

	while (!(pos & mask))
		mask >>= 1;

	if (size <= (pos & mask))
		return map_mirror(size, pos - mask);

	return mask + map_mirror(size - mask, pos - mask);
}

void map_lorom(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size)
{
	uint32_t c, i, p, addr;

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p = (c << 4) | (i >> 12);
			addr = (c & 0x7f) * 0x8000;
			Memory->Map[p] = Memory->ROM + map_mirror(size, addr) - (i & 0x8000);
			Memory->BlockIsROM[p] = true;
			Memory->BlockIsRAM[p] = false;
		}
	}
}

void map_hirom(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size)
{
	uint32_t c, i, p, addr;

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p = (c << 4) | (i >> 12);
			addr = c << 16;
			Memory->Map[p] = Memory->ROM + map_mirror(size, addr);
			Memory->BlockIsROM[p] = true;
			Memory->BlockIsRAM[p] = false;
		}
	}
}

void map_lorom_offset(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size, uint32_t offset)
{
	uint32_t c, i, p, addr;

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p = (c << 4) | (i >> 12);
			addr = ((c - bank_s) & 0x7f) * 0x8000;
			Memory->Map[p] = Memory->ROM + offset + map_mirror(size, addr) - (i & 0x8000);
			Memory->BlockIsROM[p] = true;
			Memory->BlockIsRAM[p] = false;
		}
	}
}

void map_hirom_offset(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size, uint32_t offset)
{
	uint32_t c, i, p, addr;

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p = (c << 4) | (i >> 12);
			addr = (c - bank_s) << 16;
			Memory->Map[p] = Memory->ROM + offset + map_mirror(size, addr);
			Memory->BlockIsROM[p] = true;
			Memory->BlockIsRAM[p] = false;
		}
	}
}

void map_space(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint8_t* data)
{
	uint32_t c, i, p;

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p = (c << 4) | (i >> 12);
			Memory->Map[p] = data;
			Memory->BlockIsROM[p] = false;
			Memory->BlockIsRAM[p] = true;
		}
	}
}

void map_index(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, int index, int type)
{
	uint32_t c, i, p;
	bool8  isROM, isRAM;
	isROM = ((type == MAP_TYPE_I_O) || (type == MAP_TYPE_RAM)) ? false : true;
	isRAM = ((type == MAP_TYPE_I_O) || (type == MAP_TYPE_ROM)) ? false : true;

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p             = (c << 4) | (i >> 12);
			Memory->Map[p]        = (uint8_t*) (intptr_t) index;
			Memory->BlockIsROM[p] = isROM;
			Memory->BlockIsRAM[p] = isRAM;
		}
	}
}

void map_System()
{
	/* will be overwritten */
	map_space(0x00, 0x3f, 0x0000, 0x1fff, Memory->RAM);
	map_index(0x00, 0x3f, 0x2000, 0x3fff, MAP_PPU, MAP_TYPE_I_O);
	map_index(0x00, 0x3f, 0x4000, 0x5fff, MAP_CPU, MAP_TYPE_I_O);
	map_space(0x80, 0xbf, 0x0000, 0x1fff, Memory->RAM);
	map_index(0x80, 0xbf, 0x2000, 0x3fff, MAP_PPU, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x4000, 0x5fff, MAP_CPU, MAP_TYPE_I_O);
}

void map_WRAM()
{
	/* will overwrite others */
	map_space(0x7e, 0x7e, 0x0000, 0xffff, Memory->RAM);
	map_space(0x7f, 0x7f, 0x0000, 0xffff, Memory->RAM + 0x10000);
}

void map_LoROMSRAM()
{
	map_index(0x70, 0x7f, 0x0000, 0x7fff, MAP_LOROM_SRAM, MAP_TYPE_RAM);
	map_index(0xf0, 0xff, 0x0000, 0x7fff, MAP_LOROM_SRAM, MAP_TYPE_RAM);
}

void map_DSP()
{
	switch (DSP0.maptype)
	{
		case M_DSP1_LOROM_S:
			map_index(0x20, 0x3f, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0xa0, 0xbf, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			break;
		case M_DSP1_LOROM_L:
			map_index(0x60, 0x6f, 0x0000, 0x7fff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0xe0, 0xef, 0x0000, 0x7fff, MAP_DSP, MAP_TYPE_I_O);
			break;
		case M_DSP1_HIROM:
			map_index(0x00, 0x1f, 0x6000, 0x7fff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0x80, 0x9f, 0x6000, 0x7fff, MAP_DSP, MAP_TYPE_I_O);
			break;
		case M_DSP2_LOROM:
			map_index(0x20, 0x3f, 0x6000, 0x6fff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0x20, 0x3f, 0x8000, 0xbfff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0xa0, 0xbf, 0x6000, 0x6fff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0xa0, 0xbf, 0x8000, 0xbfff, MAP_DSP, MAP_TYPE_I_O);
			break;
		case M_DSP3_LOROM:
			map_index(0x20, 0x3f, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0xa0, 0xbf, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			break;
		case M_DSP4_LOROM:
			map_index(0x30, 0x3f, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0xb0, 0xbf, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			break;
	}
}

void map_CX4()
{
	map_index(0x00, 0x3f, 0x6000, 0x7fff, MAP_CX4, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x6000, 0x7fff, MAP_CX4, MAP_TYPE_I_O);
}

void map_OBC1()
{
	map_index(0x00, 0x3f, 0x6000, 0x7fff, MAP_OBC_RAM, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x6000, 0x7fff, MAP_OBC_RAM, MAP_TYPE_I_O);
}

void map_SetaRISC()
{
	map_index(0x00, 0x3f, 0x3000, 0x3fff, MAP_SETA_RISC, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x3000, 0x3fff, MAP_SETA_RISC, MAP_TYPE_I_O);
}

void map_SetaDSP()
{
	/* where does the SETA chip access, anyway? please confirm these? */
	map_index(0x68, 0x6f, 0x0000, 0x7fff, MAP_SETA_DSP, MAP_TYPE_RAM);
	map_index(0x60, 0x67, 0x0000, 0x3fff, MAP_SETA_DSP, MAP_TYPE_I_O);
}

void map_WriteProtectROM()
{
	int32_t c;

	/* memmove converted: Different mallocs [Neb] */
	memcpy(Memory->WriteMap, Memory->Map, sizeof(Memory->Map));

	for (c = 0; c < 0x1000; c++)
		if (Memory->BlockIsROM[c])
			Memory->WriteMap[c] = (uint8_t*) MAP_NONE;
}

void Map_Initialize()
{
	for (int c = 0; c < 0x1000; c++)
	{
		Memory->Map[c]        = (uint8_t*) MAP_NONE;
		Memory->WriteMap[c]   = (uint8_t*) MAP_NONE;
		Memory->BlockIsROM[c] = false;
		Memory->BlockIsRAM[c] = false;
	}
}

void Map_LoROMMap()
{
	map_System();
	map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x40, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize);

	if ((Settings.Chip & DSP) == DSP)
		map_DSP();
	else if (Settings.Chip == CX_4)
		map_CX4();
	else if (Settings.Chip == OBC_1)
		map_OBC1();
	else if (Settings.Chip == ST_018)
		map_SetaRISC();

	map_LoROMSRAM();
	map_WRAM();
	map_WriteProtectROM();
}

bool8 LoadSRTC()
{
	FILE* fp = fopen(GetFilename(".rtc", SRAM_DIR), "rb");
	size_t ignore;

	if (!fp)
		return (false);

	ignore = fread(RTCData.reg, 1, 20, fp);
	fclose(fp);
	return (true);
}

bool8 SaveSRTC()
{
	FILE* fp = fopen(GetFilename(".rtc", SRAM_DIR), "wb");
	size_t ignore;

	if (!fp)
		return (false);

	ignore = fwrite(RTCData.reg, 1, 20, fp);
	fclose(fp);
	return (true);
}

// BS-X SRAM data
const static uint8_t bsxsramdata1[] = { 0x53, 0x47, 0x5C, 0x6C, 0xA3, 0x93, 0x82, 0xB3, 0x82, 0xF1, 0x82, 0xDC, 0x82, 0xA2, 0x82, 0xED, 0x82, 0xB5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x88, 0x13 };

const static uint8_t bsxsramdata2[] = { 0xD9, 0x98, 0x94, 0x31, 0xA4, 0x94, 0x00, 0x00, 0x00, 0x00, 0x6B, 0x08, 0x00, 0x00, 0x6B, 0x08, 0x00, 0x00, 0x6B, 0x08, 0x00, 0x00, 0x6B, 0x08, 0x00, 0x00, 0x6B, 0x08, 0x00, 0x00, 0x6B, 0x08 };

bool8 LoadSRAM(const char* filename)
{
	int size = Memory->SRAMSize ? (1 << (Memory->SRAMSize + 3)) * 128 : 0;

	if ((Settings.Chip & BS) == BS)
	{
		memset(Memory->SRAM, 0x00, 0x20000);

		// BS-X SRAM data transfer
		if (Memory->BSXMemoryPack > 0)
		{
			// memset(SRAM, 0, 0x6000);
			memmove(Memory->SRAM, bsxsramdata1, 32);
			memmove(Memory->SRAM + 0x3000, bsxsramdata1, 32);
			memmove(Memory->SRAM + 0x96a, bsxsramdata2, 32);
			memmove(Memory->SRAM + 0x396a, bsxsramdata2, 32);
			memmove(Memory->SRAM + 0x98c, Memory->BIOSROM + 0x45d0, 0x314);
			memmove(Memory->SRAM + 0x398c, Memory->BIOSROM + 0x45d0, 0x314);
			memmove(Memory->SRAM + 0xca0, Memory->BIOSROM + 0xc5e9, 0x202);
			memmove(Memory->SRAM + 0x3ca0, Memory->BIOSROM + 0xc5e9, 0x202);
		}
	}
	else
		memset(Memory->SRAM, Settings.SRAMInitialValue, 0x20000);

	if (size > 0x20000)
		size = 0x20000;

	if (size)
	{
		FILE* file;

		if ((file = fopen(filename, "rb")))
		{
			int len = fread((char*) Memory->SRAM, 1, 0x20000, file);
			fclose(file);

			if (len - size == 512) // S-RAM file has a header - remove it
				memmove(Memory->SRAM, Memory->SRAM + 512, size);

			if ((Settings.Chip & S_RTC) == S_RTC)
				LoadSRTC();

			return (true);
		}

		return (false);
	}

	return (true);
}

bool8 SaveSRAM(const char* filename)
{
	if ((Settings.Chip & GSU) == GSU && Memory->ROMType < 0x15)
		return true;

	if (Settings.Chip == SA_1 && Memory->ROMType == 0x34)
		return true;

	int size = Memory->SRAMSize ? (1 << (Memory->SRAMSize + 3)) * 128 : 0;

	if (size > 0x20000)
		size = 0x20000;

	if (size && *Memory->ROMFilename)
	{
		FILE* file;

		if ((file = fopen(filename, "wb")))
		{
			fwrite((char*) Memory->SRAM, size, 1, file);
			fclose(file);
			chown(filename, getuid(), getgid());

			if ((Settings.Chip & S_RTC) == S_RTC)
				SaveSRTC();

			return (true);
		}
	}

	return (false);
}

void FixROMSpeed()
{
	int c;

	if (CPUExtra.FastROMSpeed == 0)
		CPUExtra.FastROMSpeed = Timings.SlowOneCycle;

	for (c = 0x800; c < 0x1000; c++)
		if (c & 0x8 || c & 0x400)
			Memory->MemorySpeed[c] = (uint8_t) CPUExtra.FastROMSpeed;
}

void ResetSpeedMap()
{
	int i;
	memset(Memory->MemorySpeed, Timings.SlowOneCycle, 0x1000);

	for (i = 0; i < 0x400; i += 0x10)
	{
		Memory->MemorySpeed[i + 2] = Memory->MemorySpeed[0x800 + i + 2] = Timings.OneCycle;
		Memory->MemorySpeed[i + 3] = Memory->MemorySpeed[0x800 + i + 3] = Timings.OneCycle;
		Memory->MemorySpeed[i + 4] = Memory->MemorySpeed[0x800 + i + 4] = Timings.OneCycle;
		Memory->MemorySpeed[i + 5] = Memory->MemorySpeed[0x800 + i + 5] = Timings.OneCycle;
	}

	FixROMSpeed();
}

void WriteProtectROM()
{
	memmove((void*) Memory->WriteMap, (void*) Memory->Map, sizeof(Memory->Map));

	for (int c = 0; c < 0x1000; c++)
		if (Memory->BlockIsROM[c])
			Memory->WriteMap[c] = (uint8_t*) MAP_NONE;
}

void MapRAM()
{
	int i, c;

	if (Memory->LoROM && Settings.Chip != S_DD1)
	{
		// Banks 70->7d and f0->fe 0x0000-0x7FFF, S-RAM
		for (c = 0; c < 0x0f; c++)
		{
			for (i = 0; i < 8; i++)
			{
				Memory->Map[(c << 4) + 0xF00 + i] = Memory->Map[(c << 4) + 0x700 + i] = (uint8_t*) MAP_LOROM_SRAM;
				Memory->BlockIsRAM[(c << 4) + 0xF00 + i] = Memory->BlockIsRAM[(c << 4) + 0x700 + i] = true;
				Memory->BlockIsROM[(c << 4) + 0xF00 + i] = Memory->BlockIsROM[(c << 4) + 0x700 + i] = false;
			}
		}

		if (CalculateROM(Memory->CalculatedSize) <= 0x200000)
		{
			// Banks 70->7d 0x8000-0xffff S-RAM
			for (c = 0; c < 0x0e; c++)
			{
				for (i = 8; i < 16; i++)
				{
					Memory->Map[(c << 4) + 0x700 + i] = (uint8_t*) MAP_LOROM_SRAM;
					Memory->BlockIsRAM[(c << 4) + 0x700 + i] = true;
					Memory->BlockIsROM[(c << 4) + 0x700 + i] = false;
				}
			}
		}
	}
	else if (Memory->LoROM && Settings.Chip == S_DD1)
	{
		// Banks 70->7d 0x0000-0x7FFF, S-RAM
		for (c = 0; c < 0x0f; c++)
		{
			for (i = 0; i < 8; i++)
			{
				Memory->Map[(c << 4) + 0x700 + i] = (uint8_t*) MAP_LOROM_SRAM;
				Memory->BlockIsRAM[(c << 4) + 0x700 + i] = true;
				Memory->BlockIsROM[(c << 4) + 0x700 + i] = false;
			}
		}
	}

	// Banks 7e->7f, RAM
	for (c = 0; c < 16; c++)
	{
		Memory->Map[c + 0x7e0]        = Memory->RAM;
		Memory->Map[c + 0x7f0]        = Memory->RAM + 0x10000;
		Memory->BlockIsRAM[c + 0x7e0] = true;
		Memory->BlockIsRAM[c + 0x7f0] = true;
		Memory->BlockIsROM[c + 0x7e0] = false;
		Memory->BlockIsROM[c + 0x7f0] = false;
	}

	WriteProtectROM();
}

void MapExtraRAM()
{
	int c;

	// Banks 7e->7f, RAM
	for (c = 0; c < 16; c++)
	{
		Memory->Map[c + 0x7e0]        = Memory->RAM;
		Memory->Map[c + 0x7f0]        = Memory->RAM + 0x10000;
		Memory->BlockIsRAM[c + 0x7e0] = true;
		Memory->BlockIsRAM[c + 0x7f0] = true;
		Memory->BlockIsROM[c + 0x7e0] = false;
		Memory->BlockIsROM[c + 0x7f0] = false;
	}

	// Banks 70->73, S-RAM
	for (c = 0; c < 16; c++)
	{
		Memory->Map[c + 0x700] = Memory->SRAM;
		Memory->Map[c + 0x710] = Memory->SRAM + 0x8000;
		Memory->Map[c + 0x720] = Memory->SRAM + 0x10000;
		Memory->Map[c + 0x730] = Memory->SRAM + 0x18000;
		Memory->BlockIsRAM[c + 0x700] = true;
		Memory->BlockIsROM[c + 0x700] = false;
		Memory->BlockIsRAM[c + 0x710] = true;
		Memory->BlockIsROM[c + 0x710] = false;
		Memory->BlockIsRAM[c + 0x720] = true;
		Memory->BlockIsROM[c + 0x720] = false;
		Memory->BlockIsRAM[c + 0x730] = true;
		Memory->BlockIsROM[c + 0x730] = false;
	}
}

void LoROMMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;

		if (Settings.Chip == ST_018)
			Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_SETA_RISC;
		else
			Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;

		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;

		if (Settings.Chip == CX_4)
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_CX4;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_CX4;
		}
		else if (Settings.Chip == OBC_1)
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_OBC_RAM;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_OBC_RAM;
		}
		else
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) bytes0x2000 - 0x6000;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) bytes0x2000 - 0x6000;
		}

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 8; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM];

		for (i = c + 8; i < c + 16; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[((c << 11) + 0x200000) % Memory->CalculatedSizeROM] - 0x8000;

		for (i = c; i < c + 16; i++)
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
	}

	if ((Settings.Chip & DSP) == DSP)
		map_DSP();

	MapRAM();
	WriteProtectROM();
}

void SetaDSPMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;

		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) bytes0x2000 - 0x6000;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) bytes0x2000 - 0x6000;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c + 8; i < c + 16; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[((c << 11) + 0x200000) % Memory->CalculatedSizeROM] - 0x8000;

		// only upper half is ROM
		for (i = c + 8; i < c + 16; i++)
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
	}

	memset(Memory->SRAM, 0, 0x1000);

	for (c = 0x600; c < 0x680; c += 0x10)
	{
		for (i = 0; i < 0x08; i++)
		{
			// where does the SETA chip access, anyway?
			// please confirm this?
			Memory->Map[c + 0x80 + i]        = (uint8_t*) MAP_SETA_DSP;
			Memory->BlockIsROM[c + 0x80 + i] = false;
			Memory->BlockIsRAM[c + 0x80 + i] = true;
		}

		for (i = 0; i < 0x04; i++)
		{
			// and this!
			Memory->Map[c + i]        = (uint8_t*) MAP_SETA_DSP;
			Memory->BlockIsROM[c + i] = false;
		}
	}

	MapRAM();
	WriteProtectROM();
}

void BSLoROMMap()
{
	int c;
	int i;
	uint16_t srammask;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	switch (Memory->SRAMSize)
	{
	case 3:
		srammask = 0x10;
		break;
	case 4:
		srammask = 0x30;
		break;
	case 5:
		srammask = 0x70;
		break;
	case 6:
		srammask = 0xf0;
		break;
	case 7:
		srammask = 0x1f0;
		break;
	default:
		srammask = 0;
		break;
	}

	// Banks 00->3f and 80->bf 0000-7FFF
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;
	}

	// Banks 00->1f and 80->9f 8000-FFFF  BS-X BIOS
	for (c = 0; c < 0x200; c += 16)
	{
		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->BIOSROM[(c << 11) % 0x100000] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 20->3f and A0->bf
	for (c = 0x200; c < 0x400; c += 16)
	{
		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 12) % 0x100000];
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 01->0E:5000-5FFF is BS-X MMC
	for (c = 0x010; c < 0x0F0; c += 16)
		Memory->Map[c + 5] = (uint8_t*) MAP_BSX;

	// Banks 10->17:5000-5FFF is BS-X SRAM
	for (c = 0x100; c < 0x180; c += 16)
	{
		Memory->Map[c + 5] = (uint8_t*) Memory->SRAM + ((c & srammask) << 8) - 0x5000;
		Memory->BlockIsRAM[c + 5] = true;
	}

	// Banks 20->3f:6000-7FFF mirrors 70-77:6000-7FFF BSRAM
	for (c = 0x200; c < 0x400; c += 16)
	{
		Memory->Map[c + 6] = &Memory->BSRAM[(c & 0x70) << 12];
		Memory->Map[c + 7] = &Memory->BSRAM[(c & 0x70) << 12];
		Memory->BlockIsRAM[c + 6] = true;
		Memory->BlockIsRAM[c + 7] = true;
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 12) % 0x100000];
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	// BS-X BSRAM
	//  Banks 70->77:0000-FFFF
	for (c = 0; c < 0x80; c++)
	{
		Memory->Map[c + 0x700] = &Memory->BSRAM[(c & 0x70) << 12];
		Memory->BlockIsRAM[c + 0x700] = true;
		Memory->BlockIsROM[c + 0x700] = false;
	}

	// Banks 7e->7f, RAM
	for (c = 0; c < 16; c++)
	{
		Memory->Map[c + 0x7e0] = Memory->RAM;
		Memory->Map[c + 0x7f0] = Memory->RAM + 0x10000;
		Memory->BlockIsRAM[c + 0x7e0] = true;
		Memory->BlockIsRAM[c + 0x7f0] = true;
		Memory->BlockIsROM[c + 0x7e0] = false;
		Memory->BlockIsROM[c + 0x7f0] = false;
	}

	WriteProtectROM();
}

void HiROMMap()
{
	int i;
	int c;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 30->3f and b0->bf, address ranges 6000->7fff is S-RAM.
	for (c = 0; c < 16; c++)
	{
		Memory->Map[0x306 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x307 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0xb06 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0xb07 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->BlockIsRAM[0x306 + (c << 4)] = true;
		Memory->BlockIsRAM[0x307 + (c << 4)] = true;
		Memory->BlockIsRAM[0xb06 + (c << 4)] = true;
		Memory->BlockIsRAM[0xb07 + (c << 4)] = true;
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	if ((Settings.Chip & DSP) == DSP)
		map_DSP();

	MapRAM();
	WriteProtectROM();
}

void TalesROMMap(bool8 Interleaved)
{
	int c;
	int i;

	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	uint32_t OFFSET0 = 0x400000;
	uint32_t OFFSET1 = 0x400000;
	uint32_t OFFSET2 = 0x000000;

	if (Interleaved)
	{
		OFFSET0 = 0x000000;
		OFFSET1 = 0x000000;
		OFFSET2 = Memory->CalculatedSize - 0x400000; // changed to work with interleaved DKJM2.
	}

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;

		// makes more sense to map the range here.
		// ToP seems to use sram to skip intro???
		if (c >= 0x300)
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_HIROM_SRAM;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_HIROM_SRAM;
			Memory->BlockIsRAM[6 + c] = Memory->BlockIsRAM[7 + c] = Memory->BlockIsRAM[0x806 + c] = Memory->BlockIsRAM[0x807 + c] = true;
		}
		else
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;
		}
		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i]         = &Memory->ROM[((c << 12) % (Memory->CalculatedSize - 0x400000)) + OFFSET0];
			Memory->Map[i + 0x800] = &Memory->ROM[((c << 12) % 0x400000) + OFFSET2];
			Memory->BlockIsROM[i]         = true;
			Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 8; i++)
		{
			Memory->Map[i + 0x400] = &Memory->ROM[((c << 12) % (Memory->CalculatedSize - 0x400000)) + OFFSET1];
			Memory->Map[i + 0x408] = &Memory->ROM[((c << 12) % (Memory->CalculatedSize - 0x400000)) + OFFSET1];
			Memory->Map[i + 0xc00] = &Memory->ROM[((c << 12) % 0x400000) + OFFSET2];
			Memory->Map[i + 0xc08] = &Memory->ROM[((c << 12) % 0x400000) + OFFSET2];
			Memory->BlockIsROM[i + 0x400] = true;
			Memory->BlockIsROM[i + 0x408] = true;
			Memory->BlockIsROM[i + 0xc00] = true;
			Memory->BlockIsROM[i + 0xc08] = true;
		}
	}

	Memory->ROMChecksum           = *(Memory->Map[8] + 0xFFDE) + (*(Memory->Map[8] + 0xFFDF) << 8);
	Memory->ROMComplementChecksum = *(Memory->Map[8] + 0xFFDC) + (*(Memory->Map[8] + 0xFFDD) << 8);
	int sum = 0;

	for (i = 0x40; i < 0x80; i++)
	{
		uint8_t* bank_low  = (uint8_t*) Memory->Map[i << 4];
		uint8_t* bank_high = (uint8_t*) Memory->Map[(i << 4) + 0x800];

		for (c = 0; c < 0x10000; c++)
		{
			sum += bank_low[c];
			sum += bank_high[c];
		}
	}

	Memory->CalculatedChecksum = sum & 0xFFFF;
	MapRAM();
	WriteProtectROM();
}

void AlphaROMMap()
{
	int c;
	int i;

	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = true;
		}
	}

	// Banks 40->7f and c0->ff

	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0x400] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->Map[i + 0xc00] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	MapRAM();
	WriteProtectROM();
}

void DetectSuperFxRamSize()
{
	if (Memory->ROM[0x7FDA] == 0x33)
	{
		Memory->SRAMSize = Memory->ROM[0x7FBD];
	}
	else
	{
		if (strncmp(Memory->ROMName, "STAR FOX 2", 10) == 0)
		{
			Memory->SRAMSize = 6;
		}
		else
			Memory->SRAMSize = 5;
	}
}

void SuperFXROMMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);
	DetectSuperFxRamSize();

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[0x006 + c] = Memory->Map[0x806 + c] = (uint8_t*) Memory->SRAM - 0x6000;
		Memory->Map[0x007 + c] = Memory->Map[0x807 + c] = (uint8_t*) Memory->SRAM - 0x6000;
		Memory->BlockIsRAM[0x006 + c] = Memory->BlockIsRAM[0x007 + c] = Memory->BlockIsRAM[0x806 + c] = Memory->BlockIsRAM[0x807 + c] = true;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	// Banks 7e->7f, RAM
	for (c = 0; c < 16; c++)
	{
		Memory->Map[c + 0x7e0]        = Memory->RAM;
		Memory->Map[c + 0x7f0]        = Memory->RAM + 0x10000;
		Memory->BlockIsRAM[c + 0x7e0] = true;
		Memory->BlockIsRAM[c + 0x7f0] = true;
		Memory->BlockIsROM[c + 0x7e0] = false;
		Memory->BlockIsROM[c + 0x7f0] = false;
	}

	// Banks 70->71, S-RAM
	for (c = 0; c < 32; c++)
	{
		Memory->Map[c + 0x700]        = Memory->SRAM + (((c >> 4) & 1) << 16);
		Memory->BlockIsRAM[c + 0x700] = true;
		Memory->BlockIsROM[c + 0x700] = false;
	}

	// Replicate the first 2Mb of the ROM at ROM + 2MB such that each 32K
	// block is repeated twice in each 64K block.
	for (c = 0; c < 64; c++)
	{
		memmove(&Memory->ROM[0x200000 + c * 0x10000], &Memory->ROM[c * 0x8000], 0x8000);
		memmove(&Memory->ROM[0x208000 + c * 0x10000], &Memory->ROM[c * 0x8000], 0x8000);
	}

	WriteProtectROM();
}

void SA1ROMMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) &Memory->FillRAM[0x3000] - 0x3000;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_BWRAM;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_BWRAM;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 40->7f
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
			Memory->Map[i + 0x400] = (uint8_t*) &Memory->SRAM[(c << 12) & 0x1ffff];

		for (i = c; i < c + 16; i++)
			Memory->BlockIsROM[i + 0x400] = false;
	}

	// c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0xc00] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	for (c = 0; c < 16; c++)
	{
		Memory->Map[c + 0x7e0]        = Memory->RAM;
		Memory->Map[c + 0x7f0]        = Memory->RAM + 0x10000;
		Memory->BlockIsRAM[c + 0x7e0] = true;
		Memory->BlockIsRAM[c + 0x7f0] = true;
		Memory->BlockIsROM[c + 0x7e0] = false;
		Memory->BlockIsROM[c + 0x7f0] = false;
	}

	WriteProtectROM();

	// Now copy the map and correct it for the SA1 CPU.
	memmove((void*) SA1Extra.WriteMap, (void*) Memory->WriteMap, sizeof(Memory->WriteMap));
	memmove((void*) SA1Extra.Map, (void*) Memory->Map, sizeof(Memory->Map));

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		SA1Extra.Map[c + 0] = SA1Extra.Map[c + 0x800] = &Memory->FillRAM[0x3000];
		SA1Extra.Map[c + 1] = SA1Extra.Map[c + 0x801] = (uint8_t*) MAP_NONE;
		SA1Extra.WriteMap[c + 0] = SA1Extra.WriteMap[c + 0x800] = &Memory->FillRAM[0x3000];
		SA1Extra.WriteMap[c + 1] = SA1Extra.WriteMap[c + 0x801] = (uint8_t*) MAP_NONE;
	}

	// Banks 60->6f
	for (c = 0; c < 0x100; c++)
		SA1Extra.Map[c + 0x600] = SA1Extra.WriteMap[c + 0x600] = (uint8_t*) MAP_BWRAM_BITMAP;

	Memory->BWRAM = Memory->SRAM;
}

void LoROM24MBSMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x200; c += 16)
	{
		Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i + 0x800] = &Memory->ROM[((c << 11) + 0x200000) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 8; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[((c << 11) + 0x200000) % Memory->CalculatedSizeROM];

		for (i = c + 8; i < c + 16; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[((c << 11) + 0x200000) % Memory->CalculatedSizeROM] - 0x8000;

		for (i = c; i < c + 16; i++)
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
	}

	MapExtraRAM();
	WriteProtectROM();
}

void Map_SufamiTurboPseudoLoROMMap()
{
	// for combined images
	map_System();
	map_lorom_offset(0x00, 0x1f, 0x8000, 0xffff, 0x40000, 0);
	map_lorom_offset(0x20, 0x3f, 0x8000, 0xffff, 0x80000, 0x100000);
	map_lorom_offset(0x40, 0x5f, 0x8000, 0xffff, 0x80000, 0x200000);
	map_lorom_offset(0x80, 0x9f, 0x8000, 0xffff, 0x40000, 0);
	map_lorom_offset(0xa0, 0xbf, 0x8000, 0xffff, 0x80000, 0x100000);
	map_lorom_offset(0xc0, 0xdf, 0x8000, 0xffff, 0x80000, 0x200000);

	// I don't care :P
	map_space(0x60, 0x63, 0x8000, 0xffff, Memory->SRAM - 0x8000);
	map_space(0xe0, 0xe3, 0x8000, 0xffff, Memory->SRAM - 0x8000);
	map_space(0x70, 0x73, 0x8000, 0xffff, Memory->SRAM + 0x4000 - 0x8000);
	map_space(0xf0, 0xf3, 0x8000, 0xffff, Memory->SRAM + 0x4000 - 0x8000);

	// Banks 00->3f and 80->bf  6000-7FFF "memory cassette" flashROM area ??
	for (int c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 6] = &Memory->ROM[(c << 9) + 0x100000 - 0x6000];
		Memory->Map[c + 7] = &Memory->ROM[(c << 9) + 0x100000 - 0x6000];
		Memory->Map[c + 0x806] = &Memory->ROM[(c << 9) + 0x200000 - 0x6000];
		Memory->Map[c + 0x807] = &Memory->ROM[(c << 9) + 0x200000 - 0x6000];
	}

	map_WRAM();
	map_WriteProtectROM();
}

void SRAM512KLoROMMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 8; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[((c << 11) + 0x200000) % Memory->CalculatedSizeROM];

		for (i = c + 8; i < c + 16; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[((c << 11) + 0x200000) % Memory->CalculatedSizeROM] - 0x8000;

		for (i = c; i < c + 16; i++)
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
	}

	MapExtraRAM();
	WriteProtectROM();
}

void SRAM1024KLoROMMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->Map[c + 0x400] = Memory->Map[c + 0xc00] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->Map[c + 0x401] = Memory->Map[c + 0xc01] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = Memory->BlockIsRAM[c + 0x400] = Memory->BlockIsRAM[c + 0xc00] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = Memory->BlockIsRAM[c + 0x401] = Memory->BlockIsRAM[c + 0xc01] = true;

		Memory->Map[c + 2] = Memory->Map[c + 0x802] = Memory->Map[c + 0x402] = Memory->Map[c + 0xc02] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = Memory->Map[c + 0x403] = Memory->Map[c + 0xc03] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = Memory->Map[c + 0x404] = Memory->Map[c + 0xc04] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = Memory->Map[c + 0x405] = Memory->Map[c + 0xc05] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = Memory->Map[c + 0x406] = Memory->Map[c + 0xc06] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = Memory->Map[c + 0x407] = Memory->Map[c + 0xc07] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	MapExtraRAM();
	WriteProtectROM();
}

void CapcomProtect_LoROMMap()
{
	int c;
	int i;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->Map[c + 0x400] = Memory->Map[c + 0xc00] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->Map[c + 0x401] = Memory->Map[c + 0xc01] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = Memory->BlockIsRAM[c + 0x400] = Memory->BlockIsRAM[c + 0xc00] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = Memory->BlockIsRAM[c + 0x401] = Memory->BlockIsRAM[c + 0xc01] = true;

		Memory->Map[c + 2] = Memory->Map[c + 0x802] = Memory->Map[c + 0x402] = Memory->Map[c + 0xc02] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = Memory->Map[c + 0x403] = Memory->Map[c + 0xc03] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = Memory->Map[c + 0x404] = Memory->Map[c + 0xc04] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = Memory->Map[c + 0x405] = Memory->Map[c + 0xc05] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = Memory->Map[c + 0x406] = Memory->Map[c + 0xc06] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = Memory->Map[c + 0x407] = Memory->Map[c + 0xc07] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 11) % Memory->CalculatedSizeROM] - 0x8000;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	MapRAM();
	WriteProtectROM();
}

void JumboLoROMMap(bool8 Interleaved)
{
	int c;
	int i;
	uint32_t OFFSET0 = 0x400000;
	uint32_t OFFSET1 = 0x400000;
	uint32_t OFFSET2 = 0x000000;

	if (Interleaved)
	{
		OFFSET0 = 0x000000;
		OFFSET1 = 0x000000;
		OFFSET2 = Memory->CalculatedSize - 0x400000; // changed to work with interleaved DKJM2.
	}

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;

		if ((Settings.Chip & DSP) == DSP)
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_DSP;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_DSP;
		}
		else if (Settings.Chip == CX_4)
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_CX4;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_CX4;
		}
		else
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) bytes0x2000 - 0x6000;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) bytes0x2000 - 0x6000;
		}

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i]         = &Memory->ROM[((c << 11) % (Memory->CalculatedSize - 0x400000)) + OFFSET0] - 0x8000;
			Memory->Map[i + 0x800] = &Memory->ROM[((c << 11) % (0x400000)) + OFFSET2] - 0x8000;
			Memory->BlockIsROM[i + 0x800] = Memory->BlockIsROM[i] = true;
		}
	}

	if ((Settings.Chip & DSP) == DSP)
	{
		// Banks 30->3f and b0->bf
		for (c = 0x300; c < 0x400; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i + 0x800] = (uint8_t*) MAP_DSP;
				Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = false;
			}
		}
	}

	// Banks 40->7f and c0->ff
	for (c = 0x400; c < 0x800; c += 16)
	{
		// updated mappings to correct A15 mirroring
		for (i = c; i < c + 8; i++)
		{
			Memory->Map[i] = &Memory->ROM[((c << 11) % (Memory->CalculatedSize - 0x400000)) + OFFSET0];
			Memory->Map[i + 0x800] = &Memory->ROM[((c << 11) % 0x400000) + OFFSET2];
		}

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = &Memory->ROM[((c << 11) % (Memory->CalculatedSize - 0x400000)) + OFFSET0] - 0x8000;
			Memory->Map[i + 0x800] = &Memory->ROM[((c << 11) % 0x400000) + OFFSET2] - 0x8000;
		}

		for (i = c; i < c + 16; i++)
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
	}

	// ROM type has to be 64 Mbit header!
	int sum = 0, k, l;

	for (k = 0; k < 256; k++)
	{
		uint8_t* bank = 0x8000 + Memory->Map[8 + (k << 4)]; // use upper half of the banks, and adjust for LoROM.

		for (l = 0; l < 0x8000; l++)
			sum += bank[l];
	}

	Memory->CalculatedChecksum = sum & 0xFFFF;
	MapRAM();
	WriteProtectROM();
}

void SPC7110HiROMMap()
{
	int c;
	int i;

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] /*= Map [c + 0x806]*/ = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[c + 7] /*= Map [c + 0x807]*/ = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[c + 0x806] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 12) % Memory->CalculatedSize];
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 30->3f and b0->bf, address ranges 6000->7fff is S-RAM.
	for (c = 0; c < 16; c++)
	{
		Memory->Map[0x306 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x307 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0xb06 + (c << 4)] = (uint8_t*) MAP_NONE;
		Memory->Map[0xb07 + (c << 4)] = (uint8_t*) MAP_NONE;
		Memory->BlockIsRAM[0x306 + (c << 4)] = true;
		Memory->BlockIsRAM[0x307 + (c << 4)] = true;
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 12) % Memory->CalculatedSize];
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	for (c = 0; c < 0x10; c++)
	{
		Memory->Map[0x500 + c] = (uint8_t*) MAP_SPC7110_DRAM;
		Memory->BlockIsROM[0x500 + c] = true;
	}

	for (c = 0; c < 0x100; c++)
	{
		Memory->Map[0xD00 + c] = (uint8_t*) MAP_SPC7110_ROM;
		Memory->Map[0xE00 + c] = (uint8_t*) MAP_SPC7110_ROM;
		Memory->Map[0xF00 + c] = (uint8_t*) MAP_SPC7110_ROM;
		Memory->BlockIsROM[0xD00 + c] = Memory->BlockIsROM[0xE00 + c] = Memory->BlockIsROM[0xF00 + c] = true;
	}

	int sum = 0;

	for (i = 0; i < (int) Memory->CalculatedSize; i++)
		sum += Memory->ROM[i];

	if (Memory->CalculatedSize == 0x300000)
		sum <<= 1;

	Memory->CalculatedChecksum = sum & 0xFFFF;
	MapRAM();
	WriteProtectROM();
}
void SPC7110Sram(uint8_t newstate)
{
	if (newstate & 0x80)
	{
		Memory->Map[6]     = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[7]     = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x306] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x307] = (uint8_t*) MAP_HIROM_SRAM;
	}
	else
	{
		Memory->Map[6]     = (uint8_t*) MAP_RONLY_SRAM;
		Memory->Map[7]     = (uint8_t*) MAP_RONLY_SRAM;
		Memory->Map[0x306] = (uint8_t*) MAP_RONLY_SRAM;
		Memory->Map[0x307] = (uint8_t*) MAP_RONLY_SRAM;
	}
}

void XBANDHiROMMap()
{
	int i;
	int c;
	Memory->CalculatedSizeROM = CalculateROM(Memory->CalculatedSize);

	// Banks 00->3f and 80->bf
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;

		if ((Settings.Chip & DSP) == DSP)
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_DSP;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_DSP;
		}
		else
		{
			Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
			Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;
		}

		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = true;
		}
	}

	// Banks 30->3f and b0->bf, address ranges 6000->7fff is S-RAM.
	for (c = 0; c < 16; c++)
	{
		Memory->Map[0x306 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x307 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0xb06 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0xb07 + (c << 4)] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->BlockIsRAM[0x306 + (c << 4)] = true;
		Memory->BlockIsRAM[0x307 + (c << 4)] = true;
		Memory->BlockIsRAM[0xb06 + (c << 4)] = true;
		Memory->BlockIsRAM[0xb07 + (c << 4)] = true;
	}

	// Banks 40->7f and c0->ff
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = &Memory->ROM[(c << 12) % Memory->CalculatedSizeROM];
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xc00] = true;
		}
	}

	// XBAND
	for (c = 0; c < 0x200; c++)
	{
		Memory->Map[c + 0xe00] = (uint8_t*) MAP_XBAND;
		Memory->BlockIsRAM[c + 0xe00] = true;
		Memory->BlockIsROM[c + 0xe00] = false;
	}

	MapRAM();
	WriteProtectROM();
}

const char* TVStandard()
{
	return Settings.PAL ? "PAL" : "NTSC";
}

const char* Speed()
{
	return Memory->ROMSpeed & 0x10 ? "120ns" : "200ns";
}

const char* MapType()
{
	return Memory->HiROM ? "HiROM" : "LoROM";
}

const char* StaticRAMSize()
{
	static char tmp[20];

	if (Memory->SRAMSize > 16)
		return ("Corrupt");

	sprintf(tmp, "%dKB", (Memory->SRAMMask + 1) / 1024);
	return (tmp);
}

const char* Size()
{
	static char tmp[20];

	if (Memory->ROMSize < 7 || Memory->ROMSize - 7 > 23)
		return ("Corrupt");

	sprintf(tmp, "%dMbits", 1 << (Memory->ROMSize - 7));
	return (tmp);
}

const char* KartContents()
{
	static char        tmp[30];
	static const char* CoPro[16]   = { "DSP", "SuperFX", "OBC1", "SA-1", "S-DD1", "S-RTC", "CoPro#6", "CoPro#7", "CoPro#8", "CoPro#9", "CoPro#10", "CoPro#11", "CoPro#12", "CoPro#13", "CoPro#14", "CoPro-Custom" };
	static const char* Contents[3] = { "ROM", "ROM+RAM", "ROM+RAM+BAT" };
	static const char* DSPSel[4]   = { "DSP1", "DSP2", "DSP3", "DSP4" };

	if (Memory->ROMType == 0 && (Settings.Chip & BS) != BS)
		return ("ROM only");

	sprintf(tmp, "%s", Contents[(Memory->ROMType & 0xf) % 3]);

	if ((Settings.Chip & BS) == BS)
		sprintf(tmp, "%s+%s", tmp, "BSX");
	else if (Settings.Chip == SPC7110RTC)
		sprintf(tmp, "%s+%s", tmp, "SPC7110+RTC");
	else if (Settings.Chip == SPC7110)
		sprintf(tmp, "%s+%s", tmp, "SPC7110");
	else if (Settings.Chip == CX_4)
		sprintf(tmp, "%s+%s", tmp, "CX4");
	else if (Settings.Chip == ST_010 || Settings.Chip == ST_011 || Settings.Chip == ST_018)
	{
		switch (Settings.Chip)
		{
		case ST_010:
			sprintf(tmp, "%s+%s", tmp, "ST-010");
			break;
		case ST_011:
			sprintf(tmp, "%s+%s", tmp, "ST-011");
			break;
		case ST_018:
			sprintf(tmp, "%s+%s", tmp, "ST-018");
			break;
		}
	}
	else if ((Memory->ROMType & 0xf) >= 3)
	{
		if (Memory->ROMType & 0xf0)
			sprintf(tmp, "%s+%s", tmp, CoPro[(Memory->ROMType & 0xf0) >> 4]);
		else
			sprintf(tmp, "%s+%s", tmp, DSPSel[Settings.Chip & ~DSP]);
	}

	return (tmp);
}

const char* MapMode()
{
	static char tmp[4];
	sprintf(tmp, "%02x", Memory->ROMSpeed & ~0x10);
	return (tmp);
}

const char* ROMID()
{
	return (Memory->ROMId);
}

bool8 match_na(const char* str)
{
	return (strcmp(Memory->ROMName, str) == 0);
}

bool8 match_id(const char* str)
{
	return (strncmp(Memory->ROMId, str, strlen(str)) == 0);
}

void ApplyROMFixes()
{
	/*
	HACKS NSRT can fix that we hadn't detected before.
[14:25:13] <@Nach>     case 0x0c572ef0: //So called Hook (US)(2648)
[14:25:13] <@Nach>     case 0x6810aa95: //Bazooka Blitzkreig swapped sizes hack -handled
[14:25:17] <@Nach>     case 0x61E29C06: //The Tick region hack
[14:25:19] <@Nach>     case 0x1EF90F74: //Jikkyou Keiba Simulation Stable Star PAL hack
[14:25:23] <@Nach>     case 0x4ab225b5: //So called Krusty's Super Fun House (E)
[14:25:25] <@Nach>     case 0x77fd806a: //Donkey Kong Country 2 (E) v1.1 bad dump -handled
[14:25:27] <@Nach>     case 0x340f23e5: //Donkey Kong Country 3 (U) copier hack - handled
	*/

	// not MAD-1 compliant
	if (strcmp(Memory->ROMName, "WANDERERS FROM YS") == 0)
	{
		for (int c = 0; c < 0xE0; c++)
		{
			Memory->Map[c + 0x700] = (uint8_t*) MAP_LOROM_SRAM;
			Memory->BlockIsROM[c + 0x700] = false;
			Memory->BlockIsRAM[c + 0x700] = true;
		}

		WriteProtectROM();
	}

	if (strncmp(Memory->ROMName, "WAR 2410", 8) == 0)
	{
		Memory->Map[0x005] = (uint8_t*) Memory->RAM;
		Memory->BlockIsRAM[0x005] = true;
		Memory->BlockIsROM[0x005] = false;
	}

	// The HC counter (CPUExtra.Cycles for snes9x) passes over the WRAM refresh point (HC~536)
	// while preparing to jump to the IRQ vector address.
	// That is to say, the WRAM refresh point is passed over in CPUOpcodeIRQ().
	// Then, HDMA starts just after $210e is half updated, and it causes the flicker of the ground.
	// IRQ timing is bad? HDMA timing is bad? else?
	if (match_na("GUNDAMW ENDLESSDUEL")) // Shin Kidou Senki Gundam W - Endless Duel
	{
		Timings.HDMAStart -= 10;
		Timings.HBlankStart -= 10;
	}

	// Due to Snes9x's very inaccurate timings,
	// HDMA transfer to $210D-$2114 between the first and second writings to the same addresses.
	if (match_na("POWER RANGERS FIGHT")) // Mighty Morphin Power Rangers - The Fighting Edition
	{
		Timings.HDMAStart -= 10;
		Timings.HBlankStart -= 10;
	}

	if (match_na("SFX SUPERBUTOUDEN2")) // Dragon Ball Z - Super Butouden 2
	{
		Timings.HDMAStart += 20;
		Timings.HBlankStart += 20;
	}

	// The delay to sync CPU and DMA which Snes9x cannot emulate.
	// Some games need really severe delay timing...
	if (match_na("BATTLE GRANDPRIX")) // Battle Grandprix
		Timings.DMACPUSync = 20;

	// Opcode-based emulators cannot escape from "reading $4211/BPL" infinite loop...
	// The true IRQ can be triggered inside an opcode.
	if (match_na("TRAVERSE")) // Traverse - Starlight & Prairie
		Timings.IRQPendCount = 1;

	// An infinite loop reads $4212 and waits V-blank end, whereas VIRQ is set V=0.
	// If Snes9x succeeds to escape from the loop before jumping into the IRQ handler, the game goes further.
	// If Snes9x jumps into the IRQ handler before escaping from the loop,
	// Snes9x cannot escape from the loop permanently because the RTI is in the next V-blank.
	if (match_na("Aero the AcroBat 2"))
		Timings.IRQPendCount = 2;

	// XXX: What's happening?
	if (match_na("X-MEN")) // Spider-Man and the X-Men
		Settings.BlockInvalidVRAMAccess = false;

	// OAM hacks because we don't fully understand the
	// behavior of the SNES.
	if (Settings.Chip == SA_1)
	{
		// Itoi Shigesato no Bass Tsuri No.1 (J)
		if (match_id("ZBPJ"))
		{
			SA1.WaitAddress      = 0x0093f1;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x304a;
		}

		// Daisenryaku Expert WWII (J)
		if (match_id("AEVJ"))
		{
			SA1.WaitAddress      = 0x0ed18d;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3000;
		}

		// Derby Jockey 2 (J)
		if (match_id("A2DJ"))
		{
			SA1.WaitAddress = 0x008b62;
		}

		// Dragon Ball Z - Hyper Dimension (J)
		if (match_id("AZIJ"))
		{
			SA1.WaitAddress      = 0x008083;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3020;
		}

		// SD Gundam G NEXT (J)
		if (match_id("ZX3J"))
		{
			SA1.WaitAddress      = 0x0087f2;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x30c4;
		}

		// Shougi no Hanamichi (J)
		if (match_id("AARJ"))
		{
			SA1.WaitAddress      = 0xc1f85a;
			SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x0c64;
			SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x0c66;
		}

		// Asahi Shinbun Rensai Katou Hifumi Kudan Shougi Shingiryu (J)
		if (match_id("A23J"))
		{
			SA1.WaitAddress      = 0xc25037;
			SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x0c06;
			SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x0c08;
		}

		// Taikyoku Igo - Idaten (J)
		if (match_id("AIIJ"))
		{
			SA1.WaitAddress      = 0xc100be;
			SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x1002;
			SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x1004;
		}

		// Takemiya Masaki Kudan no Igo Taishou (J)
		if (match_id("AITJ"))
		{
			SA1.WaitAddress = 0x0080b7;
		}

		// J. League '96 Dream Stadium (J)
		if (match_id("AJ6J"))
		{
			SA1.WaitAddress = 0xc0f74a;
		}

		// Jumpin' Derby (J)
		if (match_id("AJUJ"))
		{
			SA1.WaitAddress = 0x00d926;
		}

		// Kakinoki Shougi (J)
		if (match_id("AKAJ"))
		{
			SA1.WaitAddress = 0x00f070;
		}

		// Hoshi no Kirby 3 (J), Kirby's Dream Land 3 (U)
		if (match_id("AFJJ") || match_id("AFJE"))
		{
			SA1.WaitAddress      = 0x0082d4;
			SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x72a4;
		}

		// Hoshi no Kirby - Super Deluxe (J)
		if (match_id("AKFJ"))
		{
			SA1.WaitAddress      = 0x008c93;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x300a;
			SA1Extra.WaitByteAddress2 = Memory->FillRAM + 0x300e;
		}

		// Kirby Super Star (U)
		if (match_id("AKFE"))
		{
			SA1.WaitAddress      = 0x008cb8;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x300a;
			SA1Extra.WaitByteAddress2 = Memory->FillRAM + 0x300e;
		}

		// Super Mario RPG (J), (U)
		if (match_id("ARWJ") || match_id("ARWE"))
		{
			SA1.WaitAddress      = 0xc0816f;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3000;
		}

		// Marvelous (J)
		if (match_id("AVRJ"))
		{
			SA1.WaitAddress      = 0x0085f2;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3024;
		}

		// Harukanaru Augusta 3 - Masters New (J)
		if (match_id("AO3J"))
		{
			SA1.WaitAddress      = 0x00dddb;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x37b4;
		}

		// Jikkyou Oshaberi Parodius (J)
		if (match_id("AJOJ"))
		{
			SA1.WaitAddress = 0x8084e5;
		}

		// Super Bomberman - Panic Bomber W (J)
		if (match_id("APBJ"))
		{
			SA1.WaitAddress = 0x00857a;
		}

		// Pebble Beach no Hatou New - Tournament Edition (J)
		if (match_id("AONJ"))
		{
			SA1.WaitAddress      = 0x00df33;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x37b4;
		}

		// PGA European Tour (U)
		if (match_id("AEPE"))
		{
			SA1.WaitAddress      = 0x003700;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3102;
		}

		// PGA Tour 96 (U)
		if (match_id("A3GE"))
		{
			SA1.WaitAddress      = 0x003700;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3102;
		}

		// Power Rangers Zeo - Battle Racers (U)
		if (match_id("A4RE"))
		{
			SA1.WaitAddress      = 0x009899;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3000;
		}

		// SD F-1 Grand Prix (J)
		if (match_id("AGFJ"))
		{
			SA1.WaitAddress = 0x0181bc;
		}

		// Saikousoku Shikou Shougi Mahjong (J)
		if (match_id("ASYJ"))
		{
			SA1.WaitAddress      = 0x00f2cc;
			SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x7ffe;
			SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x7ffc;
		}

		// Shougi Saikyou II (J)
		if (match_id("AX2J"))
		{
			SA1.WaitAddress = 0x00d675;
		}

		// Mini Yonku Shining Scorpion - Let's & Go!! (J)
		if (match_id("A4WJ"))
		{
			SA1.WaitAddress = 0xc048be;
		}

		// Shin Shougi Club (J)
		if (match_id("AHJJ"))
		{
			SA1.WaitAddress      = 0xc1002a;
			SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x0806;
			SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x0808;
		}

		// sanmaiwashi added
		/* ｼｮｳｷﾞｻｲｷｮｳ */
		if (match_id("AMSJ"))
		{
			SA1.WaitAddress = 0x00CD6A;
		}

		// sanmaiwashi added
		/* ﾊﾌﾞﾒｲｼﾞﾝﾉｵﾓｼﾛｼｮｳｷﾞ */
		if (match_id("IL"))
		{
			SA1.WaitAddress = 0x008549;
		}

		// sanmaiwashi added
		/* MASOUKISHIN */
		if (match_id("ALXJ"))
		{
			SA1.WaitAddress      = 0x00EC9C;
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3072;
		}

		// sanmaiwashi added
		/* SUPER SHOGI3 */
		if (match_id("A3IJ"))
		{
			SA1.WaitAddress = 0x00F669;
		}

		// rest games:
		// Habu Meijin no Omoshiro Shougi (J)
		// Hayashi Kaihou Kudan no Igo Taidou (J)
		// Shougi Saikyou (J)
		// Super Robot Wars Gaiden (J)
		// Super Shougi 3 - Kitaihei (J)
	}

	// Other

	// sram value fixes
	if (strcmp(Memory->ROMName, "SUPER DRIFT OUT") == 0 || strcmp(Memory->ROMName, "SATAN IS OUR FATHER!") == 0 || strcmp(Memory->ROMName, "goemon 4") == 0)
		Settings.SRAMInitialValue = 0x00;

	if ((Settings.Chip & BS) == BS && Memory->LoROM && Memory->BSXMemoryPack == 0x80000 && strcmp(Memory->ROMName, "F-ZERO") == 0 && Memory->ROMChecksum == 0xb10d && Memory->ROMComplementChecksum == 0x4ef2 && Memory->ROM[0x7fd0] != 0xFF) // fix memory pack position bits
		Memory->ROM[0x7fd0] = 0xFF;
}

// Read variable size MSB int from a file
static long ReadInt(FILE* f, unsigned nbytes)
{
	long v = 0;

	while (nbytes--)
	{
		int c = fgetc(f);

		if (c == EOF)
			return -1;

		v = (v << 8) | (c & 0xFF);
	}

	return (v);
}

// 7FC0h or FFC0h
//
// FFC0h - FFCFh: CartName
// FFD0h        : Memory pack location
// FFD1h - FFD5 : 00:00:00:00:00 (??)
// FFD6h        : Month 10h, 20h, 30h...
// FFD7h        : Day   This byte / 8  low 3bits is unknown.
// FFD8h        : ROMSpeed
// FFD9h        : Satellaview ROM Type
// FFDAh        : Maker ID
// FFDBh        : ROM Version

static int is_bsx(unsigned char* p) // p == "0xFFC0" or "0x7FC0" ROM offset pointer
{
	unsigned c;
	int      i;
	bool8    b  = false;
	bool8    bb = false;

	// Satellaview ROM Type
	if (p[0x19] & 0x4f)
		goto notbsx;

	// Maker ID
	c = p[0x1a];
	if ((c != 0x33) && (c != 0xff)) // 0x33 = Manufacturer: Nintendo
		goto notbsx;

	// Month, Day
	c = (p[0x17] << 8) | p[0x16];
	if ((c != 0x0000) && (c != 0xffff))
	{
		if ((c & 0x040f) != 0)
			goto notbsx;
		if ((c & 0xff) > 0xc0)
			goto notbsx;
	}

	// ROMSpeed
	c = p[0x18];
	if ((c & 0xce) || ((c & 0x30) == 0))
		goto notbsx;

	// Memory pack location
	if (p[0x10] == 0)
		goto notbsx;

	for (i = 0; i < 8; i++)
	{
		if (p[0x10] & (1 << i))
		{
			if (bb)
				goto notbsx;
			else
				b = true;
		}
		else if (b)
			bb = true;
	}

	if ((p[0x15] & 0x03) != 0)
		goto notbsx;

	c = p[0x13];
	if ((c != 0x00) && (c != 0xff))
		goto notbsx;

	if (p[0x14] != 0x00)
		goto notbsx;

	if (bs_name(p) != 0)
		goto notbsx;

	return 0; // It's a Satellaview ROM!
notbsx:
	return -1;
}

static int bs_name(unsigned char* p)
{
	int lcount;
	for (lcount = 16; lcount; lcount--)
	{
		// null strings
		if (*p == 0)
		{
			if (lcount != 16)
				p++;
			else
				goto notBsName;
		}
		// SJIS single byte char
		else if ((*p >= 0x20 && *p <= 0x7f) || (*p >= 0xa0 && *p <= 0xdf))
		{
			p++;
		}
		// SJIS multi byte char
		else if (lcount >= 2)
		{
			if (((*p >= 0x81 && *p <= 0x9f) || (*p >= 0xe0 && *p <= 0xfc)) && ((*(p + 1) >= 0x40 && *(p + 1) <= 0x7e) || (*(p + 1) >= 0x80 && *(p + 1) <= 0xfc)))
			{
				p += 2;
				lcount--;
			}
			else
				goto notBsName;
		}
		else
			goto notBsName;
	}
	return 0;
notBsName:
	return -1;
}

static bool8 SufamiTurboBIOSSig(uint8_t* file, int32_t size)
{
	if (!strncmp((const char*) file, "BANDAI SFC-ADX", 14) && !strncmp((const char*) (file + 0x10), "SFC-ADX BACKUP", 14))
	{
		// possible match.
		// check size
		if (size != 0x40000)
			return false;
		// and CRC32
		return true;
	}
	return false;
}

static bool8 BSXBIOSSig(uint8_t* file, int32_t size)
{
	if (!strncmp((const char*) (file + 0x7fc0), "Satellaview BS-X     ", 21))
	{
		// possible match.
		// check size
		if (size != 0x100000)
			return false;
		return true;
	}
	return false;
}

void LoadSFTBIOS()
{
	FILE* fbios;

	if ((fbios = fopen(Memory->SFTBIOSROMFileName, "rb")))
	{
		size_t len = fread(Memory->BIOSROM, 1, 0x40200, fbios);
		fclose(fbios);
		int fbios_ofs = 0;

		if (len == 0x40200)
			fbios_ofs = 0x200;

		if (SufamiTurboBIOSSig(&Memory->BIOSROM[fbios_ofs], 0x40000))
		{
			memmove(&Memory->ROM[0x100000], &Memory->ROM[0], 0x200000);
			memmove(&Memory->ROM[0], &Memory->BIOSROM[fbios_ofs], 0x100000);

			if (fbios_ofs)
				memmove(&Memory->BIOSROM[0], &Memory->BIOSROM[fbios_ofs], 0x100000);

			Memory->SufamiTurbo    = Memory->CalculatedSize;
			Memory->CalculatedSize = 0x300000;
		}
	}
}

void LoadBSXBIOS()
{
	FILE* fbios;

	if ((Memory->CalculatedSize == 0x100000 && !memcmp(&Memory->ROM[0x7fc0], "Satellaview BS-X     ", 21)) || !memcmp(&Memory->ROM[0x7fc0], "SOUND NOVEL-TCOOL", 17) || !memcmp(&Memory->ROM[0x7fc0], "DERBY STALLION 96", 17) || !memcmp(&Memory->ROM[0x7fc0], "SFC SDGUNDAMGNEXT", 17))
		return;

	Memory->BSXMemoryPack = Memory->CalculatedSize;

	if ((fbios = fopen(Memory->BSXBIOSROMFileName, "rb")))
	{
		size_t len = fread(Memory->BIOSROM, 1, 0x100200, fbios);
		fclose(fbios);
		int fbios_ofs = 0;

		if (len == 0x100200)
			fbios_ofs = 0x200;

		if (BSXBIOSSig(&Memory->BIOSROM[fbios_ofs], 0x100000))
			if (fbios_ofs)
				memmove(&Memory->BIOSROM[0], &Memory->BIOSROM[fbios_ofs], 0x100000);
	}
}

void ParseSNESHeader(uint8_t* RomHeader)
{
	Memory->SRAMSize = ((Settings.Chip & BS) == BS) ? 0x05 : RomHeader[0x28];

	if ((Settings.Chip & BS) == BS)
	{
		strncpy(Memory->ROMName, (char*) &RomHeader[0x10], 17);
		memset(Memory->ROMName + 17, 0, ROM_NAME_LEN - 1 - 17);
	}
	else
		strncpy(Memory->ROMName, (char*) &RomHeader[0x10], ROM_NAME_LEN - 1);

	Memory->ROMSpeed = ((Settings.Chip & BS) == BS) ? RomHeader[0x28] : RomHeader[0x25];
	Memory->ROMType  = ((Settings.Chip & BS) == BS) ? 0xe5 : RomHeader[0x26];

	if ((Settings.Chip & BS) == BS)
	{
		Memory->ROMSize = 1;

		for (uint32_t size_count = 0x800; size_count < Memory->CalculatedSize; size_count <<= 1, Memory->ROMSize++)
			;
	}
	else
		Memory->ROMSize = RomHeader[0x27];

	Memory->ROMChecksum           = RomHeader[0x2e] + (RomHeader[0x2f] << 8);
	Memory->ROMComplementChecksum = RomHeader[0x2c] + (RomHeader[0x2d] << 8);
	Memory->ROMRegion             = ((Settings.Chip & BS) == BS) ? 0 : RomHeader[0x29];
	memmove(Memory->ROMId, &RomHeader[0x2], 4);

	if (RomHeader[0x2A] == 0x33)
		memmove(Memory->CompanyId, &RomHeader[0], 2);
	else
		sprintf(Memory->CompanyId, "%02X", RomHeader[0x2A]);
}

uint32_t CalculateROM(uint32_t data_size)
{
	if (data_size == 0)
		return 0;

	uint32_t s;

	for (s = 1; s < data_size; s <<= 1)
		;

	return s;
}

#undef inline
#define inline
#include "getset.h"
