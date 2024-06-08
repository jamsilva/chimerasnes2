#include "new/cx4.h"

#include "utils/math.h"

#include "memmap.h"
#include "ppu.h"
#include "getset.h"

static uint8_t Cx4TestPattern[] =
{
	0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0xff,
	0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0x00,
	0xff, 0xff, 0x00, 0x00, 0x80, 0xff, 0xff, 0x7f,
	0x00, 0x80, 0x00, 0xff, 0x7f, 0x00, 0xff, 0x7f,
	0xff, 0x7f, 0xff, 0xff, 0x00, 0x00, 0x01, 0xff,
	0xff, 0xfe, 0x00, 0x01, 0x00, 0xff, 0xfe, 0x00
};

static const int8_t Cx4AtanTable[256] =
{
	0,   1,   1,   2,   3,   3,   4,   4,   5,   6,   6,   7,   8,   8,   9,   10,
	10,  11,  11,  12,  13,  13,  14,  15,  15,  16,  16,  17,  18,  18,  19,  20,
	20,  21,  21,  22,  23,  23,  24,  25,  25,  26,  26,  27,  28,  28,  29,  29,
	30,  31,  31,  32,  33,  33,  34,  34,  35,  36,  36,  37,  37,  38,  39,  39,
	40,  40,  41,  42,  42,  43,  43,  44,  44,  45,  46,  46,  47,  47,  48,  49,
	49,  50,  50,  51,  51,  52,  53,  53,  54,  54,  55,  55,  56,  57,  57,  58,
	58,  59,  59,  60,  60,  61,  62,  62,  63,  63,  64,  64,  65,  65,  66,  66,
	67,  67,  68,  69,  69,  70,  70,  71,  71,  72,  72,  73,  73,  74,  74,  75,
	75,  76,  76,  77,  77,  78,  78,  79,  79,  80,  80,  81,  81,  82,  82,  83,
	83,  84,  84,  85,  85,  86,  86,  86,  87,  87,  88,  88,  89,  89,  90,  90,
	91,  91,  92,  92,  92,  93,  93,  94,  94,  95,  95,  96,  96,  96,  97,  97,
	98,  98,  99,  99,  99,  100, 100, 101, 101, 101, 102, 102, 103, 103, 104, 104,
	104, 105, 105, 106, 106, 106, 107, 107, 108, 108, 108, 109, 109, 109, 110, 110,
	111, 111, 111, 112, 112, 113, 113, 113, 114, 114, 114, 115, 115, 115, 116, 116,
	117, 117, 117, 118, 118, 118, 119, 119, 119, 120, 120, 120, 121, 121, 121, 122,
	122, 122, 123, 123, 123, 124, 124, 124, 125, 125, 125, 126, 126, 126, 127, 127
};

static inline int16_t Cx4CosToSinAngle(int16_t angle)
{
	return (angle + 0x7f) & 0x1ff;
}

static inline int16_t Cx4Atan(int16_t x, int16_t y) /* Arc-tangent extracted from cx4.c */
{
	int32_t absAtan;
	int32_t x1, y1;

	if (x == 0)
		return 0;

	x1 = AbsN(x);
	y1 = AbsN(y);

	if (x1 > y1)
		absAtan = Cx4AtanTable[(uint8_t) (SignedShiftLeftN(y1, 8) / x1)];
	else
		absAtan = Cx4AtanTable[(uint8_t) (SignedShiftLeftN(x1, 8) / y1)];

	if ((x < 0) ^ (y < 0))
		return -absAtan;

	return absAtan;
}

static inline int32_t SAR32s(const int32_t b, const int32_t n)
{
	if (b < 0)
		return (b >> n) | (~0u << (32 - n));

	return b >> n;
}

static inline int64_t SAR64s(const int64_t b, const int32_t n)
{
	if (b < 0)
		return (b >> n) | (~0u << (64 - n));

	return b >> n;
}

static void Cx4TransfWireFrameCommon()
{
	Cx4.X = Cx4.FXValW;
	Cx4.Y = Cx4.FYValW;

	/* Rotate X */
	Cx4.TanVal = SignedShiftLeftN(-Cx4.FX2ValW, 9);
	Cx4.Y2 = SignedShiftRightN(Cx4.Y * Cos16s(Cx4.TanVal) - Cx4.Z * Sin16s(Cx4.TanVal), 15);
	Cx4.Z2 = SignedShiftRightN(Cx4.Y * Sin16s(Cx4.TanVal) + Cx4.Z * Cos16s(Cx4.TanVal), 15);

	/* Rotate Y */
	Cx4.TanVal = SignedShiftLeftN(-Cx4.FY2ValW, 9);
	Cx4.X2 = SignedShiftRightN(Cx4.X * Cos16s(Cx4.TanVal) + Cx4.Z2 * Sin16s(Cx4.TanVal), 15);
	Cx4.Z = SignedShiftRightN(Cx4.X * -Sin16s(Cx4.TanVal) + Cx4.Z2 * Cos16s(Cx4.TanVal), 15);

	/* Rotate Z */
	Cx4.TanVal = SignedShiftLeftN(-Cx4.FDistW, 9);
	Cx4.X = SignedShiftRightN(Cx4.X2 * Cos16s(Cx4.TanVal) - Cx4.Y2 * Sin16s(Cx4.TanVal), 15);
	Cx4.Y = SignedShiftRightN(Cx4.X2 * Sin16s(Cx4.TanVal) + Cx4.Y2 * Cos16s(Cx4.TanVal), 15);
}

static void Cx4TransfWireFrame()
{
	int32_t scale, div;
	Cx4.Z = Cx4.FZValW - 0x95;
	Cx4TransfWireFrameCommon();

	/* Scale */
	scale = (int32_t) Cx4.FScaleW * 0x95;
	div = (0x90 * ((int32_t) Cx4.Z + 0x95));
	Cx4.FXValW = (int16_t) (Cx4.X * scale / div);
	Cx4.FYValW = (int16_t) (Cx4.Y * scale / div);
}

static void Cx4TransfWireFrame2()
{
	Cx4.Z = Cx4.FZValW;
	Cx4TransfWireFrameCommon();

	/* Scale */
	Cx4.FXValW = (int16_t) SignedShiftRightN((int32_t) Cx4.X * Cx4.FScaleW, 8);
	Cx4.FYValW = (int16_t) SignedShiftRightN((int32_t) Cx4.Y * Cx4.FScaleW, 8);
}

static void Cx4CalcWireFrame()
{
	Cx4.FXValW = Cx4.FX2ValW - Cx4.FXValW;
	Cx4.FYValW = Cx4.FY2ValW - Cx4.FYValW;

	if (AbsN(Cx4.FXValW) > AbsN(Cx4.FYValW))
	{
		Cx4.FDistW = AbsN(Cx4.FXValW) + 1;
		Cx4.FYValW = (int16_t) (SignedShiftLeftN((int32_t) Cx4.FYValW, 8) / AbsN(Cx4.FXValW));

		if (Cx4.FXValW < 0)
			Cx4.FXValW = -256;
		else
			Cx4.FXValW = 256;
	}
	else if (Cx4.FYValW != 0)
	{
		Cx4.FDistW = AbsN(Cx4.FYValW) + 1;
		Cx4.FXValW = (int16_t) (SignedShiftLeftN((int32_t) Cx4.FXValW, 8) / AbsN(Cx4.FYValW));

		if (Cx4.FYValW < 0)
			Cx4.FYValW = -256;
		else
			Cx4.FYValW = 256;
	}
	else
		Cx4.FDistW = 0;
}

static void Cx4ConvOAM()
{
	uint16_t globalX, globalY;
	uint8_t* OAMptr2;
	int16_t SprX, SprY;
	uint8_t SprName, SprAttr, SprCount, offset;
	uint8_t* m;
	int32_t prio, i;
	uint8_t* OAMptr = Cx4.RAM + (Cx4.RAM[0x626] << 2);

	for (m = Cx4.RAM + 0x1fd; m > OAMptr; m -= 4)
		*m = 0xe0; /* Clear OAM-to-be */

	if (Cx4.RAM[0x0620] == 0)
		return;

	globalX = Read16u(Cx4.RAM + 0x0621);
	globalY = Read16u(Cx4.RAM + 0x0623);
	OAMptr2 = Cx4.RAM + 0x200 + (Cx4.RAM[0x626] >> 2);
	SprCount = 128 - Cx4.RAM[0x626];
	offset = (Cx4.RAM[0x626] & 3) << 1;

	for (prio = 0x30; prio >= 0; prio -= 0x10)
	{
		uint8_t* srcptr = Cx4.RAM + 0x220;

		for (i = Cx4.RAM[0x0620]; i > 0 && SprCount > 0; i--, srcptr += 16)
		{
			uint8_t* sprptr;

			if ((srcptr[4] & 0x30) != prio)
				continue;

			SprX = Read16u(srcptr) - globalX;
			SprY = Read16u(srcptr + 2) - globalY;
			SprName = srcptr[5];
			SprAttr = srcptr[4] | srcptr[0x06];
			sprptr = GetMemPointer(Read24u(srcptr + 7));

			if (*sprptr != 0)
			{
				int32_t SprCnt;
				int16_t X, Y;

				for (SprCnt = *sprptr++; SprCnt > 0 && SprCount > 0; SprCnt--, sprptr += 4)
				{
					X = (int8_t) sprptr[1];

					if (SprAttr & 0x40) /* flip X */
						X = -X - ((sprptr[0] & 0x20) ? 16 : 8);

					X += SprX;

					if (X < -16 || X > 272)
						continue;

					Y = (int8_t) sprptr[2];

					if (SprAttr & 0x80)
						Y = -Y - ((sprptr[0] & 0x20) ? 16 : 8);

					Y += SprY;

					if (Y < -16 || Y > 224)
						continue;

					OAMptr[0] = X & 0xff;
					OAMptr[1] = (uint8_t) Y;
					OAMptr[2] = SprName + sprptr[3];
					OAMptr[3] = SprAttr ^ (sprptr[0] & 0xc0);
					*OAMptr2 &= ~(3 << offset);

					if (X & 0x100)
						*OAMptr2 |= 1 << offset;

					if (sprptr[0] & 0x20)
						*OAMptr2 |= 2 << offset;

					OAMptr += 4;
					SprCount--;
					offset = (offset + 2) & 6;

					if (offset == 0)
						OAMptr2++;
				}
			}
			else if (SprCount > 0)
			{
				OAMptr[0] = (uint8_t) SprX;
				OAMptr[1] = (uint8_t) SprY;
				OAMptr[2] = SprName;
				OAMptr[3] = SprAttr;
				*OAMptr2 &= ~(3 << offset);

				if (SprX & 0x100)
					*OAMptr2 |= 3 << offset;
				else
					*OAMptr2 |= 2 << offset;

				OAMptr += 4;
				SprCount--;
				offset = (offset + 2) & 6;

				if (offset == 0)
					OAMptr2++;
			}
		}
	}
}

static void Cx4DoScaleRotate(int32_t row_padding)
{
	int16_t  A, B, C, D;
	uint8_t  w, h;
	int32_t  Cx, Cy;
	int32_t  LineX, LineY;
	uint32_t X, Y;
	int32_t  outidx = 0;
	int32_t  x, y;
	uint8_t  bit = 0x80;
	int32_t  XScale = Read16u(Cx4.RAM + 0x1f8f);
	int32_t  YScale = Read16u(Cx4.RAM + 0x1f92);

	/* Calculate matrix */
	if (XScale & 0x8000)
		XScale = 0x7fff;

	if (YScale & 0x8000)
		YScale = 0x7fff;

	if (Read16u(Cx4.RAM + 0x1f80) == 0) /* no rotation */
	{
		A = (int16_t) XScale;
		B = 0;
		C = 0;
		D = (int16_t) YScale;
	}
	else if (Read16u(Cx4.RAM + 0x1f80) == 128) /* 90 degree rotation */
	{
		A = 0;
		B = (int16_t) -YScale;
		C = (int16_t)  XScale;
		D = 0;
	}
	else if (Read16u(Cx4.RAM + 0x1f80) == 256) /* 180 degree rotation */
	{
		A = (int16_t) -XScale;
		B = 0;
		C = 0;
		D = (int16_t) -YScale;
	}
	else if (Read16u(Cx4.RAM + 0x1f80) == 384) /* 270 degree rotation */
	{
		A = 0;
		B = (int16_t)  YScale;
		C = (int16_t) -XScale;
		D = 0;
	}
	else
	{
		int16_t AngleS = (Read16u(Cx4.RAM + 0x1f80) + 1) & 0x1ff;
		int16_t AngleC = SignedShiftRightN(Cx4CosToSinAngle(AngleS), 1);
		AngleS = SignedShiftRightN(AngleS, 1);
		A = (int16_t)   SAR32s(sinTable[AngleC] * XScale, 15);
		B = (int16_t) (-SAR32s(sinTable[AngleS] * YScale, 15));
		C = (int16_t)   SAR32s(sinTable[AngleS] * XScale, 15);
		D = (int16_t)   SAR32s(sinTable[AngleC] * YScale, 15);
	}

	/* Calculate Pixel Resolution */
	w = Cx4.RAM[0x1f89] & ~7;
	h = Cx4.RAM[0x1f8c] & ~7;

	/* Clear the output RAM */
	memset(Cx4.RAM, 0, (w + row_padding / 4) * h / 2);
	Cx = Read16s(Cx4.RAM + 0x1f83);
	Cy = Read16s(Cx4.RAM + 0x1f86);

	/* Calculate start position (i.e. (Ox, Oy) = (0, 0))
	 * The low 12 bits are fractional, so (Cx<<12) gives us the Cx we want in
	 * the function. We do Cx*A etc normally because the matrix parameters
	 * already have the fractional parts. */
	LineX = (Cx << 12) - Cx * A - Cx * B;
	LineY = (Cy << 12) - Cy * C - Cy * D;

	for (y = 0; y < h; y++) /* Start loop */
	{
		X = LineX;
		Y = LineY;

		for (x = 0; x < w; x++)
		{
			if ((X >> 12) < w && (Y >> 12) < h)
			{
				uint32_t addr = (Y >> 12) * w + (X >> 12);
				uint8_t byte = Cx4.RAM[0x600 + (addr >> 1)];

				if (addr & 1)
					byte >>= 4;

				/* De-bitplanify */
				if (byte & 1)
					Cx4.RAM[outidx] |= bit;

				if (byte & 2)
					Cx4.RAM[outidx + 1] |= bit;

				if (byte & 4)
					Cx4.RAM[outidx + 16] |= bit;

				if (byte & 8)
					Cx4.RAM[outidx + 17] |= bit;
			}

			bit >>= 1;

			if (bit == 0)
			{
				bit = 0x80;
				outidx += 32;
			}

			X += A; /* Add 1 to output x => add an A and a C */
			Y += C;
		}

		outidx += 2 + row_padding;

		if (outidx & 0x10)
			outidx &= ~0x10;
		else
			outidx -= w * 4 + row_padding;

		LineX += B; /* Add 1 to output y => add a B and a D */
		LineY += D;
	}
}

static void Cx4DrawLine(int32_t X1, int32_t Y1, int16_t Z1, int32_t X2, int32_t Y2, int16_t Z2, uint8_t Color)
{
	int32_t i;

	/* Transform coordinates */
	Cx4.FXValW = (int16_t) X1;
	Cx4.FYValW = (int16_t) Y1;
	Cx4.FZValW = Z1;
	Cx4.FScaleW = Cx4.RAM[0x1f90];
	Cx4.FX2ValW = Cx4.RAM[0x1f86];
	Cx4.FY2ValW = Cx4.RAM[0x1f87];
	Cx4.FDistW = Cx4.RAM[0x1f88];
	Cx4TransfWireFrame2();
	X1 = SignedShiftLeftN(Cx4.FXValW + 48, 8);
	Y1 = SignedShiftLeftN(Cx4.FYValW + 48, 8);
	Cx4.FXValW = (int16_t) X2;
	Cx4.FYValW = (int16_t) Y2;
	Cx4.FZValW = Z2;
	Cx4TransfWireFrame2();
	X2 = SignedShiftLeftN(Cx4.FXValW + 48, 8);
	Y2 = SignedShiftLeftN(Cx4.FYValW + 48, 8);

	/* Get line info */
	Cx4.FXValW  = (int16_t) SignedShiftRightN(X1, 8);
	Cx4.FYValW  = (int16_t) SignedShiftRightN(Y1, 8);
	Cx4.FX2ValW = (int16_t) SignedShiftRightN(X2, 8);
	Cx4.FY2ValW = (int16_t) SignedShiftRightN(Y2, 8);
	Cx4CalcWireFrame();
	X2 = (int16_t) Cx4.FXValW;
	Y2 = (int16_t) Cx4.FYValW;

	/* Render line */
	for (i = Cx4.FDistW ? Cx4.FDistW : 1; i > 0; i--) /*.loop */
	{
		if (X1 > 0xff && Y1 > 0xff && X1 < 0x6000 && Y1 < 0x6000)
		{
			uint16_t addr = (((Y1 >> 8) >> 3) << 8) - (((Y1 >> 8) >> 3) << 6) + (((X1 >> 8) >> 3) << 4) + ((Y1 >> 8) & 7) * 2;
			uint8_t bit = 0x80 >> ((X1 >> 8) & 7);
			Cx4.RAM[addr + 0x300] &= ~bit;
			Cx4.RAM[addr + 0x301] &= ~bit;

			if (Color & 1)
				Cx4.RAM[addr + 0x300] |= bit;

			if (Color & 2)
				Cx4.RAM[addr + 0x301] |= bit;
		}

		X1 += X2;
		Y1 += Y2;
	}
}

static void Cx4DrawWireFrame()
{
	uint8_t* line = GetMemPointer(Read24u(Cx4.RAM + 0x1f80));
	uint8_t* point1;
	uint8_t* point2;
	int16_t X1, Y1, Z1;
	int16_t X2, Y2, Z2;
	uint8_t Color;
	int32_t i;

	for (i = Cx4.RAM[0x0295]; i > 0; i--, line += 5)
	{
		if (line[0] == 0xff && line[1] == 0xff)
		{
			uint8_t* tmp = line - 5;

			while (tmp[2] == 0xff && tmp[3] == 0xff)
				tmp -= 5;

			point1 = GetMemPointer((Cx4.RAM[0x1f82] << 16) | (tmp[2] << 8) | tmp[3]);
		}
		else
			point1 = GetMemPointer((Cx4.RAM[0x1f82] << 16) | (line[0] << 8) | line[1]);

		point2 = GetMemPointer((Cx4.RAM[0x1f82] << 16) | (line[2] << 8) | line[3]);
		X1 = (point1[0] << 8) | point1[1];
		Y1 = (point1[2] << 8) | point1[3];
		Z1 = (point1[4] << 8) | point1[5];
		X2 = (point2[0] << 8) | point2[1];
		Y2 = (point2[2] << 8) | point2[3];
		Z2 = (point2[4] << 8) | point2[5];
		Color = line[4];
		Cx4DrawLine(X1, Y1, Z1, X2, Y2, Z2, Color);
	}
}

static void Cx4TransformLines()
{
	int32_t i;
	uint8_t* ptr = Cx4.RAM;
	uint8_t* ptr2;
	Cx4.FX2ValW = Cx4.RAM[0x1f83];
	Cx4.FY2ValW = Cx4.RAM[0x1f86];
	Cx4.FDistW = Cx4.RAM[0x1f89];
	Cx4.FScaleW = Cx4.RAM[0x1f8c];

	/* transform vertices */

	for (i = Read16u(Cx4.RAM + 0x1f80); i > 0; i--, ptr += 0x10)
	{
		Cx4.FXValW = Read16u(ptr + 1);
		Cx4.FYValW = Read16u(ptr + 5);
		Cx4.FZValW = Read16u(ptr + 9);
		Cx4TransfWireFrame();

		/* displace */
		Write16u(ptr + 1, Cx4.FXValW + 0x80);
		Write16u(ptr + 5, Cx4.FYValW + 0x50);
	}

	Write16u(Cx4.RAM + 0x600, 23);
	Write16u(Cx4.RAM + 0x602, 0x60);
	Write16u(Cx4.RAM + 0x605, 0x40);
	Write16u(Cx4.RAM + 0x600 + 8, 23);
	Write16u(Cx4.RAM + 0x602 + 8, 0x60);
	Write16u(Cx4.RAM + 0x605 + 8, 0x40);
	ptr = Cx4.RAM + 0xb02;
	ptr2 = Cx4.RAM;

	for (i = Read16u(Cx4.RAM + 0xb00); i > 0; i--, ptr += 2, ptr2 += 8)
	{
		Cx4.FXValW = Read16u(Cx4.RAM + (ptr[0] << 4) + 1);
		Cx4.FYValW = Read16u(Cx4.RAM + (ptr[0] << 4) + 5);
		Cx4.FX2ValW = Read16u(Cx4.RAM + (ptr[1] << 4) + 1);
		Cx4.FY2ValW = Read16u(Cx4.RAM + (ptr[1] << 4) + 5);
		Cx4CalcWireFrame();
		Write16u(ptr2 + 0x600, Cx4.FDistW ? Cx4.FDistW : 1);
		Write16u(ptr2 + 0x602, Cx4.FXValW);
		Write16u(ptr2 + 0x605, Cx4.FYValW);
	}
}

static inline uint16_t Cx4BitmapData(uint16_t index)
{
	return ((index & 7u) << 1) | ((index & ~7u) << 6);
}

static void Cx4BitPlaneWave()
{
	uint8_t* dst = Cx4.RAM;
	uint32_t waveptr = Cx4.RAM[0x1f83];
	uint16_t mask1 = 0xc0c0;
	uint16_t mask2 = 0x3f3f;
	uint16_t i, j;

	for (j = 0; j < 0x20; j++, dst += 16)
	{
		uint8_t* base = Cx4.RAM + (0xa00 | ((j & 1) << 4));

		do
		{
			int16_t height = (-((int8_t) Cx4.RAM[waveptr + 0xb00]) - 16) * 2;

			for (i = 0; i < 40; i++)
			{
				uint16_t tmp = Read16u(dst + Cx4BitmapData(i)) & mask2;

				if (height >= 0)
				{
					if (height < 16)
						tmp |= mask1 & Read16u(base + height);
					else
						tmp |= mask1 & 0xff00;
				}

				Write16u(dst + Cx4BitmapData(i), tmp);
				height += 2;
			}

			waveptr = (waveptr + 1) & 0x7f;
			mask1 = (mask1 >> 2) | (mask1 << 6);
			mask2 = (mask2 >> 2) | (mask2 << 6);
		} while (mask1 != 0xc0c0);
	}
}

static void Cx4SprDisintegrate()
{
	uint32_t x, y, i, j;
	uint8_t width = Cx4.RAM[0x1f89];
	uint8_t height = Cx4.RAM[0x1f8c];
	int32_t Cx = Read16s(Cx4.RAM + 0x1f80);
	int32_t Cy = Read16s(Cx4.RAM + 0x1f83);
	int32_t scaleX = Read16s(Cx4.RAM + 0x1f86);
	int32_t scaleY = Read16s(Cx4.RAM + 0x1f8f);
	uint32_t StartX = -Cx * scaleX + (Cx << 8);
	uint32_t StartY = -Cy * scaleY + (Cy << 8);
	uint8_t* src = Cx4.RAM + 0x600;
	memset(Cx4.RAM, 0, width * height / 2);

	for (y = StartY, i = 0; i < height; i++, y += scaleY)
	{
		for (x = StartX, j = 0; j < width; j++, x += scaleX)
		{
			if ((x >> 8) < width && (y >> 8) < height && (y >> 8) * width + (x >> 8) < 0x2000)
			{
				uint8_t pixel = (j & 1) ? (*src >> 4) : *src;
				int32_t idx = (y >> 11) * width * 4 + (x >> 11) * 32 + ((y >> 8) & 7) * 2;
				uint8_t mask = 0x80 >> ((x >> 8) & 7);

				if (pixel & 1)
					Cx4.RAM[idx] |= mask;

				if (pixel & 2)
					Cx4.RAM[idx + 1] |= mask;

				if (pixel & 4)
					Cx4.RAM[idx + 16] |= mask;

				if (pixel & 8)
					Cx4.RAM[idx + 17] |= mask;
			}

			if (j & 1)
				src++;
		}
	}
}

static void Cx4ProcessSprites()
{
	switch (Cx4.RAM[0x1f4d])
	{
		case 0x00: /* Build OAM */
			Cx4ConvOAM();
			break;
		case 0x03: /* Scale/Rotate */
			Cx4DoScaleRotate(0);
			break;
		case 0x05: /* Transform Lines */
			Cx4TransformLines();
			break;
		case 0x07: /* Scale/Rotate */
			Cx4DoScaleRotate(64);
			break;
		case 0x08: /* Draw wireframe */
			Cx4DrawWireFrame();
			break;
		case 0x0b: /* Disintegrate */
			Cx4SprDisintegrate();
			break;
		case 0x0c: /* Wave */
			Cx4BitPlaneWave();
			break;
		default:
			break;
	}
}

uint8_t Cx4Get(uint16_t Address)
{
	if (Address == 0x7f5e)
		return 0;

	return Memory->FillRAM[Address];
}

void Cx4Set(uint8_t byte, uint16_t Address)
{
	int32_t i, tmp;
	Memory->FillRAM[Address] = byte;

	if (Address == 0x7f47)
	{
		/* memmove required: Can overlap arbitrarily [Neb] */
		memmove(Cx4.RAM + (Read16u(Cx4.RAM + 0x1f45) & 0x1fff), GetMemPointer(Read24u(Cx4.RAM + 0x1f40)), Read16u(Cx4.RAM + 0x1f43));
		return;
	}

	if (Address != 0x7f4f)
		return;

	if (Cx4.RAM[0x1f4d] == 0x0e && byte < 0x40 && (byte & 3) == 0)
	{
		Cx4.RAM[0x1f80] = byte >> 2;
		return;
	}

	switch (byte)
	{
		case 0x00: /* Sprite */
			Cx4ProcessSprites();
			break;
		case 0x01: /* Draw wireframe */
			memset(Cx4.RAM + 0x300, 0, 16 * 12 * 3 * 4);
			Cx4DrawWireFrame();
			break;
		case 0x05: /* Propulsion (?) */
			tmp = 0x10000;

			if (Read16u(Cx4.RAM + 0x1f83))
				tmp = SAR32s((tmp / Read16u(Cx4.RAM + 0x1f83)) * Read16u(Cx4.RAM + 0x1f81), 8);

			Write16u(Cx4.RAM + 0x1f80, (uint16_t) tmp);
			break;
		case 0x0d: /* Set vector length */
			Cx4.FXVal1 = Read16u(Cx4.RAM + 0x1f80);
			Cx4.FYVal1 = Read16u(Cx4.RAM + 0x1f83);
			Cx4.FDistVal1 = Read16u(Cx4.RAM + 0x1f86);
			Cx4.TanVal = Cx4.FDistVal1 / Sqrt32s((int32_t) Cx4.FYVal1 * Cx4.FYVal1 + (int32_t) Cx4.FXVal1 * Cx4.FXVal1);
			Cx4.FYVal1 = (int16_t) (((int32_t) Cx4.FYVal1 * Cx4.TanVal * 99) / 100);
			Cx4.FXVal1 = (int16_t) (((int32_t) Cx4.FXVal1 * Cx4.TanVal * 98) / 100);
			Write16u(Cx4.RAM + 0x1f89, Cx4.FXVal1);
			Write16u(Cx4.RAM + 0x1f8c, Cx4.FYVal1);
			break;
		case 0x10: /* Polar to rectangular */
		{
			int16_t AngleS = (Read16u(Cx4.RAM + 0x1f80) + 1) & 0x1ff;
			int16_t AngleC = Cx4CosToSinAngle(AngleS) >> 1;
			int32_t r1 = Read16u(Cx4.RAM + 0x1f83);
			AngleS >>= 1;

			if (r1 & 0x8000)
				r1 |= ~0x7fff;
			else
				r1 &= 0x7fff;

			r1 <<= 1;
			tmp = SAR32s(r1 * sinTable[AngleC], 16);
			Write24u(Cx4.RAM + 0x1f86, tmp);
			tmp = SAR32s(r1 * sinTable[AngleS], 16);
			Write24u(Cx4.RAM + 0x1f89, (tmp - SAR32s(tmp, 6)));
			break;
		}
		case 0x13: /* Polar to rectangular */
		{
			int16_t AngleS = (Read16u(Cx4.RAM + 0x1f80) + 1) & 0x1ff;
			int16_t AngleC = Cx4CosToSinAngle(AngleS) >> 1;
			AngleS >>= 1;
			tmp = SAR32s((int32_t) Read16u(Cx4.RAM + 0x1f83) * sinTable[AngleC] * 2, 8);
			Write24u(Cx4.RAM + 0x1f86, tmp);
			tmp = SAR32s((int32_t) Read16u(Cx4.RAM + 0x1f83) * sinTable[AngleS] * 2, 8);
			Write24u(Cx4.RAM + 0x1f89, tmp);
			break;
		}
		case 0x15: /* Pythagorean */
			Cx4.FXVal1 = Read16u(Cx4.RAM + 0x1f80);
			Cx4.FYVal1 = Read16u(Cx4.RAM + 0x1f83);
			Cx4.FDist1 = (int16_t) Sqrt32s((int32_t) Cx4.FXVal1 * Cx4.FXVal1 + (int32_t) Cx4.FYVal1 * Cx4.FYVal1);
			Write16u(Cx4.RAM + 0x1f80, Cx4.FDist1);
			break;
		case 0x1f: /* atan */
			Cx4.FXVal1 = Read16u(Cx4.RAM + 0x1f80);
			Cx4.FYVal1 = Read16u(Cx4.RAM + 0x1f83);

			if (Cx4.FXVal1 != 0)
			{
				Cx4.FAngleRes1 = Cx4Atan(Cx4.FYVal1, Cx4.FXVal1) / 2;

				if (Cx4.FXVal1 < 0)
					Cx4.FAngleRes1 += 0x100;

				Cx4.FAngleRes1 &= 0x1FF;
			}
			else if (Cx4.FYVal1 > 0)
				Cx4.FAngleRes1 = 0x80;
			else
				Cx4.FAngleRes1 = 0x180;

			Write16u(Cx4.RAM + 0x1f86, Cx4.FAngleRes1);
			break;
		case 0x22: /* Trapezoid */
		{
			int16_t angleS1 = (Read16u(Cx4.RAM + 0x1f8c) + 1) & 0x1ff;
			int16_t angleS2 = (Read16u(Cx4.RAM + 0x1f8f) + 1) & 0x1ff;
			int16_t angleC1 = Cx4CosToSinAngle(angleS1) >> 1;
			int16_t angleC2 = Cx4CosToSinAngle(angleS2) >> 1;
			int32_t j, tan1, tan2;
			int16_t y, left, right;
			angleS1 >>= 1;
			angleS2 >>= 1;
			tan1 = (sinTable[angleC1] != 0) ? ((((int32_t) sinTable[angleS1]) << 16) / sinTable[angleC1]) : (int32_t) 0x80000000;
			tan2 = (sinTable[angleC2] != 0) ? ((((int32_t) sinTable[angleS2]) << 16) / sinTable[angleC2]) : (int32_t) 0x80000000;
			y = Read16u(Cx4.RAM + 0x1f83) - Read16u(Cx4.RAM + 0x1f89);

			for (j = 0; j < 225; j++)
			{
				if (y >= 0)
				{
					left  = SAR32s((int32_t) tan1 * y, 16) - Read16u(Cx4.RAM + 0x1f80) + Read16u(Cx4.RAM + 0x1f86);
					right = SAR32s((int32_t) tan2 * y, 16) - Read16u(Cx4.RAM + 0x1f80) + Read16u(Cx4.RAM + 0x1f86) + Read16u(Cx4.RAM + 0x1f93);

					if (left < 0 && right < 0)
					{
						left = 1;
						right = 0;
					}
					else if (left < 0)
						left = 0;
					else if (right < 0)
						right = 0;

					if (left > 255 && right > 255)
					{
						left = 255;
						right = 254;
					}
					else if (left > 255)
						left = 255;
					else if (right > 255)
						right = 255;
				}
				else
				{
					left = 1;
					right = 0;
				}

				Cx4.RAM[j + 0x800] = (uint8_t) left;
				Cx4.RAM[j + 0x900] = (uint8_t) right;
				y++;
			}

			break;
		}
		case 0x25: /* Multiply */
		{
			int32_t foo = Read24u(Cx4.RAM + 0x1f80);
			int32_t bar = Read24u(Cx4.RAM + 0x1f83);
			foo *= bar;
			Write24u(Cx4.RAM + 0x1f80, foo);
			break;
		}
		case 0x2d: /* Transform Coords */
			Cx4.FXValW = Read16u(Cx4.RAM + 0x1f81);
			Cx4.FYValW = Read16u(Cx4.RAM + 0x1f84);
			Cx4.FZValW = Read16u(Cx4.RAM + 0x1f87);
			Cx4.FX2ValW = Cx4.RAM[0x1f89];
			Cx4.FY2ValW = Cx4.RAM[0x1f8a];
			Cx4.FDistW = Cx4.RAM[0x1f8b];
			Cx4.FScaleW = Read16u(Cx4.RAM + 0x1f90);
			Cx4TransfWireFrame2();
			Write16u(Cx4.RAM + 0x1f80, Cx4.FXValW);
			Write16u(Cx4.RAM + 0x1f83, Cx4.FYValW);
			break;
		case 0x40: /* Sum */
		{
			uint16_t sum = 0;

			for (i = 0; i < 0x800; sum += Cx4.RAM[i++]);

			Write16u(Cx4.RAM + 0x1f80, sum);
			break;
		}
		case 0x54: /* Square */
		{
			int64_t a = (int64_t) Read24u(Cx4.RAM + 0x1f80);
			a |= 0xffffffffff000000 * ((a >> 23) & 1);
			a *= a;
			Write24u(Cx4.RAM + 0x1f83, a);
			Write24u(Cx4.RAM + 0x1f86, (a >> 24));
			break;
		}
		case 0x5c: /* Immediate Reg */
			memcpy(Cx4.RAM, Cx4TestPattern, sizeof(Cx4TestPattern));
			break;
		case 0x89: /* Immediate ROM */
			Cx4.RAM[0x1f80] = 0x36;
			Cx4.RAM[0x1f81] = 0x43;
			Cx4.RAM[0x1f82] = 0x05;
			break;
		default:
			break;
	}
}

uint8_t* Cx4GetBasePointer(uint16_t Address)
{
	if (Address >= 0x7f40 && Address <= 0x7f5e)
		return NULL;

	return Memory->FillRAM;
}

uint8_t* Cx4GetMemPointer(uint16_t Address)
{
	if (Address >= 0x7f40 && Address <= 0x7f5e)
		return NULL;

	return Memory->FillRAM + (Address & 0xffff);
}
