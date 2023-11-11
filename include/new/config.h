#pragma once

#include "utils/base.h"

enum
{
	NOCHIP     = 0,

	/* Variant in the bottom 2 bits */
	V0         = 0,
	V1         = 1,
	V2         = 2,
	V3         = 3,

	/* Chip categories */
	DSP        = BIT_AT(2),
	GSU_SETA   = BIT_AT(3),
	PERIPHERAL = BIT_AT(4),
	OPTRTC     = BIT_AT(5),
	OTHERCHIP  = BIT_AT(6),

	/* Actual chips */
	DSP_1      = DSP | V0,
	DSP_2      = DSP | V1,
	DSP_3      = DSP | V2,
	DSP_4      = DSP | V3,

	GSU        = GSU_SETA | V0,
	ST_010     = GSU_SETA | V1,
	ST_011     = GSU_SETA | V2, /* Unsupported */
	ST_018     = GSU_SETA | V3, /* Unsupported */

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

	NUMCHIPS   = 0x7f
};

enum /* Version of the SNES chips for the original SNES model; model 2 (Mini / Jr.) increased each by 1, also SA-1 */
{
	CPU_VER  = 2,   /* S-CPU  aka 5A22 */
	PPU1_VER = 1,   /* S-PPU1 aka 5C77 */
	PPU2_VER = 3,   /* S-PPU2 aka 5C78 */
	SA1_VER  = 0x23 /* SA-1 */
};

typedef struct
{
	BIT(    InterlaceField);
	BITS(2, IRQPendCount); /* At most 2.  Hack - we can't emulate any events in an opcode. */
	BITS(5, NMIDMADelay);  /* At most 24. Hack - delay of NMI trigger after DMA transfers, that we can't emulate correctly. */
	BITS(5, DMACPUSync);   /* At most 20. Hack - cycles to synchronize DMA and CPU, that we can't emulate correctly. */
	BITS(3, OneCycle);     /* At most 6. */
	BITS(4, SlowOneCycle); /* At most 8. */
	BITS(4, TwoCycles);    /* At most 12. */
	int32_t HMaxMaster;
	int32_t HMax;
	int32_t VMaxMaster;
	int32_t VMax;
	int32_t HBlankStart;
	int32_t HBlankEnd;
	int32_t HDMAInit;
	int32_t HDMAStart;
	int32_t NMITriggerPos;
	int32_t WRAMRefreshPos;
	int32_t RenderPos;
} STimings;

extern STimings Timings;

typedef struct
{
	BIT(         PAL);
	BIT(         Mute);
	BIT(         Paused);
	BIT(         ApplyCheats);
	BIT(         APUEnabled);
	BIT(         BlockInvalidVRAMAccess);
	BIT(         JoystickEnabled);
	BIT(         DisableMasterVolume);
	BITS(7,      Chip); /* Bitmask, see the related enum above */
	BIT_ARRAY(8, JoystickConnected);
	uint8_t      SRAMInitialValue;
	uint8_t      RAMInitialValue;
	uint8_t      SoundSkipMethod;
	uint32_t     FrameTimePAL;
	uint32_t     FrameTimeNTSC;
	uint32_t     FrameTime;
	uint32_t     SoundPlaybackRate;
	uint32_t     SoundInputRate;
	int32_t      ControllerOption; /* uosnes */
	int32_t      HDMATimingHack;
	int32_t      HMaxTimingHack;   /* uosnes */
	int32_t      SoundBufferSize;
	int32_t      SoundMixInterval;
} SSettings;

extern SSettings Settings;
