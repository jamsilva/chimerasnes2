#include "new/apu.h"
#include "new/config.h"
#include "new/ppu.h"

apu_state_t apu_state;

void SoundInit(void)
{
	apu_state.lag = apu_state.lag_master = 0;
	apu_state.buffer_size = APU_MINIMUM_SAMPLE_COUNT << 2;
	apu_state.timing_hack_denominator = SSMP_TEMPO_UNIT;

	if (!apu_state.landing_buffer)
	{
		apu_state.landing_buffer = (int16_t*) malloc(apu_state.buffer_size);

		if (!apu_state.landing_buffer)
			return;
	}

	APUFlushSampleBuffer();
}

void APUDeinit(void)
{
	if (!apu_state.landing_buffer)
		return;

	free(apu_state.landing_buffer);
	apu_state.landing_buffer = NULL;
}

static inline uint32_t APUGetClockRemainder(void)
{
	uint32_t value = apu_state.ratio_numerator * (CPUExtra.Cycles - apu_state.reference_time) + apu_state.ssmp_remainder;
	uint32_t quotient = QDIVL(uint32_t, value, apu_state.ratio_denominator);
	return value - quotient * apu_state.ratio_denominator;
}

void APUExecute(void)
{
	ssmp_end_frame(APUGetClock()); /* Accumulate partial APU cycles */
	apu_state.ssmp_remainder = APUGetClockRemainder();
	apu_state.reference_time = CPUExtra.Cycles;
}

void APUTimingSetSpeedup(int8_t ticks)
{
	apu_state.timing_hack_denominator = SSMP_TEMPO_UNIT - ticks;
	ssmp_set_tempo(apu_state.timing_hack_denominator);
	apu_state.ratio_numerator   = Settings.PAL ? APU_NUMERATOR_PAL   : APU_NUMERATOR_NTSC;
	apu_state.ratio_denominator = QDIVL(uint32_t, (Settings.PAL ? APU_DENOMINATOR_PAL : APU_DENOMINATOR_NTSC) * apu_state.timing_hack_denominator, SSMP_TEMPO_UNIT);
}
