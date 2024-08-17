#include "new/config.h"

#include "new/apu.h"
#include "new/sa1.h"

#include "pixform.h"
#include "gfx.h"
#include "memmap.h"

#include "ini.h"

static bool EarlyFixes;

void ReadSNESAdvanceDat(void)
{
	unsigned size;
	uint32_t i = 0;
	char c;
	uint8_t* saDAT;
	FILE* f = OpenAssetFile("snesadvance.dat");

	if (!f)
		f = OpenFileAtROMPath("snesadvance.dat");

	if (!f)
		return;

	fseek(f, 0, SEEK_END);
	size = ftell(f);
	fseek(f, 0, SEEK_SET);
	saDAT = malloc(size);
	fread(saDAT, 1, size, f);
	fclose(f);

	while (true)
	{
		uint32_t hack_crc32, j = i;

		while ((i < size) && (saDAT[i] != '|')) /* get CRC32 */
			i++;

		if (i == size)
			break;

		hack_crc32 = 0;

		while (j < i) /* Convert CRC32 to number */
		{
			c = saDAT[j];

			if (c >= '0' && c <= '9')
				hack_crc32 = (hack_crc32 << 4) | (c - '0');
			else if (c >= 'A' && c <= 'F')
				hack_crc32 = (hack_crc32 << 4) | (c - 'A' + 10);
			else if (c >= 'a' && c <= 'f')
				hack_crc32 = (hack_crc32 << 4) | (c - 'a' + 10);

			j++;
		}

		if (Memory->CRC32 == hack_crc32)
		{
			while (true)
			{
				unsigned int addr, val = 0xffffffff;
				char str[256];
				i++;
				j = i;

				while (i < size && saDAT[i] != '\r' && saDAT[i] != '\n' && saDAT[i] != ',')
				{
					if (saDAT[i] == '|')
						j = i + 1;

					i++;
				}

				if (i == size)
				{
					free(saDAT);
					return;
				}

				memcpy(str, &saDAT[j], i - j);
				str[i - j] = 0;
				sscanf(str, "%X=%X", &addr, &val);

				if (val != 0xffffffff)
				{
					Settings.ROMHacks = true;

					if (val & 0xff000000)
						WriteSwapped32u(Memory->ROM + addr, val);
					else if (val & 0xff0000)
						WriteSwapped24u(Memory->ROM + addr, val);
					else if (val & 0xff00)
						WriteSwapped16u(Memory->ROM + addr, val);
					else
						Memory->ROM[addr] = val;
				}

				if (saDAT[i] != '\r' && saDAT[i] != '\n')
					continue;

				free(saDAT);
				return;
			}
		}

		while (i < size && saDAT[i] != '\r' && saDAT[i] != '\n')
			i++;

		if (i == size)
			break;

		i++; /* new line */
	}

	free(saDAT);
}

static int HandleFix(const char* section, const char* name, const char* value)
{
	int          tmp;
	unsigned int utmp, utmp2;
	size_t       slen = strlen(section);

	if (slen <= 4 && section[slen - 1] != ' ')
	{
		if (!match_id(section))
			return 1;
	}
	else if (slen == 8 && sscanf(section, "%X%n", &utmp, &tmp) && (size_t) tmp == slen)
	{
		if (utmp != Memory->CRC32)
			return 1;
	}
	else if (!match_na(section))
		return 1;

	if (EarlyFixes)
	{
		if (!strncmp(name, "ROMPatch", 8))
		{
			if (sscanf(name + 8, "%x", &utmp) && sscanf(value, "%x", &utmp2) && utmp < (1 << 24))
			{
				if (utmp2 == 0)
				{
					Memory->ROM[utmp] = 0;
					return 1;
				}

				utmp += BinaryLog32u(utmp2) >> 3;

				while (utmp2 != 0)
				{
					uint8_t utmp3 = utmp2 & 0xff;
					Memory->ROM[utmp--] = utmp3;
					utmp2 >>= 8;

					if (utmp3 == 0x42 || utmp3 == 0xDB)
						Settings.ROMHacks = true;
				}
			}
		}

		return 1;
	}

	if (!strcmp(name, "APUAccurateDSP"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 1)
			APUSetDSPMode(!!utmp);
	}
	else if (!strcmp(name, "APUAllowTimeOverflow"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 1)
			APUSetAllowTimeOverflow(!!utmp);
	}
	else if (!strcmp(name, "APUDoNotClearCPUIO0"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 1)
			APUSetDoNotClearCPUIO0(!!utmp);
	}
	else if (!strcmp(name, "APUEnableEchoRAMSeparation"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 1)
			APUSetEnableEchoRAMSeparation(!!utmp);
	}
	else if (!strcmp(name, "APUSpeedup"))
	{
		if (sscanf(value, "%d", &tmp) && Abs32s(tmp) <= 16)
			APUTimingSetSpeedup((int8_t) tmp);
	}
	else if (!strcmp(name, "BlockInvalidVRAMAccess"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 1)
			Settings.BlockInvalidVRAMAccess = !!utmp;
	}
	else if (!strcmp(name, "ClearIRQActiveOnCLI"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 1)
			Settings.ClearIRQActiveOnCLIHack = !!utmp;
	}
	else if (!strcmp(name, "HMaxPercentMultiplier"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 200)
		{
			Timings.HMax = (SNES_CYCLES_PER_SCANLINE * utmp) / 100;
			Timings.HBlankStart = (256 * Timings.HMax) / SNES_MAX_HCOUNTER;
		}
	}
	else if (!strcmp(name, "IRQPendCount"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 3)
			Timings.IRQPendCount = utmp;
	}
	else if (!strcmp(name, "ReducedSpriteFlicker"))
	{
		if (sscanf(value, "%u", &utmp) && utmp <= 1)
			GFX.ReducedSpriteFlicker = !!utmp;
	}
	else if (!strcmp(name, "SA1WaitAddress"))
	{
		if (Settings.Chip == SA_1 && sscanf(value, "%x", &utmp) && utmp < (1 << 24))
			SA1.WaitAddress = (uint32_t) utmp;
	}
	else if (!strcmp(name, "SA1Wait1FillRAM"))
	{
		if (Settings.Chip == SA_1 && sscanf(value, "%x", &utmp) && utmp < (1 << 16))
			SA1Extra.WaitByteAddress1 = Memory->FillRAM + utmp;
	}
	else if (!strcmp(name, "SA1Wait1SRAM"))
	{
		if (Settings.Chip == SA_1 && sscanf(value, "%x", &utmp) && utmp < (1 << 16))
			SA1Extra.WaitByteAddress1 = Memory->SRAM + utmp;
	}
	else if (!strcmp(name, "SA1Wait2FillRAM"))
	{
		if (Settings.Chip == SA_1 && sscanf(value, "%x", &utmp) && utmp < (1 << 16))
			SA1Extra.WaitByteAddress2 = Memory->FillRAM + utmp;
	}
	else if (!strcmp(name, "SA1Wait2SRAM"))
	{
		if (Settings.Chip == SA_1 && sscanf(value, "%x", &utmp) && utmp < (1 << 16))
			SA1Extra.WaitByteAddress2 = Memory->SRAM + utmp;
	}
	else if (!strcmp(name, "SRAMInitialValue"))
	{
		if (sscanf(value, "%x", &utmp) && utmp < (1 << 8))
			Settings.SRAMInitialValue = (uint8_t) utmp;
	}

	return 1;
}

void ReadFixIni(bool earlyFixes)
{
	FILE* fixDB;
	EarlyFixes = earlyFixes;

	if (!earlyFixes)
	{
		APUSetDSPMode(false);
		APUSetAllowTimeOverflow(false);
		APUSetDoNotClearCPUIO0(false);
		APUSetEnableEchoRAMSeparation(false);
		APUTimingSetSpeedup(0);
		Settings.BlockInvalidVRAMAccess = true;
		Settings.ClearIRQActiveOnCLIHack = false;
		Timings.HMax = SNES_CYCLES_PER_SCANLINE;
		Timings.HBlankStart = (256 * ONE_DOT_CYCLE);
		Timings.IRQPendCount = 0;
		GFX.ReducedSpriteFlicker = false;
		SA1.WaitAddress = 0;
		SA1Extra.WaitByteAddress1 = NULL;
		SA1Extra.WaitByteAddress2 = NULL;
		Settings.SRAMInitialValue = 0x60;
	}
	else
		Settings.ROMHacks = false;

	fixDB = OpenAssetFile("chimerasnes2fixes.ini");

	if (!fixDB)
		fixDB = OpenFileAtROMPath("chimerasnes2fixes.ini");

	if (!fixDB)
		return;

	ini_parse_file(fixDB, HandleFix);
	fclose(fixDB);
}
