#ifndef CHISNES_MEMMAP_H_
#define CHISNES_MEMMAP_H_

#include "chisnes.h"

#define MEMMAP_BLOCK_SIZE      (0x1000)
#define MEMMAP_NUM_BLOCKS      (0x1000000 / MEMMAP_BLOCK_SIZE)
#define MEMMAP_BLOCKS_PER_BANK (0x10000 / MEMMAP_BLOCK_SIZE)
#define MEMMAP_SHIFT           12
#define MEMMAP_MASK            (MEMMAP_BLOCK_SIZE - 1)

// Extended ROM Formats
#define NOPE       0
#define YEAH       1
#define BIGFIRST   2
#define SMALLFIRST 3

enum
{
	MAP_TYPE_I_O,
	MAP_TYPE_ROM,
	MAP_TYPE_RAM
};

enum
{
	MAP_CPU,
	MAP_PPU,
	MAP_LOROM_SRAM,
	MAP_LOROM_SRAM_B,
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
	MAP_SETA_RISC,
	MAP_BSX,
	MAP_XBAND,
	MAP_NONE,
	MAP_LAST
};

enum
{
	MAX_ROM_SIZE = 0x800000
};

typedef struct
{
	uint8_t NSRTHeader[32];
	int32_t HeaderCount;

	uint8_t* RAM;
	uint8_t* ROM;
	uint8_t* VRAM;
	uint8_t* SRAM;
	uint8_t* BWRAM;
	uint8_t* FillRAM;
	uint8_t* CX4RAM;
	uint8_t* OBC1RAM;
	uint8_t* BSRAM;
	uint8_t* BIOSROM;

	bool8  HiROM;
	bool8  LoROM;
	uint32_t SRAMMask;
	uint8_t  SRAMSize;
	uint8_t* Map[MEMMAP_NUM_BLOCKS];
	uint8_t* WriteMap[MEMMAP_NUM_BLOCKS];
	uint8_t  MemorySpeed[MEMMAP_NUM_BLOCKS];
	uint8_t  BlockIsRAM[MEMMAP_NUM_BLOCKS];
	uint8_t  BlockIsROM[MEMMAP_NUM_BLOCKS];
	char   ROMName[ROM_NAME_LEN];
	char   ROMId[5];
	char   CompanyId[3];
	uint8_t  ROMSpeed;
	uint8_t  ROMType;
	uint8_t  ROMSize;
	int32_t  ROMFramesPerSecond;
	uint32_t CalculatedSize;
	uint32_t CalculatedSizeROM;
	uint32_t calc_ofs;
	uint32_t BSXMemoryPack;
	uint32_t SufamiTurbo;
	int    BSXInitialized;
	uint32_t CalculatedChecksum;
	uint32_t ROMChecksum;
	uint32_t ROMComplementChecksum;
	char   ROMFilename[_MAX_PATH];
	char   BSXBIOSROMFileName[_MAX_PATH];
	char   SFTBIOSROMFileName[_MAX_PATH];
	char   ScreenShotDirectory[_MAX_PATH];
	char   SPCDumpDirectory[_MAX_PATH];
	uint8_t  ROMRegion;
	uint32_t ROMCRC32;
	uint8_t  ExtendedFormat;
} CMemory;

uint32_t map_mirror(uint32_t, uint32_t);
void   map_lorom(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void   map_hirom(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void   map_lorom_offset(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void   map_hirom_offset(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void   map_space(uint32_t, uint32_t, uint32_t, uint32_t, uint8_t*);
void   map_index(uint32_t, uint32_t, uint32_t, uint32_t, int, int);
void   map_System();
void   map_WRAM();
void   map_LoROMSRAM();
void   map_DSP();
void   map_CX4();
void   map_OBC1();
void   map_SetaRISC();
void   map_SetaDSP();
void   map_WriteProtectROM();
void   Map_Initialize();
void   Map_LoROMMap();
void   Map_SufamiTurboPseudoLoROMMap();

bool8  LoadROM(const char*);
uint32_t HeaderRemove(uint32_t, uint8_t*);
uint32_t FileLoader(uint8_t* buffer, const char* filename, int32_t maxsize);
void   InitROM(bool8);
bool8  LoadSRAM(const char*);
bool8  SaveSRAM(const char*);
bool8  LoadSRTC();
bool8  SaveSRTC();

bool8 InitMemory();
void  DeinitMemory();
void  LoadBSXBIOS();
void  LoadSFTBIOS();

void  WriteProtectROM();
void  FixROMSpeed();
void  MapRAM();
void  MapExtraRAM();
char* Safe(const char*);

void JumboLoROMMap(bool8);
void LoROMMap();
void LoROM24MBSMap();
void SRAM512KLoROMMap();
void SRAM1024KLoROMMap();
void HiROMMap();
void SuperFXROMMap();
void TalesROMMap(bool8);
void AlphaROMMap();
void SA1ROMMap();
void BSLoROMMap();
void CapcomProtect_LoROMMap();
void SPC7110HiROMMap();
void SPC7110Sram(uint8_t);
void SetaDSPMap();
void XBANDHiROMMap();

bool8  AllASCII(uint8_t* b, int size);
int    ScoreHiROM(bool8 skip_header, int32_t offset);
int    ScoreLoROM(bool8 skip_header, int32_t offset);
uint32_t CalculateROM(uint32_t data_size);
bool8  match_na(const char*);
bool8  match_id(const char*);
void   ApplyROMFixes();
void   ClearForced();

const char* TVStandard();
const char* Speed();
const char* StaticRAMSize();
const char* MapType();
const char* MapMode();
const char* KartContents();
const char* Size();
const char* Headers();
const char* ROMID();
const char* CompanyID();
void        ParseSNESHeader(uint8_t*);
void   ResetSpeedMap();

typedef struct
{
	int    cartType;
	int32_t  cartSizeA, cartSizeB;
	int32_t  sramSizeA, sramSizeB;
	uint32_t sramMaskA, sramMaskB;
	uint32_t cartOffsetA, cartOffsetB;
	uint8_t *sramA, *sramB;
	char   fileNameA[PATH_MAX + 1], fileNameB[PATH_MAX + 1];
} SMulti;

extern CMemory Memory;
extern SMulti  Multi;

void  AutoSaveSRAM();
bool8 LoadZip(const char*, int32_t*, int32_t*, uint8_t*);

typedef enum
{
	WRAP_NONE,
	WRAP_BANK,
	WRAP_PAGE
} s9xwrap_t;

typedef enum
{
	WRITE_01,
	WRITE_10
} s9xwriteorder_t;

#include "getset.h"

#endif // _memmap_h_
