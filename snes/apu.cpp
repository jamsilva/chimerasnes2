#include "chisnes.h"
#include "memmap.h"
#include "spc700.h"
#include "apu.h"
#include "soundux.h"
#include "snesapu.h"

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
		return (false);
	}
	return (true);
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

	IAPU.TwoCycles = IAPU.OneCycle * 2;

	APU.Cycles      = CPU.Cycles;
	APU.Cycles_err  = 0;
	APU.t_ticks_err = 0;

	for (i = 0; i < 3; i++)
	{
		APU.t_ticks[i]        = 0;
		APU.t_stage1_ticks[i] = 0;
		APU.t_current_line[i] = 0;
	}

	APU.t64kCycles     = 0;
	APU.t64kCycles_err = 0;

	APURegisters.PC     = 0xffc0;
	APURegisters.YA.B.A = 0x00;
	APURegisters.X      = 0x00;
	APURegisters.YA.B.Y = 0x00;
	APURegisters.S      = 0xef;
	APURegisters.P      = 0x02;

	APUUnpackStatus();

	IAPU.Executing = Settings.APUEnabled;

	EXT.NextAPUTimerPos     = APU.Cycles;
	EXT.APUTimerCounter_err = 0;

	SetAPUTimerCounter();

	EXT.t64Cnt = 0;

	EXT.NextAPUTimerPos += ((EXT.APUTimerCounter_err += EXT.APUTimerCounter) >> FIXED_POINT_SHIFT);
	EXT.APUTimerCounter_err &= FIXED_POINT_REMAINDER;

	IAPU.RAM[0xf0] = 0x0A; // timers_enabled & ram_writable

	APU.ShowROM    = true;
	IAPU.RAM[0xf1] = 0x80;

	for (i = 0; i < 3; i++)
	{
		APU.TimerEnabled[i]      = false;
		APU.TimerValueWritten[i] = 0;
		APU.TimerTarget[i]       = 0;
		APU.Timer[i]             = 0;
	}

	// soundux.cpp SoundData
	ResetSound();

	// SNESAPU
	ResetAPUDSP();
}

void SetAPUCycle(int32_t onecycle)
{
	IAPU.OneCycle  = onecycle;
	IAPU.TwoCycles = onecycle * 2;
}

void SetAPUControl(uint8_t byte)
{
	if ((byte & 1) != 0 && !APU.TimerEnabled[0])
	{
		APU.Timer[0]   = 0;
		IAPU.RAM[0xfd] = 0;
		if ((APU.TimerTarget[0] = IAPU.RAM[0xfa]) == 0)
			APU.TimerTarget[0] = 0x100;
	}
	if ((byte & 2) != 0 && !APU.TimerEnabled[1])
	{
		APU.Timer[1]   = 0;
		IAPU.RAM[0xfe] = 0;
		if ((APU.TimerTarget[1] = IAPU.RAM[0xfb]) == 0)
			APU.TimerTarget[1] = 0x100;
	}
	if ((byte & 4) != 0 && !APU.TimerEnabled[2])
	{
		APU.Timer[2]   = 0;
		IAPU.RAM[0xff] = 0;
		if ((APU.TimerTarget[2] = IAPU.RAM[0xfc]) == 0)
			APU.TimerTarget[2] = 0x100;
	}
	APU.TimerEnabled[0] = byte & 1;
	APU.TimerEnabled[1] = (byte & 2) >> 1;
	APU.TimerEnabled[2] = (byte & 4) >> 2;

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

	if (byte & 0x80)
		APU.ShowROM = true;
	else
		APU.ShowROM = false;
}

void SetAPUTimerCounter()
{
	EXT.APUTimerCounter = (long) ((((uint64_t) SNES_CYCLES_PER_SECOND << FIXED_POINT_SHIFT) * Timings.H_Max_Master) / (SNES_CYCLES_PER_SCANLINE * RATE_64K));
	return;
}

uint8_t GetAPUDSP(uint8_t reg)
{
	uint8_t byte;

	switch (reg)
	{
	case APU_ENDX:
		byte = APU.DSP[reg];
		break;

	default:
		switch (reg & 0x0f)
		{
		case APU_OUTX:
			byte = APU.DSP[reg];
			break;

		case APU_ENVX:
			byte = APU.DSP[reg] & 0x7f;
			break;

		default:
			byte = APU.DSP[reg];
			break;
		}
		break;
	}
	return byte;
}
