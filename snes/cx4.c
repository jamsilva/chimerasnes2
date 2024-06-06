#include "cx4.h"

#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "getset.h"

#include "utils/base.h"
#include "utils/math.h"

static int16_t CX4WFXVal;
static int16_t CX4WFYVal;
static int16_t CX4WFZVal;
static int16_t CX4WFX2Val;
static int16_t CX4WFY2Val;
static int16_t CX4WFDist;
static int16_t CX4WFScale;
static int16_t CX41FXVal;
static int16_t CX41FYVal;
static int16_t CX41FAngleRes;
static int16_t CX41FDist;
static int16_t CX41FDistVal;
static int32_t tanval;
static int32_t cx4x,  cx4y,  cx4z;
static int32_t cx4x2, cx4y2, cx4z2;

static uint8_t CX4TestPattern[] =
{
	0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0xff,
	0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0x00,
	0xff, 0xff, 0x00, 0x00, 0x80, 0xff, 0xff, 0x7f,
	0x00, 0x80, 0x00, 0xff, 0x7f, 0x00, 0xff, 0x7f,
	0xff, 0x7f, 0xff, 0xff, 0x00, 0x00, 0x01, 0xff,
	0xff, 0xfe, 0x00, 0x01, 0x00, 0xff, 0xfe, 0x00
};

static inline int16_t CosToSinAngle(int16_t angle)
{
	return (angle + 0x7f) & 0x1ff;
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

static void CX4TransfWireFrameCommon()
{
	cx4x = CX4WFXVal;
	cx4y = CX4WFYVal;

	/* Rotate X */
	tanval = SignedShiftLeftN(-CX4WFX2Val, 9);
	cx4y2 = SignedShiftRightN(cx4y * Cos16s(tanval) - cx4z * Sin16s(tanval), 15);
	cx4z2 = SignedShiftRightN(cx4y * Sin16s(tanval) + cx4z * Cos16s(tanval), 15);

	/* Rotate Y */
	tanval = SignedShiftLeftN(-CX4WFY2Val, 9);
	cx4x2 = SignedShiftRightN(cx4x * Cos16s(tanval) + cx4z2 * Sin16s(tanval), 15);
	cx4z = SignedShiftRightN(cx4x * -Sin16s(tanval) + cx4z2 * Cos16s(tanval), 15);

	/* Rotate Z */
	tanval = SignedShiftLeftN(-CX4WFDist, 9);
	cx4x = SignedShiftRightN(cx4x2 * Cos16s(tanval) - cx4y2 * Sin16s(tanval), 15);
	cx4y = SignedShiftRightN(cx4x2 * Sin16s(tanval) + cx4y2 * Cos16s(tanval), 15);
}

static void CX4TransfWireFrame()
{
	int32_t scale, div;
	cx4z = CX4WFZVal - 0x95;
	CX4TransfWireFrameCommon();

	/* Scale */
	scale = (int32_t) CX4WFScale * 0x95;
	div = (0x90 * ((int32_t) cx4z + 0x95));
	CX4WFXVal = (int16_t) (cx4x * scale / div);
	CX4WFYVal = (int16_t) (cx4y * scale / div);
}

static void CX4TransfWireFrame2()
{
	cx4z = CX4WFZVal;
	CX4TransfWireFrameCommon();

	/* Scale */
	CX4WFXVal = (int16_t) SignedShiftRightN((int32_t) cx4x * CX4WFScale, 8);
	CX4WFYVal = (int16_t) SignedShiftRightN((int32_t) cx4y * CX4WFScale, 8);
}

static void CX4CalcWireFrame()
{
	CX4WFXVal = CX4WFX2Val - CX4WFXVal;
	CX4WFYVal = CX4WFY2Val - CX4WFYVal;

	if (AbsN(CX4WFXVal) > AbsN(CX4WFYVal))
	{
		CX4WFDist = AbsN(CX4WFXVal) + 1;
		CX4WFYVal = (int16_t) (SignedShiftLeftN((int32_t) CX4WFYVal, 8) / AbsN(CX4WFXVal));

		if (CX4WFXVal < 0)
			CX4WFXVal = -256;
		else
			CX4WFXVal = 256;
	}
	else if (CX4WFYVal != 0)
	{
		CX4WFDist = AbsN(CX4WFYVal) + 1;
		CX4WFXVal = (int16_t) (SignedShiftLeftN((int32_t) CX4WFXVal, 8) / AbsN(CX4WFYVal));

		if (CX4WFYVal < 0)
			CX4WFYVal = -256;
		else
			CX4WFYVal = 256;
	}
	else
		CX4WFDist = 0;
}

static void CX4ConvOAM()
{
	uint16_t globalX, globalY;
	uint8_t* OAMptr2;
	int16_t SprX, SprY;
	uint8_t SprName, SprAttr, SprCount, offset;
	uint8_t* m;
	int32_t prio, i;
	uint8_t* OAMptr = Memory->CX4RAM + (Memory->CX4RAM[0x626] << 2);

	for (m = Memory->CX4RAM + 0x1fd; m > OAMptr; m -= 4)
		*m = 0xe0; /* Clear OAM-to-be */

	if (Memory->CX4RAM[0x0620] == 0)
		return;

	globalX = Read16u(Memory->CX4RAM + 0x0621);
	globalY = Read16u(Memory->CX4RAM + 0x0623);
	OAMptr2 = Memory->CX4RAM + 0x200 + (Memory->CX4RAM[0x626] >> 2);
	SprCount = 128 - Memory->CX4RAM[0x626];
	offset = (Memory->CX4RAM[0x626] & 3) << 1;

	for (prio = 0x30; prio >= 0; prio -= 0x10)
	{
		uint8_t* srcptr = Memory->CX4RAM + 0x220;

		for (i = Memory->CX4RAM[0x0620]; i > 0 && SprCount > 0; i--, srcptr += 16)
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

static void CX4DoScaleRotate(int32_t row_padding)
{
	int16_t  A, B, C, D;
	uint8_t  w, h;
	int32_t  Cx, Cy;
	int32_t  LineX, LineY;
	uint32_t X, Y;
	int32_t  outidx = 0;
	int32_t  x, y;
	uint8_t  bit = 0x80;
	int32_t  XScale = Read16u(Memory->CX4RAM + 0x1f8f);
	int32_t  YScale = Read16u(Memory->CX4RAM + 0x1f92);

	/* Calculate matrix */
	if (XScale & 0x8000)
		XScale = 0x7fff;

	if (YScale & 0x8000)
		YScale = 0x7fff;

	if (Read16u(Memory->CX4RAM + 0x1f80) == 0) /* no rotation */
	{
		A = (int16_t) XScale;
		B = 0;
		C = 0;
		D = (int16_t) YScale;
	}
	else if (Read16u(Memory->CX4RAM + 0x1f80) == 128) /* 90 degree rotation */
	{
		A = 0;
		B = (int16_t) -YScale;
		C = (int16_t)  XScale;
		D = 0;
	}
	else if (Read16u(Memory->CX4RAM + 0x1f80) == 256) /* 180 degree rotation */
	{
		A = (int16_t) -XScale;
		B = 0;
		C = 0;
		D = (int16_t) -YScale;
	}
	else if (Read16u(Memory->CX4RAM + 0x1f80) == 384) /* 270 degree rotation */
	{
		A = 0;
		B = (int16_t)  YScale;
		C = (int16_t) -XScale;
		D = 0;
	}
	else
	{
		int16_t AngleS = (Read16u(Memory->CX4RAM + 0x1f80) + 1) & 0x1ff;
		int16_t AngleC = SignedShiftRightN(CosToSinAngle(AngleS), 1);
		AngleS = SignedShiftRightN(AngleS, 1);
		A = (int16_t)   SAR32s(sinTable[AngleC] * XScale, 15);
		B = (int16_t) (-SAR32s(sinTable[AngleS] * YScale, 15));
		C = (int16_t)   SAR32s(sinTable[AngleS] * XScale, 15);
		D = (int16_t)   SAR32s(sinTable[AngleC] * YScale, 15);
	}

	/* Calculate Pixel Resolution */
	w = Memory->CX4RAM[0x1f89] & ~7;
	h = Memory->CX4RAM[0x1f8c] & ~7;

	/* Clear the output RAM */
	memset(Memory->CX4RAM, 0, (w + row_padding / 4) * h / 2);
	Cx = Read16s(Memory->CX4RAM + 0x1f83);
	Cy = Read16s(Memory->CX4RAM + 0x1f86);

	/* Calculate start position (i.e. (Ox, Oy) = (0, 0))
	   The low 12 bits are fractional, so (Cx<<12) gives us the Cx we want in
	   the function. We do Cx*A etc normally because the matrix parameters
	   already have the fractional parts. */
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
				uint8_t byte = Memory->CX4RAM[0x600 + (addr >> 1)];

				if (addr & 1)
					byte >>= 4;

				/* De-bitplanify */
				if (byte & 1)
					Memory->CX4RAM[outidx] |= bit;

				if (byte & 2)
					Memory->CX4RAM[outidx + 1] |= bit;

				if (byte & 4)
					Memory->CX4RAM[outidx + 16] |= bit;

				if (byte & 8)
					Memory->CX4RAM[outidx + 17] |= bit;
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

static void CX4DrawLine(int32_t X1, int32_t Y1, int16_t Z1, int32_t X2, int32_t Y2, int16_t Z2, uint8_t Color)
{
	int32_t i;

	/* Transform coordinates */
	CX4WFXVal = (int16_t) X1;
	CX4WFYVal = (int16_t) Y1;
	CX4WFZVal = Z1;
	CX4WFScale = Memory->CX4RAM[0x1f90];
	CX4WFX2Val = Memory->CX4RAM[0x1f86];
	CX4WFY2Val = Memory->CX4RAM[0x1f87];
	CX4WFDist = Memory->CX4RAM[0x1f88];
	CX4TransfWireFrame2();
	X1 = SignedShiftLeftN(CX4WFXVal + 48, 8);
	Y1 = SignedShiftLeftN(CX4WFYVal + 48, 8);
	CX4WFXVal = (int16_t) X2;
	CX4WFYVal = (int16_t) Y2;
	CX4WFZVal = Z2;
	CX4TransfWireFrame2();
	X2 = SignedShiftLeftN(CX4WFXVal + 48, 8);
	Y2 = SignedShiftLeftN(CX4WFYVal + 48, 8);

	/* Get line info */
	CX4WFXVal  = (int16_t) SignedShiftRightN(X1, 8);
	CX4WFYVal  = (int16_t) SignedShiftRightN(Y1, 8);
	CX4WFX2Val = (int16_t) SignedShiftRightN(X2, 8);
	CX4WFY2Val = (int16_t) SignedShiftRightN(Y2, 8);
	CX4CalcWireFrame();
	X2 = (int16_t) CX4WFXVal;
	Y2 = (int16_t) CX4WFYVal;

	/* Render line */
	for (i = CX4WFDist ? CX4WFDist : 1; i > 0; i--) /*.loop */
	{
		if (X1 > 0xff && Y1 > 0xff && X1 < 0x6000 && Y1 < 0x6000)
		{
			uint16_t addr = (((Y1 >> 8) >> 3) << 8) - (((Y1 >> 8) >> 3) << 6) + (((X1 >> 8) >> 3) << 4) + ((Y1 >> 8) & 7) * 2;
			uint8_t bit = 0x80 >> ((X1 >> 8) & 7);
			Memory->CX4RAM[addr + 0x300] &= ~bit;
			Memory->CX4RAM[addr + 0x301] &= ~bit;

			if (Color & 1)
				Memory->CX4RAM[addr + 0x300] |= bit;

			if (Color & 2)
				Memory->CX4RAM[addr + 0x301] |= bit;
		}

		X1 += X2;
		Y1 += Y2;
	}
}

static void CX4DrawWireFrame()
{
	uint8_t* line = GetMemPointer(Read24u(Memory->CX4RAM + 0x1f80));
	uint8_t* point1;
	uint8_t* point2;
	int16_t X1, Y1, Z1;
	int16_t X2, Y2, Z2;
	uint8_t Color;
	int32_t i;

	for (i = Memory->CX4RAM[0x0295]; i > 0; i--, line += 5)
	{
		if (line[0] == 0xff && line[1] == 0xff)
		{
			uint8_t* tmp = line - 5;

			while (tmp[2] == 0xff && tmp[3] == 0xff)
				tmp -= 5;

			point1 = GetMemPointer((Memory->CX4RAM[0x1f82] << 16) | (tmp[2] << 8) | tmp[3]);
		}
		else
			point1 = GetMemPointer((Memory->CX4RAM[0x1f82] << 16) | (line[0] << 8) | line[1]);

		point2 = GetMemPointer((Memory->CX4RAM[0x1f82] << 16) | (line[2] << 8) | line[3]);
		X1 = (point1[0] << 8) | point1[1];
		Y1 = (point1[2] << 8) | point1[3];
		Z1 = (point1[4] << 8) | point1[5];
		X2 = (point2[0] << 8) | point2[1];
		Y2 = (point2[2] << 8) | point2[3];
		Z2 = (point2[4] << 8) | point2[5];
		Color = line[4];
		CX4DrawLine(X1, Y1, Z1, X2, Y2, Z2, Color);
	}
}

static void CX4TransformLines()
{
	int32_t i;
	uint8_t* ptr = Memory->CX4RAM;
	uint8_t* ptr2;
	CX4WFX2Val = Memory->CX4RAM[0x1f83];
	CX4WFY2Val = Memory->CX4RAM[0x1f86];
	CX4WFDist = Memory->CX4RAM[0x1f89];
	CX4WFScale = Memory->CX4RAM[0x1f8c];

	/* transform vertices */

	for (i = Read16u(Memory->CX4RAM + 0x1f80); i > 0; i--, ptr += 0x10)
	{
		CX4WFXVal = Read16u(ptr + 1);
		CX4WFYVal = Read16u(ptr + 5);
		CX4WFZVal = Read16u(ptr + 9);
		CX4TransfWireFrame();

		/* displace */
		Write16u(ptr + 1, CX4WFXVal + 0x80);
		Write16u(ptr + 5, CX4WFYVal + 0x50);
	}

	Write16u(Memory->CX4RAM + 0x600, 23);
	Write16u(Memory->CX4RAM + 0x602, 0x60);
	Write16u(Memory->CX4RAM + 0x605, 0x40);
	Write16u(Memory->CX4RAM + 0x600 + 8, 23);
	Write16u(Memory->CX4RAM + 0x602 + 8, 0x60);
	Write16u(Memory->CX4RAM + 0x605 + 8, 0x40);
	ptr = Memory->CX4RAM + 0xb02;
	ptr2 = Memory->CX4RAM;

	for (i = Read16u(Memory->CX4RAM + 0xb00); i > 0; i--, ptr += 2, ptr2 += 8)
	{
		CX4WFXVal = Read16u(Memory->CX4RAM + (ptr[0] << 4) + 1);
		CX4WFYVal = Read16u(Memory->CX4RAM + (ptr[0] << 4) + 5);
		CX4WFX2Val = Read16u(Memory->CX4RAM + (ptr[1] << 4) + 1);
		CX4WFY2Val = Read16u(Memory->CX4RAM + (ptr[1] << 4) + 5);
		CX4CalcWireFrame();
		Write16u(ptr2 + 0x600, CX4WFDist ? CX4WFDist : 1);
		Write16u(ptr2 + 0x602, CX4WFXVal);
		Write16u(ptr2 + 0x605, CX4WFYVal);
	}
}

static inline uint16_t bmpData(uint16_t index)
{
	return ((index & 7u) << 1) | ((index & ~7u) << 6);
}

static void CX4BitPlaneWave()
{
	uint8_t* dst = Memory->CX4RAM;
	uint32_t waveptr = Memory->CX4RAM[0x1f83];
	uint16_t mask1 = 0xc0c0;
	uint16_t mask2 = 0x3f3f;
	uint16_t i, j;

	for (j = 0; j < 0x20; j++, dst += 16)
	{
		uint8_t* base = Memory->CX4RAM + (0xa00 | ((j & 1) << 4));

		do
		{
			int16_t height = (-((int8_t) Memory->CX4RAM[waveptr + 0xb00]) - 16) * 2;

			for (i = 0; i < 40; i++)
			{
				uint16_t tmp = Read16u(dst + bmpData(i)) & mask2;

				if (height >= 0)
				{
					if (height < 16)
						tmp |= mask1 & Read16u(base + height);
					else
						tmp |= mask1 & 0xff00;
				}

				Write16u(dst + bmpData(i), tmp);
				height += 2;
			}

			waveptr = (waveptr + 1) & 0x7f;
			mask1 = (mask1 >> 2) | (mask1 << 6);
			mask2 = (mask2 >> 2) | (mask2 << 6);
		} while (mask1 != 0xc0c0);
	}
}

static void CX4SprDisintegrate()
{
	uint32_t x, y, i, j;
	uint8_t width = Memory->CX4RAM[0x1f89];
	uint8_t height = Memory->CX4RAM[0x1f8c];
	int32_t Cx = Read16s(Memory->CX4RAM + 0x1f80);
	int32_t Cy = Read16s(Memory->CX4RAM + 0x1f83);
	int32_t scaleX = Read16s(Memory->CX4RAM + 0x1f86);
	int32_t scaleY = Read16s(Memory->CX4RAM + 0x1f8f);
	uint32_t StartX = -Cx * scaleX + (Cx << 8);
	uint32_t StartY = -Cy * scaleY + (Cy << 8);
	uint8_t* src = Memory->CX4RAM + 0x600;
	memset(Memory->CX4RAM, 0, width * height / 2);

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
					Memory->CX4RAM[idx] |= mask;

				if (pixel & 2)
					Memory->CX4RAM[idx + 1] |= mask;

				if (pixel & 4)
					Memory->CX4RAM[idx + 16] |= mask;

				if (pixel & 8)
					Memory->CX4RAM[idx + 17] |= mask;
			}

			if (j & 1)
				src++;
		}
	}
}

static void CX4ProcessSprites()
{
	switch (Memory->CX4RAM[0x1f4d])
	{
		case 0x00: /* Build OAM */
			CX4ConvOAM();
			break;
		case 0x03: /* Scale/Rotate */
			CX4DoScaleRotate(0);
			break;
		case 0x05: /* Transform Lines */
			CX4TransformLines();
			break;
		case 0x07: /* Scale/Rotate */
			CX4DoScaleRotate(64);
			break;
		case 0x08: /* Draw wireframe */
			CX4DrawWireFrame();
			break;
		case 0x0b: /* Disintegrate */
			CX4SprDisintegrate();
			break;
		case 0x0c: /* Wave */
			CX4BitPlaneWave();
			break;
		default:
			break;
	}
}

void InitCX4()
{
	Memory->CX4RAM = Memory->FillRAM + 0x6000;
}

uint8_t GetCX4(uint16_t Address)
{
	if (Address == 0x7f5e)
		return 0;

	return Memory->CX4RAM[Address - 0x6000];
}

void SetCX4(uint8_t byte, uint16_t Address)
{
	int32_t i, tmp;
	Memory->CX4RAM[Address - 0x6000] = byte;

	if (Address == 0x7f47)
	{
		/* memmove required: Can overlap arbitrarily [Neb] */
		memmove(Memory->CX4RAM + (Read16u(Memory->CX4RAM + 0x1f45) & 0x1fff), GetMemPointer(Read24u(Memory->CX4RAM + 0x1f40)), Read16u(Memory->CX4RAM + 0x1f43));
		return;
	}

	if (Address != 0x7f4f)
		return;

	if (Memory->CX4RAM[0x1f4d] == 0x0e && byte < 0x40 && (byte & 3) == 0)
	{
		Memory->CX4RAM[0x1f80] = byte >> 2;
		return;
	}

	switch (byte)
	{
		case 0x00: /* Sprite */
			CX4ProcessSprites();
			break;
		case 0x01: /* Draw wireframe */
			memset(Memory->CX4RAM + 0x300, 0, 16 * 12 * 3 * 4);
			CX4DrawWireFrame();
			break;
		case 0x05: /* Propulsion (?) */
			tmp = 0x10000;

			if (Read16u(Memory->CX4RAM + 0x1f83))
				tmp = SAR32s((tmp / Read16u(Memory->CX4RAM + 0x1f83)) * Read16u(Memory->CX4RAM + 0x1f81), 8);

			Write16u(Memory->CX4RAM + 0x1f80, (uint16_t) tmp);
			break;
		case 0x0d: /* Set vector length */
			CX41FXVal = Read16u(Memory->CX4RAM + 0x1f80);
			CX41FYVal = Read16u(Memory->CX4RAM + 0x1f83);
			CX41FDistVal = Read16u(Memory->CX4RAM + 0x1f86);
			tanval = CX41FDistVal / Sqrt32s((int32_t) CX41FYVal * CX41FYVal + (int32_t) CX41FXVal * CX41FXVal);
			CX41FYVal = (int16_t) (((int32_t) CX41FYVal * tanval * 99) / 100);
			CX41FXVal = (int16_t) (((int32_t) CX41FXVal * tanval * 98) / 100);
			Write16u(Memory->CX4RAM + 0x1f89, CX41FXVal);
			Write16u(Memory->CX4RAM + 0x1f8c, CX41FYVal);
			break;
		case 0x10: /* Polar to rectangular */
		{
			int16_t AngleS = (Read16u(Memory->CX4RAM + 0x1f80) + 1) & 0x1ff;
			int16_t AngleC = CosToSinAngle(AngleS) >> 1;
			int32_t r1 = Read16u(Memory->CX4RAM + 0x1f83);
			AngleS >>= 1;

			if (r1 & 0x8000)
				r1 |= ~0x7fff;
			else
				r1 &= 0x7fff;

			r1 <<= 1;

			tmp = SAR32s(r1 * sinTable[AngleC], 16);
			Write24u(Memory->CX4RAM + 0x1f86, tmp);
			tmp = SAR32s(r1 * sinTable[AngleS], 16);
			Write24u(Memory->CX4RAM + 0x1f89, (tmp - SAR32s(tmp, 6)));
			break;
		}
		case 0x13: /* Polar to rectangular */
		{
			int16_t AngleS = (Read16u(Memory->CX4RAM + 0x1f80) + 1) & 0x1ff;
			int16_t AngleC = CosToSinAngle(AngleS) >> 1;
			AngleS >>= 1;
			tmp = SAR32s((int32_t) Read16u(Memory->CX4RAM + 0x1f83) * sinTable[AngleC] * 2, 8);
			Write24u(Memory->CX4RAM + 0x1f86, tmp);
			tmp = SAR32s((int32_t) Read16u(Memory->CX4RAM + 0x1f83) * sinTable[AngleS] * 2, 8);
			Write24u(Memory->CX4RAM + 0x1f89, tmp);
			break;
		}
		case 0x15: /* Pythagorean */
			CX41FXVal = Read16u(Memory->CX4RAM + 0x1f80);
			CX41FYVal = Read16u(Memory->CX4RAM + 0x1f83);
			CX41FDist = (int16_t) Sqrt32s((int32_t) CX41FXVal * CX41FXVal + (int32_t) CX41FYVal * CX41FYVal);
			Write16u(Memory->CX4RAM + 0x1f80, CX41FDist);
			break;
		case 0x1f: /* atan */
			CX41FXVal = Read16u(Memory->CX4RAM + 0x1f80);
			CX41FYVal = Read16u(Memory->CX4RAM + 0x1f83);

			if (CX41FXVal != 0)
			{
				CX41FAngleRes = Atan16s(CX41FYVal, CX41FXVal) / 2;

				if (CX41FXVal < 0)
					CX41FAngleRes += 0x100;

				CX41FAngleRes &= 0x1FF;
			}
			else if (CX41FYVal > 0)
				CX41FAngleRes = 0x80;
			else
				CX41FAngleRes = 0x180;

			Write16u(Memory->CX4RAM + 0x1f86, CX41FAngleRes);
			break;
		case 0x22: /* Trapezoid */
		{
			int16_t angleS1 = (Read16u(Memory->CX4RAM + 0x1f8c) + 1) & 0x1ff;
			int16_t angleS2 = (Read16u(Memory->CX4RAM + 0x1f8f) + 1) & 0x1ff;
			int16_t angleC1 = CosToSinAngle(angleS1) >> 1;
			int16_t angleC2 = CosToSinAngle(angleS2) >> 1;
			int32_t j, tan1, tan2;
			int16_t y, left, right;
			angleS1 >>= 1;
			angleS2 >>= 1;
			tan1 = (sinTable[angleC1] != 0) ? ((((int32_t) sinTable[angleS1]) << 16) / sinTable[angleC1]) : (int32_t) 0x80000000;
			tan2 = (sinTable[angleC2] != 0) ? ((((int32_t) sinTable[angleS2]) << 16) / sinTable[angleC2]) : (int32_t) 0x80000000;
			y = Read16u(Memory->CX4RAM + 0x1f83) - Read16u(Memory->CX4RAM + 0x1f89);

			for (j = 0; j < 225; j++)
			{
				if (y >= 0)
				{
					left  = SAR32s((int32_t) tan1 * y, 16) - Read16u(Memory->CX4RAM + 0x1f80) + Read16u(Memory->CX4RAM + 0x1f86);
					right = SAR32s((int32_t) tan2 * y, 16) - Read16u(Memory->CX4RAM + 0x1f80) + Read16u(Memory->CX4RAM + 0x1f86) + Read16u(Memory->CX4RAM + 0x1f93);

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

				Memory->CX4RAM[j + 0x800] = (uint8_t) left;
				Memory->CX4RAM[j + 0x900] = (uint8_t) right;
				y++;
			}

			break;
		}
		case 0x25: /* Multiply */
		{
			int32_t foo = Read24u(Memory->CX4RAM + 0x1f80);
			int32_t bar = Read24u(Memory->CX4RAM + 0x1f83);
			foo *= bar;
			Write24u(Memory->CX4RAM + 0x1f80, foo);
			break;
		}
		case 0x2d: /* Transform Coords */
			CX4WFXVal = Read16u(Memory->CX4RAM + 0x1f81);
			CX4WFYVal = Read16u(Memory->CX4RAM + 0x1f84);
			CX4WFZVal = Read16u(Memory->CX4RAM + 0x1f87);
			CX4WFX2Val = Memory->CX4RAM[0x1f89];
			CX4WFY2Val = Memory->CX4RAM[0x1f8a];
			CX4WFDist = Memory->CX4RAM[0x1f8b];
			CX4WFScale = Read16u(Memory->CX4RAM + 0x1f90);
			CX4TransfWireFrame2();
			Write16u(Memory->CX4RAM + 0x1f80, CX4WFXVal);
			Write16u(Memory->CX4RAM + 0x1f83, CX4WFYVal);
			break;
		case 0x40: /* Sum */
		{
			uint16_t sum = 0;

			for (i = 0; i < 0x800; sum += Memory->CX4RAM[i++]);

			Write16u(Memory->CX4RAM + 0x1f80, sum);
			break;
		}
		case 0x54: /* Square */
		{
			int64_t a = (int64_t) Read24u(Memory->CX4RAM + 0x1f80);
			a |= 0xffffffffff000000 * ((a >> 23) & 1);
			a *= a;
			Write24u(Memory->CX4RAM + 0x1f83, a);
			Write24u(Memory->CX4RAM + 0x1f86, (a >> 24));
			break;
		}
		case 0x5c: /* Immediate Reg */
			memcpy(Memory->CX4RAM, CX4TestPattern, sizeof(CX4TestPattern));
			break;
		case 0x89: /* Immediate ROM */
			Memory->CX4RAM[0x1f80] = 0x36;
			Memory->CX4RAM[0x1f81] = 0x43;
			Memory->CX4RAM[0x1f82] = 0x05;
			break;
		default:
			break;
	}
}

uint8_t* GetBasePointerCX4(uint16_t Address)
{
	if (Address >= 0x7f40 && Address <= 0x7f5e)
		return NULL;

	return Memory->CX4RAM - 0x6000;
}

uint8_t* GetMemPointerCX4(uint16_t Address)
{
	if (Address >= 0x7f40 && Address <= 0x7f5e)
		return NULL;

	return Memory->CX4RAM + (Address & 0xffff) - 0x6000;
}
