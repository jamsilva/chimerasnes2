#include <stdbool.h>

#include "resampler.h"
#include "utils/base.h"

static double hermite(double mu1, double a, double b, double c, double d)
{
	const double tension = 0.0; //-1 = low, 0 = normal, 1 = high
	const double bias    = 0.0; //-1 = left, 0 = even, 1 = right

	double mu2, mu3, m0, m1, a0, a1, a2, a3;

	mu2 = mu1 * mu1;
	mu3 = mu2 * mu1;

	m0 = (b - a) * (1 + bias) * (1 - tension) / 2;
	m0 += (c - b) * (1 - bias) * (1 - tension) / 2;
	m1 = (c - b) * (1 + bias) * (1 - tension) / 2;
	m1 += (d - c) * (1 - bias) * (1 - tension) / 2;

	a0 = +2 * mu3 - 3 * mu2 + 1;
	a1 = mu3 - 2 * mu2 + mu1;
	a2 = mu3 - mu2;
	a3 = -2 * mu3 + 3 * mu2;

	return (a0 * b) + (a1 * m0) + (a2 * m1) + (a3 * c);
}

void resampler_init(Resampler* r, int num_samples)
{
	r->buffer_size = num_samples << 1;
	r->buffer = (unsigned char*) malloc(sizeof(unsigned char) * r->buffer_size);
	memset(r->buffer, 0, r->buffer_size);
	r->size  = 0;
	r->start = 0;
	r->frac = 0.0;
}

void resampler_deinit(Resampler* r)
{
	free(r->buffer);
}

void resampler_time_ratio(Resampler* r, double ratio)
{
	r->step = ratio;
	resampler_clear(r);
}

void resampler_clear(Resampler* r)
{
	r->start = 0;
	r->size = 0;
	r->frac = 0;
	r->left[0] = r->left[1] = r->left[2] = r->left[3] = 0;
	r->right[0] = r->right[1] = r->right[2] = r->right[3] = 0;
	memset(r->buffer, 0, r->buffer_size);
}

void resampler_read(Resampler* r, short* data, int num_samples)
{
	int    i_position      = r->start >> 1;
	short* internal_buffer = (short*) r->buffer;
	int    o_position      = 0;
	int    consumed        = 0;

	while (o_position < num_samples)
	{
		while (r->frac <= 1.0 && o_position < num_samples)
		{
			data[o_position]     = Clamp16s(hermite(r->frac, r->left[0], r->left[1], r->left[2], r->left[3]));
			data[o_position + 1] = Clamp16s(hermite(r->frac, r->right[0], r->right[1], r->right[2], r->right[3]));

			o_position += 2;

			r->frac += r->step;
		}

		if (consumed >= r->buffer_size)
			break;

		if (r->frac > 1.0)
		{
			r->frac -= 1.0;

			int s_left  = internal_buffer[i_position];
			int s_right = internal_buffer[i_position + 1];

			r->left[0] = r->left[1];
			r->left[1] = r->left[2];
			r->left[2] = r->left[3];
			r->left[3] = s_left;

			r->right[0] = r->right[1];
			r->right[1] = r->right[2];
			r->right[2] = r->right[3];
			r->right[3] = s_right;

			i_position = (i_position + 2) % (r->buffer_size >> 1);
			consumed += 2;
		}
	}

	r->size -= consumed << 1;
	r->start = (r->start + (consumed << 1)) % r->buffer_size;
}

bool8 resampler_push(Resampler* r, short* src, int num_samples)
{
	if (resampler_max_write(r) < num_samples)
		return false;

	int bytes = num_samples << 1;
	unsigned char* usrc = (unsigned char*) src;

	if (r->buffer_size - r->size < bytes)
		return false;

	int end = (r->start + r->size) % r->buffer_size;
	int first_write_size = MinN(bytes, r->buffer_size - end);

	memcpy(r->buffer + end, usrc, first_write_size);

	if (bytes > first_write_size)
		memcpy(r->buffer, usrc + first_write_size, bytes - first_write_size);

	r->size += bytes;
	return true;
}

int resampler_max_write(Resampler* r)
{
	return (r->buffer_size - r->size) >> 1;
}

void resampler_resize(Resampler* r, int num_samples)
{
	free(r->buffer);
	r->buffer_size = r->size;
	r->buffer = (unsigned char*) malloc(sizeof(unsigned char) * r->buffer_size);
	memset(r->buffer, 0, r->buffer_size);
	r->size = 0;
	r->start = 0;
}

int resampler_avail(Resampler* r)
{
	int a = ((int) ((double) (r->size >> 2) + 1.0 - r->frac) / r->step) * 2;
	return a >= 0 ? a : 0;
}
