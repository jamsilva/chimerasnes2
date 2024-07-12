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

#define NTSC_MASTER_CLOCK 21477272.0
#define PAL_MASTER_CLOCK  21281370.0

#define SNES_MAX_NTSC_VCOUNTER 262
#define SNES_MAX_PAL_VCOUNTER  312

// 0-340
#define SNES_HCOUNTER_MAX 341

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

#define SNES_CYCLES_PER_SCANLINE (SNES_HCOUNTER_MAX * ONE_DOT_CYCLE)

#define SNES_WRAM_REFRESH_HC     538
#define SNES_WRAM_REFRESH_CYCLES 40

#define SNES_HBLANK_START_HC  1096                 // H=274
#define SNES_HDMA_START_HC    1106                 // FIXME: not true
#define SNES_HBLANK_END_HC    4                    // H=1
#define SNES_HDMA_INIT_HC     20                   // FIXME: not true
#define SNES_RENDER_START_HC (48 * ONE_DOT_CYCLE) // FIXME: Snes9x renders a line at a time.

enum
{
	HC_HBLANK_START_EVENT,
	HC_IRQ_1_3_EVENT,
	HC_HDMA_START_EVENT,
	HC_IRQ_3_5_EVENT,
	HC_HCOUNTER_MAX_EVENT,
	HC_IRQ_5_7_EVENT,
	HC_HDMA_INIT_EVENT,
	HC_IRQ_7_9_EVENT,
	HC_RENDER_EVENT,
	HC_IRQ_9_A_EVENT,
	HC_WRAM_REFRESH_EVENT,
	HC_IRQ_A_1_EVENT
};

void  LoadSettings      (void);
FILE* OpenSaveFile      (const char* file, const char* mode);
FILE* OpenSystemFile    (const char* file);
FILE* OpenFileAtROMPath (const char* file);
FILE* OpenROMRelatedFile(const char* suffix);
