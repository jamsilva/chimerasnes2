#include "new/config.h"

#include "utils/buffer.h"

#include "new/apu.h"
#include "new/sa1.h"

#include "pixform.h"
#include "gfx.h"
#include "memmap.h"

#include "ini.h"

#define HASH_OF(str) (((str)[7] << 8) | (str)[8])

enum
{
	HASH_ROM_PATCH                      = ('h' << 8),
	HASH_APU_ACCURATE_DSP               = ('r' << 8) | 'a',
	HASH_APU_ALLOW_TIME_OVERFLOW        = ('l' << 8) | 'l',
	HASH_APU_DO_NOT_CLEAR_CPUIO0        = ('o' << 8) | 't',
	HASH_APU_ENABLE_ECHO_RAM_SEPARATION = ('b' << 8) | 'l',
	HASH_APU_SPEEDUP                    = ('e' << 8) | 'e',
	HASH_BLOCK_INVALID_VRAM_ACCESS      = ('n' << 8) | 'v',
	HASH_CLEAR_IRQ_ACTIVE_ON_CLI        = ('I' << 8) | 'R',
	HASH_HMAX_PERCENT_MULTIPLIER        = ('x' << 8) | 'P',
	HASH_IRQ_PEND_COUNT                 = ('e' << 8) | 'n',
	HASH_REDUCED_SPRITE_FLICKER         = ('c' << 8) | 'e',
	HASH_SA1_WAIT_ADDRESS               = ('A' << 8) | 'd',
	HASH_SA1_WAIT1_FILL_RAM             = ('1' << 8) | 'F',
	HASH_SA1_WAIT1_SRAM                 = ('1' << 8) | 'S',
	HASH_SA1_WAIT2_FILL_RAM             = ('2' << 8) | 'F',
	HASH_SA1_WAIT2_SRAM                 = ('2' << 8) | 'S',
	HASH_SRAM_INITIAL_VALUE             = ('I' << 8) | 'n'
};

static bool CompatibleFix(const char* section)
{
	uint32_t utmp;
	size_t   slen = strlen(section);

	if (slen <= 4 && section[slen - 1] != ' ' && match_id(section))
		return true;

	if (slen == 8 && Scan32u(section, 16, &utmp) == slen && utmp == Memory->CRC32)
		return true;

	if (match_na(section))
		return true;

	return false;
}

static int ApplyRomPatch(const char* name, const char* value)
{
	uint32_t utmp, utmp2;

	if ((HASH_OF(name) & 0xff00) != HASH_ROM_PATCH || !Scan32u(name + 8, 16, &utmp) || !Scan32u(value, 16, &utmp2) || utmp >= (1 << 24))
		return 1;

	if (utmp2 != 0)
	{
		uint8_t bytes = BinaryLog32u(utmp2) >> 3;

		switch (bytes)
		{
			case 0:
				Memory->ROM[utmp] = (uint8_t) utmp2;
				break;
			case 1:
				WriteSwapped16u(Memory->ROM + utmp, (uint16_t) utmp2);
				break;
			case 2:
				WriteSwapped24u(Memory->ROM + utmp, (uint32_t) utmp2);
				break;
			case 3:
				WriteSwapped32u(Memory->ROM + utmp, (uint32_t) utmp2);
				break;
			default:
				break;
		}
	}
	else
		Memory->ROM[utmp] = 0;

	return 1;
}


static int HandleEarlyFix(const char* section, const char* name, const char* value)
{
	if (!CompatibleFix(section))
		return 1;

	return ApplyRomPatch(name, value);
}

static int HandleLateFix(const char* section, const char* name, const char* value)
{
	int32_t  tmp;
	uint32_t utmp;
	uint16_t hash = HASH_OF(name);

	if (!CompatibleFix(section))
		return 1;

	switch (hash)
	{
		case HASH_APU_ACCURATE_DSP:
			if (Scan32u(value, 10, &utmp) && utmp <= 1)
				APUSetDSPMode(!!utmp);

			break;
		case HASH_APU_ALLOW_TIME_OVERFLOW:
			if (Scan32u(value, 10, &utmp) && utmp <= 1)
				APUSetAllowTimeOverflow(!!utmp);

			break;
		case HASH_APU_DO_NOT_CLEAR_CPUIO0:
			if (Scan32u(value, 10, &utmp) && utmp <= 1)
				APUSetDoNotClearCPUIO0(!!utmp);

			break;
		case HASH_APU_ENABLE_ECHO_RAM_SEPARATION:
			if (Scan32u(value, 10, &utmp) && utmp <= 1)
				APUSetEnableEchoRAMSeparation(!!utmp);

			break;
		case HASH_APU_SPEEDUP:
			if (Scan32s(value, 10, &tmp) && Abs32s(tmp) <= 16)
				APUTimingSetSpeedup((int8_t) tmp);

			break;
		case HASH_BLOCK_INVALID_VRAM_ACCESS:
			if (Scan32u(value, 10, &utmp) && utmp <= 1)
				Settings.BlockInvalidVRAMAccess = !!utmp;

			break;
		case HASH_CLEAR_IRQ_ACTIVE_ON_CLI:
			if (Scan32u(value, 10, &utmp) && utmp <= 1)
				Settings.ClearIRQActiveOnCLIHack = !!utmp;

			break;
		case HASH_HMAX_PERCENT_MULTIPLIER:
			if (Scan32u(value, 10, &utmp) && utmp <= 200)
			{
				Timings.HMax = (SNES_CYCLES_PER_SCANLINE * utmp) / 100;
				Timings.HBlankStart = (256 * Timings.HMax) / SNES_MAX_HCOUNTER;
			}

			break;
		case HASH_IRQ_PEND_COUNT:
			if (Scan32u(value, 10, &utmp) && utmp <= 3)
				Timings.IRQPendCount = utmp;

			break;
		case HASH_REDUCED_SPRITE_FLICKER:
			if (Scan32u(value, 10, &utmp) && utmp <= 1)
				GFX.ReducedSpriteFlicker = !!utmp;

			break;
		case HASH_SA1_WAIT_ADDRESS:
			if (Settings.Chip == SA_1 && Scan32u(value, 16, &utmp) && utmp < (1 << 24))
				SA1.WaitAddress = utmp;

			break;
		case HASH_SA1_WAIT1_FILL_RAM:
			if (Settings.Chip == SA_1 && Scan32u(value, 16, &utmp) && utmp < (1 << 16))
				SA1Extra.WaitByteAddress1 = Memory->FillRAM + utmp;

			break;
		case HASH_SA1_WAIT1_SRAM:
			if (Settings.Chip == SA_1 && Scan32u(value, 16, &utmp) && utmp < (1 << 16))
				SA1Extra.WaitByteAddress1 = Memory->SRAM + utmp;

			break;
		case HASH_SA1_WAIT2_FILL_RAM:
			if (Settings.Chip == SA_1 && Scan32u(value, 16, &utmp) && utmp < (1 << 16))
				SA1Extra.WaitByteAddress2 = Memory->FillRAM + utmp;

			break;
		case HASH_SA1_WAIT2_SRAM:
			if (Settings.Chip == SA_1 && Scan32u(value, 16, &utmp) && utmp < (1 << 16))
				SA1Extra.WaitByteAddress2 = Memory->SRAM + utmp;

			break;
		case HASH_SRAM_INITIAL_VALUE:
			if (Scan32u(value, 16, &utmp) && utmp < (1 << 8))
				Settings.SRAMInitialValue = (uint8_t) utmp;

			break;
		default:
			ApplyRomPatch(name, value);
			break;
	}

	return 1;
}

void ReadFixIni(bool earlyFixes)
{
	FILE* fixDB;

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

	fixDB = OpenAssetFile("chimerasnes2fixes.ini");

	if (!fixDB)
		fixDB = OpenFileAtROMPath("chimerasnes2fixes.ini");

	if (!fixDB)
		return;

	ini_parse_file(fixDB, earlyFixes ? HandleEarlyFix : HandleLateFix);
	fclose(fixDB);
}
