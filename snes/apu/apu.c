#include "new/apu.h"
#include "new/config.h"
#include "new/libretro.h"
#include "new/ppu.h"
#include "new/sdsp.h"

extern retro_audio_sample_t AddSample;

apu_state_t apu_state;

void InitSound(void)
{
	apu_state.lag = apu_state.lag_master = 0;
	apu_state.buffer_size = APU_MINIMUM_SAMPLE_COUNT << 2;
	apu_state.timing_hack_denominator = SSMP_TEMPO_UNIT;

	if (apu_state.landing_buffer)
		free(apu_state.landing_buffer);

	apu_state.landing_buffer = (int16_t*) malloc(apu_state.buffer_size);

	if (!apu_state.landing_buffer)
		return;

	ssmp_state.extra_clocks &= SSMP_CLOCKS_PER_SAMPLE - 1;
	ssmp_set_output(apu_state.landing_buffer, apu_state.buffer_size >> 1);
}

void DeinitAPU(void)
{
	if (!apu_state.landing_buffer)
		return;

	free(apu_state.landing_buffer);
	apu_state.landing_buffer = NULL;
}

void CommonResetAPU(void)
{
	apu_state.reference_time = apu_state.ssmp_remainder = 0;
	ssmp_state.extra_clocks &= SSMP_CLOCKS_PER_SAMPLE - 1;
	ssmp_set_output(apu_state.landing_buffer, apu_state.buffer_size >> 1);
}

static inline uint32_t APUGetClockRemainder(void)
{
	return (apu_state.ratio_numerator * (CPUExtra.Cycles - apu_state.reference_time) + apu_state.ssmp_remainder) % apu_state.ratio_denominator;
}

void APUExecute(void)
{
	ssmp_end_frame(APUGetClock()); /* Accumulate partial APU cycles */
	apu_state.ssmp_remainder = APUGetClockRemainder();
	apu_state.reference_time = CPUExtra.Cycles;
}

void APUTimingSetSpeedup(int32_t ticks)
{
	apu_state.timing_hack_denominator = SSMP_TEMPO_UNIT - ticks;
	ssmp_set_tempo(apu_state.timing_hack_denominator);
	apu_state.ratio_numerator   =  Settings.PAL ? APU_NUMERATOR_PAL   : APU_NUMERATOR_NTSC;
	apu_state.ratio_denominator = (Settings.PAL ? APU_DENOMINATOR_PAL : APU_DENOMINATOR_NTSC) * apu_state.timing_hack_denominator / SSMP_TEMPO_UNIT;
}

void MixSamples(void)
{
	int32_t i, n = ssmp_sample_count();

	for (i = 0; i < n; i += 2)
		AddSample(apu_state.landing_buffer[i], apu_state.landing_buffer[i + 1]);

	ssmp_state.extra_clocks &= SSMP_CLOCKS_PER_SAMPLE - 1;
	ssmp_set_output(apu_state.landing_buffer, apu_state.buffer_size);
}
