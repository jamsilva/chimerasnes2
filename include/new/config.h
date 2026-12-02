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
	DSPCHIP    = BIT_AT(2),
	GSU_SETA   = BIT_AT(3),
	PERIPHERAL = BIT_AT(4),
	OPTRTC     = BIT_AT(5),
	OTHERCHIP  = BIT_AT(6),

	/* Actual chips */
	DSP_1      = DSPCHIP | V0,
	DSP_2      = DSPCHIP | V1,
	DSP_3      = DSPCHIP | V2,
	DSP_4      = DSPCHIP | V3,

	GSU        = GSU_SETA | V0,
	ST_010     = GSU_SETA | V1,
	ST_011     = GSU_SETA | V2,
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
	OBC_1      = OTHERCHIP | V3
};

enum /* Version of the SNES chips for the original SNES model; model 2 (Mini / Jr.) increased each by 1; also the SA-1 chip version */
{
	CPU_VER  = 2,   /* S-CPU  aka 5A22 */
	PPU1_VER = 1,   /* S-PPU1 aka 5C77 */
	PPU2_VER = 3,   /* S-PPU2 aka 5C78 */
	SA1_VER  = 0x23 /* SA-1 */
};

typedef struct
{
	BIT(     InterlaceField);
	BITS(2,  IRQPendCount);  /* At most 3.  Hack - we can't emulate any events in an opcode. */
	uint16_t HMax;           /* 1364 (or 1360 on missing dot scanline) */
	uint16_t VMax;           /* 262 (NTSC) or 312 (PAL) - LSB toggled for interlace */
	uint16_t HBlankStart;    /* 1096 (H=274) */
	uint16_t HDMAStart;      /* ~1106 (H=~276) */
	uint16_t WRAMRefreshPos; /* 534 or 538 (H=534 or H=538) */
	uint16_t NMITriggerPos;  /* HC position where NMI triggers */
} STimings;

extern STimings Timings;

typedef struct
{
	BIT(    JoypadSupportsBitmask);
	BIT(    LoadBSXBIOS);
	BIT(    PAL);
	BIT(    BlockInvalidVRAMAccess);
	BIT(    ClearIRQActiveOnCLIHack);
	BIT(    MSU);
	BITS(7, Chip); /* Bitmask, see the related enum above */
	uint8_t SRAMInitialValue;
} SSettings;

extern SSettings Settings;

void ReadFixIni        (bool earlyFixes);
void ReadSNESAdvanceDat(void);
