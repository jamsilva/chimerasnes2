#include "new/apu.h"

#include "utils/math.h"

static struct
{
	uint32_t step;
	uint32_t inv_step;
	uint32_t frac;
	int32_t  used;
	int32_t  capacity;
	int32_t  start;
	int32_t  left;
	int32_t  right;
	uint8_t* buffer;
} resampler;

static inline int32_t resampler_lerp(int32_t t, int32_t a, int32_t b)
{
	return (((b - a) * t) >> DECIMALS) + a;
}

void resampler_resize(int32_t num_samples)
{
	num_samples <<= 1;

	if (resampler.buffer && num_samples != resampler.capacity)
		free(resampler.buffer);

	if (num_samples == 0)
	{
		resampler.buffer = NULL;
		return;
	}

	if (num_samples != resampler.capacity)
	{
		resampler.capacity = num_samples;
		resampler.buffer = (uint8_t*) calloc(resampler.capacity, 1);
	}

	resampler_clear();
}

void resampler_clear(void)
{
	resampler.used = resampler.start = 0;
	resampler.frac = 0;
	resampler.left = 0;
	resampler.right = 0;
}

void resampler_read(int16_t* data, int32_t num_samples)
{
	int32_t  i_position = resampler.start >> 1;
	int16_t* buffer = (int16_t*) resampler.buffer;
	int32_t  o_position = 0;
	int32_t  consumed = 0;
	int32_t  max_samples = (resampler.capacity >> 1);

	while (o_position < num_samples && consumed < resampler.capacity)
	{
		if (resampler.step == RESAMPLER_STEPS)
		{
			data[o_position]     = buffer[i_position];
			data[o_position + 1] = buffer[i_position + 1];
			o_position += 2;
			i_position += 2;

			if (i_position >= max_samples)
				i_position -= max_samples;

			consumed += 2;
			continue;
		}

		while (resampler.frac <= RESAMPLER_STEPS && o_position < num_samples)
		{
			data[o_position]     = resampler_lerp(resampler.frac, resampler.left,  buffer[i_position]);
			data[o_position + 1] = resampler_lerp(resampler.frac, resampler.right, buffer[i_position + 1]);
			o_position += 2;
			resampler.frac += resampler.step;
		}

		if (resampler.frac > RESAMPLER_STEPS)
		{
			resampler.frac -= RESAMPLER_STEPS;
			resampler.left  = buffer[i_position];
			resampler.right = buffer[i_position + 1];
			i_position += 2;

			if (i_position >= max_samples)
				i_position -= max_samples;

			consumed += 2;
		}
	}

	resampler.used  -= consumed << 1;
	resampler.start += consumed << 1;

	if (resampler.start >= resampler.capacity)
		resampler.start -= resampler.capacity;
}

bool resampler_push(int16_t* src, int32_t num_samples)
{
	int32_t bytes, end, first_write_size;
	int32_t space = resampler.capacity - resampler.used;
	uint8_t* src_ring;
	bytes = num_samples << 1;

	if (space < bytes)
		return false;

	src_ring = (uint8_t*) src;
	end = (resampler.start + resampler.used) % resampler.capacity;
	first_write_size = MinN(bytes, resampler.capacity - end);
	memcpy(resampler.buffer + end, src_ring, first_write_size);

	if (bytes > first_write_size)
		memcpy(resampler.buffer, src_ring + first_write_size, bytes - first_write_size);

	resampler.used += bytes;
	return true;
}

void resampler_time_ratio_steps(uint32_t ratio_steps)
{
	resampler.step = ratio_steps;
	resampler.inv_step = (RESAMPLER_STEPS * RESAMPLER_STEPS) / ratio_steps;
	resampler_clear();
}

int32_t resampler_available_samples(void)
{
	return (((resampler.used >> 2) * resampler.inv_step) - ((resampler.frac * resampler.inv_step) >> DECIMALS)) >> (DECIMALS - 1);
}
