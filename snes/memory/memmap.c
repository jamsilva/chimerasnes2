#include "memmap.h"

#include "utils/buffer.h"

#include "chisnes.h"
#include "fxemu.h"
#include "fxinst.h"
#include "dsp.h"
#include "srtc.h"
#include "sdd1.h"
#include "spc7110.h"
#include "bsx.h"
#include "cheats.h"
#include "ppu.h"
#include "cpuexec.h"

#include "new/apu.h"
#include "new/bootleg.h"
#include "new/config.h"
#include "new/cpu.h"
#include "new/sa1.h"
#include "new/seta.h"

static uint32_t CalcCRC32(const uint8_t* array, uint32_t size)
{
	uint32_t i, crc32 = 0xFFFFFFFF;

	for (i = 0; i < size; i++)
	{
		crc32 ^= array[i];

		for (uint8_t j = 0; j < 8; j++)
			crc32 = (crc32 >> 1) ^ ((crc32 & 1) ? 0xEDB88320 : 0);
	}

	return ~crc32;
}

static void DeinterleaveType1(int32_t size, uint8_t* base)
{
	uint8_t  b;
	int32_t  i, j;
	uint8_t* tmp = NULL;
	uint8_t  blocks[256];
	int32_t  nblocks = size >> 15;

	for (i = 0, j = 0; i < nblocks; i += 2, j++)
	{
		blocks[i]     = j + nblocks;
		blocks[i + 1] = j;
	}

	tmp = malloc(0x8000);

	if (!tmp)
		return;

	for (i = 0; i < nblocks; i++)
	{
		for (j = i; j < nblocks; j++)
		{
			if (blocks[j] != i)
				continue;

			memcpy(tmp,                       base + blocks[j] * 0x8000, 0x8000); /* memmove converted: Different mallocs [Neb] */
			memcpy(base + blocks[j] * 0x8000, base + blocks[i] * 0x8000, 0x8000); /* memmove converted: Different addresses, or identical for blocks[i] == blocks[j] [Neb] */
			memcpy(base + blocks[i] * 0x8000, tmp,                       0x8000); /* memmove converted: Different mallocs [Neb] */
			b = blocks[j];
			blocks[j] = blocks[i];
			blocks[i] = b;
			break;
		}
	}

	free(tmp);
}

static int32_t ScoreHiROM(bool skip_header, int32_t romoff)
{
	const uint8_t* buf = Memory->ROM + 0xff00 + romoff + (skip_header ? 0x200 : 0);
	int32_t score = 0;

	/* Check for extended HiROM expansion used in Mother 2 Deluxe et al.*/
	/* Looks for size byte 13 (8MB) and an actual ROM size greater than 4MB */
	if (buf[0xd7] == 13 && Memory->CalculatedSize > 1024 * 1024 * 4)
		score += 30;

	if (buf[0xd5] & 0x1)
		score += 20;

	if (buf[0xd5] == 0x23) /* Mode 23 is SA-1 */
		score -= 20;

	if (buf[0xd4] == 0x20)
		score += 20;

	if (Read16u(buf + 0xdc) + Read16u(buf + 0xde) == 0xffff)
	{
		score += 20;

		if (Read16u(buf + 0xde))
			score += 10;
	}

	if (buf[0xda] == 0x33)
		score += 20;

	if ((buf[0xd5] & 0xf) < 4)
		score += 20;

	if (!(buf[0xfd] & 0x80))
		score -= 60;

	if (Read16u(buf + 0xfc) > 0xffb0)
		score -= 20; /* reduced after looking at a scan by Cowering */

	if (Memory->CalculatedSize > 1024 * 1024 * 3)
		score += 40;

	if (buf[0xd7] > 12)
		score -= 10;

	if (!AllPrintableASCIILength(buf + 0xb0, 6))
		score -= 11;

	if (!AllPrintableASCIILength(buf + 0xc0, ROM_NAME_LEN - 1))
		score -= 12;

	return score;
}

static int32_t ScoreLoROM(bool skip_header, int32_t romoff)
{
	const uint8_t* buf = Memory->ROM + 0x7f00 + romoff + (skip_header ? 0x200 : 0);
	int32_t score = 0;

	if (!(buf[0xd5] & 0x1))
		score += 30;

	if (buf[0xd5] == 0x23) /* Mode 23 is SA-1 */
		score += 20;

	if (Read16u(buf + 0xdc) + Read16u(buf + 0xde) == 0xffff)
	{
		score += 20;

		if (Read16u(buf + 0xde))
			score += 10;
	}

	if (buf[0xda] == 0x33)
		score += 20;

	if ((buf[0xd5] & 0xf) < 4)
		score += 20;

	if (!(buf[0xfd] & 0x80))
		score -= 60;

	if (Read16u(buf + 0xfc) > 0xffb0)
		score -= 20; /* reduced per Cowering suggestion */

	if (Memory->CalculatedSize <= 1024 * 1024 * 16)
		score += 20;

	if (buf[0xd7] > 12)
		score -= 10;

	if (!AllPrintableASCIILength(buf + 0xb0, 6))
		score -= 11;

	if (!AllPrintableASCIILength(buf + 0xc0, ROM_NAME_LEN - 1))
		score -= 12;

	return score;
}

bool InitMemory(void)
{
	Memory = calloc(1, sizeof(*Memory));

	if (!Memory)
		return false;

	Memory->ROM = Memory->FillRAM + FILLRAM_SIZE;
	IPPU.TileCache[TILE_2BIT]  = (uint8_t*) calloc(128, MAX_2BIT_TILES);
	IPPU.TileCache[TILE_4BIT]  = (uint8_t*) calloc(128, MAX_4BIT_TILES);
	IPPU.TileCache[TILE_8BIT]  = (uint8_t*) calloc(128, MAX_8BIT_TILES);
	IPPU.TileCached[TILE_2BIT] = (uint8_t*) calloc(1,   MAX_2BIT_TILES);
	IPPU.TileCached[TILE_4BIT] = (uint8_t*) calloc(1,   MAX_4BIT_TILES);
	IPPU.TileCached[TILE_8BIT] = (uint8_t*) calloc(1,   MAX_8BIT_TILES);

	if (IPPU.TileCache[TILE_2BIT] && IPPU.TileCache[TILE_4BIT] && IPPU.TileCache[TILE_8BIT] && IPPU.TileCached[TILE_2BIT] && IPPU.TileCached[TILE_4BIT] && IPPU.TileCached[TILE_8BIT])
		return true;

	DeinitMemory();
	return false;
}

void DeinitMemory(void)
{
	int32_t t;
	free(Memory);
	Memory = NULL;

	for (t = 0; t < 3; t++)
	{
		free(IPPU.TileCache[t]);
		free(IPPU.TileCached[t]);
		IPPU.TileCache[t] = IPPU.TileCached[t] = NULL;
	}
}

static void LoadSFTBIOS(void)
{
	FILE* fp = OpenSystemFile("STBIOS.bin");

	if (!fp)
		return;

	fread(Memory->ROM, 1, 0x40000, fp);
	fclose(fp);
}

static char* ROMName(char* buf)
{
	buf += PrintStrLit(buf, "\"");
	buf += PrintStr(buf, Memory->ROMName);
	return buf + PrintStrLit(buf, "\"");
}

static char* ROMId(char* buf)
{
	buf += PrintStrLit(buf, "(");
	buf += PrintStr(buf, Memory->ROMId);
	return buf + PrintStrLit(buf, ")");
}

static char* CompanyName(char* buf)
{
	buf += PrintStrLit(buf, "publisher 0x");
	return buf + LPadded(buf, '0', 3, Print32u(buf, 16, Memory->CompanyId));
}

static char* HeaderType(char* buf, bool headered)
{
	return buf + (headered ? PrintStrLit(buf, "Headered ") : 0);
}

static char* MapType(char* buf)
{
	buf += (Memory->ExtendedFormat != NOPE) ? PrintStrLit(buf, "Ex") : 0;
	return buf + (Memory->LoROM ? PrintStrLit(buf, "LoROM") : PrintStrLit(buf, "HiROM"));
}

static char* CartType(char* buf)
{
	if (Settings.Chip == NOCHIP)
		return buf;

	*buf++ = '+';

	switch (Settings.Chip)
	{
		case DSP_1:      return buf + PrintStrLit(buf, "DSP-1");
		case DSP_2:      return buf + PrintStrLit(buf, "DSP-2");
		case DSP_3:      return buf + PrintStrLit(buf, "DSP-3");
		case DSP_4:      return buf + PrintStrLit(buf, "DSP-4");
		case GSU:        return buf + PrintStrLit(buf, "SuperFX");
		case ST_010:     return buf + PrintStrLit(buf, "ST-010");
		case ST_011:     return buf + PrintStrLit(buf, "ST-011");
		case ST_018:     return buf + PrintStrLit(buf, "ST-018");
		case SFT:        return buf + PrintStrLit(buf, "SuFami Turbo");
		case XBAND:      return buf + PrintStrLit(buf, "XBAND Firmware");
		case BS:         return buf + PrintStrLit(buf, "BS-X");
		case BSFW:       return buf + PrintStrLit(buf, "BS-X Firmware");
		case S_RTC:      return buf + PrintStrLit(buf, "S-RTC");
		case SPC7110:    return buf + PrintStrLit(buf, "SPC7110");
		case SPC7110RTC: return buf + PrintStrLit(buf, "SPC7110+RTC");
		case SA_1:       return buf + PrintStrLit(buf, "SA-1");
		case CX_4:       return buf + PrintStrLit(buf, "Cx4");
		case S_DD1:      return buf + PrintStrLit(buf, "S-DD1");
		case OBC_1:      return buf + PrintStrLit(buf, "OBC-1");
		default:         return buf + PrintStrLit(buf, "bad chip");
	}
}

static char* CartSize(char* buf)
{
	char    prefix  = 'K';
	uint8_t romSize = Memory->ROMSize;

	if (romSize < 6 || romSize > 30)
		return buf + PrintStrLit(buf, "with corrupted size");

	if (romSize >= 10)
	{
		prefix = 'M';
		romSize -= 10;
	}

	buf += Print32u(buf, 10, BIT_AT(romSize));
	*buf++ = prefix;
	return buf + PrintStrLit(buf, "B cartridge");
}

static char* SRAMSize(char* buf)
{
	if (Memory->SRAMSize == 0)
		return buf;

	if (Memory->SRAMSize > 16)
		return buf + PrintStrLit(buf, ", SRAM Error");

	buf += PrintStrLit(buf, " with ");
	buf += Print32u(buf, 10, (Memory->SRAMMask + 1) >> 10);
	return buf + PrintStrLit(buf, "KB SRAM");
}

static char* CRC32(char* buf)
{
	buf += PrintStrLit(buf, ", with CRC32=");
	return buf + LPadded(buf, '0', 8, Print32u(buf, 16, Memory->CRC32));
}

static char* ROMSpeed(char* buf)
{
	buf += (Memory->ROMSpeed & 0x10) ? PrintStrLit(buf, "Fast") : PrintStrLit(buf, "Slow");
	buf += PrintStrLit(buf, "ROM (0x");
	buf += Print32u(buf, 16, Memory->ROMSpeed);
	return buf + PrintStrLit(buf, ")");
}

static char* TVStandard(char* buf)
{
	return buf + (Settings.PAL ? PrintStrLit(buf, "PAL") : PrintStrLit(buf, "NTSC"));
}

static char* ROMInfo(char* buf, bool headered)
{
	char* at = ROMName(buf);

	if (*Memory->ROMId)
	{
		*at++ = ' ';
		at =  ROMId(at);
	}

	at += PrintStrLit(at, " by ");
	at =  CompanyName(at);
	at += PrintStrLit(at, ", ");
	at =  HeaderType(at, headered);
	at =  MapType(at);
	at =  CartType(at);
	*at++ = ' ';
	at =  CartSize(at);
	at =  SRAMSize(at);
	at =  CRC32(at);
	at += PrintStrLit(at, ", ");
	at =  ROMSpeed(at);
	at += PrintStrLit(at, ", ");
	at =  TVStandard(at);
	PrintStrLit(at, "\n");
	return buf;
}

bool match_na(const char* str)
{
	return !strncmp(Memory->ROMName, str, strlen(str));
}

bool match_offset_na(const char* str, uint16_t offset)
{
	const char* pos = (const char*) Memory->ROM + offset;

	if (strncmp(pos, str, strlen(str)))
		return false;

	PrintStrExactPlusNul(Memory->ROMName, pos, ROM_NAME_LEN - 1);
	return true;
}

bool match_id(const char* str)
{
	return !strncmp(Memory->ROMId, str, strlen(str));
}

bool LoadROM(const uint8_t* data, size_t size, char* info_buf)
{
	const uint8_t* src = data;
	const uint8_t* RomHeader = Memory->ROM;
	const char* nsrt = (const char*) src + 0x1e8;
	uint32_t TotalFileSize = size;
	bool interleaved = false;
	bool tales = false;
	bool headered = false;
	int32_t hi_score, lo_score;
	Settings.Chip = NOCHIP;
	DeinitSPC7110();
	Memory->CalculatedSize = 0;
	Memory->ExtendedFormat = NOPE;

	if (!strncmp("NSRT", nsrt, 4) || (TotalFileSize & 0x1FFF) == 0x200)
	{
		TotalFileSize -= 0x200;
		src += 0x200;
		headered = true;
	}

	if (TotalFileSize > MAX_ROM_SIZE)
		return false;

	memcpy(Memory->ROM, src, TotalFileSize);
	hi_score = ScoreHiROM(false, 0);
	lo_score = ScoreLoROM(false, 0);
	Memory->CalculatedSize = (TotalFileSize + 0x1fff) & ~0x1fff; /* round up to next 0x2000 */
	memset(Memory->ROM + TotalFileSize, 0, MAX_ROM_SIZE - TotalFileSize);
	Memory->CRC32 = CalcCRC32(Memory->ROM, Memory->CalculatedSize);
	ReadFixIni(true);

	if (Memory->CalculatedSize > 0x400000)
	{
		uint16_t lo = Read16u(Memory->ROM + 0x7fd5);
		uint16_t hi = Read16u(Memory->ROM + 0xffd5);

		if (lo != 0x1320 && /* exclude SuperFX */
		    lo != 0x1420 &&
		    lo != 0x1520 &&
		    lo != 0x1a20 &&
		    lo != 0x3423 && /* exclude SA-1 */
		    lo != 0x3523 &&
		    lo != 0x4332 && /* exclude S-DD1 */
		    lo != 0x4532 &&
		    hi != 0xf93a && /* exclude SPC7110 */
		    hi != 0xf53a)
		{
			int32_t loromscore   = ScoreLoROM(false, 0);
			int32_t hiromscore   = ScoreHiROM(false, 0);
			int32_t swappedlorom = ScoreLoROM(false, 0x400000);
			int32_t swappedhirom = ScoreHiROM(false, 0x400000);

			/* set swapped here. */
			if (Max32s(swappedlorom, swappedhirom) >= Max32s(loromscore, hiromscore))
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
	}

	if (lo_score >= hi_score)
	{
		Memory->LoROM = true;

		if ((RomHeader[0x7fd5] & 0xf0) == 0x20 || (RomHeader[0x7fd5] & 0xf0) == 0x30) /* Ignore map type byte if not 0x2x or 0x3x */
		{
			switch (RomHeader[0x7fd5] & 0xf)
			{
				case 5:
					tales = true;
					fallthrough();
				case 1:
					interleaved = true;
					break;
			}
		}
	}
	else
	{
		Memory->LoROM = false;

		if ((RomHeader[0xffd5] & 0xf0) == 0x20 || (RomHeader[0xffd5] & 0xf0) == 0x30)
		{
			switch (RomHeader[0xffd5] & 0xf)
			{
				case 0:
				case 3:
					interleaved = true;
					break;
			}
		}
	}

	Memory->ROMName[0] = '\0';

	/* More */
	if (!strncmp((char*) Memory->ROM, "BANDAI SFC-ADX", 0x0e) || !strncmp((char*) (Memory->ROM + 0x10), "SFC-ADX BACKUP", 0x0e))
	{
		Settings.Chip = SFT;
		Memory->LoROM = true;
		memmove(Memory->ROM + 0x100000, Memory->ROM, Memory->CalculatedSize);
		LoadSFTBIOS();
	}
	else if (match_offset_na("YUYU NO QUIZ DE GO!GO!", 0x7fc0) ||
	         match_offset_na("BATMAN--REVENGE JOKER",  0xffc0))
	{
		Memory->LoROM = true;
		interleaved = false;
	}

	if (interleaved)
	{
		if (tales)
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
		}
		else
		{
			Memory->LoROM = !Memory->LoROM;
			DeinterleaveType1(Memory->CalculatedSize, Memory->ROM);
		}
	}

	InitROM();
	ApplyCheats();
	Reset(true);
	ROMInfo(info_buf, headered);
	return true;
}

void ParseSNESHeader(const uint8_t* RomHeader)
{
	bool isBSXROM = InitBSX(); /* Set BS-X header before parsing */

	if (isBSXROM)
	{
		uint32_t size_count;
		PrintStrExactPlusNul(Memory->ROMName, (char*) (RomHeader + 0x10), 0x11);
		Memory->ROMSize   = 1;
		Memory->SRAMSize  = 0x05;
		Memory->ROMSpeed  = RomHeader[0x28];
		Memory->ROMType   = 0xe5;
		Memory->ROMRegion = 0;

		for (size_count = 0x800; size_count < Memory->CalculatedSize; size_count <<= 1, ++Memory->ROMSize);
	}
	else
	{
		if (Settings.Chip == SFT)
		{
			PrintStrExactPlusNul(Memory->ROMName, (char*) (Memory->ROM + 0x100010), 0x0e);
			Memory->ROMSize  = 7 + BinaryLog16u(Memory->ROM[0x100036]);
			Memory->SRAMSize = 0x05;
		}
		else
		{
			if (!Memory->ROMName[0])
				PrintStrExactPlusNul(Memory->ROMName, (char*) (RomHeader + 0x10), ROM_NAME_LEN - 1);

			Memory->ROMSize  = RomHeader[0x27];
			Memory->SRAMSize = RomHeader[0x28];
		}

		Memory->ROMSpeed  = RomHeader[0x25];
		Memory->ROMType   = RomHeader[0x26];
		Memory->ROMRegion = RomHeader[0x29];
	}

	memcpy(Memory->ROMId, RomHeader + 0x02, ROM_ID_LEN - 1); /* memmove converted: Different mallocs [Neb] */
	Memory->ROMId[ROM_ID_LEN - 1] = '\0';

	if (Settings.Chip == SFT)
	{
		Memory->CompanyId = 0x18e;
	}
	else if (RomHeader[0x2a] != 0x33)
	{
		Memory->CompanyId = ((RomHeader[0x2a] >> 4) & 0x0f) * 36 + (RomHeader[0x2a] & 0x0f);
	}
	else if (IsAlNum(RomHeader[0x00]) && IsAlNum(RomHeader[0x01]))
	{
		char l = ToUpper(RomHeader[0x00]);
		char r = ToUpper(RomHeader[0x01]);
		int32_t l2 = (l > '9') ? l - '7' : l - '0';
		int32_t r2 = (r > '9') ? r - '7' : r - '0';
		Memory->CompanyId = l2 * 36 + r2;
	}
}

void InitROM(void)
{
	uint8_t* RomHeader = Memory->ROM + 0x7FB0;

	if (Memory->ExtendedFormat == BIGFIRST)
		RomHeader += 0x400000;

	if (!Memory->LoROM)
		RomHeader += 0x8000;

	Memory->CompanyId = 0;
	Settings.LoadBSXBIOS = true;
	ParseSNESHeader(RomHeader);

	/* Detect and initialize chips - detection codes are compatible with NSRT */

	if (Memory->ROMType == 0x03) /* DSP1/2/3/4 */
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
			if (!Memory->LoROM)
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

	switch (((Memory->ROMType & 0xff) << 8) | (Memory->ROMSpeed & 0xff))
	{
		case 0x5535:
			Settings.Chip = S_RTC;
			SRTCInit();
			break;
		case 0xF93A:
			Settings.Chip = SPC7110RTC;
			fallthrough();
		case 0xF53A:
			Settings.Chip |= SPC7110;
			InitSPC7110();
			break;
		case 0x2530:
			Settings.Chip = OBC_1;
			break;
		case 0x3423:
		case 0x3523:
			Settings.Chip = SA_1;
			break;
		case 0x1320:
		case 0x1420:
		case 0x1520:
		case 0x1A20:
		case 0x1330:
		case 0x1430:
		case 0x1530:
		case 0x1A30:
			Settings.Chip = GSU;

			if (Memory->ROM[0x7FDA] == 0x33)
				Memory->SRAMSize = Memory->ROM[0x7FBD];
			else
				Memory->SRAMSize = 5;

			break;
		case 0x4332:
		case 0x4532:
			Settings.Chip = S_DD1;
			break;
		case 0xF530:
			Settings.Chip = ST_018;
			Memory->SRAMSize = 2;
			break;
		case 0xF630:
			if (Memory->ROM[0x7FD7] == 0x09)
				Settings.Chip = ST_011;
			else
				Settings.Chip = ST_010;

			Memory->SRAMSize = 2;
			Settings.SRAMInitialValue = 0x00;
			break;
		case 0xF320:
			Settings.Chip = CX_4;
			break;
	}

	Map_Initialize();

	if ((Settings.Chip & BS) == BS)
		;
	else if (Memory->LoROM)
	{
		if (Settings.Chip == ST_010 || Settings.Chip == ST_011)
			Map_SetaDSPLoROMMap();
		else if (Settings.Chip == GSU)
			Map_SuperFXLoROMMap();
		else if (Settings.Chip == SA_1)
			Map_SA1LoROMMap();
		else if (Settings.Chip == S_DD1)
			Map_SDD1LoROMMap();
		else if (Memory->ExtendedFormat != NOPE)
			Map_JumboLoROMMap();
		else if (match_na("WANDERERS FROM YS"))
			Map_NoMAD1LoROMMap();
		else if (match_na("SOUND NOVEL-TCOOL") ||
		         match_na("DERBY STALLION 96"))
			Map_ROM24MBSLoROMMap();
		else if (match_na("THOROUGHBRED BREEDER3") ||
		         match_na("RPG-TCOOL 2"))
			Map_SRAM512KLoROMMap();
		else if (Settings.Chip == SFT)
			Map_SufamiTurboPseudoLoROMMap();
		else
			Map_LoROMMap();
	}
	else
	{
		if (match_na("XBAND JAPANESE MODEM") ||
		    match_na("XBAND VIDEOGAME MODEM"))
			Settings.Chip = XBAND;

		if ((Settings.Chip & SPC7110) == SPC7110)
			Map_SPC7110HiROMMap();
		else if (Memory->ExtendedFormat != NOPE)
			Map_ExtendedHiROMMap();
		else
			Map_HiROMMap();
	}

	Settings.PAL = (Settings.Chip & BS) != BS && (((Memory->ROMRegion >= 2) && (Memory->ROMRegion <= 12)) || Memory->ROMRegion == 18);
	Memory->SRAMMask = Memory->SRAMSize ? (BIT_AT(Memory->SRAMSize + 3) * 128) - 1 : 0;

	/* Initialize emulation */
	Timings.HMax = SNES_CYCLES_PER_SCANLINE;
	Timings.VMax = Settings.PAL ? SNES_MAX_PAL_VCOUNTER : SNES_MAX_NTSC_VCOUNTER;
	CleanupString(Memory->ROMName);
	CleanupString(Memory->ROMId);
	ReadFixIni(false);

	if ((Settings.Chip & BS) == BS)
		BSXLoadUserData();
	else
		memset(Memory->SRAM, Settings.SRAMInitialValue, GetSRAMSize());

	if ((Settings.Chip & SPC7110) == SPC7110)
		memcpy(Memory->SRAM + 0x1ff0, "SPC7110 CHECK OK", 0x10);
}

uint32_t map_mirror(uint32_t size, uint32_t pos)
{
	uint32_t mask = 1u << 31;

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
			Memory->BlockMapType[p] = MAP_TYPE_ROM;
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
			Memory->BlockMapType[p] = MAP_TYPE_ROM;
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
			Memory->BlockMapType[p] = MAP_TYPE_ROM;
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
			Memory->BlockMapType[p] = MAP_TYPE_ROM;
		}
	}
}

void map_index(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, intptr_t index, uint8_t type)
{
	uint32_t c, i, p;

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p = (c << 4) | (i >> 12);
			Memory->Map[p] = (uint8_t*) index;
			Memory->BlockMapType[p] = type;
		}
	}
}

void map_space(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint8_t* data)
{
	map_index(bank_s, bank_e, addr_s, addr_e, (intptr_t) data, MAP_TYPE_RAM);
}

void map_System(void)
{
	/* will be overwritten */
	map_space(0x00, 0x3f, 0x0000, 0x1fff, Memory->RAM);
	map_index(0x00, 0x3f, 0x2000, 0x3fff, MAP_PPU, MAP_TYPE_I_O);
	map_index(0x00, 0x3f, 0x4000, 0x5fff, MAP_CPU, MAP_TYPE_I_O);
	map_space(0x80, 0xbf, 0x0000, 0x1fff, Memory->RAM);
	map_index(0x80, 0xbf, 0x2000, 0x3fff, MAP_PPU, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x4000, 0x5fff, MAP_CPU, MAP_TYPE_I_O);
}

void map_WRAM(void)
{
	/* will overwrite others */
	map_space(0x7e, 0x7e, 0x0000, 0xffff, Memory->RAM);
	map_space(0x7f, 0x7f, 0x0000, 0xffff, Memory->RAM + 0x10000);
}

void map_LoROMSRAM(void)
{
	uint32_t hi;

	if (Memory->ROMSize > 11 || Memory->SRAMSize > 5)
		hi = 0x7fff;
	else
		hi = 0xffff;

	map_index(0x70, 0x7d, 0x0000, hi, MAP_LOROM_SRAM, MAP_TYPE_RAM);

	if (Memory->SRAMSize > 0)
		map_index(0xf0, 0xff, 0x0000, hi, MAP_LOROM_SRAM, MAP_TYPE_RAM);
}

void map_HiROMSRAM(void)
{
	map_index(0x20, 0x3f, 0x6000, 0x7fff, MAP_HIROM_SRAM, MAP_TYPE_RAM);
	map_index(0xa0, 0xbf, 0x6000, 0x7fff, MAP_HIROM_SRAM, MAP_TYPE_RAM);
}

void map_DSP(void)
{
	switch (DSP0.maptype)
	{
		case M_DSP1_LOROM_S:
		case M_DSP3_LOROM:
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
		case M_DSP4_LOROM:
			map_index(0x30, 0x3f, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			map_index(0xb0, 0xbf, 0x8000, 0xffff, MAP_DSP, MAP_TYPE_I_O);
			break;
	}
}

void map_Cx4(void)
{
	map_index(0x00, 0x3f, 0x6000, 0x7fff, MAP_CX4, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x6000, 0x7fff, MAP_CX4, MAP_TYPE_I_O);
}

void map_OBC1(void)
{
	map_index(0x00, 0x3f, 0x6000, 0x7fff, MAP_OBC_RAM, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x6000, 0x7fff, MAP_OBC_RAM, MAP_TYPE_I_O);
}

void map_SetaDSP(void)
{
	map_index(0x60, 0x67, 0x0000, 0x3fff, MAP_SETA_DSP, MAP_TYPE_I_O);
	map_index(0x68, 0x6f, 0x0000, 0x7fff, MAP_SETA_DSP, MAP_TYPE_RAM);
}

void map_XBAND(void)
{
	map_index(0xe0, 0xff, 0x0000, 0xffff, MAP_XBAND, MAP_TYPE_RAM);
}

void Map_Initialize(void)
{
	int32_t c;

	for (c = 0; c < 0x1000; c++)
	{
		Memory->Map[c] = (uint8_t*) MAP_NONE;
		Memory->BlockMapType[c] = MAP_TYPE_I_O;
	}
}

void Map_LoROMMap(void)
{
	map_System();
	map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x40, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize);

	switch(Settings.Chip)
	{
		case DSP_1:
		case DSP_2:
		case DSP_3:
		case DSP_4:
			map_DSP();
			break;
		case CX_4:
			map_Cx4();
			break;
		case OBC_1:
			map_OBC1();
			break;
		case NOCHIP:
			switch (Memory->CRC32)
			{
				case 0x5BBA4EB3: /* Dragon Ball Z - Final Bout */
				case 0x45874D3D: /* Hercules */
				case 0xC97D1D7B: /* Soul Blade */
					SetBootlegType(BOOTLEG_FIXED);
					map_index(0x80, 0x80, 0x8000, 0xffff, MAP_BOOTLEG, MAP_TYPE_ROM);
					map_index(0x81, 0xbf, 0x0000, 0xffff, MAP_BOOTLEG, MAP_TYPE_ROM);
					break;
				case 0x752A25D3: /* Aladdin 2000 */
				case 0x4F660972: /* Digimon Adventure */
				case 0xA7813943: /* King of Fighters 2000  (aka KOF2000) */
				case 0x892C6765: /* Pocket Monster (aka Picachu) */
				case 0x7C0B798D: /* Pokemon Gold & Silver */
				case 0xF863C642: /* Pokemon Stadium */
				case 0x5E4ADA04: /* Soul Edge Vs Samurai */
				case 0xBAD1D9B8: /* Squirrel */
				case 0x40242231: /* X-Men vs. Street Fighter */
					SetBootlegType(BOOTLEG_BITSWAP);
					map_index(0x80, 0x80, 0x8000, 0xffff, MAP_BOOTLEG, MAP_TYPE_I_O);
					map_index(0x88, 0x88, 0x8000, 0xffff, MAP_BOOTLEG, MAP_TYPE_I_O);
					map_index(0x90, 0x90, 0x8000, 0xffff, MAP_BOOTLEG, MAP_TYPE_I_O);
					map_index(0x98, 0x98, 0x8000, 0xffff, MAP_BOOTLEG, MAP_TYPE_I_O);
					break;
				case 0xCDB590E4: /* Marvel Super Heroes vs. Street Fighter */
					SetBootlegType(BOOTLEG_BITSWAP);
					map_index(0x40, 0x4f, 0x8000, 0xffff, MAP_BOOTLEG, MAP_TYPE_I_O);
					break;
				case 0x066687CA: /* Tekken 2 */
					SetBootlegType(BOOTLEG_ALU);
					map_index(0x80, 0xbf, 0x8000, 0x8fff, MAP_BOOTLEG, MAP_TYPE_I_O);
					break;
				default:
					break;
			}

			break;
		default:
			break;
	}

	if (Memory->CRC32 == 0xF36B620D) /* Gamars Puzzle */
	{
		Memory->SRAMSize = 1;
		map_index(0x30, 0x31, 0x6000, 0x7FFF, MAP_LOROM_SRAM, MAP_TYPE_RAM);
	}
	else
		map_LoROMSRAM();

	map_WRAM();
}

void Map_NoMAD1LoROMMap(void)
{
	map_System();
	map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x40, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize);
	map_index(0x70, 0x7f, 0x0000, 0xffff, MAP_LOROM_SRAM, MAP_TYPE_RAM);
	map_index(0xf0, 0xff, 0x0000, 0xffff, MAP_LOROM_SRAM, MAP_TYPE_RAM);
	map_WRAM();
}

void Map_JumboLoROMMap(void)
{
	/* XXX: Which game uses this? */
	map_System();
	map_lorom_offset(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize - 0x400000, 0x400000);
	map_lorom_offset(0x40, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize - 0x600000, 0x600000);
	map_lorom_offset(0x80, 0xbf, 0x8000, 0xffff, 0x400000,                          0);
	map_lorom_offset(0xc0, 0xff, 0x0000, 0xffff, 0x400000,                          0x200000);
	map_LoROMSRAM();
	map_WRAM();
}

void Map_ROM24MBSLoROMMap(void)
{
	/* PCB: BSC-1A5M-01, BSC-1A7M-10 */
	map_System();
	map_lorom_offset(0x00, 0x1f, 0x8000, 0xffff, 0x100000, 0);
	map_lorom_offset(0x20, 0x3f, 0x8000, 0xffff, 0x100000, 0x100000);
	map_lorom_offset(0x80, 0x9f, 0x8000, 0xffff, 0x100000, 0x200000);
	map_lorom_offset(0xa0, 0xbf, 0x8000, 0xffff, 0x100000, 0x100000);
	map_LoROMSRAM();
	map_WRAM();
}

void Map_SRAM512KLoROMMap(void)
{
	map_System();
	map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x40, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize);
	map_space(0x70, 0x70, 0x0000, 0xffff, Memory->SRAM);
	map_space(0x71, 0x71, 0x0000, 0xffff, Memory->SRAM + 0x8000);
	map_space(0x72, 0x72, 0x0000, 0xffff, Memory->SRAM + 0x10000);
	map_space(0x73, 0x73, 0x0000, 0xffff, Memory->SRAM + 0x18000);
	map_WRAM();
}

void Map_SufamiTurboPseudoLoROMMap(void)
{
	/* for combined images */
	map_System();
	map_lorom_offset(0x00, 0x1f, 0x8000, 0xffff, 0x40000, 0);
	map_lorom_offset(0x20, 0x3f, 0x8000, 0xffff, 0x100000, 0x100000);
	map_lorom_offset(0x40, 0x5f, 0x8000, 0xffff, 0x100000, 0x200000);
	map_lorom_offset(0x80, 0x9f, 0x8000, 0xffff, 0x40000, 0);
	map_lorom_offset(0xa0, 0xbf, 0x8000, 0xffff, 0x100000, 0x100000);
	map_lorom_offset(0xc0, 0xdf, 0x8000, 0xffff, 0x100000, 0x200000);
	map_space(0x60, 0x63, 0x8000, 0xffff, Memory->SRAM - 0x8000);
	map_space(0xe0, 0xe3, 0x8000, 0xffff, Memory->SRAM - 0x8000);
	map_space(0x70, 0x73, 0x8000, 0xffff, Memory->SRAM + 0x4000 - 0x8000);
	map_space(0xf0, 0xf3, 0x8000, 0xffff, Memory->SRAM + 0x4000 - 0x8000);
	map_WRAM();
}

void Map_SuperFXLoROMMap(void)
{
	int32_t c;
	map_System();

	/* Replicate the first 2Mb of the ROM at ROM + 8MB such that each 32K
	 * block is repeated twice in each 64K block. */
	for (c = 0; c < 64; c++)
	{
		memmove(Memory->ROM + 0x800000 + c * 0x10000, Memory->ROM + c * 0x8000, 0x8000);
		memmove(Memory->ROM + 0x808000 + c * 0x10000, Memory->ROM + c * 0x8000, 0x8000);
	}

	/* Check GSU revision (not 100% accurate but it works) */
	if (Memory->CalculatedSize > 0x400000) /* GSU2 */
	{
		map_lorom(0x00, 0x3f, 0x8000, 0xffff, 0x200000);
		map_lorom_offset(0x80, 0xbf, 0x8000, 0xffff, 0x200000, 0x200000);
		map_hirom_offset(0x40, 0x5f, 0x0000, 0xffff, 0x200000, 0);
		map_hirom_offset(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize - 0x400000, 0x400000);
		map_space(0x00, 0x3f, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
		map_space(0x80, 0xbf, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
		map_space(0x70, 0x70, 0x0000, 0xffff, Memory->SRAM);
		map_space(0x71, 0x71, 0x0000, 0xffff, Memory->SRAM + 0x10000);
	}
	else if (Memory->CalculatedSize > 0x200000) /* GSU2 */
	{
		map_lorom(0x00, 0x3f, 0x8000, 0xffff, 0x200000);
		map_lorom_offset(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize - 0x200000, 0x200000);
		map_hirom_offset(0x40, 0x5f, 0x0000, 0xffff, 0x200000, 0);
		map_hirom_offset(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize - 0x200000, 0x200000);
		map_space(0x00, 0x3f, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
		map_space(0x80, 0xbf, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
		map_space(0x70, 0x70, 0x0000, 0xffff, Memory->SRAM);
		map_space(0x71, 0x71, 0x0000, 0xffff, Memory->SRAM + 0x10000);
	}
	else /* GSU1 */
	{
		map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
		map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
		map_hirom_offset(0x40, 0x5f, 0x0000, 0xffff, Memory->CalculatedSize, 0);
		map_hirom_offset(0xc0, 0xdf, 0x0000, 0xffff, Memory->CalculatedSize, 0);
		map_space(0x00, 0x3f, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
		map_space(0x80, 0xbf, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
		map_space(0x70, 0x70, 0x0000, 0xffff, Memory->SRAM);
		map_space(0x71, 0x71, 0x0000, 0xffff, Memory->SRAM + 0x10000);
		map_space(0xf0, 0xf0, 0x0000, 0xffff, Memory->SRAM);
		map_space(0xf1, 0xf1, 0x0000, 0xffff, Memory->SRAM + 0x10000);
	}

	map_WRAM();
}

void Map_SetaDSPLoROMMap(void)
{
	map_System();
	map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x40, 0x7f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0xc0, 0xff, 0x8000, 0xffff, Memory->CalculatedSize);
	map_SetaDSP();
	map_LoROMSRAM();
	map_WRAM();
}

void Map_SDD1LoROMMap(void)
{
	map_System();
	map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_hirom_offset(0x60, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize, 0);
	map_hirom_offset(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize, 0); /* will be overwritten dynamically */
	map_index(0x70, 0x7f, 0x0000, 0x7fff, MAP_LOROM_SRAM, MAP_TYPE_RAM);
	map_index(0xa0, 0xbf, 0x6000, 0x7fff, MAP_LOROM_SRAM, MAP_TYPE_RAM);
	map_WRAM();
}

void Map_SA1LoROMMap(void)
{
	int32_t c;
	map_System();
	map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_hirom_offset(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize, 0);
	map_space(0x00, 0x3f, 0x3000, 0x37ff, Memory->FillRAM);
	map_space(0x80, 0xbf, 0x3000, 0x37ff, Memory->FillRAM);
	map_index(0x00, 0x3f, 0x6000, 0x7fff, MAP_BWRAM, MAP_TYPE_I_O);
	map_index(0x80, 0xbf, 0x6000, 0x7fff, MAP_BWRAM, MAP_TYPE_I_O);

	for (c = 0x40; c < 0x4f; c++)
		map_space(c, c, 0x0000, 0xffff, Memory->SRAM + (c & 3) * 0x10000);

	map_WRAM();

	/* Now copy the map and correct it for the SA1 CPU. */
	memcpy(SA1Extra.Map, Memory->Map, sizeof(Memory->Map)); /* memmove converted: Different mallocs [Neb] */

	for (c = 0x000; c < 0x400; c += 0x10) /* SA-1 Banks 00->3f and 80->bf */
	{
		SA1Extra.Map[c]     = SA1Extra.Map[c + 0x800] = Memory->FillRAM + 0x3000;
		SA1Extra.Map[c + 1] = SA1Extra.Map[c + 0x801] = (uint8_t*) MAP_NONE;
	}

	for (c = 0x400; c < 0x500; c++) /* SA-1 Banks 40->4f */
		SA1Extra.Map[c] = (uint8_t*) MAP_SA1RAM;

	for (c = 0x600; c < 0x700; c++) /* SA-1 Banks 60->6f */
		SA1Extra.Map[c] = (uint8_t*) MAP_BWRAM_BITMAP;

	for (c = 0x7e0; c < 0x800; c++) /* WRAM is inaccessible */
		SA1Extra.Map[c] = (uint8_t*) MAP_NONE;

	Memory->BWRAM = Memory->SRAM;
}

void Map_HiROMMap(void)
{
	map_System();
	map_hirom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_hirom(0x40, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize);
	map_hirom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
	map_hirom(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize);

	if ((Settings.Chip & DSP) == DSP)
		map_DSP();
	else if ((Settings.Chip & XBAND) == XBAND)
		map_XBAND();

	map_HiROMSRAM();
	map_WRAM();
}

void Map_ExtendedHiROMMap(void)
{
	map_System();
	map_hirom_offset(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize - 0x400000, 0x400000);
	map_hirom_offset(0x40, 0x7f, 0x0000, 0xffff, Memory->CalculatedSize - 0x400000, 0x400000);
	map_hirom_offset(0x80, 0xbf, 0x8000, 0xffff, 0x400000,                          0);
	map_hirom_offset(0xc0, 0xff, 0x0000, 0xffff, 0x400000,                          0);
	map_HiROMSRAM();
	map_WRAM();
}

void Map_SPC7110HiROMMap(void)
{
	map_System();
	map_index(0x00, 0x00, 0x6000, 0x7fff, MAP_HIROM_SRAM, MAP_TYPE_RAM);
	map_hirom(0x00, 0x0f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_index(0x30, 0x30, 0x6000, 0x7fff, MAP_HIROM_SRAM, MAP_TYPE_RAM);

	if (Memory->ROMSize >= 13)
		map_hirom_offset(0x40, 0x4f, 0x0000, 0xffff, Memory->CalculatedSize, 0x600000);

	map_index(0x50, 0x50, 0x0000, 0xffff, MAP_SPC7110_DRAM, MAP_TYPE_ROM);
	map_hirom(0x80, 0x8f, 0x8000, 0xffff, Memory->CalculatedSize);
	map_hirom_offset(0xc0, 0xcf, 0x0000, 0xffff, Memory->CalculatedSize, 0);
	map_index(0xd0, 0xff, 0x0000, 0xffff, MAP_SPC7110_ROM,  MAP_TYPE_ROM);
	map_WRAM();
}

uint32_t GetSRAMSize(void)
{
	uint32_t size = Memory->SRAMSize ? BIT_AT(Memory->SRAMSize + 3) * 128 : 0;

	if (Settings.Chip == GSU && Memory->ROMType < 0x15)
		return 0;
	else if (Settings.Chip == SA_1 && Memory->ROMType == 0x34)
		return 0;

	if (Memory->LoROM && size > 0x70000)
		return 0x70000;
	else if (!Memory->LoROM && size > 0x40000)
		return 0x40000;

	return size;
}
