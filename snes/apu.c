#include <stdbool.h>

#include "chisnes.h"
#include "memmap.h"
#include "spc700.h"
#include "apu.h"
#include "soundux.h"
#include "snesapu.h"
#include "new/config.h"

uint8_t APUROM[64] =
{
	0xCD, 0xEF, 0xBD, 0xE8, 0x00, 0xC6, 0x1D, 0xD0,
	0xFC, 0x8F, 0xAA, 0xF4, 0x8F, 0xBB, 0xF5, 0x78,
	0xCC, 0xF4, 0xD0, 0xFB, 0x2F, 0x19, 0xEB, 0xF4,
	0xD0, 0xFC, 0x7E, 0xF4, 0xD0, 0x0B, 0xE4, 0xF5,
	0xCB, 0xF4, 0xD7, 0x00, 0xFC, 0xD0, 0xF3, 0xAB,
	0x01, 0x10, 0xEF, 0x7E, 0xF4, 0x10, 0xEB, 0xBA,
	0xF6, 0xDA, 0x00, 0xBA, 0xF4, 0xC4, 0xF4, 0xDD,
	0x5D, 0xD0, 0xDB, 0x1F, 0x00, 0x00, 0xC0, 0xFF
};

bool8 InitAPU()
{
	IAPU.RAM = (uint8_t*) malloc(0x10000);

	if (!IAPU.RAM || !InitAPUDSP())
	{
		DeinitAPU();
		return false;
	}

	return true;
}

void DeinitAPU()
{
	if (IAPU.RAM)
	{
		free((char*) IAPU.RAM);
		IAPU.RAM = NULL;
	}

	DeinitAPUDSP();
}

void ResetAPU()
{
	int i;
	Settings.APUEnabled = true;
	memset(IAPU.RAM, 0, 0x10000);
	memset(APU.OutPorts, 0, 4);

	APU.Cycles         = CPUExtra.Cycles;
	APU.Cycles_err     = 0;
	APU.t_ticks_err    = 0;
	APU.t_stage1_ticks = 0;
	APU.t_current_line = 0;
	APU.t64kCycles     = 0;
	APU.t64kCycles_err = 0;

	for (i = 0; i < 3; i++)
		APU.t_ticks[i] = 0;

	IAPU.Registers.PC     = 0xffc0;
	IAPU.Registers.YA.B.A = 0x00;
	IAPU.Registers.X      = 0x00;
	IAPU.Registers.YA.B.Y = 0x00;
	IAPU.Registers.S      = 0xef;
	IAPU.Registers.P      = 0x02;

	APUUnpackStatus();
	IAPU.Executing = Settings.APUEnabled;

	EXT.NextAPUTimerPos     = APU.Cycles;
	EXT.APUTimerCounter_err = 0;

	SetAPUTimerCounter();

	EXT.t64Cnt = 0;
	EXT.APUTimerCounter_err += EXT.APUTimerCounter;
	EXT.NextAPUTimerPos += EXT.APUTimerCounter_err >> FIXED_POINT_SHIFT;
	EXT.APUTimerCounter_err &= FIXED_POINT_REMAINDER;

	IAPU.RAM[0xf0] = 0x0A; // timers_enabled & ram_writable

	APU.ShowROM      = true;
	IAPU.RAM[0xf1]   = 0x80;
	APU.TimerEnabled = 0;

	for (i = 0; i < 3; i++)
	{
		APU.TimerTarget[i]       = 0;
		APU.Timer[i]             = 0;
	}

	// soundux.cpp SoundData
	ResetSound();

	// SNESAPU
	ResetAPUDSP();
}

void SetAPUControl(uint8_t byte)
{
	uint8_t i;

	for (i = 0; i <= 2; i++)
	{
		if (!(byte & (1 << i)) || (APU.TimerEnabled & BIT_AT(i)))
			continue;

		APU.Timer[i]   = 0;
		IAPU.RAM[0xfd + i] = 0;
		APU.TimerTarget[i] = IAPU.RAM[0xfa + i];

		if (APU.TimerTarget[i] == 0)
			APU.TimerTarget[i] = 0x100;
	}

	SET_VALUE_OF_BIT_AT(APU.TimerEnabled, 0,  byte & 1);
	SET_VALUE_OF_BIT_AT(APU.TimerEnabled, 1, (byte & 2) >> 1);
	SET_VALUE_OF_BIT_AT(APU.TimerEnabled, 2, (byte & 4) >> 2);

	if (byte & 0x10)
	{
		IAPU.RAM[0xf4] = 0;
		IAPU.RAM[0xf5] = 0;
	}

	if (byte & 0x20)
	{
		IAPU.RAM[0xf6] = 0;
		IAPU.RAM[0xf7] = 0;
	}

	APU.ShowROM = !!(byte & 0x80);
}

void SetAPUTimerCounter()
{
	EXT.APUTimerCounter = (long) ((((uint64_t) SNES_CYCLES_PER_SECOND << FIXED_POINT_SHIFT) * SNES_CYCLES_PER_SCANLINE) / (SNES_CYCLES_PER_SCANLINE * RATE_64K));
	return;
}

uint8_t GetAPUDSP(uint8_t reg)
{
	if (reg == APU_ENDX || (reg & 0x0f) != APU_ENVX)
		return APU.DSP[reg];

	return APU.DSP[reg] & 0x7f;
}
