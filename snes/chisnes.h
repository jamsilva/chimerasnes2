#ifndef CHISNES_SNES9X_H_
#define CHISNES_SNES9X_H_

#include "uosnes.h"

#include "port.h"
#include "65c816.h"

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

#define SNES_WRAM_REFRESH_HC_v1  530
#define SNES_WRAM_REFRESH_HC_v2  538
#define SNES_WRAM_REFRESH_CYCLES 40

#define SNES_HBLANK_START_HC 1096                 // H=274
#define SNES_HDMA_START_HC   1106                 // FIXME: not true
#define SNES_HBLANK_END_HC   4                    // H=1
#define SNES_HDMA_INIT_HC    20                   // FIXME: not true
#define SNES_RENDER_START_HC (48 * ONE_DOT_CYCLE) // FIXME: Snes9x renders a line at a time.

#define SNES_TR_MASK     (1 << 4)
#define SNES_TL_MASK     (1 << 5)
#define SNES_X_MASK      (1 << 6)
#define SNES_A_MASK      (1 << 7)
#define SNES_RIGHT_MASK  (1 << 8)
#define SNES_LEFT_MASK   (1 << 9)
#define SNES_DOWN_MASK   (1 << 10)
#define SNES_UP_MASK     (1 << 11)
#define SNES_START_MASK  (1 << 12)
#define SNES_SELECT_MASK (1 << 13)
#define SNES_Y_MASK      (1 << 14)
#define SNES_B_MASK      (1 << 15)

// wchisnes.h defs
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

#define SAVE_SNAPSHOT_FLAG (1 << 5)  // old
#define DELAYED_NMI_FLAG   (1 << 6)  // old
#define NMI_FLAG           (1 << 7)  // CPU
#define PROCESS_SOUND_FLAG (1 << 8)  // old
#define IRQ_FLAG           (1 << 11) // CPU
#define SCAN_KEYS_FLAG     (1 << 4)  // CPU
#define HALTED_FLAG        (1 << 12) // APU
#define DELAYED_NMI_FLAG2  (1 << 10) // old

#define ROM_NAME_LEN   23
#define AUTO_FRAMERATE 200

typedef struct
{
	int32_t  Cycles;
	int32_t  PrevCycles;
	int32_t  V_Counter;
	uint32_t Flags;
	uint8_t* PCBase;
	bool8  BranchSkip; // old
	bool8  IRQActive;
	int32_t  IRQPending;
	int32_t  MemSpeed;
	int32_t  MemSpeedx2;
	int32_t  FastROMSpeed;
	bool8  InDMA;
	bool8  InHDMA;
	bool8  InDMAorHDMA;
	bool8  InWRAMDMAorHDMA;
	uint8_t  HDMARanInDMA;
	int32_t  CurrentDMAorHDMAChannel;
	uint8_t  WhichEvent;
	int32_t  NextEvent;
	bool8  WaitingForInterrupt;
	uint32_t WaitAddress;
	uint32_t WaitCounter;
	uint32_t PBPCAtOpcodeStart;
	bool8  SRAMModified;
	bool8  ssmp_sync;
} SCPUState;

typedef struct
{
	uint32_t Clock;
	uint32_t t64Cnt;
	long   NMICycleCount;
	int32_t  IRQCycleCount;
	long   SA1NMICycleCount;
	long   SA1IRQCycleCount;
	long   NextAPUTimerPos;
	long   APUTimerCounter;
	uint32_t APUTimerCounter_err;
} SEXTState;

#define HBLANK_START_EVENT  0
#define HBLANK_END_EVENT    1
#define HTIMER_BEFORE_EVENT 2
#define HTIMER_AFTER_EVENT  3
#define HBLANK_HMAX_EVENT   4
#define DRAM_REFRESH_EVENT  5
#define NO_EVENT            6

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

typedef struct
{
	int32_t H_Max_Master;
	int32_t H_Max;
	int32_t V_Max_Master;
	int32_t V_Max;
	int32_t HBlankStart;
	int32_t HBlankEnd;
	int32_t HDMAInit;
	int32_t HDMAStart;
	int32_t NMITriggerPos;
	int32_t WRAMRefreshPos;
	int32_t RenderPos;
	bool8 InterlaceField;
	int32_t DMACPUSync;   // The cycles to synchronize DMA and CPU. Snes9x cannot emulate correctly.
	int32_t NMIDMADelay;  // The delay of NMI trigger after DMA transfers. Snes9x cannot emulate correctly.
	int32_t IRQPendCount; // This value is just a hack, because Snes9x cannot emulate any events in an opcode.
} STimings;

enum
{
	NOCHIP     = 0,

	/* Variant in the bottom 2 bits */
	V0         = 0,
	V1         = 1,
	V2         = 2,
	V3         = 3,

	/* Generic chips */
	DSP        = 1 << 2,
	GSU        = 1 << 3,
	SETA       = 1 << 4,
	PERIPHERAL = 1 << 5,
	OPTRTC     = 1 << 6,
	OTHERCHIP  = 1 << 7,

	/* Actual chips */
	DSP_1      = DSP | V0,
	DSP_2      = DSP | V1,
	DSP_3      = DSP | V2,
	DSP_4      = DSP | V3,

	GSU_1      = GSU | V1,
	GSU_2      = GSU | V2,

	ST_010     = SETA | V1,
	ST_011     = SETA | V2, /* Unsupported */
	ST_018     = SETA | V3, /* Unsupported */

	SFT        = PERIPHERAL | V0,
	XBAND      = PERIPHERAL | V1,
	BS         = PERIPHERAL | V2,
	BSFW       = PERIPHERAL | V3,

	S_RTC      = OPTRTC | V1,
	SPC7110    = OPTRTC | V2,
	SPC7110RTC = OPTRTC | V3,

	SA_1       = OTHERCHIP | V0,
	CX_4       = OTHERCHIP | V1,
	S_DD1      = OTHERCHIP | V2,
	OBC_1      = OTHERCHIP | V3,

	NUMCHIPS   = 0xff
};

typedef struct
{
	uint8_t Chip;
	int ControllerOption; // uosnes

	bool8  PAL;
	uint32_t FrameTimePAL;
	uint32_t FrameTimeNTSC;
	uint32_t FrameTime;

	uint32_t SoundPlaybackRate;
	uint32_t SoundInputRate;
	bool8  Mute;

	bool8 Multi;
	char  CartAName[PATH_MAX + 1];
	char  CartBName[PATH_MAX + 1];

	bool8 BlockInvalidVRAMAccess;
	int32_t HDMATimingHack;
	int32_t H_MaxTimingHack;  // uosnes
	bool8 Paused;

	bool8 ApplyCheats;

	/* CPU options */
	bool8 APUEnabled;
	uint8_t SoundSkipMethod;

	/* Joystick options */
	bool8 JoystickEnabled;
	bool8 JoystickConnected[8];

	/* Sound options */
	int   SoundBufferSize;
	int   SoundMixInterval;
	bool8 DisableMasterVolume;

	uint8_t SRAMInitialValue;
	uint8_t RAMInitialValue;
} SSettings;

void Exit();
void LoadDefaultSettings(); // old

extern SSettings Settings;
extern SSettings DefaultSettings; // old
extern SCPUState CPU;
extern SEXTState EXT; // old
extern STimings  Timings;

#endif
