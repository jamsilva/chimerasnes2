#ifndef CHISNES_CHEATS_H_
#define CHISNES_CHEATS_H_

#include "utils/base.h"

#define MAX_CHEATS 256

typedef struct
{
	uint32_t address;
	uint8_t  byte;
	uint8_t  saved_byte;
	bool8    enabled;
	bool8    saved;
	char     name[22];
} SCheat;

typedef struct
{
	SCheat c[MAX_CHEATS];
	uint32_t num_cheats;
	uint8_t  CWRAM[0x20000];
	uint8_t  CSRAM[0x10000];
	uint8_t  CIRAM[0x2000];
	uint8_t* RAM;
	uint8_t* FillRAM;
	uint8_t* SRAM;
	uint32_t ALL_BITS[0x32000 >> 5];
	uint8_t  CWatchRAM[0x32000];
} SCheatData;

typedef struct
{
	bool8  on;
	int    size;
	int    format;
	uint32_t address;
	char   buf[12];
	char   desc[32];
} Watch;

typedef enum
{
	S9X_LESS_THAN,
	S9X_GREATER_THAN,
	S9X_LESS_THAN_OR_EQUAL,
	S9X_GREATER_THAN_OR_EQUAL,
	S9X_EQUAL,
	S9X_NOT_EQUAL
} CheatComparisonType;

typedef enum
{
	S9X_8_BITS,
	S9X_16_BITS,
	S9X_24_BITS,
	S9X_32_BITS
} CheatDataSize;

extern SCheatData Cheat;
extern Watch      watches[16];

void  ApplyCheat(uint32_t);
void  ApplyCheats();
void  RemoveCheat(uint32_t);
void  RemoveCheats();
void  DeleteCheat(uint32_t);
void  DeleteCheats();
void  EnableCheat(uint32_t);
void  DisableCheat(uint32_t);
void  AddCheat(bool8, bool8, uint32_t, uint8_t);
void  InitCheatData();
void  InitWatchedAddress();
bool8 LoadCheatFile(const char*);
bool8 SaveCheatFile(const char*);

void StartCheatSearch(SCheatData*);
void SearchForChange(SCheatData*, CheatComparisonType, CheatDataSize, bool8, bool8);
void SearchForValue(SCheatData*, CheatComparisonType, CheatDataSize, uint32_t, bool8, bool8);
void SearchForAddress(SCheatData*, CheatComparisonType, CheatDataSize, uint32_t, bool8);
void OutputCheatSearchResults(SCheatData*);

const char* GameGenieToRaw(const char*, uint32_t*, uint8_t*);
const char* ProActionReplayToRaw(const char*, uint32_t*, uint8_t*);
const char* GoldFingerToRaw(const char*, uint32_t*, bool8*, uint8_t*, uint8_t bytes[3]);

#endif
