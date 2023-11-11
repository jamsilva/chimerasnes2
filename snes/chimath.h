#ifndef CHISNES_MATH_H_
#define CHISNES_MATH_H_

#include "port.h"

#define AbsN(v) \
	((v) <  0  ? -(v) : (v))

#define MinN(a, b) \
	((a) < (b) ?  (a) : (b))

#define MaxN(a, b) \
	((a) > (b) ?  (a) : (b))

extern const int16_t atanTable[256];
extern const int16_t mulTable[256];
extern const int16_t sinTable[256];

int16_t Atan16s(int16_t x, int16_t y);
int16_t Cos16s(int16_t angle);
int16_t Sin16s(int16_t angle);
int32_t Sqrt32s(int32_t val);
#endif
