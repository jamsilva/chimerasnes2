#include "new/config.h"

#include "utils/buffer.h"

#include "new/apu.h"
#include "new/file.h"
#include "new/sa1.h"

#include "pixform.h"
#include "gfx.h"
#include "memmap.h"

#include "ini.h"

#define HASH_0_OF(str)                      ((str)[7])
#define HASH_OF(str, len)                   (((len) << 16) | ((str)[7] << 8) | (str)[8])
#define STATIC_HASH_OF(left, c1, c2, right) (((sizeof(#left) + sizeof(#right)) << 16) | ((c1) << 8) | (c2))

enum
{
	HASH_APU_ACCURATE_DSP               = STATIC_HASH_OF(APUAccu, 'r', 'a', teDSP),
	HASH_APU_ALLOW_TIME_OVERFLOW        = STATIC_HASH_OF(APUAllo, 'w', 'T', imeOverflow),
	HASH_APU_DO_NOT_CLEAR_CPUIO0        = STATIC_HASH_OF(APUDoNo, 't', 'C', learCPUIO0),
	HASH_APU_ENABLE_ECHO_RAM_SEPARATION = STATIC_HASH_OF(APUEnab, 'l', 'e', EchoRAMSeparation),
	HASH_APU_SPEEDUP                    = STATIC_HASH_OF(APUSpee, 'd', 'U', p),
	HASH_BLOCK_INVALID_VRAM_ACCESS      = STATIC_HASH_OF(BlockIn, 'v', 'a', lidVRAMAccess),
	HASH_CLEAR_IRQ_ACTIVE_ON_CLI        = STATIC_HASH_OF(ClearIR, 'Q', 'A', ctiveOnCLI),
	HASH_HDMA_TIMING_OFFSET             = STATIC_HASH_OF(HDMATim, 'i', 'n', gOffset),
	HASH_IRQ_PEND_COUNT                 = STATIC_HASH_OF(IRQPend, 'C', 'o', unt),
	HASH_REDUCED_SPRITE_FLICKER         = STATIC_HASH_OF(Reduced, 'S', 'p', riteFlicker),
	HASH_SA1_WAIT_ADDRESS               = STATIC_HASH_OF(SA1Wait, 'A', 'd', dress),
	HASH_SA1_WAIT1_FILL_RAM             = STATIC_HASH_OF(SA1Wait, '1', 'F', illRAM),
	HASH_SA1_WAIT1_SRAM                 = STATIC_HASH_OF(SA1Wait, '1', 'S', RAM),
	HASH_SA1_WAIT2_FILL_RAM             = STATIC_HASH_OF(SA1Wait, '2', 'F', illRAM),
	HASH_SA1_WAIT2_SRAM                 = STATIC_HASH_OF(SA1Wait, '2', 'S', RAM),
	HASH_SRAM_INITIAL_VALUE             = STATIC_HASH_OF(SRAMIni, 't', 'i', alValue),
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

static int ApplyRomPatch(const char* name, uint32_t name_len, const char* value)
{
	uint32_t utmp, utmp2;

	if (HASH_0_OF(name) != HASH_0_OF("ROMPatch") || name_len < 9 || !Scan32u(name + 8, 16, &utmp) || !Scan32u(value, 16, &utmp2) || utmp >= (1 << 24))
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


static int HandleEarlyFix(const char* section, const char* name, uint32_t name_len, const char* value)
{
	if (!CompatibleFix(section))
		return 1;

	return ApplyRomPatch(name, name_len, value);
}

static int HandleLateFix(const char* section, const char* name, uint32_t name_len, const char* value)
{
	int32_t  tmp;
	uint32_t utmp;
	uint32_t hash = HASH_OF(name, name_len);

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
		case HASH_HDMA_TIMING_OFFSET:
			if (Scan32s(value, 10, &tmp) && Abs32s(tmp) <= 20)
			{
				Timings.HDMAStart = SNES_HDMA_START_HC + tmp;
				Timings.HBlankStart = SNES_HBLANK_START_HC + tmp;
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
			ApplyRomPatch(name, name_len, value);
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
		Timings.HDMAStart = SNES_HDMA_START_HC;
		Timings.HBlankStart = SNES_HBLANK_START_HC;
		Timings.IRQPendCount = 0;
		GFX.ReducedSpriteFlicker = false;
		SA1.WaitAddress = 0;
		SA1Extra.WaitByteAddress1 = NULL;
		SA1Extra.WaitByteAddress2 = NULL;
		Settings.SRAMInitialValue = 0x60;
	}

	fixDB = OpenFileAtROMPath("chimerasnes2fixes.ini");

	if (!fixDB)
		fixDB = OpenSystemFile("chimerasnes2fixes.ini");

	if (!fixDB)
		fixDB = OpenAssetFile("chimerasnes2fixes.ini");

	if (!fixDB)
		return;

	ini_parse_file(fixDB, earlyFixes ? HandleEarlyFix : HandleLateFix);
	fclose(fixDB);
}
