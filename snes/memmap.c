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
#include "snesapu.h"

#include "new/config.h"
#include "new/cpu.h"
#include "new/sa1.h"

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

static bool AllASCII(uint8_t* b, int32_t size)
{
	int32_t i;

	for (i = 0; i < size; i++)
		if (b[i] < 32 || b[i] > 126)
			return false;

	return true;
}

static int32_t ScoreHiROM(bool skip_header, int32_t romoff)
{
	uint8_t* buf = Memory->ROM + 0xff00 + romoff + (skip_header ? 0x200 : 0);
	int32_t  score = 0;

	/* Check for extended HiROM expansion used in Mother 2 Deluxe et al.*/
	/* Looks for size byte 13 (8MB) and an actual ROM size greater than 4MB */
	if (buf[0xd7] == 13 && Memory->CalculatedSize > 1024 * 1024 * 4)
		score += 3;

	if (buf[0xd5] & 0x1)
		score += 2;

	if (buf[0xd5] == 0x23) /* Mode 23 is SA-1 */
		score -= 2;

	if (buf[0xd4] == 0x20)
		score += 2;

	if ((buf[0xdc] | (buf[0xdd] << 8)) + (buf[0xde] | (buf[0xdf] << 8)) == 0xffff)
	{
		score += 2;

		if (buf[0xde] + (buf[0xdf] << 8))
			score++;
	}

	if (buf[0xda] == 0x33)
		score += 2;

	if ((buf[0xd5] & 0xf) < 4)
		score += 2;

	if (!(buf[0xfd] & 0x80))
		score -= 6;

	if ((buf[0xfc] | (buf[0xfd] << 8)) > 0xffb0)
		score -= 2; /* reduced after looking at a scan by Cowering */

	if (Memory->CalculatedSize > 1024 * 1024 * 3)
		score += 4;

	if (buf[0xd7] > 12)
		score -= 1;

	if (!AllASCII(buf + 0xb0, 6))
		score -= 1;

	if (!AllASCII(buf + 0xc0, ROM_NAME_LEN - 1))
		score -= 1;

	return score;
}

static int32_t ScoreLoROM(bool skip_header, int32_t romoff)
{
	uint8_t* buf = Memory->ROM + 0x7f00 + romoff + (skip_header ? 0x200 : 0);
	int32_t  score = 0;

	if (!(buf[0xd5] & 0x1))
		score += 3;

	if (buf[0xd5] == 0x23) /* Mode23 is SA-1 */
		score += 2;

	if ((buf[0xdc] | (buf[0xdd] << 8)) + (buf[0xde] | (buf[0xdf] << 8)) == 0xffff)
	{
		score += 2;

		if (buf[0xde] + (buf[0xdf] << 8))
			score++;
	}

	if (buf[0xda] == 0x33)
		score += 2;

	if ((buf[0xd5] & 0xf) < 4)
		score += 2;

	if (!(buf[0xfd] & 0x80))
		score -= 6;

	if ((buf[0xfc] | (buf[0xfd] << 8)) > 0xffb0)
		score -= 2; /* reduced per Cowering suggestion */

	if (Memory->CalculatedSize <= 1024 * 1024 * 16)
		score += 2;

	if (BIT_AT(buf[0xd7] - 7) > 48)
		score -= 1;

	if (!AllASCII(buf + 0xb0, 6))
		score -= 1;

	if (!AllASCII(buf + 0xc0, ROM_NAME_LEN - 1))
		score -= 1;

	return score;
}

static void MakeSafe(char* s)
{
	size_t olen = strlen(s);
	uint8_t* oc = (uint8_t*) s + olen * (SAFE_LEN_MULTIPLIER - 1);
	uint8_t* nc = (uint8_t*) s;
	memmove(oc, s, olen + 1);

	for ( ; *oc ; oc++)
	{
		if (*oc >= 32 && *oc <= 127)
			*nc++ = *oc;
		else
			nc += sprintf((char*) nc, "$%02x", *oc);
	}

	*nc = '\0';
}

bool InitMemory(void)
{
	Memory          = calloc(1, sizeof(*Memory));
	Memory->ROM     = Memory->FillRAM + 0x8000;
	Memory->CX4RAM  = Memory->ROM + 0x400000 + 8192 * 8; /* CX4 */
	Memory->OBC1RAM = Memory->ROM + 0x400000;            /* OBC1 */
	Memory->BIOSROM = Memory->ROM + 0x300000;            /* BS-X */
	Memory->PSRAM   = Memory->ROM + 0x400000;            /* BS-X */
	IPPU.TileCache[TILE_2BIT]  = (uint8_t*) calloc(MAX_2BIT_TILES, 128);
	IPPU.TileCache[TILE_4BIT]  = (uint8_t*) calloc(MAX_4BIT_TILES, 128);
	IPPU.TileCache[TILE_8BIT]  = (uint8_t*) calloc(MAX_8BIT_TILES, 128);
	IPPU.TileCached[TILE_2BIT] = (uint8_t*) calloc(MAX_2BIT_TILES, 1);
	IPPU.TileCached[TILE_4BIT] = (uint8_t*) calloc(MAX_4BIT_TILES, 1);
	IPPU.TileCached[TILE_8BIT] = (uint8_t*) calloc(MAX_8BIT_TILES, 1);

	if (!Memory || !IPPU.TileCache[TILE_2BIT] || !IPPU.TileCache[TILE_4BIT] || !IPPU.TileCache[TILE_8BIT] || !IPPU.TileCached[TILE_2BIT] || !IPPU.TileCached[TILE_4BIT] || !IPPU.TileCached[TILE_8BIT])
	{
		DeinitMemory();
		return false;
	}

	SuperFX.pvRegisters = Memory->FillRAM + 0x3000;
	SuperFX.nRamBanks = 2; /* Most only use 1.  1 = 64KB = 512Mb, 2 = 128KB = 1024Mb */
	SuperFX.pvRam = Memory->SRAM;
	SuperFX.nRomBanks = (2 * 1024 * 1024) / (32 * 1024);
	SuperFX.pvRom = (uint8_t*) Memory->ROM;
	return true;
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
	FILE* fp;
	char path[PATH_MAX + 1];
	const char* dir = "."; // FIXME: GetBIOSDir();
	strcpy(path, dir);
	strcat(path, SLASH_STR);
	strcat(path, "STBIOS.bin");
	fp = fopen(path, "rb");

	if (!fp)
		return;

	fread(Memory->ROM, 1, 0x40000, fp);
	fclose(fp);
}

static char* ROMName(char* buf)
{
	return buf + sprintf(buf, "\"%s\"", Memory->ROMName);
}

static char* ROMId(char* buf)
{
	return buf + sprintf(buf, "(%s)", Memory->ROMId);
}

static char* CompanyName(char* buf)
{
	static const char* nintendo_licensees[] =
	{
		[0x000] = "Unlicensed",
		[0x001] = "Nintendo",
		[0x002] = "Rocket Games/Ajinomoto",
		[0x003] = "Imagineer-Zoom",
		[0x004] = "Gray Matter",
		[0x005] = "Zamuse",
		[0x006] = "Falcom",
		[0x008] = "Capcom",
		[0x009] = "Hot B Co.",
		[0x00A] = "Jaleco",
		[0x00B] = "Coconuts Japan",
		[0x00C] = "Coconuts Japan/G.X.Media",
		[0x00D] = "Micronet",
		[0x00E] = "Technos",
		[0x00F] = "Mebio Software",
		[0x010] = "Shouei System",
		[0x011] = "Starfish",
		[0x013] = "Mitsui Fudosan/Dentsu",
		[0x015] = "Warashi Inc.",
		[0x017] = "Nowpro",
		[0x019] = "Game Village",
		[0x01A] = "IE Institute",
		[0x024] = "Banarex",
		[0x025] = "Starfish",
		[0x026] = "Infocom",
		[0x027] = "Electronic Arts Japan",
		[0x029] = "Cobra Team",
		[0x02A] = "Human/Field",
		[0x02B] = "KOEI",
		[0x02C] = "Hudson Soft",
		[0x02D] = "S.C.P./Game Village",
		[0x02E] = "Yanoman",
		[0x030] = "Tecmo Products",
		[0x031] = "Japan Glary Business",
		[0x032] = "Forum/OpenSystem",
		[0x033] = "Virgin Games (Japan)",
		[0x034] = "SMDE",
		[0x035] = "Yojigen",
		[0x037] = "Daikokudenki",
		[0x03D] = "Creatures Inc.",
		[0x03E] = "TDK Deep Impresion",
		[0x048] = "Destination Software/KSS",
		[0x049] = "Sunsoft/Tokai Engineering",
		[0x04A] = "POW (Planning Office Wada)/VR 1 Japan",
		[0x04B] = "Micro World",
		[0x04D] = "San-X",
		[0x04E] = "Enix",
		[0x04F] = "Loriciel/Electro Brain",
		[0x050] = "Kemco Japan",
		[0x051] = "Seta Co.,Ltd.",
		[0x052] = "Culture Brain",
		[0x053] = "Irem Corp.",
		[0x054] = "Palsoft",
		[0x055] = "Visit Co., Ltd.",
		[0x056] = "Intec",
		[0x057] = "System Sacom",
		[0x058] = "Poppo",
		[0x059] = "Ubisoft Japan",
		[0x05B] = "Media Works",
		[0x05C] = "NEC InterChannel",
		[0x05D] = "Tam",
		[0x05E] = "Gajin/Jordan",
		[0x05F] = "Smilesoft",
		[0x062] = "Mediakite",
		[0x06C] = "Viacom",
		[0x06D] = "Carrozzeria",
		[0x06E] = "Dynamic",
		[0x070] = "Magifact",
		[0x071] = "Hect",
		[0x072] = "Codemasters",
		[0x073] = "Taito/GAGA Communications",
		[0x074] = "Laguna",
		[0x075] = "Telstar Fun & Games/Event/Taito",
		[0x077] = "Arcade Zone Ltd.",
		[0x078] = "Entertainment International/Empire Software",
		[0x079] = "Loriciel",
		[0x07A] = "Gremlin Graphics",
		[0x090] = "Seika Corp.",
		[0x091] = "UBI SOFT Entertainment Software",
		[0x092] = "Sunsoft US",
		[0x094] = "Life Fitness",
		[0x096] = "System 3",
		[0x097] = "Spectrum Holobyte",
		[0x099] = "Irem",
		[0x09B] = "Raya Systems",
		[0x09C] = "Renovation Products",
		[0x09D] = "Malibu Games",
		[0x09F] = "Eidos/U.S. Gold",
		[0x0A0] = "Playmates Interactive",
		[0x0A3] = "Fox Interactive",
		[0x0A4] = "Time Warner Interactive",
		[0x0AA] = "Disney Interactive",
		[0x0AC] = "Black Pearl",
		[0x0AE] = "Advanced Productions",
		[0x0B1] = "GT Interactive",
		[0x0B2] = "RARE",
		[0x0B3] = "Crave Entertainment",
		[0x0B4] = "Absolute Entertainment",
		[0x0B5] = "Acclaim",
		[0x0B6] = "Activision",
		[0x0B7] = "American Sammy",
		[0x0B8] = "Take 2/GameTek",
		[0x0B9] = "Hi Tech",
		[0x0BA] = "LJN Ltd.",
		[0x0BC] = "Mattel",
		[0x0BE] = "Mindscape/Red Orb Entertainment",
		[0x0BF] = "Romstar",
		[0x0C0] = "Taxan",
		[0x0C1] = "Midway/Tradewest",
		[0x0C3] = "American Softworks Corp.",
		[0x0C4] = "Majesco Sales Inc.",
		[0x0C5] = "3DO",
		[0x0C8] = "Hasbro",
		[0x0C9] = "NewKidCo",
		[0x0CA] = "Telegames",
		[0x0CB] = "Metro3D",
		[0x0CD] = "Vatical Entertainment",
		[0x0CE] = "LEGO Media",
		[0x0D0] = "Xicat Interactive",
		[0x0D1] = "Cryo Interactive",
		[0x0D4] = "Red Storm Entertainment",
		[0x0D5] = "Microids",
		[0x0D7] = "Conspiracy/Swing",
		[0x0D8] = "Titus",
		[0x0D9] = "Virgin Interactive",
		[0x0DA] = "Maxis",
		[0x0DC] = "LucasArts Entertainment",
		[0x0DF] = "Ocean",
		[0x0E1] = "Electronic Arts",
		[0x0E3] = "Laser Beam",
		[0x0E6] = "Elite Systems",
		[0x0E7] = "Electro Brain",
		[0x0E8] = "The Learning Company",
		[0x0E9] = "BBC",
		[0x0EB] = "Software 2000",
		[0x0ED] = "BAM! Entertainment",
		[0x0EE] = "Studio 3",
		[0x0F2] = "Classified Games",
		[0x0F4] = "TDK Mediactive",
		[0x0F6] = "DreamCatcher",
		[0x0F7] = "JoWood Produtions",
		[0x0F8] = "SEGA",
		[0x0F9] = "Wannado Edition",
		[0x0FA] = "LSP (Light & Shadow Prod.)",
		[0x0FB] = "ITE Media",
		[0x0FC] = "Infogrames",
		[0x0FD] = "Interplay",
		[0x0FE] = "JVC (US)",
		[0x0FF] = "Parker Brothers",
		[0x101] = "SCI (Sales Curve Interactive)/Storm",
		[0x104] = "THQ Software",
		[0x105] = "Accolade Inc.",
		[0x106] = "Triffix Entertainment",
		[0x108] = "Microprose Software",
		[0x109] = "Universal Interactive/Sierra/Simon & Schuster",
		[0x10B] = "Kemco",
		[0x10C] = "Rage Software",
		[0x10D] = "Encore",
		[0x10F] = "Zoo",
		[0x110] = "Kiddinx",
		[0x111] = "Simon & Schuster Interactive",
		[0x112] = "Asmik Ace Entertainment Inc./AIA",
		[0x113] = "Empire Interactive",
		[0x116] = "Jester Interactive",
		[0x118] = "Rockstar Games",
		[0x119] = "Scholastic",
		[0x11A] = "Ignition Entertainment",
		[0x11B] = "Summitsoft",
		[0x11C] = "Stadlbauer",
		[0x120] = "Misawa",
		[0x121] = "Teichiku",
		[0x122] = "Namco Ltd.",
		[0x123] = "LOZC",
		[0x124] = "KOEI",
		[0x126] = "Tokuma Shoten Intermedia",
		[0x127] = "Tsukuda Original",
		[0x128] = "DATAM-Polystar",
		[0x12B] = "Bullet-Proof Software",
		[0x12C] = "Vic Tokai Inc.",
		[0x12E] = "Character Soft",
		[0x12F] = "I'Max",
		[0x130] = "Saurus",
		[0x133] = "General Entertainment",
		[0x136] = "I'Max",
		[0x137] = "Success",
		[0x139] = "SEGA Japan",
		[0x144] = "Takara",
		[0x145] = "Chun Soft",
		[0x146] = "Video System Co., Ltd./McO'River",
		[0x147] = "BEC",
		[0x149] = "Varie",
		[0x14A] = "Yonezawa/S'pal",
		[0x14B] = "Kaneko",
		[0x14D] = "Victor Interactive Software/Pack-in-Video",
		[0x14E] = "Nichibutsu/Nihon Bussan",
		[0x14F] = "Tecmo",
		[0x150] = "Imagineer",
		[0x153] = "Nova",
		[0x154] = "Den'Z",
		[0x155] = "Bottom Up",
		[0x157] = "TGL (Technical Group Laboratory)",
		[0x159] = "Hasbro Japan",
		[0x15B] = "Marvelous Entertainment",
		[0x15D] = "Keynet Inc.",
		[0x15E] = "Hands-On Entertainment",
		[0x168] = "Telenet",
		[0x169] = "Hori",
		[0x16C] = "Konami",
		[0x16D] = "K.Amusement Leasing Co.",
		[0x16E] = "Kawada",
		[0x16F] = "Takara",
		[0x171] = "Technos Japan Corp.",
		[0x172] = "JVC (Europe/Japan)/Victor Musical Industries",
		[0x174] = "Toei Animation",
		[0x175] = "Toho",
		[0x177] = "Namco",
		[0x178] = "Media Rings Corp.",
		[0x179] = "J-Wing",
		[0x17B] = "Pioneer LDC",
		[0x17C] = "KID",
		[0x17D] = "Mediafactory",
		[0x181] = "Infogrames Hudson",
		[0x18C] = "Acclaim Japan",
		[0x18D] = "ASCII Co./Nexoft",
		[0x18E] = "Bandai",
		[0x190] = "Enix",
		[0x192] = "HAL Laboratory/Halken",
		[0x193] = "SNK",
		[0x195] = "Pony Canyon Hanbai",
		[0x196] = "Culture Brain",
		[0x197] = "Sunsoft",
		[0x198] = "Toshiba EMI",
		[0x199] = "Sony Imagesoft",
		[0x19B] = "Sammy",
		[0x19C] = "Magical",
		[0x19D] = "Visco",
		[0x19F] = "Compile",
		[0x1A1] = "MTO Inc.",
		[0x1A3] = "Sunrise Interactive",
		[0x1A5] = "Global A Entertainment",
		[0x1A6] = "Fuuki",
		[0x1B0] = "Taito",
		[0x1B2] = "Kemco",
		[0x1B3] = "Square",
		[0x1B4] = "Tokuma Shoten",
		[0x1B5] = "Data East",
		[0x1B6] = "Tonkin House",
		[0x1B8] = "KOEI",
		[0x1BA] = "Konami/Ultra/Palcom",
		[0x1BB] = "NTVIC/VAP",
		[0x1BC] = "Use Co., Ltd.",
		[0x1BD] = "Meldac",
		[0x1BE] = "Pony Canyon (Japan)/FCI (US)",
		[0x1BF] = "Angel/Sotsu Agency/Sunrise",
		[0x1C0] = "Yumedia/Aroma Co., Ltd.",
		[0x1C3] = "Boss",
		[0x1C4] = "Axela/Crea-Tech",
		[0x1C5] = "Sekaibunka-Sha/Sumire kobo/Marigul Management Inc.",
		[0x1C6] = "Konami Computer Entertainment Osaka",
		[0x1C9] = "Enterbrain",
		[0x1D4] = "Taito/Disco",
		[0x1D5] = "Sofel",
		[0x1D6] = "Quest Corp.",
		[0x1D7] = "Sigma",
		[0x1D8] = "Ask Kodansha",
		[0x1DA] = "Naxat",
		[0x1DB] = "Copya System",
		[0x1DC] = "Capcom Co., Ltd.",
		[0x1DD] = "Banpresto",
		[0x1DE] = "TOMY",
		[0x1DF] = "Acclaim/LJN Japan",
		[0x1E1] = "NCS",
		[0x1E2] = "Human Entertainment",
		[0x1E3] = "Altron",
		[0x1E4] = "Jaleco",
		[0x1E5] = "Gaps Inc.",
		[0x1EB] = "Elf",
		[0x1F8] = "Jaleco",
		[0x1FA] = "Yutaka",
		[0x1FB] = "Varie",
		[0x1FC] = "T&ESoft",
		[0x1FD] = "Epoch Co., Ltd.",
		[0x1FF] = "Athena",
		[0x200] = "Asmik",
		[0x201] = "Natsume",
		[0x202] = "King Records",
		[0x203] = "Atlus",
		[0x204] = "Epic/Sony Records (Japan)",
		[0x206] = "IGS (Information Global Service)",
		[0x208] = "Chatnoir",
		[0x209] = "Right Stuff",
		[0x20B] = "NTT COMWARE",
		[0x20D] = "Spike",
		[0x20E] = "Konami Computer Entertainment Tokyo",
		[0x20F] = "Alphadream Corp.",
		[0x211] = "Sting",
		[0x21C] = "A Wave",
		[0x21D] = "Motown Software",
		[0x21E] = "Left Field Entertainment",
		[0x21F] = "Extreme Entertainment Group",
		[0x220] = "TecMagik",
		[0x225] = "Cybersoft",
		[0x227] = "Psygnosis",
		[0x22A] = "Davidson/Western Tech.",
		[0x22B] = "Unlicensed",
		[0x230] = "The Game Factory Europe",
		[0x231] = "Hip Games",
		[0x232] = "Aspyr",
		[0x235] = "Mastiff",
		[0x236] = "iQue",
		[0x237] = "Digital Tainment Pool",
		[0x238] = "XS Games",
		[0x239] = "Daiwon",
		[0x241] = "PCCW Japan",
		[0x244] = "KiKi Co. Ltd.",
		[0x245] = "Open Sesame Inc.",
		[0x246] = "Sims",
		[0x247] = "Broccoli",
		[0x248] = "Avex",
		[0x249] = "D3 Publisher",
		[0x24B] = "Konami Computer Entertainment Japan",
		[0x24D] = "Square-Enix",
		[0x24E] = "KSG",
		[0x24F] = "Micott & Basara Inc.",
		[0x251] = "Orbital Media",
		[0x262] = "The Game Factory USA",
		[0x265] = "Treasure",
		[0x266] = "Aruze",
		[0x267] = "Ertain",
		[0x268] = "SNK Playmore",
		[0x299] = "Yojigen"
	};

	if (Memory->CompanyId <= 0x299 && nintendo_licensees[Memory->CompanyId])
		return buf + sprintf(buf, "%s", nintendo_licensees[Memory->CompanyId]);
	else
		return buf + sprintf(buf, "Unknown company 0x%X", Memory->CompanyId);
}

static char* HeaderType(char* buf, bool headered)
{
	return buf + (headered ? sprintf(buf, "Headered ") : 0);
}

static char* MapType(char* buf)
{
	buf += (Memory->ExtendedFormat != NOPE) ? sprintf(buf, "Ex") : 0;
	return buf + sprintf(buf, Memory->LoROM ? "LoROM" : "HiROM");
}

static char* CartType(char* buf)
{
	static const char* EnhancementChips[NUMCHIPS] = {
		[NOCHIP]     = "",
		[DSP_1]      = "+DSP-1",
		[DSP_2]      = "+DSP-2",
		[DSP_3]      = "+DSP-3",
		[DSP_4]      = "+DSP-4",
		[GSU]        = "+SuperFX",
		[ST_010]     = "+ST-010",
		[ST_011]     = "+ST-011",
		[ST_018]     = "+ST-018",
		[SFT]        = "+SuFami Turbo",
		[XBAND]      = "+XBAND Firmware",
		[BS]         = "+Satellaview",
		[BSFW]       = "+Satellaview Firmware",
		[S_RTC]      = "+S-RTC",
		[SPC7110]    = "+SPC7110",
		[SPC7110RTC] = "+SPC7110+RTC",
		[SA_1]       = "+SA-1",
		[CX_4]       = "+CX4",
		[S_DD1]      = "+S-DD1",
		[OBC_1]      = "+OBC-1"
	};

	const char* chip = EnhancementChips[Settings.Chip] ? EnhancementChips[Settings.Chip] : "+bad chip";
	return buf + sprintf(buf, "%s", chip);
}

static char* CartSize(char* buf)
{
	if (Memory->ROMSize < 7 || Memory->ROMSize - 7 > 23)
		return buf + sprintf(buf, "with corrupted size");
	else
		return buf + sprintf(buf, "%dMbit cartridge", 1 << (Memory->ROMSize - 7));
}

static char* SRAMSize(char* buf)
{
	if (Memory->SRAMSize == 0)
		return buf;

	if (Memory->SRAMSize > 16)
		return buf + sprintf(buf, ", SRAM Error");
	else
		return buf + sprintf(buf, " with %dKB SRAM", (Memory->SRAMMask + 1) / 1024);
}

static char* ROMSpeed(char* buf)
{
	return buf + sprintf(buf, "%s (0x%02x)", (Memory->ROMSpeed & 0x10) ? "FastROM" : "SlowROM", Memory->ROMSpeed);
}

static char* TVStandard(char* buf)
{
	return buf + sprintf(buf, Settings.PAL ? "PAL" : "NTSC");
}

static char* ROMInfo(char* buf, bool headered)
{
	char* at = ROMName(buf);
	*at++ = ' ';
	at =  ROMId(at);
	at += sprintf(at, " by ");
	at =  CompanyName(at);
	at += sprintf(at, ", ");
	at =  HeaderType(at, headered);
	at =  MapType(at);
	at =  CartType(at);
	*at++ = ' ';
	at =  CartSize(at);
	at =  SRAMSize(at);
	at += sprintf(at, ", ");
	at =  ROMSpeed	(at);
	at += sprintf(at, ", ");
	at =  TVStandard(at);
	sprintf(at, "\n");
	return buf;
}

bool match_na(const char* str)
{
	return !strncmp(Memory->ROMName, str, strlen(str));
}

bool match_lo_na(const char* str)
{
	return !strncmp((char*) Memory->ROM + 0x7fc0, str, strlen(str));
}

bool match_hi_na(const char* str)
{
	return !strncmp((char*) Memory->ROM + 0xffc0, str, strlen(str));
}

bool match_id(const char* str)
{
	return !strncmp(Memory->ROMId, str, strlen(str));
}

bool LoadROMX(const uint8_t* data, size_t size, char* info_buf)
{
	int32_t TotalFileSize = size;
	bool interleaved = false;
	bool tales = false;
	bool headered = false;
	const uint8_t* src = data;
	uint8_t* RomHeader = Memory->ROM;
	int32_t hi_score, lo_score;
	char* nsrt = (char*) src + 0x1e8;
	Settings.Chip = NOCHIP;
	Settings.SRAMInitialValue = 0x60;
	Settings.RAMInitialValue  = 0x55;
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
	Memory->CalculatedSize = TotalFileSize & ~0x1FFF; /* round down to lower 0x2000 */
	memset(Memory->ROM + Memory->CalculatedSize, 0, MAX_ROM_SIZE - Memory->CalculatedSize);

	if (Memory->CalculatedSize > 0x400000 &&
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x1320 && /* exclude SuperFX */
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x1420 &&
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x1520 &&
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x1A20 &&
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x3423 && /* exclude SA-1 */
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x3523 &&
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x4332 && /* exclude S-DD1 */
	   (Memory->ROM[0x7fd5] + (Memory->ROM[0x7fd6] << 8)) != 0x4532 &&
	   (Memory->ROM[0xffd5] + (Memory->ROM[0xffd6] << 8)) != 0xf93a && /* exclude SPC7110 */
	   (Memory->ROM[0xffd5] + (Memory->ROM[0xffd6] << 8)) != 0xf53a)
		Memory->ExtendedFormat = YEAH; /* you might be a Jumbo! */

	if (Memory->ExtendedFormat != NOPE)
	{
		int32_t loromscore, hiromscore, swappedlorom, swappedhirom;
		loromscore   = ScoreLoROM(false, 0);
		hiromscore   = ScoreHiROM(false, 0);
		swappedlorom = ScoreLoROM(false, 0x400000);
		swappedhirom = ScoreHiROM(false, 0x400000);

		/* set swapped here. */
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

	if (lo_score >= hi_score)
	{
		Memory->LoROM = true;

		if ((RomHeader[0x7fd5] & 0xf0) == 0x20 || (RomHeader[0x7fd5] & 0xf0) == 0x30) /* ignore map type byte if not 0x2x or 0x3x */
		{
			switch (RomHeader[0x7fd5] & 0xf)
			{
				case 5:
					tales = true;
					/* fall through */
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

	/* More */
	if (!strncmp((char*) Memory->ROM, "BANDAI SFC-ADX", 0x0E) || !strncmp((char*) (Memory->ROM + 0x10), "SFC-ADX BACKUP", 0x0E))
	{
		snprintf(Memory->ROMName, 0xF, "%s", (char*) (Memory->ROM + 0x10));
		Settings.Chip = SFT;
		Memory->LoROM = true;
		Memory->SRAMSize = 5;
		memmove(Memory->ROM + 0x100000, Memory->ROM, Memory->CalculatedSize);
		LoadSFTBIOS();
	}
	else if (match_lo_na("YUYU NO QUIZ DE GO!GO!") || match_hi_na("BATMAN--REVENGE JOKER"))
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
	LoadCheatFile(GetFilename(".cht", CHEAT_DIR));
	InitCheatData();
	ApplyCheats();
	Reset();
	ROMInfo(info_buf, headered);
	return true;
}

void ParseSNESHeader(uint8_t* RomHeader)
{
	if ((Settings.Chip & BS) == BS)
	{
		uint32_t size_count;
		snprintf(Memory->ROMName, 0x12, "%s", (char*) (RomHeader + 0x10));
		Memory->ROMSpeed = RomHeader[0x28];
		Memory->ROMType = 0xe5;
		Memory->ROMSize = 1;
		Memory->SRAMSize = 0x05;
		Memory->ROMRegion = 0;

		for (size_count = 0x800; size_count < Memory->CalculatedSize; size_count <<= 1, ++Memory->ROMSize);
	}
	else
	{
		if (Settings.Chip != SFT)
			snprintf(Memory->ROMName, ROM_NAME_LEN, "%s", (char*) (RomHeader + 0x10));

		Memory->ROMSpeed = RomHeader[0x25];
		Memory->ROMType = RomHeader[0x26];
		Memory->ROMSize = RomHeader[0x27];
		Memory->SRAMSize = RomHeader[0x28];
		Memory->ROMRegion = RomHeader[0x29];
	}

	memcpy(Memory->ROMId, RomHeader + 0x02, ROM_ID_LEN - 1); /* memmove converted: Different mallocs [Neb] */

	if (RomHeader[0x2A] != 0x33)
	{
		Memory->CompanyId = ((RomHeader[0x2A] >> 4) & 0x0F) * 36 + (RomHeader[0x2A] & 0x0F);
	}
	else if (isalnum(RomHeader[0x00]) && isalnum(RomHeader[0x01]))
	{
		int32_t l, r, l2, r2;
		l = toupper(RomHeader[0x00]);
		r = toupper(RomHeader[0x01]);
		l2 = (l > '9') ? l - '7' : l - '0';
		r2 = (r > '9') ? r - '7' : r - '0';
		Memory->CompanyId = l2 * 36 + r2;
	}
}

static size_t FileLoader(uint8_t* buffer, const char* filename, size_t maxsize)
{
	size_t size;
	FILE* fp = fopen(filename, "rb");

	if (!fp)
		return 0;

	size = fread(buffer, 1, maxsize, fp);
	fclose(fp);
	return size;
}

bool LoadROM(const char* filename)
{
	char info_buf[256];
	size_t size = FileLoader(Memory->ROM, filename, MAX_ROM_SIZE);
	bool status = LoadROMX(Memory->ROM, size, info_buf);
	fputs(info_buf, stdout);
	return status;
}

void InitROM(void)
{
	uint8_t* RomHeader = Memory->ROM + 0x7FB0;
	SuperFX.nRomBanks  = Memory->CalculatedSize >> 15;

	if (Memory->ExtendedFormat == BIGFIRST)
		RomHeader += 0x400000;

	if (!Memory->LoROM)
		RomHeader += 0x8000;

	Memory->ROMId[ROM_ID_LEN - 1] = '\0';
	Memory->CompanyId = 0;
	Settings.LoadBSXBIOS = true;
	InitBSX(); /* Set BS-X header before parsing */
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

	switch (((Memory->ROMType & 0xff) << 8) + (Memory->ROMSpeed & 0xff))
	{
		case 0x5535:
			Settings.Chip = S_RTC;
			InitSRTC();
			break;
		case 0xF93A:
			Settings.Chip = SPC7110RTC;
			InitSPC7110();
			break;
		case 0xF53A:
			Settings.Chip = SPC7110;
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
			SetSETA = &NullSet;
			GetSETA = &NullGet;
			Memory->SRAMSize = 2;
			Settings.SRAMInitialValue = 0x00;
			break;
		case 0xF630:
			if (Memory->ROM[0x7FD7] == 0x09)
			{
				Settings.Chip = ST_011;
				SetSETA = &NullSet;
				GetSETA = &NullGet;
			}
			else
			{
				Settings.Chip = ST_010;
				SetSETA = &SetST010;
				GetSETA = &GetST010;
			}

			Memory->SRAMSize = 2;
			Settings.SRAMInitialValue = 0x00;
			break;
		case 0xF320:
			Settings.Chip = CX_4;
			break;
	}

	Map_Initialize();

	if ((Settings.Chip & BS) == BS)
	{
		Settings.SRAMInitialValue = 0x00;
	}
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
		else if (strncmp(Memory->ROMName, "WANDERERS FROM YS", 17) == 0)
			Map_NoMAD1LoROMMap();
		else if (strncmp(Memory->ROMName, "SOUND NOVEL-TCOOL", 17) == 0 ||
		         strncmp(Memory->ROMName, "DERBY STALLION 96", 17) == 0)
			Map_ROM24MBSLoROMMap();
		else if (strncmp(Memory->ROMName, "THOROUGHBRED BREEDER3", 21) == 0 ||
		         strncmp(Memory->ROMName, "RPG-TCOOL 2", 11) == 0)
			Map_SRAM512KLoROMMap();
		else if (Settings.Chip == SFT)
			Map_SufamiTurboPseudoLoROMMap();
		else
			Map_LoROMMap();
	}
	else
	{
		if (match_na("XBAND JAPANESE MODEM") || match_na("XBAND VIDEOGAME MODEM"))
			Settings.Chip = XBAND;

		if ((Settings.Chip & SPC7110) == SPC7110)
			Map_SPC7110HiROMMap();
		else if (Memory->ExtendedFormat != NOPE)
			Map_ExtendedHiROMMap();
		else
			Map_HiROMMap();
	}

	Settings.PAL = (Settings.Chip & BS) != BS && (((Memory->ROMRegion >= 2) && (Memory->ROMRegion <= 12)) || Memory->ROMRegion == 18);
	Memory->ROMName[ROM_NAME_LEN - 1] = 0;

	if (strlen(Memory->ROMName))
	{
		char* p = Memory->ROMName + strlen(Memory->ROMName);

		if (p > Memory->ROMName + 21 && Memory->ROMName[20] == ' ')
			p = Memory->ROMName + 21;

		while (p > Memory->ROMName && p[-1] == ' ')
			p--;

		*p = 0;
	}

	Memory->SRAMMask = Memory->SRAMSize ? ((1 << (Memory->SRAMSize + 3)) * 128) - 1 : 0;

	/* Initialize emulation */
	Timings.HMax         = SNES_CYCLES_PER_SCANLINE;
	Timings.HBlankStart  = SNES_HBLANK_START_HC;
	Timings.HDMAStart    = SNES_HDMA_START_HC;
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
	SetHCycles();
	MakeSafe(Memory->ROMName);
	MakeSafe(Memory->ROMId);
	CPUSetMainLoop();
	ApplyROMFixes();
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

void map_index(uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, intptr_t index, int32_t type)
{
	uint32_t c, i, p;
	bool isROM = (type != MAP_TYPE_I_O && type != MAP_TYPE_RAM);
	bool isRAM = (type != MAP_TYPE_I_O && type != MAP_TYPE_ROM);

	for (c = bank_s; c <= bank_e; c++)
	{
		for (i = addr_s; i <= addr_e; i += 0x1000)
		{
			p = (c << 4) | (i >> 12);
			Memory->Map[p] = (uint8_t*) index;
			Memory->BlockIsROM[p] = isROM;
			Memory->BlockIsRAM[p] = isRAM;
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

void map_CX4(void)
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
	/* where does the SETA chip access, anyway? please confirm these? */
	map_index(0x68, 0x6f, 0x0000, 0x7fff, MAP_SETA_DSP, MAP_TYPE_RAM);
	map_index(0x60, 0x67, 0x0000, 0x3fff, MAP_SETA_DSP, MAP_TYPE_I_O);
}

void map_LoROMExtra(void)
{
	map_space(0x00, 0x3f, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
	map_space(0x80, 0xbf, 0x6000, 0x7fff, Memory->SRAM - 0x6000);
}

void map_XBAND(void)
{
	int32_t c;

	for (c = 0; c < 0x200; c++)
	{
		Memory->Map[c + 0xe00] = (uint8_t*) MAP_XBAND;
		Memory->BlockIsRAM[c + 0xe00] = true;
		Memory->BlockIsROM[c + 0xe00] = false;
	}
}

void map_WriteProtectROM(void)
{
	int32_t c;
	memcpy(Memory->WriteMap, Memory->Map, sizeof(Memory->Map)); /* memmove converted: Different mallocs [Neb] */

	for (c = 0; c < 0x1000; c++)
		if (Memory->BlockIsROM[c])
			Memory->WriteMap[c] = (uint8_t*) MAP_NONE;
}

void Map_Initialize(void)
{
	int32_t c;

	for (c = 0; c < 0x1000; c++)
	{
		Memory->Map[c]      = (uint8_t*) MAP_NONE;
		Memory->WriteMap[c] = (uint8_t*) MAP_NONE;
		Memory->BlockIsROM[c] = false;
		Memory->BlockIsRAM[c] = false;
	}
}

void Map_LoROMMap(void)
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
	else
		map_LoROMExtra();

	map_LoROMSRAM();
	map_WRAM();
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	if (Memory->CalculatedSize > 0x200000) /* GSU2 */
	{
		map_lorom(0x00, 0x3f, 0x8000, 0xffff, 0x200000);
		map_lorom(0x80, 0xbf, 0x8000, 0xffff, 0x200000);
		map_hirom_offset(0x40, 0x5f, 0x0000, 0xffff, 0x200000,               0);
		map_hirom_offset(0xc0, 0xff, 0x0000, 0xffff, Memory->CalculatedSize, 0);
		map_LoROMExtra();
		map_space(0x70, 0x70, 0x0000, 0xffff, Memory->SRAM);
		map_space(0x71, 0x71, 0x0000, 0xffff, Memory->SRAM + 0x10000);
	}
	else /* GSU1 */
	{
		map_lorom(0x00, 0x3f, 0x8000, 0xffff, Memory->CalculatedSize);
		map_lorom(0x80, 0xbf, 0x8000, 0xffff, Memory->CalculatedSize);
		map_hirom_offset(0x40, 0x5f, 0x0000, 0xffff, Memory->CalculatedSize, 0);
		map_hirom_offset(0xc0, 0xdf, 0x0000, 0xffff, Memory->CalculatedSize, 0);
		map_LoROMExtra();
		map_space(0x70, 0x70, 0x0000, 0xffff, Memory->SRAM);
		map_space(0x71, 0x71, 0x0000, 0xffff, Memory->SRAM + 0x10000);
		map_space(0xf0, 0xf0, 0x0000, 0xffff, Memory->SRAM);
		map_space(0xf1, 0xf1, 0x0000, 0xffff, Memory->SRAM + 0x10000);
	}

	map_WRAM();
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	map_WriteProtectROM();

	/* Now copy the map and correct it for the SA1 CPU. */
	memcpy(SA1Extra.Map,      Memory->Map,      sizeof(Memory->Map));      /* memmove converted: Different mallocs [Neb] */
	memcpy(SA1Extra.WriteMap, Memory->WriteMap, sizeof(Memory->WriteMap)); /* memmove converted: Different mallocs [Neb] */

	for (c = 0x000; c < 0x400; c += 0x10) /* SA-1 Banks 00->3f and 80->bf */
	{
		SA1Extra.Map[c]          = SA1Extra.Map[c + 0x800]      = Memory->FillRAM + 0x3000;
		SA1Extra.Map[c + 1]      = SA1Extra.Map[c + 0x801]      = (uint8_t*) MAP_NONE;
		SA1Extra.WriteMap[c]     = SA1Extra.WriteMap[c + 0x800] = Memory->FillRAM + 0x3000;
		SA1Extra.WriteMap[c + 1] = SA1Extra.WriteMap[c + 0x801] = (uint8_t*) MAP_NONE;
	}

	for (c = 0x400; c < 0x500; c++) /* SA-1 Banks 40->4f */
		SA1Extra.Map[c] = SA1Extra.WriteMap[c] = (uint8_t*) MAP_HIROM_SRAM;

	for (c = 0x600; c < 0x700; c++) /* SA-1 Banks 60->6f */
		SA1Extra.Map[c] = SA1Extra.WriteMap[c] = (uint8_t*) MAP_BWRAM_BITMAP;

	for (c = 0x7e0; c < 0x800; c++) /* WRAM is inaccessible */
		SA1Extra.Map[c] = SA1Extra.WriteMap[c] = (uint8_t*) MAP_NONE;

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
	map_WriteProtectROM();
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
	map_WriteProtectROM();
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
	map_WriteProtectROM();
}

void ApplyROMFixes(void)
{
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
	if (match_na("TRAVERSE") ||   // Traverse - Starlight & Prairie
	    match_na("BATTLE BLAZE")) // Battle Blaze
		Timings.IRQPendCount = 1;

	// An infinite loop reads $4212 and waits V-blank end, whereas VIRQ is set V=0.
	// If Snes9x succeeds to escape from the loop before jumping into the IRQ handler, the game goes further.
	// If Snes9x jumps into the IRQ handler before escaping from the loop,
	// Snes9x cannot escape from the loop permanently because the RTI is in the next V-blank.
	if (match_na("Aero the AcroBat 2"))
		Timings.IRQPendCount = 2;

	// XXX: What's happening?
	if (match_na("X-MEN") || // Spider-Man and the X-Men
	    match_na("SUPER MARIOWORLD"))
		Settings.BlockInvalidVRAMAccess = false;

	APUSeparateEcho(match_na("SUPER MARIOWORLD"));

	if (Settings.Chip == SA_1)
		SA1ShutdownAddressHacks();

	/* Other */

	/* SRAM value fixes */
	if (match_na("SUPER DRIFT OUT")       || /* Super Drift Out */
	    match_na("SATAN IS OUR FATHER!")  ||
	    match_na("S.F.S.95 della SerieA") ||
	    match_id("AACJ")                  || /* Nichibutsu Arcade Classics */
	    match_na("goemon 4"))                /* Ganbare Goemon Kirakira Douchuu */
		Settings.SRAMInitialValue = 0x00;
}

bool LoadSRTC(void)
{
	FILE* fp = fopen(GetFilename(".rtc", SRAM_DIR), "rb");

	if (!fp)
		return false;

	(void) fread(RTCData.reg, 1, 20, fp);
	fclose(fp);
	return true;
}

bool SaveSRTC(void)
{
	FILE* fp = fopen(GetFilename(".rtc", SRAM_DIR), "wb");

	if (!fp)
		return false;

	(void) fwrite(RTCData.reg, 1, 20, fp);
	fclose(fp);
	return true;
}

int32_t GetSRAMSize(void)
{
	int32_t size = Memory->SRAMSize ? BIT_AT(Memory->SRAMSize + 3) * 128 : 0;

	if (Settings.Chip == GSU && Memory->ROMType < 0x15)
		return 0;
	else if (Settings.Chip == SA_1 && Memory->ROMType == 0x34)
		return 0;

	if (Memory->LoROM && size > 0x70000)
		size = 0x70000;
	else if (!Memory->LoROM && size > 0x40000)
		size = 0x40000;

	return size;
}

bool LoadSRAMInternal(const char* filename, int32_t size, size_t offset)
{
	FILE* file;
	int32_t len;
	uint8_t* offsetSRAM = Memory->SRAM + offset;

	if (size <= 0)
		return true;

	file = fopen(filename, "rb");

	if (!file)
		return false;

	len = fread((char*) offsetSRAM, 1, size, file);
	fclose(file);

	if (len - size == 512)
		memmove(offsetSRAM, offsetSRAM + 512, size);

	memset(offsetSRAM + size, Settings.SRAMInitialValue, 0x80000 - size);

	if ((Settings.Chip & S_RTC) == S_RTC)
		LoadSRTC();

	return true;
}

bool LoadSRAM(const char* filename)
{
	int32_t size = GetSRAMSize();

	if (Settings.Chip != BS)
		return LoadSRAMInternal(filename, size, 0);

	if (!LoadSRAMInternal("BS-X.srm", 0x8000, 0)) /* FIXME use the saves dir */
		return false;

	return LoadSRAMInternal(filename, size - 0x8000, 0);
}

bool SaveSRAMInternal(const char* filename, int32_t size)
{
	FILE* file;

	if (size <= 0)
		return true;

	file = fopen(filename, "wb");

	if (!file)
		return false;

	(void) fwrite((char*) Memory->SRAM, size, 1, file);
	fclose(file);
	chown(filename, getuid(), getgid());

	if ((Settings.Chip & S_RTC) == S_RTC)
		SaveSRTC();

	return true;
}

bool SaveSRAM(const char* filename)
{
	int32_t size = GetSRAMSize();

	if (Settings.Chip != BS)
		return SaveSRAMInternal(filename, size); /* FIXME use the saves dir */

	return SaveSRAMInternal("BS-X.srm", 0x8000) && SaveSRAMInternal(filename, size - 0x8000);
}

void SA1ShutdownAddressHacks(void)
{
	/* SA-1 Speedup settings */
	SA1.WaitAddress = 0xffffffff;
	SA1Extra.WaitByteAddress1 = NULL;
	SA1Extra.WaitByteAddress2 = NULL;

	if (match_id("ZBPJ")) /* Itoi Shigesato no Bass Tsuri No.1 (J) */
	{
		SA1.WaitAddress = 0x0093f1;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x304a;
	}
	else if (match_id("AEVJ")) /* Daisenryaku Expert WWII (J) */
	{
		SA1.WaitAddress = 0x0ed18d;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3000;
	}
	else if (match_id("A2DJ")) /* Derby Jockey 2 (J) */
	{
		SA1.WaitAddress = 0x008b62;
	}
	else if (match_id("AZIJ")) /* Dragon Ball Z - Hyper Dimension (J) */
	{
		SA1.WaitAddress = 0x008083;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3020;
	}
	else if (match_id("ZX3J")) /* SD Gundam G NEXT (J) */
	{
		SA1.WaitAddress = 0x0087f2;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x30c4;
	}
	else if (match_id("AARJ")) /* Shougi no Hanamichi (J) */
	{
		SA1.WaitAddress = 0xc1f85a;
		SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x0c64;
		SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x0c66;
	}
	else if (match_id("A23J")) /* Asahi Shinbun Rensai Katou Hifumi Kudan Shougi Shingiryu (J) */
	{
		SA1.WaitAddress = 0xc25037;
		SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x0c06;
		SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x0c08;
	}
	else if (match_id("AIIJ")) /* Taikyoku Igo - Idaten (J) */
	{
		SA1.WaitAddress = 0xc100be;
		SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x1002;
		SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x1004;
	}
	else if (match_id("AITJ")) /* Takemiya Masaki Kudan no Igo Taishou (J) */
	{
		SA1.WaitAddress = 0x0080b7;
	}
	else if (match_id("AJ6J")) /* J. League '96 Dream Stadium (J) */
	{
		SA1.WaitAddress = 0xc0f74a;
	}
	else if (match_id("AJUJ")) /* Jumpin' Derby (J) */
	{
		SA1.WaitAddress = 0x00d926;
	}
	else if (match_id("AKAJ")) /* Kakinoki Shougi (J) */
	{
		SA1.WaitAddress = 0x00f070;
	}
	else if (match_id("AFJJ") || /* Hoshi no Kirby 3 (J) */
	         match_id("AFJE"))   /* Kirby's Dream Land 3 (U) */
	{
		SA1.WaitAddress = 0x0082d4;
		SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x72a4;
	}
	else if (match_id("AKFJ")) /* Hoshi no Kirby - Super Deluxe (J) */
	{
		SA1.WaitAddress = 0x008c93;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x300a;
		SA1Extra.WaitByteAddress2 = Memory->FillRAM + 0x300e;
	}
	else if (match_id("AKFE")) /* Kirby Super Star (U) */
	{
		SA1.WaitAddress = 0x008cb8;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x300a;
		SA1Extra.WaitByteAddress2 = Memory->FillRAM + 0x300e;
	}
	else if (match_id("ARWJ") || /* Super Mario RPG (J) */
	         match_id("ARWE"))   /* Super Mario RPG (U) */
	{
		SA1.WaitAddress = 0xc0816f;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3000;
	}
	else if (match_id("AVRJ")) /* Marvelous (J) */
	{
		SA1.WaitAddress = 0x0085f2;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3024;
	}
	else if (match_id("AO3J")) /* Harukanaru Augusta 3 - Masters New (J) */
	{
		SA1.WaitAddress = 0x00dddb;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x37b4;
	}
	else if (match_id("AJOJ")) /* Jikkyou Oshaberi Parodius (J) */
	{
		SA1.WaitAddress = 0x8084e5;
	}
	else if (match_id("APBJ")) /* Super Bomberman - Panic Bomber W (J) */
	{
		SA1.WaitAddress = 0x00857a;
	}
	else if (match_id("AONJ")) /* Pebble Beach no Hatou New - Tournament Edition (J) */
	{
		SA1.WaitAddress = 0x00df33;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x37b4;
	}
	else if (match_id("AEPE") || /* PGA European Tour (U) */
	         match_id("A3GE"))   /* PGA Tour 96 (U) */
	{
		SA1.WaitAddress = 0x003700;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3102;
	}
	else if (match_id("A4RE")) /* Power Rangers Zeo - Battle Racers (U) */
	{
		SA1.WaitAddress = 0x009899;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3000;
	}
	else if (match_id("AGFJ")) /* SD F-1 Grand Prix (J) */
	{
		SA1.WaitAddress = 0x0181bc;
	}
	else if (match_id("ASYJ")) /* Saikousoku Shikou Shougi Mahjong (J) */
	{
		SA1.WaitAddress = 0x00f2cc;
		SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x7ffe;
		SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x7ffc;
	}
	else if (match_id("AX2J")) /* Shougi Saikyou II (J) */
	{
		SA1.WaitAddress = 0x00d675;
	}
	else if (match_id("A4WJ")) /* Mini Yonku Shining Scorpion - Let's & Go!! (J) */
	{
		SA1.WaitAddress = 0xc048be;
	}
	else if (match_id("AHJJ")) /* Shin Shougi Club (J) */
	{
		SA1.WaitAddress = 0xc1002a;
		SA1Extra.WaitByteAddress1 = Memory->SRAM + 0x0806;
		SA1Extra.WaitByteAddress2 = Memory->SRAM + 0x0808;
	}
	else if (match_id("AMSJ")) /* ｼｮｳｷﾞｻｲｷｮｳ */
	{
		SA1.WaitAddress = 0x00cd6a;
	}
	else if (match_id("IL")) /* ﾊﾌﾞﾒｲｼﾞﾝﾉｵﾓｼﾛｼｮｳｷﾞ */
	{
		SA1.WaitAddress = 0x008549;
	}
	else if (match_id("ALXJ")) /* MASOUKISHIN */
	{
		SA1.WaitAddress = 0x00ec9c;
		SA1Extra.WaitByteAddress1 = Memory->FillRAM + 0x3072;
	}
	else if (match_id("A3IJ")) /* SUPER SHOGI3 */
	{
		SA1.WaitAddress = 0x00f669;
	}
}
