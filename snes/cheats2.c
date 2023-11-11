#include <stdbool.h>

#include "chisnes.h"
#include "memmap.h"
#include "cheats.h"
#include "config.h"

static uint8_t CPUGetByteFree(uint32_t);
static void  CPUSetByteFree(uint8_t, uint32_t);

static uint8_t CPUGetByteFree(uint32_t address)
{
	uint32_t Cycles      = CPU.Cycles;
	uint32_t WaitAddress = CPU.WaitAddress;
	uint8_t  byte;

	byte = CPUGetByte(address);

	CPU.WaitAddress = WaitAddress;
	CPU.Cycles      = Cycles;

	return (byte);
}

static void CPUSetByteFree(uint8_t byte, uint32_t address)
{
	uint32_t Cycles      = CPU.Cycles;
	uint32_t WaitAddress = CPU.WaitAddress;

	CPUSetByte(byte, address);

	CPU.WaitAddress = WaitAddress;
	CPU.Cycles      = Cycles;
}

void InitWatchedAddress()
{
	for (unsigned int i = 0; i < sizeof(watches) / sizeof(watches[0]); i++)
		watches[i].on = false;
}

void InitCheatData()
{
	Cheat.RAM     = Memory->RAM;
	Cheat.SRAM    = Memory->SRAM;
	Cheat.FillRAM = Memory->FillRAM;
}

void AddCheat(bool8 enable, bool8 save_current_value, uint32_t address, uint8_t byte)
{
	if (Cheat.num_cheats < sizeof(Cheat.c) / sizeof(Cheat.c[0]))
	{
		Cheat.c[Cheat.num_cheats].address = address;
		Cheat.c[Cheat.num_cheats].byte    = byte;
		Cheat.c[Cheat.num_cheats].enabled = enable;

		if (save_current_value)
		{
			Cheat.c[Cheat.num_cheats].saved_byte = CPUGetByteFree(address);
			Cheat.c[Cheat.num_cheats].saved      = true;
		}

		Cheat.num_cheats++;
	}
}

void DeleteCheat(uint32_t which1)
{
	if (which1 < Cheat.num_cheats)
	{
		if (Cheat.c[which1].enabled)
			RemoveCheat(which1);

		memmove(&Cheat.c[which1], &Cheat.c[which1 + 1], sizeof(Cheat.c[0]) * (Cheat.num_cheats - which1 - 1));

		Cheat.num_cheats--;
	}
}

void DeleteCheats()
{
	RemoveCheats();
	Cheat.num_cheats = 0;
}

void RemoveCheat(uint32_t which1)
{
	if (Cheat.c[which1].saved)
	{
		uint32_t address = Cheat.c[which1].address;

		int    block = (address & 0xffffff) >> MEMMAP_SHIFT;
		uint8_t* ptr   = Memory->Map[block];

		if (ptr >= (uint8_t*) MAP_LAST)
			*(ptr + (address & 0xffff)) = Cheat.c[which1].saved_byte;
		else
			CPUSetByteFree(Cheat.c[which1].saved_byte, address);
	}
}

void RemoveCheats()
{
	for (uint32_t i = 0; i < Cheat.num_cheats; i++)
		if (Cheat.c[i].enabled)
			RemoveCheat(i);
}

void EnableCheat(uint32_t which1)
{
	if (which1 < Cheat.num_cheats && !Cheat.c[which1].enabled)
	{
		Cheat.c[which1].enabled = true;
		ApplyCheat(which1);
	}
}

void DisableCheat(uint32_t which1)
{
	if (which1 < Cheat.num_cheats && Cheat.c[which1].enabled)
	{
		RemoveCheat(which1);
		Cheat.c[which1].enabled = false;
	}
}

void ApplyCheat(uint32_t which1)
{
	uint32_t address = Cheat.c[which1].address;

	if (!Cheat.c[which1].saved)
	{
		Cheat.c[which1].saved_byte = CPUGetByteFree(address);
		Cheat.c[which1].saved      = true;
	}

	int    block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* ptr   = Memory->Map[block];

	if (ptr >= (uint8_t*) MAP_LAST)
		*(ptr + (address & 0xffff)) = Cheat.c[which1].byte;
	else
		CPUSetByteFree(Cheat.c[which1].byte, address);
}

void ApplyCheats()
{
	if (Settings.ApplyCheats)
	{
		for (uint32_t i = 0; i < Cheat.num_cheats; i++)
			if (Cheat.c[i].enabled)
				ApplyCheat(i);
	}
}

bool8 LoadCheatFile(const char* filename)
{
	FILE* fs;
	uint8_t data[28];

	Cheat.num_cheats = 0;

	fs = fopen(filename, "rb");
	if (!fs)
		return (false);

	while (fread((void*) data, 1, 28, fs) == 28)
	{
		Cheat.c[Cheat.num_cheats].enabled    = (data[0] & 4) == 0;
		Cheat.c[Cheat.num_cheats].byte       = data[1];
		Cheat.c[Cheat.num_cheats].address    = data[2] | (data[3] << 8) | (data[4] << 16);
		Cheat.c[Cheat.num_cheats].saved_byte = data[5];
		Cheat.c[Cheat.num_cheats].saved      = (data[0] & 8) != 0;
		memmove(Cheat.c[Cheat.num_cheats].name, &data[8], 20);
		Cheat.c[Cheat.num_cheats++].name[20] = 0;
	}

	fclose(fs);

	return (true);
}

bool8 SaveCheatFile(const char* filename)
{
	if (Cheat.num_cheats == 0)
	{
		remove(filename);
		return (true);
	}

	FILE* fs;
	uint8_t data[28];

	fs = fopen(filename, "wb");
	if (!fs)
		return (false);

	for (uint32_t i = 0; i < Cheat.num_cheats; i++)
	{
		memset(data, 0, 28);

		if (i == 0)
		{
			data[6] = 254;
			data[7] = 252;
		}

		if (!Cheat.c[i].enabled)
			data[0] |= 4;

		if (Cheat.c[i].saved)
			data[0] |= 8;

		data[1] = Cheat.c[i].byte;
		data[2] = (uint8_t) (Cheat.c[i].address >> 0);
		data[3] = (uint8_t) (Cheat.c[i].address >> 8);
		data[4] = (uint8_t) (Cheat.c[i].address >> 16);
		data[5] = Cheat.c[i].saved_byte;

		memmove(&data[8], Cheat.c[i].name, 19);

		if (fwrite(data, 28, 1, fs) != 1)
		{
			fclose(fs);
			return (false);
		}
	}

	return (fclose(fs) == 0);
}
