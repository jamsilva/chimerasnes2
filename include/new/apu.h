#pragma once

#include "utils/base.h"

enum
{
	DECIMALS        = 15,
	RESAMPLER_STEPS = 1 << DECIMALS
};

/* resampler.c */
void    resampler_resize           (int32_t num_samples);
void    resampler_clear            (void);
void    resampler_read             (int16_t* data, int32_t num_samples);
bool    resampler_push             (int16_t* src, int32_t num_samples);
void    resampler_time_ratio_steps (uint32_t ratio_steps);
int32_t resampler_available_samples(void);
