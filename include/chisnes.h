#pragma once

#include "port.h"
#include "new/cpu.h"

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
 * 63.509us / (1 / 3.579545MHz) -> 228 cycles per scanline
 * From Earth Worm Jim: APU executes an average of 65.14285714 cycles per
 * scanline giving an APU clock speed of 1.022731096MHz                    */

/* PAL master clock signal 21.28137MHz
 * PPU: master clock / 4
 * 1 / PPU clock * 341 -> 64.093us
 * 64.093us / (1 / 3.546895MHz) -> 228 cycles per scanline.  */

#define SNES_CYCLES_PER_SCANLINE (SNES_HCOUNTER_MAX * ONE_DOT_CYCLE)

// SPC700 Master Clock, defined by bsnes
// 32040.5 * 768
#define SMP_MASTER_CLOCK 24607104
#define SMP_ONE_CYCLE    24
#define FREQ_64K         384

// NTSC/PAL Differences, It referred to nesdev.
//
// Consoles in the USA and Europe run at different speeds due to the different television standards used.
// The main differences between the NTSC and PAL PPUs is as follows:
//
// Property 	        NTSC                PAL
// Clock speed       21.477272MHz / 4    26.601712MHz / 5
// Length of VBLANK 	20 scanlines        70 scanlines
#define SNES_NTSC_CYCLES_PER_SECOND 21477272
// 26601712 * 4 / 5 == 21281369.6
#define SNES_PAL_CYCLES_PER_SECOND  21281370
#define SNES_CYCLES_PER_SECOND     (Settings.PAL ? SNES_PAL_CYCLES_PER_SECOND : SNES_NTSC_CYCLES_PER_SECOND)

#define SNES_WRAM_REFRESH_HC     538
#define SNES_WRAM_REFRESH_CYCLES 40

#define SNES_HBLANK_START_HC  1096                 // H=274
#define SNES_HDMA_START_HC    1106                 // FIXME: not true
#define SNES_HBLANK_END_HC    4                    // H=1
#define SNES_HDMA_INIT_HC     20                   // FIXME: not true
#define SNES_RENDER_START_HC (48 * ONE_DOT_CYCLE) // FIXME: Snes9x renders a line at a time.

typedef struct
{
	uint32_t t64Cnt;
} SEXTState;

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

void LoadSettings(void);

extern SEXTState EXT; // old
