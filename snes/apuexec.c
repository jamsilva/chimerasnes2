#include "chisnes.h"
#include "memmap.h"
#include "apu.h"
#include "snesapu.h"
#include "apumem.h"
#include "new/config.h"

static const int32_t t_freq[3] = { 192, 192, 24 };

static inline int32_t calc_t64kCycles(int32_t add)
{
	int32_t a = add * SNES_CYCLES_PER_SCANLINE;
	int32_t b = SNES_CYCLES_PER_SCANLINE;
	APU.t64kCycles += (a + APU.t64kCycles_err) / b;
	APU.t64kCycles_err = (a + APU.t64kCycles_err) % b;
	int32_t r = APU.t64kCycles / FREQ_64K;
	APU.t64kCycles %= FREQ_64K;
	return r;
}

static inline void APUExecute()
{
	uint8_t op;

	if (!Settings.APUEnabled)
	{
		APU.Cycles = CPUExtra.Cycles;
		return;
	}

	while (APU.Cycles < CPUExtra.Cycles)
	{
		if ((IAPU.RAM[0xf0] & 0xC0) == 0x80) /* 0% speed -- locks S-SMP */
		{
			APU.Cycles = CPUExtra.Cycles;
			return;
		}

		op = APUGetByte(IAPU.Registers.PC);
		smp_add_clocks(APUCycleLengths[op]);
		(*ApuOpcodes[op])();
	}
}

static inline void t_tick(int32_t t, int32_t step)
{
	APU.t_ticks[t] += step;

	if (APU.t_ticks[t] < t_freq[t])
		return;

	APU.t_ticks[t] -= t_freq[t];
	APU.t_stage1_ticks ^= BIT_AT(t);
	t_sync_stage1(t);
}

void t_sync_stage1(int32_t t)
{
	bool oldLine;
	bool newLine = !!(APU.t_stage1_ticks & BIT_AT(t));

	if (!(IAPU.RAM[0xf0] & 0x08) || (IAPU.RAM[0xf0] & 0x01)) /* timers_enabled & timers_disabled */
		newLine = false;

	oldLine = !!(APU.t_current_line & BIT_AT(t));
	SET_VALUE_OF_BITS(APU.t_current_line, newLine, BIT_AT(t));

	if (oldLine != 1 || newLine != 0) /* only pulse on 1->0 transition */
		return;

	if (!(APU.TimerEnabled & BIT_AT(t)))
		return;

	APU.Timer[t] = (APU.Timer[t] + 1) & 0xff; /* 8-bit counter increment */

	if (APU.Timer[t] != (APU.TimerTarget[t] & 0xff))
		return;

	APU.Timer[t] = 0;
	IAPU.RAM[0xfd + t] = (IAPU.RAM[0xfd + t] + 1) & 0xf;
}

void smp_add_clocks(int32_t clocks)
{
	int64_t x, y;
	int32_t c, step, speed, addc, tc;
	int32_t b = (SMP_ONE_CYCLE >> Settings.FastAPUCycleHack) * SNES_CYCLES_PER_SCANLINE;
	int32_t a = clocks * b;
	int32_t t_ticks = (a + APU.t_ticks_err) / b;
	APU.t_ticks_err = (a + APU.t_ticks_err) % b;
	step = (1 << ((IAPU.RAM[0xf0] >> 6) & 3)) + (2 << ((IAPU.RAM[0xf0] >> 4) & 3));

	for (c = 0; c < t_ticks; c++)
	{
		t_tick(0, step);
		t_tick(1, step);
		t_tick(2, step);
	}

	switch ((IAPU.RAM[0xf0] & 0xC0))
	{
		case 0x40:
			speed = 2;
			break;
		case 0xC0:
			speed = 10;
			break;
		default:
			speed = 1;
			break;
	}

	addc = (SMP_ONE_CYCLE >> Settings.FastAPUCycleHack) * clocks * speed;
	x = (int64_t) SNES_CYCLES_PER_SECOND * addc;
	y = (int64_t) SMP_MASTER_CLOCK;
	APU.Cycles += (x + APU.Cycles_err) / y;
	APU.Cycles_err = (x + APU.Cycles_err) % y;
	tc = calc_t64kCycles(addc);

	for (c = 0; c < tc; c++, EXT.t64Cnt++)
		if (!(EXT.t64Cnt & 1))
			smpdsp_run();
}

void APUMainLoop()
{
	APUExecute();
}
