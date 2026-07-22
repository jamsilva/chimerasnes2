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
	SNES_WRAM_REFRESH_CYCLES = 40,
	SNES_CYCLES_PER_SCANLINE = SNES_MAX_HCOUNTER * ONE_DOT_CYCLE
};

enum
{
	SNES_HBLANK_START_HC     =  1096,                /* H = 274 */
	SNES_HBLANK_END_HC       =  4,                   /* H = 1 */
	SNES_HDMA_START_HC       =  1106,                /* FIXME: not true */
	SNES_HDMA_INIT_HC        =  20,                  /* FIXME: not true */
	SNES_RENDER_START_HC     = (48 * ONE_DOT_CYCLE), /* FIXME: we render a line at a time */
	SNES_WRAM_REFRESH_HC     =  538,
};

enum
{
	IRQ_BIT = BIT_AT(0),
	HC_HBLANK_START_EVENT = 0 << IRQ_BIT,
	HC_HDMA_START_EVENT   = 1 << IRQ_BIT,
	HC_HCOUNTER_MAX_EVENT = 2 << IRQ_BIT,
	HC_HDMA_INIT_EVENT    = 3 << IRQ_BIT,
	HC_RENDER_EVENT       = 4 << IRQ_BIT,
	HC_WRAM_REFRESH_EVENT = 5 << IRQ_BIT,
	HC_IRQ_1_3_EVENT = HC_HBLANK_START_EVENT | IRQ_BIT,
	HC_IRQ_3_5_EVENT = HC_HDMA_START_EVENT   | IRQ_BIT,
	HC_IRQ_5_7_EVENT = HC_HCOUNTER_MAX_EVENT | IRQ_BIT,
	HC_IRQ_7_9_EVENT = HC_HDMA_INIT_EVENT    | IRQ_BIT,
	HC_IRQ_9_A_EVENT = HC_RENDER_EVENT       | IRQ_BIT,
	HC_IRQ_A_1_EVENT = HC_WRAM_REFRESH_EVENT | IRQ_BIT
};

FILE* OpenSaveFile      (const char* file, const char* mode);
FILE* OpenAssetFile     (const char* file);
FILE* OpenSystemFile    (const char* file);
FILE* OpenFileAtROMPath (const char* file);
FILE* OpenROMRelatedFile(const char* suffix);
