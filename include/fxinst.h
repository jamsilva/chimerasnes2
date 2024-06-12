#ifndef CHISNES_FXINST_H_
#define CHISNES_FXINST_H_

#include "utils/base.h"

/*
 * FX chip (GSU) register space specification (Register address space 3000-32ff)
 *
 * The 16 generic 16 bit registers:
 * (Some have a special function in special circumstances)
 * 3000 - R0   default source/destination register
 * 3002 - R1   pixel plot X position register
 * 3004 - R2   pixel plot Y position register
 * 3006 - R3
 * 3008 - R4   lower 16 bit result of lmult
 * 300a - R5
 * 300c - R6   multiplier for fmult and lmult
 * 300e - R7   fixed point texel X position for merge
 * 3010 - R8   fixed point texel Y position for merge
 * 3012 - R9
 * 3014 - R10
 * 3016 - R11  return address set by link
 * 3018 - R12  loop counter
 * 301a - R13  loop point address
 * 301c - R14  rom address for getb, getbh, getbl, getbs
 * 301e - R15  program counter
 * 3020-302f - unused
 *
 * Other internal registers
 * 3030 - SFR  status flag register (16bit)
 * 3032 - unused
 * 3033 - BRAMR Backup RAM register (8bit)
 * 3034 - PBR  program bank register (8bit)
 * 3035 - unused
 * 3036 - ROMBR   rom bank register (8bit)
 * 3037 - CFGR control flags register (8bit)
 * 3038 - SCBR screen base register (8bit)
 * 3039 - CLSR clock speed register (8bit)
 * 303a - SCMR screen mode register (8bit)
 * 303b - VCR  version code register (8bit) (read only)
 * 303c - RAMBR   ram bank register (8bit)
 * 303d - unused
 * 303e - CBR  cache base register (16bit)
 * 3040-30ff - unused
 * 3100-32ff - CACHERAM 512 bytes of GSU cache memory
 *
 * SFR status flag register bits:
 *  0   -
 *  1   Z    Zero flag
 *  2   CY   Carry flag
 *  3   S    Sign flag
 *  4   OV   Overflow flag
 *  5   G    Go flag (set to 1 when the GSU is running)
 *  6   R    Set to 1 when reading ROM using R14 address
 *  7   -
 *  8   ALT1 Mode set-up flag for the next instruction
 *  9   ALT2 Mode set-up flag for the next instruction
 * 10   IL   Immediate lower 8-bit flag
 * 11   IH   Immediate higher 8-bit flag
 * 12   B    Set to 1 when the WITH instruction is executed
 * 13   -
 * 14   -
 * 15   IRQ  Set to 1 when GSU caused an interrupt
 *           Set to 0 when read by 658c16
 *
 * BRAMR = 0, BackupRAM is disabled
 * BRAMR = 1, BackupRAM is enabled
 *
 * CFGR control flags register bits:
 *  0   -
 *  1   -
 *  2   -
 *  3   -
 *  4   -
 *  5   MS0 Multiplier speed, 0=standard, 1=high speed
 *  6   -
 *  7   IRQ Set to 1 when GSU interrupt request is masked
 *
 * CLSR clock speed register bits:
 *  0   CLSR   clock speed, 0 = 10.7Mhz, 1 = 21.4Mhz
 *
 * SCMR screen mode register bits:
 *  0 MD0   color depth mode bit 0
 *  1 MD1   color depth mode bit 1
 *  2 HT0   screen height bit 1
 *  3 RAN   RAM access control
 *  4 RON   ROM access control
 *  5 HT1   screen height bit 2
 *  6 -
 *  7 -
 *
 * RON = 0  SNES CPU has ROM access
 * RON = 1  GSU has ROM access
 * RAN = 0  SNES has game pak RAM access
 * RAN = 1  GSU has game pak RAM access
 *
 * HT1  HT0 Screen height mode
 *  0    0  128 pixels high
 *  0    1  160 pixels high
 *  1    0  192 pixels high
 *  1    1  OBJ mode
 *
 * MD1  MD0 Color depth mode
 *  0    0  4 color mode
 *  0    1  16 color mode
 *  1    0  not used
 *  1    1  256 color mode
 *
 * CBR cache base register bits:
 * 15-4       Specify base address for data to cache from ROM or RAM
 *  3-0       Are 0 when address is read
 *
 * Write access to the program counter (301e) from
 * the SNES-CPU will start the GSU, and it will not
 * stop until it reaches a stop instruction.
 */

enum
{
	FX_RAM_BANKS = 4 /* Number of banks in GSU RAM */
};

enum /* GSU registers */
{
	GSU_SFR   = 0x030,
	GSU_BRAMR = 0x033,
	GSU_PBR   = 0x034,
	GSU_ROMBR = 0x036,
	GSU_CFGR  = 0x037,
	GSU_SCBR  = 0x038,
	GSU_CLSR  = 0x039,
	GSU_SCMR  = 0x03a,
	GSU_VCR   = 0x03b,
	GSU_RAMBR = 0x03c,
	GSU_CBR   = 0x03e
};

enum /* SFR flags */
{
	FLG_Z    = BIT_AT(1),
	FLG_CY   = BIT_AT(2),
	FLG_S    = BIT_AT(3),
	FLG_OV   = BIT_AT(4),
	FLG_G    = BIT_AT(5),
	FLG_R    = BIT_AT(6),
	FLG_ALT1 = BIT_AT(8),
	FLG_ALT2 = BIT_AT(9),
	FLG_IL   = BIT_AT(10),
	FLG_IH   = BIT_AT(11),
	FLG_B    = BIT_AT(12),
	FLG_IRQ  = BIT_AT(15)
};

typedef void (*SOpcode)(void);

typedef struct
{
	BIT(           OneLineDone);
	BIT(           CacheActive);
	BIT(           Carry);                 /* a value of 1 or 0 */
	BIT(           Overflow);              /* (v >= 0x8000 || v < -0x8000) */
	BIT(           Sign);                  /* v & 0x8000 */
	BIT(           Zero);                  /* v == 0 */
	BIT(           SCBRDirty);             /* if SCBR is written, our cached screen pointers need updating */
	BITS(2,        Mode);                  /* Color depth/mode */
	BITS(2,        PrevMode);              /* Previous depth */
	BITS(2,        RAMBankReg);            /* Ram bank index register */
	uint8_t        ROMBuffer;              /* Current byte read by R14 */
	uint8_t        Pipe;                   /* Instruction set pipe */
	uint8_t        ColorReg;               /* Internal color register */
	uint8_t        PlotOptionReg;          /* Plot option register */
	uint16_t       StatusReg;              /* Status register */
	uint16_t       ProgramBankReg;         /* Program bank index register */
	uint16_t       ROMBankReg;             /* ROM bank index register */
	uint16_t       CacheBaseReg;           /* Cache base address register */
	uint16_t       LastRAMAddress;         /* Last RAM address accessed */
	uint16_t       ScreenHeight;           /* 128, 160, 192 or 256 (could be overriden by cmode) */
	uint16_t       ScreenRealHeight;       /* 128, 160, 192 or 256 */
	uint16_t       PrevScreenHeight;
	uint16_t       ScreenSize;
	uint16_t       SpeedPerLine;
	uint16_t       NumROMBanks;            /* Number of 32kb-banks in Cart-ROM */
	uint16_t       R[16];                  /* 16 Generic registers */
	uint16_t       X[32];
	uint8_t*       RegMemory;              /* 768 bytes located in the memory at address 0x3000 */
	uint8_t*       ScreenBase;
	uint8_t*       RAMBank;                /* Pointer to current RAM-bank */
	uint8_t*       ROMBank;                /* Pointer to current ROM-bank */
	uint8_t*       ProgramBank;            /* Pointer to current program ROM-bank */
	uint8_t*       RAMBanks[FX_RAM_BANKS]; /* Ram bank table (max 256kb) */
	uint8_t*       ScreenColumns[32];           /* Pointer to each of the 32 screen columns */
	uint8_t*       ROMBanks[256];          /* ROM bank table */
	uint16_t*      D;                      /* Pointer to current destination register */
	uint16_t*      S;                      /* Pointer to current source register */
	const SOpcode* Opcodes;
} SFX;

extern SFX           FX;
extern const SOpcode FXOpcodesA0[256];
extern const SOpcode FXOpcodesA1[256];
extern const SOpcode FXOpcodesA2[256];
extern const SOpcode FXOpcodesA3[256];

void FXRun(uint32_t nInstructions);

static inline void FXClearFlags(void)
{
	FX.Opcodes = FXOpcodesA0;
	FX.StatusReg &= ~(FLG_ALT1 | FLG_ALT2 | FLG_B);
	FX.D = FX.S = FX.R;
}

#endif
