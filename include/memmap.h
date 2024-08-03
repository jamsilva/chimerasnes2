#pragma once

#include "utils/base.h"

#include "chisnes.h"

enum
{
	MEMMAP_BLOCK_SIZE      = 0x1000,
	MEMMAP_NUM_BLOCKS      = 0x1000000 / MEMMAP_BLOCK_SIZE,
	MEMMAP_BLOCKS_PER_BANK = 0x10000 / MEMMAP_BLOCK_SIZE,
	MEMMAP_SHIFT           = 12,
	MEMMAP_MASK            = MEMMAP_BLOCK_SIZE - 1
};

enum /* Extended ROM Formats */
{
	NOPE,
	BIGFIRST,
	SMALLFIRST
};

enum
{
	MAP_CPU,
	MAP_PPU,
	MAP_LOROM_SRAM,
	MAP_HIROM_SRAM,
	MAP_DSP,
	MAP_SA1RAM,
	MAP_BWRAM,
	MAP_BWRAM_BITMAP,
	MAP_BWRAM_BITMAP2,
	MAP_SPC7110_ROM,
	MAP_SPC7110_DRAM,
	MAP_RONLY_SRAM,
	MAP_CX4,
	MAP_OBC_RAM,
	MAP_SETA_DSP,
	MAP_BSX,
	MAP_XBAND,
	MAP_NONE,
	MAP_LAST
};

enum
{
	FILLRAM_SIZE = 0x8000,
	RAM_SIZE     = 0x20000,
	SRAM_SIZE    = 0x80000,
	VRAM_SIZE    = 0x10000,
	MAX_ROM_SIZE = 0xC00000
};

enum
{
	MAP_TYPE_I_O,
	MAP_TYPE_ROM,
	MAP_TYPE_RAM
};

typedef struct
{
	BIT(     LoROM);
	BITS(2,  ExtendedFormat);
	char     ROMId[SAFE_ROM_ID_LEN];
	char     ROMName[SAFE_ROM_NAME_LEN];
	uint8_t  SRAMSize;
	uint8_t  ROMRegion;
	uint8_t  ROMSize;
	uint8_t  ROMSpeed;
	uint8_t  ROMType;
	uint8_t  BlockMapType[MEMMAP_NUM_BLOCKS];
	uint8_t  RAM[RAM_SIZE];
	uint8_t  SRAM[SRAM_SIZE];
	uint8_t  VRAM[VRAM_SIZE];
	uint8_t  FillRAM[FILLRAM_SIZE + MAX_ROM_SIZE + 0x200];
	uint16_t CompanyId;
	uint32_t CalculatedSize;
	uint32_t SRAMMask;
	uint32_t CRC32;
	uint8_t* BWRAM;
	uint8_t* ROM;
	uint8_t* Map[MEMMAP_NUM_BLOCKS];
} CMemory;

extern CMemory* Memory;

bool     LoadROM        (const uint8_t* data, size_t size, char* info_buf);
void     InitROM        (void);
bool     InitMemory     (void);
void     DeinitMemory   (void);
bool     match_na       (const char* str);
bool     match_offset_na(const char* str, uint16_t offset);
bool     match_id       (const char* str);
void     ApplyROMFixes  (void);
void     ParseSNESHeader(const uint8_t* RomHeader);
void     LoadBSXBIOS    (void);
uint32_t CalculateROM   (uint32_t data_size);
void     ResetSpeedMap  (void);
uint32_t GetSRAMSize    (void);

uint32_t map_mirror                   (uint32_t size, uint32_t pos);
void     map_lorom                    (uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size);
void     map_hirom                    (uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size);
void     map_lorom_offset             (uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size, uint32_t offset);
void     map_hirom_offset             (uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint32_t size, uint32_t offset);
void     map_index                    (uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, intptr_t index, uint8_t type);
void     map_space                    (uint32_t bank_s, uint32_t bank_e, uint32_t addr_s, uint32_t addr_e, uint8_t* data);
void     map_System                   (void);
void     map_WRAM                     (void);
void     map_LoROMSRAM                (void);
void     map_HiROMSRAM                (void);
void     map_DSP                      (void);
void     map_Cx4                      (void);
void     map_OBC1                     (void);
void     map_SetaDSP                  (void);
void     map_XBAND                    (void);
void     Map_Initialize               (void);
void     Map_LoROMMap                 (void);
void     Map_NoMAD1LoROMMap           (void);
void     Map_JumboLoROMMap            (void);
void     Map_ROM24MBSLoROMMap         (void);
void     Map_SRAM512KLoROMMap         (void);
void     Map_SufamiTurboPseudoLoROMMap(void);
void     Map_SuperFXLoROMMap          (void);
void     Map_SetaDSPLoROMMap          (void);
void     Map_SDD1LoROMMap             (void);
void     Map_SA1LoROMMap              (void);
void     Map_HiROMMap                 (void);
void     Map_ExtendedHiROMMap         (void);
void     Map_SPC7110HiROMMap          (void);

/* state.c */
size_t MemorySaveSize(void);
void   MemorySave    (uint8_t** buffer);
void   MemoryLoad    (const uint8_t** buffer);

/* string.c */
size_t AllPrintableASCIILength(const uint8_t* b, size_t max);
void   CleanupString          (char* s);

static inline bool IsDigit(char c)
{
	return c >= '0' && c <= '9';
}

static inline bool IsXDigit(char c)
{
	return IsDigit(c)             ||
	       (c >= 'a' && c <= 'f') ||
	       (c >= 'A' && c <= 'F');
}

static inline bool IsAlpha(char c)
{
	return (c >= 'a' && c <= 'z') ||
	       (c >= 'A' && c <= 'Z');
}

static inline bool IsAlNum(char c)
{
	return IsDigit(c) ||  IsAlpha(c);
}

static inline bool IsSpace(char c)
{
	return c == ' ' || c == '\t' || c == '\n';
}

static inline bool IsPrint(char c)
{
	return c >= ' ' && c <= '~';
}

static inline char ToUpper(char c)
{
	if (c >= 'a' && c <= 'z')
		return c - 'a' + 'A';

	return c;
}
