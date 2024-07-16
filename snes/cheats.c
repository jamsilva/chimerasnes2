#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>

#include "cheats.h"
#include "memmap.h"

enum
{
	MAX_CHEATS = 300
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
	uint16_t max_cheat;
	SCheat   c[MAX_CHEATS][3];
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
	uint32_t addr;
	uint8_t i, count = 0;
	char tmp[6];

	if (strlen(code) != 14)
		return false;

	snprintf(tmp, 6, "%s", code);

	if (sscanf(tmp, "%x", &addr) != 1)
		return false;

	*address = (addr & 0x7FFF) | ((addr & 0x7F8000) << 1) | 0x8000;

	for (i = 0; i < 3; i++)
	{
		uint8_t byte;
		snprintf(tmp, 3, "%s", code + 5 + i * 2);

		if (sscanf(tmp, "%" SCNx8, &byte) != 1)
			continue;

		bytes[count] = (uint8_t) byte;
		count++;
	}

	*num_bytes = count;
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

static bool GameHackingOrgRawToRaw(const char* code, uint32_t* address, uint8_t* byte)
{
	char tmp[9];

	if (strlen(code) != 9 || code[6] != ':')
		return false;

	memcpy(tmp,     code,     6);
	memcpy(tmp + 6, code + 7, 2);
	tmp[8] = '\0';
	return ProActionReplayToRaw(tmp, address, byte);
}

static void UndoCheat(uint16_t index)
{
	uint8_t i;

	for (i = 0; i < 3; i++)
	{
		int32_t  block;
		uint8_t* ptr;
		uint32_t address = Cheat.c[index][i].address;

		if (!address)
			return;

		block = (address & 0xffffff) >> MEMMAP_SHIFT;
		ptr = Memory->Map[block];

		if (!Cheat.c[index][i].saved)
			continue;

		if (ptr >= (uint8_t*) MAP_LAST)
			ptr[address & 0xffff] = Cheat.c[index][i].saved_byte;
		else
			CPUSetByteFree(Cheat.c[index][i].saved_byte, address);
	}
}

void SetCheat(const char* code, uint16_t index, bool enabled)
{
	uint8_t  bytes[3];
	uint8_t  i, num_bytes = 1;
	uint32_t address;

	if (index >= MAX_CHEATS)
		return;

	UndoCheat(index);
	memset(Cheat.c[index], 0, sizeof(Cheat.c[index]));

	if (!enabled)
		return;

	if (!GameGenieToRaw(code, &address, bytes) && !ProActionReplayToRaw(code, &address, bytes) && !GameHackingOrgRawToRaw(code, &address, bytes) && !GoldFingerToRaw(code, &address, &num_bytes, bytes))
		return; /* bad code, ignore */

	if (Cheat.max_cheat < index)
		Cheat.max_cheat = index;

	for (i = 0; i < num_bytes; ++i)
	{
		Cheat.c[index][i].saved   = false;
		Cheat.c[index][i].byte    = bytes[i];
		Cheat.c[index][i].address = address + i;
	}

	ApplyCheats();
}

void ApplyCheats(void)
{
	uint16_t i, j;

	for (i = 0; i <= Cheat.max_cheat; i++)
	{
		for (j = 0; j < 3; j++)
		{
			int32_t  block;
			uint8_t* ptr;
			uint32_t address = Cheat.c[i][j].address;

			if (!address)
				continue;

			block = (address & 0xffffff) >> MEMMAP_SHIFT;
			ptr = Memory->Map[block];

			if (!Cheat.c[i][j].saved)
			{
				Cheat.c[i][j].saved_byte = CPUGetByteFree(address);
				Cheat.c[i][j].saved = true;
			}

			if (ptr >= (uint8_t*) MAP_LAST)
				ptr[address & 0xffff] = Cheat.c[i][j].byte;
			else
				CPUSetByteFree(Cheat.c[i][j].byte, address);
		}
	}
}

void RemoveCheats(void)
{
	uint16_t i;

	for (i = 0; i <= Cheat.max_cheat; i++)
		UndoCheat(i);

	memset(&Cheat, 0, sizeof(Cheat));
}
