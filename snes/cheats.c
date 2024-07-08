#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>

#include "cheats.h"
#include "memmap.h"

enum
{
	MAX_CHEATS = 800
};

typedef struct
{
	BIT(     saved);
	uint8_t  byte;
	uint8_t  saved_byte;
	uint32_t address;
} SCheat;

typedef struct
{
	uint16_t num_cheats;
	SCheat   c[MAX_CHEATS];
} SCheatData;

static SCheatData Cheat;

static inline uint8_t CPUGetByteFree(uint32_t address)
{
	int32_t  Cycles = CPUExtra.Cycles;
	uint32_t WaitAddress = CPU.WaitAddress;
	uint8_t  byte = CPUGetByte(address);
	CPU.WaitAddress = WaitAddress;
	CPUExtra.Cycles = Cycles;
	return byte;
}

static inline void CPUSetByteFree(uint8_t byte, uint32_t address)
{
	int32_t  Cycles = CPUExtra.Cycles;
	uint32_t WaitAddress = CPU.WaitAddress;
	CPUSetByte(byte, address);
	CPU.WaitAddress = WaitAddress;
	CPUExtra.Cycles = Cycles;
}

static inline bool AllHex(const char* code, uint8_t len)
{
	uint8_t i;

	for (i = 0; i < len; i++)
		if (!isxdigit(code[i]))
			return false;

	return true;
}

static bool GameGenieToRaw(const char* code, uint32_t* address, uint8_t* byte)
{
	static const char* genie_hex = "DF4709156BC8A23E";
	int32_t i, j;
	char hexChar;
	uint32_t data = 0;

	if (strlen(code) != 9 || code[4] != '-')
		return false;

	for (i = 0; i < 9; i++)
	{
		if (i == 4)
			i++;

		hexChar = toupper(code[i]);

		for (j = 0; j < 16; j++)
		{
			if (hexChar != genie_hex[j])
				continue;

			data = (data << 4) | j;
			break;
		}

		if (j == 16)
			return false;
	}

	*byte = (uint8_t) (data >> 24);
	*address = ((data & 0x003c00) << 10) + ((data & 0x00003c) << 14) + ((data & 0xf00000) >> 8) + ((data & 0x000003) << 10) + ((data & 0x00c000) >> 6) + ((data & 0x0f0000) >> 12) + ((data & 0x0003c0) >> 6);
	return true;
}

static bool GoldFingerToRaw(const char* code, uint32_t* address, uint8_t* num_bytes, uint8_t* bytes)
{
	uint8_t i;
	char tmp[6];

	if (strlen(code) != 14)
		return false;

	snprintf(tmp, 6, "%s", code);

	if (sscanf(tmp, "%x", address) != 1)
		return false;

	for (i = 0; i < 3; i++)
	{
		uint8_t byte;
		snprintf(tmp, 3, "%s", code + 5 + i * 2);

		if (sscanf(tmp, "%" SCNx8, &byte) != 1)
			break;

		bytes[i] = (uint8_t) byte;
	}

	*num_bytes = i;
	return true;
}

static bool ProActionReplayToRaw(const char* code, uint32_t* address, uint8_t* byte)
{
	uint32_t data = 0;

	if (strlen(code) != 8 || !AllHex(code, 8) || sscanf(code, "%x", &data) != 1)
		return false;

	*address = data >> 8;
	*byte = (uint8_t) data;
	return true;
}

void AddCheat(const char* code)
{
	uint8_t  bytes[3];
	uint8_t  i, num_bytes = 1;
	uint32_t address;

	if (!GameGenieToRaw(code, &address, bytes) && !ProActionReplayToRaw(code, &address, bytes) && !GoldFingerToRaw(code, &address, &num_bytes, bytes))
		return; /* bad code, ignore */

	if (Cheat.num_cheats + num_bytes >= MAX_CHEATS)
		return;

	for (i = 0; i < num_bytes; ++i)
	{
		Cheat.c[Cheat.num_cheats].address = address + i;
		Cheat.c[Cheat.num_cheats].byte = bytes[i];
		Cheat.c[Cheat.num_cheats].saved = false;
		Cheat.num_cheats++;
	}

	ApplyCheats();
}

void ApplyCheats(void)
{
	uint16_t i;

	for (i = 0; i < Cheat.num_cheats; i++)
	{
		uint32_t address = Cheat.c[i].address;
		int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
		uint8_t* ptr = Memory->Map[block];

		if (!Cheat.c[i].saved)
		{
			Cheat.c[i].saved_byte = CPUGetByteFree(address);
			Cheat.c[i].saved = true;
		}

		if (ptr >= (uint8_t*) MAP_LAST)
			ptr[address & 0xffff] = Cheat.c[i].byte;
		else
			CPUSetByteFree(Cheat.c[i].byte, address);
	}
}

void RemoveCheats(void)
{
	uint16_t i;

	for (i = 0; i < Cheat.num_cheats; i++)
	{
		uint32_t address = Cheat.c[i].address;
		int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
		uint8_t* ptr = Memory->Map[block];

		if (!Cheat.c[i].saved)
			continue;

		if (ptr >= (uint8_t*) MAP_LAST)
			ptr[address & 0xffff] = Cheat.c[i].saved_byte;
		else
			CPUSetByteFree(Cheat.c[i].saved_byte, address);
	}

	Cheat.num_cheats = 0;
}
