#pragma once

#include "chisnes.h"

#include "new/cpu.h"
#include "new/sdsp.h"
#include "new/ssmp.h"

enum
{
	APU_DEFAULT_INPUT_RATE   = 32040,
	APU_MINIMUM_SAMPLE_COUNT = 512 * 8,
	APU_MINIMUM_SAMPLE_BLOCK = 128 * 8,
	APU_NUMERATOR_NTSC       = 15664,
	APU_DENOMINATOR_NTSC     = 328125,
	APU_NUMERATOR_PAL        = 34176,
	APU_DENOMINATOR_PAL      = 709379
};

typedef struct
{
	int32_t  buffer_size;
	int32_t  lag_master;
	int32_t  lag;
	int32_t  reference_time;
	uint16_t ratio_numerator;
	uint32_t ratio_denominator;
	uint16_t timing_hack_denominator;
	uint32_t ssmp_remainder;
	int16_t* landing_buffer;
} apu_state_t;

extern apu_state_t apu_state;

void SoundInit          (void);
void APUDeinit          (void);
void APUExecute         (void);
void APUTimingSetSpeedup(int8_t ticks);

/* state.c */
size_t APUSaveSize(void);
void   APUSave    (uint8_t** buffer);
void   APULoad    (const uint8_t** buffer);

static inline void InitAPU(void)
{
	ssmp_init();
	apu_state.landing_buffer = NULL;
	SoundInit();
}

static inline void APUFlushSampleBuffer(void)
{
	ssmp_state.extra_clocks &= SSMP_CLOCKS_PER_SAMPLE - 1;
	ssmp_set_output(apu_state.landing_buffer, apu_state.buffer_size >> 1);
}

static inline void APUReset(bool full)
{
	ssmp_reset(full);
	apu_state.reference_time = apu_state.ssmp_remainder = 0;
	APUFlushSampleBuffer();
}

static inline int32_t APUGetClock(void)
{
	return (apu_state.ratio_numerator * (CPUExtra.Cycles - apu_state.reference_time) + apu_state.ssmp_remainder) / apu_state.ratio_denominator;
}

static inline uint8_t APUReadPort(int32_t port) /* Emulated port read at specified time */
{
	return ((uint8_t) ssmp_run_until(APUGetClock())[port]);
}

static inline void APUWritePort(int32_t port, uint8_t byte) /* Emulated port write at specified time */
{
	ssmp_run_until(APUGetClock())[0x10 + port] = byte;
	ssmp_state.ram[0xF4 + port] = byte;
}

static inline int16_t* APUSampleBuffer(void)
{
	return apu_state.landing_buffer;
}

static inline uint16_t APUSampleCount(void)
{
	return ssmp_sample_count();
}

static inline void APUSetDSPMode(bool accurate)
{
	sdsp_set_mode(accurate);
}

static inline void APUSetReferenceTime(int32_t cpu_cycles)
{
	apu_state.reference_time = cpu_cycles;
}

static inline void APUSetAllowTimeOverflow(bool allow_time_overflow)
{
	ssmp_allow_time_overflow(allow_time_overflow);
}

static inline void APUSetDoNotClearCPUIO0(bool do_not_clear_cpuio0)
{
	ssmp_do_not_clear_cpuio0(do_not_clear_cpuio0);
}

static inline void APUSetEnableEchoRAMSeparation(bool enable_echo_ram_separation)
{
	sdsp_enable_echo_ram_separation(enable_echo_ram_separation);
}
