#pragma once

#include "new/cpu.h"

#include <stdio.h>

enum
{
	ROM_NAME_LEN        =  22 + 1,
	ROM_ID_LEN          =  4 + 1,
	SAFE_LEN_MULTIPLIER =  3,
	SAFE_ROM_NAME_LEN   = (ROM_NAME_LEN - 1) * SAFE_LEN_MULTIPLIER + 1,
	SAFE_ROM_ID_LEN     = (ROM_ID_LEN   - 1) * SAFE_LEN_MULTIPLIER + 1,
};

enum
{
	SNES_WIDTH           = 256,
	SNES_HEIGHT          = 224,
	SNES_HEIGHT_EXTENDED = 239,
	MAX_SNES_WIDTH       = SNES_WIDTH << 1,
	MAX_SNES_HEIGHT      = SNES_HEIGHT_EXTENDED << 1,
	EXT_WIDTH            = MAX_SNES_WIDTH + 4,
	EXT_PITCH            = EXT_WIDTH << 1,
	EXT_HEIGHT           = MAX_SNES_HEIGHT + 4
};

enum
{
	SNES_MAX_NTSC_VCOUNTER = 262,
	SNES_MAX_PAL_VCOUNTER  = 312,
	SNES_MAX_HCOUNTER      = 341
};

enum
{
	ONE_CYCLE                = 6,
	SLOW_ONE_CYCLE           = 8,
	TWO_CYCLES               = 12,
	DMA_CPU_SYNC             = 18,
	ONE_DOT_CYCLE            = 4,
	SNES_CYCLES_PER_SCANLINE = SNES_MAX_HCOUNTER * ONE_DOT_CYCLE
};

enum
{
	HBLANK_START_EVENT,
	HBLANK_END_EVENT,
	HTIMER_BEFORE_EVENT,
	HTIMER_AFTER_EVENT,
	NO_EVENT
};

FILE* OpenSaveFile      (const char* file, const char* mode);
FILE* OpenAssetFile     (const char* file);
FILE* OpenSystemFile    (const char* file);
FILE* OpenFileAtROMPath (const char* file);
FILE* OpenROMRelatedFile(const char* suffix);
