#ifndef CHIMERA_SNES_RESAMPLER_H_
#define CHIMERA_SNES_RESAMPLER_H_

#include <stdlib.h>
#include <string.h>

#include "port.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(x, low, high) (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))
#define short_clamp(n)      ((short) CLAMP((n), -32768, 32767))

typedef struct
{
	int            size;
	int            buffer_size;
	int            start;
	unsigned char* buffer;
	double         step;
	double         frac;
	int            left[4];
	int            right[4];
} Resampler;

void resampler_init(Resampler* r, int num_samples);
void resampler_deinit(Resampler* r);
void resampler_time_ratio(Resampler* r, double ratio);
void resampler_clear(Resampler* r);
void resampler_read(Resampler* r, short* data, int num_samples);
bool8 resampler_push(Resampler* r, short* src, int num_samples);
int  resampler_max_write(Resampler* r);
void resampler_resize(Resampler* r, int num_samples);
int  resampler_avail(Resampler* r);

#endif
