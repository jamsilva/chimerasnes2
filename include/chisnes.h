#ifndef CHISNES_CHISNES_H_
#define CHISNES_CHISNES_H_

#include "port.h"
#include "new_cpu.h"

#define STREAM                 FILE*
#define READ_STREAM(p, l, s)   fread(p, 1, l, s)
#define WRITE_STREAM(p, l, s)  fwrite(p, 1, l, s)
#define GETS_STREAM(p, l, s)   fgets(p, l, s)
#define GETC_STREAM(s)         fgetc(s)
#define OPEN_STREAM(f, m)      fopen(f, m)
#define REOPEN_STREAM(f, m)    fdopen(f, m)
#define FIND_STREAM(f)         ftell(f)
#define REVERT_STREAM(f, o, s) fseek(f, o, s)
#define CLOSE_STREAM(s)        fclose(s)

#define SNES_WIDTH           256
#define SNES_HEIGHT          224
#define SNES_HEIGHT_EXTENDED 239
#define MAX_SNES_WIDTH       (SNES_WIDTH << 1)
#define MAX_SNES_HEIGHT      (SNES_HEIGHT_EXTENDED << 1)
#define IMAGE_WIDTH          MAX_SNES_WIDTH
#define IMAGE_HEIGHT         MAX_SNES_HEIGHT

#define EXT_WIDTH  (MAX_SNES_WIDTH + 4)
#define EXT_PITCH  (EXT_WIDTH * 2)
#define EXT_HEIGHT (MAX_SNES_HEIGHT + 4)
// Offset into buffer to allow a two pixel border around the whole rendered
// SNES image. This is a speed up hack to allow some of the image processing
// routines to access black pixel data outside the normal bounds of the buffer.
#define EXT_OFFSET (EXT_PITCH * 2 + 2 * 2)

#define NTSC_MASTER_CLOCK 21477272.0
#define PAL_MASTER_CLOCK  21281370.0

#define SNES_MAX_NTSC_VCOUNTER 262
#define SNES_MAX_PAL_VCOUNTER  312

// 0-340
#define SNES_HCOUNTER_MAX 341

#define SPC700_TO_65C816_RATIO 2

#define ONE_CYCLE      6
#define SLOW_ONE_CYCLE 8
#define TWO_CYCLES     12
#define ONE_DOT_CYCLE  4
#define DELAY_CYCLES   16
#define MAX_CYCLES     0x7fffffff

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

#define SNES_CYCLES_PER_SCANLINE       (SNES_HCOUNTER_MAX * ONE_DOT_CYCLE)
#define SNES_CYCLES_PER_SCANLINE_SHORT ((SNES_HCOUNTER_MAX - 1) * ONE_DOT_CYCLE)

// 0.000063509 second
#define SNES_SCANLINE_TIME (SNES_CYCLES_PER_SCANLINE / NTSC_MASTER_CLOCK)

// SPC700 Mater Clock, defined by bsnes
// 32040.5 * 768
#define SMP_MASTER_CLOCK 24607104
#define SMP_ONE_CYCLE    24
#define FREQ_64K         384
#define RATE_64K         64081

#define HBLANK_START           (ONE_DOT_CYCLE * (22 + 256))
#define HBLANK_END             (ONE_DOT_CYCLE * 22)
#define RESET_POS              188
#define DRAM_REFRESH_POS       538
#define DRAM_REFRESH_POS_SHORT 534
#define DRAM_REFRESH_LENGTH    (ONE_DOT_CYCLE * 10)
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
#define SNES_PAL_CYCLES_PER_SECOND 21281370
#define SNES_CYCLES_PER_SECOND     (Settings.PAL ? SNES_PAL_CYCLES_PER_SECOND : SNES_NTSC_CYCLES_PER_SECOND)
//
// old definition End
///////////////////////

#define SNES_WRAM_REFRESH_HC     538
#define SNES_WRAM_REFRESH_CYCLES 40

#define SNES_HBLANK_START_HC 1096                 // H=274
#define SNES_HDMA_START_HC   1106                 // FIXME: not true
#define SNES_HBLANK_END_HC   4                    // H=1
#define SNES_HDMA_INIT_HC    20                   // FIXME: not true
#define SNES_RENDER_START_HC (48 * ONE_DOT_CYCLE) // FIXME: Snes9x renders a line at a time.

enum
{
	SNES_TR_MASK     = BIT_AT(4),
	SNES_TL_MASK     = BIT_AT(5),
	SNES_X_MASK      = BIT_AT(6),
	SNES_A_MASK      = BIT_AT(7),
	SNES_RIGHT_MASK  = BIT_AT(8),
	SNES_LEFT_MASK   = BIT_AT(9),
	SNES_DOWN_MASK   = BIT_AT(10),
	SNES_UP_MASK     = BIT_AT(11),
	SNES_START_MASK  = BIT_AT(12),
	SNES_SELECT_MASK = BIT_AT(13),
	SNES_Y_MASK      = BIT_AT(14),
	SNES_B_MASK      = BIT_AT(15)
};

enum
{
	SNES_JOYPAD,
	SNES_MOUSE,
	SNES_SUPERSCOPE,
	SNES_MULTIPLAYER5,
	SNES_JUSTIFIER,
	SNES_MOUSE_SWAPPED,
	SNES_MULTIPLAYER8,
	SNES_JUSTIFIER_2,
	SNES_MAX_CONTROLLER_OPTIONS
};

#define ROM_NAME_LEN 23

typedef struct
{
	uint32_t Clock;
	uint32_t t64Cnt;
	long   NextAPUTimerPos;
	long   APUTimerCounter;
	uint32_t APUTimerCounter_err;
} SEXTState;

enum
{
	HBLANK_START_EVENT  = 0,
	HBLANK_END_EVENT    = 1,
	HTIMER_BEFORE_EVENT = 2,
	HTIMER_AFTER_EVENT  = 3,
	HBLANK_HMAX_EVENT   = 4,
	DRAM_REFRESH_EVENT  = 5,
	NO_EVENT            = 6
};

enum
{
	HC_HBLANK_START_EVENT = 1,
	HC_IRQ_1_3_EVENT      = 2,
	HC_HDMA_START_EVENT   = 3,
	HC_IRQ_3_5_EVENT      = 4,
	HC_HCOUNTER_MAX_EVENT = 5,
	HC_IRQ_5_7_EVENT      = 6,
	HC_HDMA_INIT_EVENT    = 7,
	HC_IRQ_7_9_EVENT      = 8,
	HC_RENDER_EVENT       = 9,
	HC_IRQ_9_A_EVENT      = 10,
	HC_WRAM_REFRESH_EVENT = 11,
	HC_IRQ_A_1_EVENT      = 12
};

void Exit();
void LoadSettings(); // old

extern SEXTState EXT; // old

#endif
