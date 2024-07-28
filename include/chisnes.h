#pragma once

#include "new/cpu.h"

#include <stdio.h>

#define ROM_NAME_LEN        (22 + 1)
#define ROM_ID_LEN          (4 + 1)
#define SAFE_LEN_MULTIPLIER (3)
#define SAFE_ROM_NAME_LEN   (((ROM_NAME_LEN - 1) * SAFE_LEN_MULTIPLIER) + 1)
#define SAFE_ROM_ID_LEN     (((ROM_ID_LEN   - 1) * SAFE_LEN_MULTIPLIER) + 1)

#define SNES_WIDTH           256
#define SNES_HEIGHT          224
#define SNES_HEIGHT_EXTENDED 239
#define MAX_SNES_WIDTH       (SNES_WIDTH << 1)
#define MAX_SNES_HEIGHT      (SNES_HEIGHT_EXTENDED << 1)

#define EXT_WIDTH  (MAX_SNES_WIDTH + 4)
#define EXT_PITCH  (EXT_WIDTH * 2)
#define EXT_HEIGHT (MAX_SNES_HEIGHT + 4)

#define SNES_MAX_NTSC_VCOUNTER 262
#define SNES_MAX_PAL_VCOUNTER  312

// 0-340
#define SNES_MAX_HCOUNTER 341

#define ONE_CYCLE      6
#define SLOW_ONE_CYCLE 8
#define TWO_CYCLES     12
#define ONE_DOT_CYCLE  4

/* NTSC master clock signal 21.477272MHz
 * PPU: master clock / 4
 * 1 / PPU clock * 341 -> 63.509us
 * 63.509us / (1 / 3.579545MHz) -> 228 cycles per scanline */

/* PAL master clock signal 21.28137MHz
 * PPU: master clock / 4
 * 1 / PPU clock * 341 -> 64.093us
 * 64.093us / (1 / 3.546895MHz) -> 228 cycles per scanline.  */

#define SNES_CYCLES_PER_SCANLINE (SNES_MAX_HCOUNTER * ONE_DOT_CYCLE)

#define SNES_WRAM_REFRESH_HC 538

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
