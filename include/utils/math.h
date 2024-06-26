#pragma once

#include "utils/base.h"

extern const int16_t mulTable[256];
extern const int16_t sinTable[256];

static inline int16_t Cos16s(int16_t angle) /* Cosine extracted from dsp1.c */
{
	int32_t s;
	int16_t angleS8;

	if (angle < 0)
	{
		if (angle == -32768)
			return -32768;

		angle = -angle;
	}

	angleS8 = SIGNED_SHIFT_RIGHT(angle, 8);
	s = sinTable[0x40 + angleS8] - SIGNED_SHIFT_RIGHT(mulTable[angle & 0xff] * sinTable[angleS8], 15);

	if (s < -32768)
		s = -32767;

	return (int16_t) s;
}

static inline int16_t Sin16s(int16_t angle) /* Sine extracted from dsp1.c */
{
	int32_t s;
	int16_t angleS8;
	bool neg = false;

	if (angle < 0)
	{
		if (angle == -32768)
			return 0;

		angle = -angle;
		neg = true;
	}

	angleS8 = SIGNED_SHIFT_RIGHT(angle, 8);
	s = sinTable[angleS8] + SIGNED_SHIFT_RIGHT(mulTable[angle & 0xff] * sinTable[0x40 + angleS8], 15);

	if (s > 32767)
		s = 32767;

	return (int16_t) (neg ? -s : s);
}

static inline int32_t Sqrt32s(int32_t val) /* Square root by Halleck's method, with Legalize's speedup */
{
	int32_t root = 0;
	int32_t remainder = val;
	int32_t squaredBit = SIGNED_SHIFT_LEFT(1, 30);

	if (val < 1)
		return 0;

	while (squaredBit > 0)
	{
		if (remainder >= (squaredBit | root))
		{
			remainder -= (squaredBit | root);
			root  = SIGNED_SHIFT_RIGHT(root, 1);
			root |= squaredBit;
		}
		else
			root = SIGNED_SHIFT_RIGHT(root, 1);

		squaredBit = SIGNED_SHIFT_RIGHT(squaredBit, 2);
	}

	return root;
}

