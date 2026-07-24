#pragma once

#include "utils/base.h"

extern const int16_t HalfSinTable[128];

static inline int16_t SinTable(int16_t index)
{
	int16_t value = (int16_t) HalfSinTable[index & 0x7F];

	if (index & 0x80)
		return -value;

	return value;
}

static inline int16_t Cos16s(int16_t angle) /* Cosine extracted from dsp1.c */
{
	int32_t s;
	int16_t angleS8, mulAngle;

	if (angle < 0)
	{
		if (angle == -32768)
			return -32768;

		angle = -angle;
	}

	mulAngle = angle & 0xff;
	mulAngle = mulAngle + (mulAngle << 1);
	angleS8 = ShiftRight16s(angle, 8);
	s = SinTable(0x40 + angleS8) - ShiftRight32s(mulAngle * SinTable(angleS8), 15);

	if (s < -32768)
		s = -32767;

	return (int16_t) s;
}

static inline int16_t Sin16s(int16_t angle) /* Sine extracted from dsp1.c */
{
	int32_t s;
	int16_t angleS8, mulAngle;
	bool neg = false;

	if (angle < 0)
	{
		if (angle == -32768)
			return 0;

		angle = -angle;
		neg = true;
	}

	mulAngle = angle & 0xff;
	mulAngle = mulAngle + (mulAngle << 1);
	angleS8 = ShiftRight16s(angle, 8);
	s = SinTable(angleS8) + ShiftRight32s(mulAngle * SinTable(0x40 + angleS8), 15);

	if (s > 32767)
		s = 32767;

	return (int16_t) (neg ? -s : s);
}

static inline int32_t Sqrt32s(int32_t val) /* Square root by Halleck's method, with Legalize's speedup */
{
	int32_t root = 0;
	int32_t remainder = val;
	int32_t squaredBit = BIT_AT(30);

	if (val < 1)
		return 0;

	while (squaredBit > 0)
	{
		if (remainder >= (squaredBit | root))
		{
			remainder -= (squaredBit | root);
			root  = ShiftRight32s(root, 1);
			root |= squaredBit;
		}
		else
			root = ShiftRight32s(root, 1);

		squaredBit = ShiftRight32s(squaredBit, 2);
	}

	return root;
}

