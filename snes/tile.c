#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "gfx.h"
#include "tile.h"

#define RIGHT_BYTES_EXCEPT(Count) SNES32u(0xFFFFFFFFU << ((Count) * 8))
#define LEFT_BYTES(Count)         SNES32u(BIT_AT((Count) * 8) - 1)

#define TILE_PREAMBLE_VARS()      \
	const uint16_t* ScreenColors; \
	uint32_t l;                   \
	uint8_t* pCache;              \
	uint8_t BufferedTile;         \
	uint32_t TileNumber;          \
	uint32_t TileAddr

#define TILE_PREAMBLE_CODE()                                             \
	TileAddr = BG.TileAddress + ((Tile & 0x3ff) << BG.TileShift);        \
	                                                                     \
	if (Tile & 0x100)                                                    \
		TileAddr += BG.NameSelect;                                       \
	                                                                     \
	TileAddr &= 0xffff;                                                  \
	TileNumber = TileAddr >> BG.TileShift;                               \
	pCache = &BG.Buffer[TileNumber << 6];                                \
	BufferedTile = BG.Buffered[TileNumber];                              \
	                                                                     \
	if (unlikely(!BufferedTile))                                         \
	{                                                                    \
		BufferedTile = ConvertTile(pCache, TileAddr);                    \
		BG.Buffered[TileNumber] = BufferedTile;                          \
	}                                                                    \
	                                                                     \
	if (BufferedTile == BLANK_TILE)                                      \
		return;                                                          \
	                                                                     \
	if (BG.DirectColorMode)                                              \
	{                                                                    \
		if (IPPU.DirectColorMapsNeedRebuild)                             \
			BuildDirectColorMaps();                                      \
		                                                                 \
		ScreenColors = DirectColorMaps[(Tile >> 10) & BG.PaletteMask];   \
	}                                                                    \
	else                                                                 \
		ScreenColors = &IPPU.ScreenColors[(((Tile >> 10) & BG.PaletteMask) << BG.PaletteShift) + BG.StartPalette]

#define RENDER_TILE(NORMAL, FLIPPED, N)                                  \
	switch (Tile & (V_FLIP | H_FLIP))                                    \
	{                                                                    \
		case 0:                                                          \
			bp = pCache + StartLine;                                     \
			                                                             \
			for (l = LineCount; l != 0; l--, bp += 8, Offset += GFX.PPL) \
			{                                                            \
				NORMAL(Offset, bp, ScreenColors);                        \
				NORMAL(Offset + N, bp + 4, ScreenColors);                \
			}                                                            \
			                                                             \
			break;                                                       \
		case H_FLIP:                                                     \
			bp = pCache + StartLine;                                     \
			                                                             \
			for (l = LineCount; l != 0; l--, bp += 8, Offset += GFX.PPL) \
			{                                                            \
				FLIPPED(Offset, bp + 4, ScreenColors);                   \
				FLIPPED(Offset + N, bp, ScreenColors);                   \
			}                                                            \
			                                                             \
			break;                                                       \
		case H_FLIP | V_FLIP:                                            \
			bp = pCache + 56 - StartLine;                                \
			                                                             \
			for (l = LineCount; l != 0; l--, bp -= 8, Offset += GFX.PPL) \
			{                                                            \
				FLIPPED(Offset, bp + 4, ScreenColors);                   \
				FLIPPED(Offset + N, bp, ScreenColors);                   \
			}                                                            \
			                                                             \
			break;                                                       \
		case V_FLIP:                                                     \
			bp = pCache + 56 - StartLine;                                \
			                                                             \
			for (l = LineCount; l != 0; l--, bp -= 8, Offset += GFX.PPL) \
			{                                                            \
				NORMAL(Offset, bp, ScreenColors);                        \
				NORMAL(Offset + N, bp + 4, ScreenColors);                \
			}                                                            \
			                                                             \
			break;                                                       \
		default:                                                         \
			break;                                                       \
	}

#define TILE_CLIP_PREAMBLE_VARS() \
	uint32_t d1;                  \
	uint32_t d2

#define TILE_CLIP_PREAMBLE_CODE()                                                      \
	d1 = (StartPixel >= 4         ? 0x00000000 : 0xFFFFFFFF);                          \
	d2 = (StartPixel + Width <= 4 ? 0x00000000 : 0xFFFFFFFF);                          \
	                                                                                   \
	if (StartPixel > 4)                                        /* . . . . | . ? ? ? */ \
		d2 = RIGHT_BYTES_EXCEPT(StartPixel - 4);                                       \
	else if (StartPixel > 0 && StartPixel < 4)                 /* . ? ? ? | ? ? ? ? */ \
		d1 = RIGHT_BYTES_EXCEPT(StartPixel);                                           \
	                                                                                   \
	if (StartPixel + Width < 4)                                /* ? ? ? . | . . . . */ \
		d1 &= LEFT_BYTES(StartPixel + Width);                                          \
	else if (StartPixel + Width > 4 && StartPixel + Width < 8) /* ? ? ? ? | ? ? ? . */ \
		d2 &= LEFT_BYTES(StartPixel + Width - 4);

#define RENDER_CLIPPED_TILE_VARS() \
	uint32_t dd

#define RENDER_CLIPPED_TILE_CODE(NORMAL, FLIPPED, N)                             \
	switch (Tile & (V_FLIP | H_FLIP))                                            \
	{                                                                            \
		case 0:                                                                  \
			bp = pCache + StartLine;                                             \
			                                                                     \
			for (l = LineCount; l != 0; l--, bp += 8, Offset += GFX.PPL)         \
			{                                                                    \
				/* This is perfectly OK, regardless of endianness. The tiles are \
				 * cached in leftmost-endian order (when not horiz flipped) by   \
				 * the ConvertTile function. */                                  \
				if ((dd = (*(uint32_t*) bp) & d1))                               \
					NORMAL(Offset, (uint8_t*) &dd, ScreenColors);                \
				                                                                 \
				if ((dd = (*(uint32_t*) (bp + 4)) & d2))                         \
					NORMAL(Offset + N, (uint8_t*) &dd, ScreenColors);            \
			}                                                                    \
			                                                                     \
			break;                                                               \
		case H_FLIP:                                                             \
			bp = pCache + StartLine;                                             \
			d1 = Swap32u(d1);                                                    \
			d2 = Swap32u(d2);                                                    \
			                                                                     \
			for (l = LineCount; l != 0; l--, bp += 8, Offset += GFX.PPL)         \
			{                                                                    \
				if ((dd = *(uint32_t*) (bp + 4) & d1))                           \
					FLIPPED(Offset, (uint8_t*) &dd, ScreenColors);               \
				                                                                 \
				if ((dd = *(uint32_t*) bp & d2))                                 \
					FLIPPED(Offset + N, (uint8_t*) &dd, ScreenColors);           \
			}                                                                    \
			                                                                     \
			break;                                                               \
		case H_FLIP | V_FLIP:                                                    \
			bp = pCache + 56 - StartLine;                                        \
			d1 = Swap32u(d1);                                                    \
			d2 = Swap32u(d2);                                                    \
			                                                                     \
			for (l = LineCount; l != 0; l--, bp -= 8, Offset += GFX.PPL)         \
			{                                                                    \
				if ((dd = *(uint32_t*) (bp + 4) & d1))                           \
					FLIPPED(Offset, (uint8_t*) &dd, ScreenColors);               \
				                                                                 \
				if ((dd = *(uint32_t*) bp & d2))                                 \
					FLIPPED(Offset + N, (uint8_t*) &dd, ScreenColors);           \
			}                                                                    \
			                                                                     \
			break;                                                               \
		case V_FLIP:                                                             \
			bp = pCache + 56 - StartLine;                                        \
			                                                                     \
			for (l = LineCount; l != 0; l--, bp -= 8, Offset += GFX.PPL)         \
			{                                                                    \
				if ((dd = (*(uint32_t*) bp) & d1))                               \
					NORMAL(Offset, (uint8_t*) &dd, ScreenColors);                \
				                                                                 \
				if ((dd = (*(uint32_t*) (bp + 4)) & d2))                         \
					NORMAL(Offset + N, (uint8_t*) &dd, ScreenColors);            \
			}                                                                    \
			                                                                     \
			break;                                                               \
		default:                                                                 \
			break;                                                               \
	}

static const uint32_t odd_table[4][16] =
{{ENDIAN_CONST(0x00000000), ENDIAN_CONST(0x01000000), ENDIAN_CONST(0x00010000), ENDIAN_CONST(0x01010000),
  ENDIAN_CONST(0x00000100), ENDIAN_CONST(0x01000100), ENDIAN_CONST(0x00010100), ENDIAN_CONST(0x01010100),
  ENDIAN_CONST(0x00000001), ENDIAN_CONST(0x01000001), ENDIAN_CONST(0x00010001), ENDIAN_CONST(0x01010001),
  ENDIAN_CONST(0x00000101), ENDIAN_CONST(0x01000101), ENDIAN_CONST(0x00010101), ENDIAN_CONST(0x01010101)},
 {ENDIAN_CONST(0x00000000), ENDIAN_CONST(0x04000000), ENDIAN_CONST(0x00040000), ENDIAN_CONST(0x04040000),
  ENDIAN_CONST(0x00000400), ENDIAN_CONST(0x04000400), ENDIAN_CONST(0x00040400), ENDIAN_CONST(0x04040400),
  ENDIAN_CONST(0x00000004), ENDIAN_CONST(0x04000004), ENDIAN_CONST(0x00040004), ENDIAN_CONST(0x04040004),
  ENDIAN_CONST(0x00000404), ENDIAN_CONST(0x04000404), ENDIAN_CONST(0x00040404), ENDIAN_CONST(0x04040404)},
 {ENDIAN_CONST(0x00000000), ENDIAN_CONST(0x10000000), ENDIAN_CONST(0x00100000), ENDIAN_CONST(0x10100000),
  ENDIAN_CONST(0x00001000), ENDIAN_CONST(0x10001000), ENDIAN_CONST(0x00101000), ENDIAN_CONST(0x10101000),
  ENDIAN_CONST(0x00000010), ENDIAN_CONST(0x10000010), ENDIAN_CONST(0x00100010), ENDIAN_CONST(0x10100010),
  ENDIAN_CONST(0x00001010), ENDIAN_CONST(0x10001010), ENDIAN_CONST(0x00101010), ENDIAN_CONST(0x10101010)},
 {ENDIAN_CONST(0x00000000), ENDIAN_CONST(0x40000000), ENDIAN_CONST(0x00400000), ENDIAN_CONST(0x40400000),
  ENDIAN_CONST(0x00004000), ENDIAN_CONST(0x40004000), ENDIAN_CONST(0x00404000), ENDIAN_CONST(0x40404000),
  ENDIAN_CONST(0x00000040), ENDIAN_CONST(0x40000040), ENDIAN_CONST(0x00400040), ENDIAN_CONST(0x40400040),
  ENDIAN_CONST(0x00004040), ENDIAN_CONST(0x40004040), ENDIAN_CONST(0x00404040), ENDIAN_CONST(0x40404040)}};

uint8_t (*ConvertTile)(uint8_t*, uint32_t);

static uint8_t ConvertTile8bpp(uint8_t* pCache, uint32_t TileAddr)
{
	uint8_t*  tp = Memory->VRAM + TileAddr;
	uint32_t* p  = (uint32_t*) pCache;
	uint8_t   line;
	uint32_t  non_zero = 0;

	for (line = 8; line != 0; line--, tp += 2)
	{
		uint8_t pix;
		uint32_t p1 = 0, p2 = 0;

		if ((pix = tp[0]))
		{
			p1 |= odd_table[0][pix >> 4];
			p2 |= odd_table[0][pix & 0xf];
		}

		if ((pix = tp[1]))
		{
			p1 |= odd_table[0][pix >> 4]  << 1;
			p2 |= odd_table[0][pix & 0xf] << 1;
		}

		if ((pix = tp[16]))
		{
			p1 |= odd_table[1][pix >> 4];
			p2 |= odd_table[1][pix & 0xf];
		}

		if ((pix = tp[17]))
		{
			p1 |= odd_table[1][pix >> 4]  << 1;
			p2 |= odd_table[1][pix & 0xf] << 1;
		}

		if ((pix = tp[32]))
		{
			p1 |= odd_table[2][pix >> 4];
			p2 |= odd_table[2][pix & 0xf];
		}

		if ((pix = tp[33]))
		{
			p1 |= odd_table[2][pix >> 4]  << 1;
			p2 |= odd_table[2][pix & 0xf] << 1;
		}

		if ((pix = tp[48]))
		{
			p1 |= odd_table[3][pix >> 4];
			p2 |= odd_table[3][pix & 0xf];
		}

		if ((pix = tp[49]))
		{
			p1 |= odd_table[3][pix >> 4]  << 1;
			p2 |= odd_table[3][pix & 0xf] << 1;
		}

		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return non_zero ? 1 : BLANK_TILE;
}

static uint8_t ConvertTile4bpp(uint8_t* pCache, uint32_t TileAddr)
{
	uint8_t*  tp = Memory->VRAM + TileAddr;
	uint32_t* p  = (uint32_t*) pCache;
	uint8_t   line;
	uint32_t  non_zero = 0;

	for (line = 8; line != 0; line--, tp += 2)
	{
		uint8_t pix;
		uint32_t p1 = 0, p2 = 0;

		if ((pix = tp[0]))
		{
			p1 |= odd_table[0][pix >> 4];
			p2 |= odd_table[0][pix & 0xf];
		}

		if ((pix = tp[1]))
		{
			p1 |= odd_table[0][pix >> 4]  << 1;
			p2 |= odd_table[0][pix & 0xf] << 1;
		}

		if ((pix = tp[16]))
		{
			p1 |= odd_table[1][pix >> 4];
			p2 |= odd_table[1][pix & 0xf];
		}

		if ((pix = tp[17]))
		{
			p1 |= odd_table[1][pix >> 4]  << 1;
			p2 |= odd_table[1][pix & 0xf] << 1;
		}

		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return non_zero ? 1 : BLANK_TILE;
}

static uint8_t ConvertTile2bpp(uint8_t* pCache, uint32_t TileAddr)
{
	uint8_t*  tp = Memory->VRAM + TileAddr;
	uint32_t* p  = (uint32_t*) pCache;
	uint8_t   line;
	uint32_t  non_zero = 0;

	for (line = 8; line != 0; line--, tp += 2)
	{
		uint8_t pix;
		uint32_t p1 = 0, p2 = 0;

		if ((pix = tp[0]))
		{
			p1 |= odd_table[0][pix >> 4];
			p2 |= odd_table[0][pix & 0xf];
		}

		if ((pix = tp[1]))
		{
			p1 |= odd_table[0][pix >> 4]  << 1;
			p2 |= odd_table[0][pix & 0xf] << 1;
		}

		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return non_zero ? 1 : BLANK_TILE;
}

void SelectConvertTile(void)
{
	switch (BG.BitShift)
	{
		case 8:
			ConvertTile = &ConvertTile8bpp;
			break;
		case 4:
			ConvertTile = &ConvertTile4bpp;
			break;
		case 2:
			ConvertTile = &ConvertTile2bpp;
			break;
	}
}

#define PLOT_PIXEL(screen, pixel) (pixel)

static always_inline void Write4Pixels16(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors, bool hFlip)
{
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint8_t z2Pair[2] = { z2, z2 };

	for (uint8_t N = 0; N < 4; N += 2)
	{
		uint8_t p0 = Pixels[hFlip ? (3 - N) : N];
		uint8_t p1 = Pixels[hFlip ? (2 - N) : (N + 1)];
		bool draw0 = (p0 != 0) && (z1 > Depth[N]);
		bool draw1 = (p1 != 0) && (z1 > Depth[N + 1]);

		if (draw0 && draw1)
		{
			const uint16_t pair[2] = { ScreenColors[p0], ScreenColors[p1] };
			Copy32(Screen + N, pair);
			Copy16(Depth + N, z2Pair);
		}
		else
		{
			if (draw0)
			{
				Screen[N] = ScreenColors[p0];
				Depth[N]  = z2;
			}

			if (draw1)
			{
				Screen[N + 1] = ScreenColors[p1];
				Depth[N + 1]  = z2;
			}
		}
	}
}

static inline void WRITE_4PIXELS16(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	Write4Pixels16(Offset, Pixels, ScreenColors, false);
}

static inline void WRITE_4PIXELS16_FLIPPED(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	Write4Pixels16(Offset, Pixels, ScreenColors, true);
}

static void WRITE_4PIXELS16_HALFWIDTH(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	uint8_t N;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;

	for (N = 0; N < 4; N += 2)
	{
		uint8_t Pixel = Pixels[N];

		if (z1 <= Depth[N] || !Pixel)
			continue;

		Screen[N >> 1] = ScreenColors[Pixel];
		Depth[N >> 1] = z2;
	}
}

static void WRITE_4PIXELS16_FLIPPED_HALFWIDTH(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	uint8_t N;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;

	for (N = 0; N < 4; N += 2)
	{
		uint8_t Pixel = Pixels[2 - N];

		if (z1 <= Depth[N] || !Pixel)
			continue;

		Screen[N >> 1] = ScreenColors[Pixel];
		Depth[N >> 1] = z2;
	}
}

static void WRITE_4PIXELS16x2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	uint8_t N;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint8_t zPair[2] = { z2, z2 };

	for (N = 0; N < 4; N++)
	{
		uint8_t Pixel = Pixels[N];

		if (z1 <= Depth[N * 2] || !Pixel)
			continue;

		const uint16_t pair[2] = { ScreenColors[Pixel], ScreenColors[Pixel] };
		Copy32(Screen + N * 2, pair);
		Copy16(Depth + N * 2, zPair);
	}
}

static void WRITE_4PIXELS16_FLIPPEDx2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	uint8_t N;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint8_t zPair[2] = { z2, z2 };

	for (N = 0; N < 4; N++)
	{
		uint8_t Pixel = Pixels[3 - N];

		if (z1 <= Depth[N * 2] || !Pixel)
			continue;

		const uint16_t pair[2] = { ScreenColors[Pixel], ScreenColors[Pixel] };
		Copy32(Screen + N * 2, pair);
		Copy16(Depth + N * 2, zPair);
	}
}

static void WRITE_4PIXELS16x2x2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	uint8_t N;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint8_t zPair[2] = { z2, z2 };

	for (N = 0; N < 4; N++)
	{
		uint8_t Pixel = Pixels[N];

		if (z1 <= Depth[N * 2] || !Pixel)
			continue;

		const uint16_t pair[2] = { ScreenColors[Pixel], ScreenColors[Pixel] };
		Copy32(Screen + N * 2, pair);
		Copy16(Depth + N * 2, zPair);
		Copy32(Screen + (GFX.RealPPL >> 1) + N * 2, pair);
		Copy16(Depth + (GFX.RealPPL >> 1) + N * 2, zPair);
	}
}

static void WRITE_4PIXELS16_FLIPPEDx2x2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors)
{
	uint8_t N;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint8_t zPair[2] = { z2, z2 };

	for (N = 0; N < 4; N++)
	{
		uint8_t Pixel = Pixels[3 - N];

		if (z1 <= Depth[N * 2] || !Pixel)
			continue;

		const uint16_t pair[2] = { ScreenColors[Pixel], ScreenColors[Pixel] };
		Copy32(Screen + N * 2, pair);
		Copy16(Depth + N * 2, zPair);
		Copy32(Screen + (GFX.RealPPL >> 1) + N * 2, pair);
		Copy16(Depth + (GFX.RealPPL >> 1) + N * 2, zPair);
	}
}

static always_inline void DrawTile16Row(
	const uint8_t* bp, uint16_t* Screen, uint8_t* Depth,
	const uint16_t* ScreenColors, uint8_t z1, uint8_t z2, const uint8_t z2Pair[2], bool hFlip)
{
	uint64_t bp64;
	Copy64(&bp64, bp);

	if (!bp64)
		return;

	for (uint8_t N = 0; N < 8; N += 2)
	{
		uint8_t p0 = bp[hFlip ? (7 - N) : N];
		uint8_t p1 = bp[hFlip ? (6 - N) : (N + 1)];
		bool draw0 = (p0 != 0) && (z1 > Depth[N]);
		bool draw1 = (p1 != 0) && (z1 > Depth[N + 1]);

		if (draw0 && draw1)
		{
			const uint16_t pair[2] = { ScreenColors[p0], ScreenColors[p1] };
			Copy32(Screen + N, pair);
			Copy16(Depth + N, z2Pair);
		}
		else
		{
			if (draw0)
			{
				Screen[N] = ScreenColors[p0];
				Depth[N]  = z2;
			}

			if (draw1)
			{
				Screen[N + 1] = ScreenColors[p1];
				Depth[N + 1]  = z2;
			}
		}
	}
}

void DrawTile16(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = GFX.DB + Offset;
	const uint8_t* bp;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint8_t z2Pair[2] = { z2, z2 };
	const uint32_t ppl = GFX.PPL;
	const bool hFlip = !!(Tile & H_FLIP);
	const int32_t step = (Tile & V_FLIP) ? -8 : 8;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();
	bp = (Tile & V_FLIP) ? (pCache + 56 - StartLine) : (pCache + StartLine);

	if (!hFlip)
	{
		for (l = LineCount; l != 0; l--, bp += step, Screen += ppl, Depth += ppl)
			DrawTile16Row(bp, Screen, Depth, ScreenColors, z1, z2, z2Pair, false);
	}
	else
	{
		for (l = LineCount; l != 0; l--, bp += step, Screen += ppl, Depth += ppl)
			DrawTile16Row(bp, Screen, Depth, ScreenColors, z1, z2, z2Pair, true);
	}
}

void DrawClippedTile16(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16, WRITE_4PIXELS16_FLIPPED, 4);
}

void DrawTile16HalfWidth(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();
	RENDER_TILE(WRITE_4PIXELS16_HALFWIDTH, WRITE_4PIXELS16_FLIPPED_HALFWIDTH, 2);
}

void DrawClippedTile16HalfWidth(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16_HALFWIDTH, WRITE_4PIXELS16_FLIPPED_HALFWIDTH, 2);
}

void DrawTile16x2(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();
	RENDER_TILE(WRITE_4PIXELS16x2, WRITE_4PIXELS16_FLIPPEDx2, 8);
}

void DrawClippedTile16x2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16x2, WRITE_4PIXELS16_FLIPPEDx2, 8);
}

void DrawTile16x2x2(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();
	RENDER_TILE(WRITE_4PIXELS16x2x2, WRITE_4PIXELS16_FLIPPEDx2x2, 8);
}

void DrawClippedTile16x2x2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16x2x2, WRITE_4PIXELS16_FLIPPEDx2x2, 8);
}

enum
{
	TILE_BLEND_ADD    = 0,
	TILE_BLEND_ADD1_2 = 1,
	TILE_BLEND_SUB    = 2,
	TILE_BLEND_SUB1_2 = 3
};

static always_inline uint16_t BlendSinglePixel(uint16_t src, uint16_t dst, uint8_t blendMode)
{
	switch (blendMode)
	{
		case TILE_BLEND_ADD:
			return COLOR_ADD(src, dst);
		case TILE_BLEND_ADD1_2:
			return COLOR_ADD1_2(src, dst);
		case TILE_BLEND_SUB:
			return COLOR_SUB(src, dst);
		default:
			return COLOR_SUB1_2(src, dst);
	}
}

static always_inline uint32_t BlendPairPixels(uint32_t src, uint32_t dst, uint8_t blendMode)
{
	switch (blendMode)
	{
		case TILE_BLEND_ADD:
			return COLOR_ADD_PAIR(src, dst);
		case TILE_BLEND_ADD1_2:
			return COLOR_ADD1_2_PAIR(src, dst);
		case TILE_BLEND_SUB:
			return COLOR_SUB_PAIR(src, dst);
		default:
			return COLOR_SUB1_2_PAIR(src, dst);
	}
}

static always_inline void Write4Pixels16Blend(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors, uint8_t blendMode, bool hFlip)
{
	const uint8_t* SubDepth = GFX.SubZBuffer + Offset;
	uint8_t* Depth = GFX.ZBuffer + Offset;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint16_t fixedColor = (uint16_t) GFX.FixedColor;
	const ptrdiff_t delta = GFX.Delta;
	const uint8_t z2Pair[2] = { z2, z2 };

	for (uint8_t N = 0; N < 4; N += 2)
	{
		uint8_t p0 = Pixels[hFlip ? (3 - N) : N];
		uint8_t p1 = Pixels[hFlip ? (2 - N) : (N + 1)];
		bool draw0 = (p0 != 0) && (z1 > Depth[N]);
		bool draw1 = (p1 != 0) && (z1 > Depth[N + 1]);

		if (draw0 && draw1 && SubDepth[N] >= 2 && SubDepth[N + 1] >= 2)
		{
			const uint16_t srcArr[2] = { ScreenColors[p0], ScreenColors[p1] };
			uint32_t src, dst, res;
			Copy32(&src, srcArr);
			Copy32(&dst, Screen + delta + N);
			res = BlendPairPixels(src, dst, blendMode);
			Copy32(Screen + N, &res);
			Copy16(Depth + N, z2Pair);
			continue;
		}

		if (draw0)
		{
			switch (SubDepth[N])
			{
				case 0:
					Screen[N] = ScreenColors[p0];
					break;
				case 1:
					Screen[N] = (blendMode <= TILE_BLEND_ADD1_2) ? COLOR_ADD(ScreenColors[p0], fixedColor) : COLOR_SUB(ScreenColors[p0], fixedColor);
					break;
				default:
					Screen[N] = BlendSinglePixel(ScreenColors[p0], Screen[delta + N], blendMode);
					break;
			}

			Depth[N] = z2;
		}

		if (draw1)
		{
			switch (SubDepth[N + 1])
			{
				case 0:
					Screen[N + 1] = ScreenColors[p1];
					break;
				case 1:
					Screen[N + 1] = (blendMode <= TILE_BLEND_ADD1_2) ? COLOR_ADD(ScreenColors[p1], fixedColor) : COLOR_SUB(ScreenColors[p1], fixedColor);
					break;
				default:
					Screen[N + 1] = BlendSinglePixel(ScreenColors[p1], Screen[delta + N + 1], blendMode);
					break;
			}

			Depth[N + 1] = z2;
		}
	}
}

static void WRITE_4PIXELS16_ADD           (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_ADD,    false); }
static void WRITE_4PIXELS16_FLIPPED_ADD   (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_ADD,    true);  }
static void WRITE_4PIXELS16_ADD1_2        (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_ADD1_2, false); }
static void WRITE_4PIXELS16_FLIPPED_ADD1_2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_ADD1_2, true);  }
static void WRITE_4PIXELS16_SUB           (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_SUB,    false); }
static void WRITE_4PIXELS16_FLIPPED_SUB   (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_SUB,    true);  }
static void WRITE_4PIXELS16_SUB1_2        (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_SUB1_2, false); }
static void WRITE_4PIXELS16_FLIPPED_SUB1_2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16Blend(Offset, Pixels, ScreenColors, TILE_BLEND_SUB1_2, true);  }

static always_inline void DrawTile16BlendRow(
	const uint8_t* bp, uint16_t* Screen, uint8_t* Depth, const uint8_t* SubDepth,
	const uint16_t* ScreenColors, uint8_t z1, uint8_t z2,
	uint16_t fixedColor, ptrdiff_t delta, uint8_t blendMode, bool hFlip)
{
	uint64_t bp64;
	Copy64(&bp64, bp);

	if (!bp64)
		return;

	const uint8_t z2Pair[2] = { z2, z2 };
	uint64_t sub64, d64;
	Copy64(&sub64, SubDepth);
	Copy64(&d64, Depth);

	if (sub64 == 0) /* Fast path 1: No subscreen pixels in this 8-pixel span */
	{
		if (d64 == 0) /* Fast sub-path: Z-Buffer is completely empty */
		{
			for (uint8_t N = 0; N < 8; N += 2)
			{
				uint8_t p0 = bp[hFlip ? (7 - N) : N];
				uint8_t p1 = bp[hFlip ? (6 - N) : (N + 1)];

				if (p0 && p1)
				{
					const uint16_t pair[2] = { ScreenColors[p0], ScreenColors[p1] };
					Copy32(Screen + N, pair);
					Copy16(Depth + N, z2Pair);
				}
				else if (p0)
				{
					Screen[N] = ScreenColors[p0];
					Depth[N]  = z2;
				}
				else if (p1)
				{
					Screen[N + 1] = ScreenColors[p1];
					Depth[N + 1]  = z2;
				}
			}

			return;
		}


		for (uint8_t N = 0; N < 8; N++)
		{
			uint8_t Pixel = bp[hFlip ? (7 - N) : N];

			if (z1 <= Depth[N] || !Pixel)
				continue;

			Screen[N] = ScreenColors[Pixel];
			Depth[N]  = z2;
		}

		return;
	}

	if ((((sub64 | 0x8080808080808080ULL) - 0x0202020202020202ULL) & 0x8080808080808080ULL) == 0x8080808080808080ULL) /* Fast path 2: All 8 pixels blend against subscreen (SubDepth[N] >= 2) */
	{
		if (d64 == 0) /* Fast sub-path: Z-Buffer is completely empty */
		{
			for (uint8_t N = 0; N < 8; N += 2)
			{
				uint8_t p0 = bp[hFlip ? (7 - N) : N];
				uint8_t p1 = bp[hFlip ? (6 - N) : (N + 1)];

				if (p0 && p1)
				{
					const uint16_t srcArr[2] = { ScreenColors[p0], ScreenColors[p1] };
					uint32_t src, dst, res;
					Copy32(&src, srcArr);
					Copy32(&dst, Screen + delta + N);
					res = BlendPairPixels(src, dst, blendMode);
					Copy32(Screen + N, &res);
					Copy16(Depth + N, z2Pair);
				}
				else if (p0)
				{
					Screen[N] = BlendSinglePixel(ScreenColors[p0], Screen[delta + N], blendMode);
					Depth[N]  = z2;
				}
				else if (p1)
				{
					Screen[N + 1] = BlendSinglePixel(ScreenColors[p1], Screen[delta + N + 1], blendMode);
					Depth[N + 1]  = z2;
				}
			}

			return;
		}


		for (uint8_t N = 0; N < 8; N += 2)
		{
			uint8_t p0 = bp[hFlip ? (7 - N) : N];
			uint8_t p1 = bp[hFlip ? (6 - N) : (N + 1)];
			bool draw0 = (p0 != 0) && (z1 > Depth[N]);
			bool draw1 = (p1 != 0) && (z1 > Depth[N + 1]);

			if (draw0 && draw1)
			{
				const uint16_t srcArr[2] = { ScreenColors[p0], ScreenColors[p1] };
				uint32_t src, dst, res;
				Copy32(&src, srcArr);
				Copy32(&dst, Screen + delta + N);
				res = BlendPairPixels(src, dst, blendMode);
				Copy32(Screen + N, &res);
				Copy16(Depth + N, z2Pair);
			}
			else
			{
				if (draw0)
				{
					Screen[N] = BlendSinglePixel(ScreenColors[p0], Screen[delta + N], blendMode);
					Depth[N]  = z2;
				}

				if (draw1)
				{
					Screen[N + 1] = BlendSinglePixel(ScreenColors[p1], Screen[delta + N + 1], blendMode);
					Depth[N + 1]  = z2;
				}
			}
		}

		return;
	}

	if (sub64 == 0x0101010101010101ULL) /* Fast path 3: All 8 pixels blend against FixedColor (SubDepth[N] == 1) */
	{
		const uint16_t fixedArr[2] = { fixedColor, fixedColor };
		uint32_t fixedPair;
		Copy32(&fixedPair, fixedArr);
		const uint8_t fixedMode = (blendMode <= TILE_BLEND_ADD1_2) ? TILE_BLEND_ADD : TILE_BLEND_SUB;

		for (uint8_t N = 0; N < 8; N += 2)
		{
			uint8_t p0 = bp[hFlip ? (7 - N) : N];
			uint8_t p1 = bp[hFlip ? (6 - N) : (N + 1)];
			bool draw0 = (p0 != 0) && (z1 > Depth[N]);
			bool draw1 = (p1 != 0) && (z1 > Depth[N + 1]);

			if (draw0 && draw1)
			{
				const uint16_t srcArr[2] = { ScreenColors[p0], ScreenColors[p1] };
				uint32_t src, res;
				Copy32(&src, srcArr);
				res = BlendPairPixels(src, fixedPair, fixedMode);
				Copy32(Screen + N, &res);
				Copy16(Depth + N, z2Pair);
			}
			else
			{
				if (draw0)
				{
					Screen[N] = (fixedMode == TILE_BLEND_ADD)
						? COLOR_ADD(ScreenColors[p0], fixedColor)
						: COLOR_SUB(ScreenColors[p0], fixedColor);
					Depth[N]  = z2;
				}

				if (draw1)
				{
					Screen[N + 1] = (fixedMode == TILE_BLEND_ADD)
						? COLOR_ADD(ScreenColors[p1], fixedColor)
						: COLOR_SUB(ScreenColors[p1], fixedColor);
					Depth[N + 1]  = z2;
				}
			}
		}

		return;
	}

	for (uint8_t N = 0; N < 8; N++) /* General fallback: mixed subscreen states across the 8 pixels */
	{
		uint8_t Pixel = bp[hFlip ? (7 - N) : N];

		if (z1 <= Depth[N] || !Pixel)
			continue;

		switch (SubDepth[N])
		{
			case 0:
				Screen[N] = ScreenColors[Pixel];
				break;
			case 1:
				Screen[N] = (blendMode <= TILE_BLEND_ADD1_2)
					? COLOR_ADD(ScreenColors[Pixel], fixedColor)
					: COLOR_SUB(ScreenColors[Pixel], fixedColor);
				break;
			default:
				Screen[N] = BlendSinglePixel(ScreenColors[Pixel], Screen[delta + N], blendMode);
				break;
		}

		Depth[N] = z2;
	}
}

static always_inline void DrawTile16Blend(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount, uint8_t blendMode)
{
	const uint8_t* SubDepth = GFX.SubZBuffer + Offset;
	uint8_t* Depth = GFX.ZBuffer + Offset;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	uint8_t* bp;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint16_t fixedColor = (uint16_t) GFX.FixedColor;
	const ptrdiff_t delta = GFX.Delta;
	const uint32_t ppl = GFX.PPL;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();

	switch (Tile & (V_FLIP | H_FLIP))
	{
		case 0:
			bp = pCache + StartLine;

			for (l = LineCount; l != 0; l--, bp += 8, Screen += ppl, Depth += ppl, SubDepth += ppl)
				DrawTile16BlendRow(bp, Screen, Depth, SubDepth, ScreenColors, z1, z2, fixedColor, delta, blendMode, false);

			break;
		case H_FLIP:
			bp = pCache + StartLine;

			for (l = LineCount; l != 0; l--, bp += 8, Screen += ppl, Depth += ppl, SubDepth += ppl)
				DrawTile16BlendRow(bp, Screen, Depth, SubDepth, ScreenColors, z1, z2, fixedColor, delta, blendMode, true);

			break;
		case H_FLIP | V_FLIP:
			bp = pCache + 56 - StartLine;

			for (l = LineCount; l != 0; l--, bp -= 8, Screen += ppl, Depth += ppl, SubDepth += ppl)
				DrawTile16BlendRow(bp, Screen, Depth, SubDepth, ScreenColors, z1, z2, fixedColor, delta, blendMode, true);

			break;
		case V_FLIP:
			bp = pCache + 56 - StartLine;

			for (l = LineCount; l != 0; l--, bp -= 8, Screen += ppl, Depth += ppl, SubDepth += ppl)
				DrawTile16BlendRow(bp, Screen, Depth, SubDepth, ScreenColors, z1, z2, fixedColor, delta, blendMode, false);

			break;
		default:
			break;
	}
}

void DrawTile16Add   (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount) { DrawTile16Blend(Tile, Offset, StartLine, LineCount, TILE_BLEND_ADD);    }
void DrawTile16Add1_2(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount) { DrawTile16Blend(Tile, Offset, StartLine, LineCount, TILE_BLEND_ADD1_2); }
void DrawTile16Sub   (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount) { DrawTile16Blend(Tile, Offset, StartLine, LineCount, TILE_BLEND_SUB);    }
void DrawTile16Sub1_2(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount) { DrawTile16Blend(Tile, Offset, StartLine, LineCount, TILE_BLEND_SUB1_2); }

void DrawClippedTile16Add(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16_ADD, WRITE_4PIXELS16_FLIPPED_ADD, 4);
}

void DrawClippedTile16Add1_2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16_ADD1_2, WRITE_4PIXELS16_FLIPPED_ADD1_2, 4);
}

void DrawClippedTile16Sub(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16_SUB, WRITE_4PIXELS16_FLIPPED_SUB, 4);
}

void DrawClippedTile16Sub1_2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16_SUB1_2, WRITE_4PIXELS16_FLIPPED_SUB1_2, 4);
}

static always_inline void Write4Pixels16FixedBlend(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors, bool isSub, bool hFlip)
{
	const uint8_t* SubDepth = GFX.SubZBuffer + Offset;
	uint8_t* Depth = GFX.ZBuffer + Offset;
	uint16_t* Screen = (uint16_t*) GFX.S + Offset;
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint16_t fixedColor = (uint16_t) GFX.FixedColor;
	const uint16_t fixedArr[2] = { fixedColor, fixedColor };
	uint32_t fixedPair;
	Copy32(&fixedPair, fixedArr);
	const uint8_t z2Pair[2] = { z2, z2 };

	for (uint8_t N = 0; N < 4; N += 2)
	{
		uint8_t p0 = Pixels[hFlip ? (3 - N) : N];
		uint8_t p1 = Pixels[hFlip ? (2 - N) : (N + 1)];
		bool draw0 = (p0 != 0) && (z1 > Depth[N]);
		bool draw1 = (p1 != 0) && (z1 > Depth[N + 1]);

		if (draw0 && draw1 && SubDepth[N] == 1 && SubDepth[N + 1] == 1)
		{
			const uint16_t srcArr[2] = { ScreenColors[p0], ScreenColors[p1] };
			uint32_t src, res;
			Copy32(&src, srcArr);
			res = isSub ? COLOR_SUB1_2_PAIR(src, fixedPair) : COLOR_ADD1_2_PAIR(src, fixedPair);
			Copy32(Screen + N, &res);
			Copy16(Depth + N, z2Pair);
			continue;
		}

		if (draw0)
		{
			Screen[N] = (SubDepth[N] == 1)
				? (isSub ? COLOR_SUB1_2(ScreenColors[p0], fixedColor) : COLOR_ADD1_2(ScreenColors[p0], fixedColor))
				: ScreenColors[p0];
			Depth[N] = z2;
		}

		if (draw1)
		{
			Screen[N + 1] = (SubDepth[N + 1] == 1)
				? (isSub ? COLOR_SUB1_2(ScreenColors[p1], fixedColor) : COLOR_ADD1_2(ScreenColors[p1], fixedColor))
				: ScreenColors[p1];
			Depth[N + 1] = z2;
		}
	}
}

static void WRITE_4PIXELS16_ADDF1_2        (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16FixedBlend(Offset, Pixels, ScreenColors, false, false); }
static void WRITE_4PIXELS16_FLIPPED_ADDF1_2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16FixedBlend(Offset, Pixels, ScreenColors, false, true);  }
static void WRITE_4PIXELS16_SUBF1_2        (int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16FixedBlend(Offset, Pixels, ScreenColors, true,  false); }
static void WRITE_4PIXELS16_FLIPPED_SUBF1_2(int32_t Offset, const uint8_t* Pixels, const uint16_t* ScreenColors) { Write4Pixels16FixedBlend(Offset, Pixels, ScreenColors, true,  true);  }

void DrawTile16FixedAdd1_2(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();
	RENDER_TILE(WRITE_4PIXELS16_ADDF1_2, WRITE_4PIXELS16_FLIPPED_ADDF1_2, 4);
}

void DrawClippedTile16FixedAdd1_2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16_ADDF1_2, WRITE_4PIXELS16_FLIPPED_ADDF1_2, 4);
}

void DrawTile16FixedSub1_2(uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();
	RENDER_TILE(WRITE_4PIXELS16_SUBF1_2, WRITE_4PIXELS16_FLIPPED_SUBF1_2, 4);
}

void DrawClippedTile16FixedSub1_2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
	uint8_t* bp;
	TILE_PREAMBLE_VARS();
	TILE_CLIP_PREAMBLE_VARS();
	RENDER_CLIPPED_TILE_VARS();
	TILE_PREAMBLE_CODE();
	TILE_CLIP_PREAMBLE_CODE();
	RENDER_CLIPPED_TILE_CODE(WRITE_4PIXELS16_SUBF1_2, WRITE_4PIXELS16_FLIPPED_SUBF1_2, 4);
}

enum
{
	LARGE_BLEND_NONE   = 0,
	LARGE_BLEND_ADD    = 1,
	LARGE_BLEND_ADD1_2 = 2,
	LARGE_BLEND_SUB    = 3,
	LARGE_BLEND_SUB1_2 = 4
};

static always_inline void RenderLargePixel16(
	uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels,
	uint32_t StartLine, uint32_t LineCount, uint8_t blendMode, bool halfWidth)
{
	uint16_t* sp = (uint16_t*) GFX.S + Offset;
	uint8_t* Depth = (blendMode == LARGE_BLEND_NONE ? GFX.DB : GFX.ZBuffer) + Offset;
	TILE_PREAMBLE_VARS();
	TILE_PREAMBLE_CODE();

	if (Tile & H_FLIP)
		StartPixel = 7 - StartPixel;

	uint8_t pixIdx = pCache[((Tile & V_FLIP) ? (56 - StartLine) : StartLine) + StartPixel];

	if (!pixIdx)
		return;

	const uint16_t color = ScreenColors[pixIdx];
	const uint16_t colorPair[2] = { color, color };
	const uint8_t z1 = GFX.Z1;
	const uint8_t z2 = GFX.Z2;
	const uint8_t z2Pair[2] = { z2, z2 };
	const uint32_t ppl = GFX.PPL;
	const ptrdiff_t depthDelta = GFX.DepthDelta;
	const ptrdiff_t delta = GFX.Delta;
	const uint16_t fixedColor = (uint16_t) GFX.FixedColor;
	const uint32_t count = halfWidth ? (Pixels >> 1) : Pixels;

	for (l = LineCount; l != 0; l--, sp += ppl, Depth += ppl)
	{
		if (blendMode == LARGE_BLEND_NONE)
		{
			uint32_t x = 0;

			while (x + 2 <= count)
			{
				if (z1 > Depth[x] && z1 > Depth[x + 1])
				{
					Copy32(sp + x, colorPair);
					Copy16(Depth + x, z2Pair);
				}
				else
				{
					if (z1 > Depth[x])
					{
						sp[x] = color;
						Depth[x] = z2;
					}

					if (z1 > Depth[x + 1])
					{
						sp[x + 1] = color;
						Depth[x + 1] = z2;
					}
				}

				x += 2;
			}

			if (x < count && z1 > Depth[x])
			{
				sp[x] = color;
				Depth[x] = z2;
			}

			continue;
		}

		for (uint32_t x = 0; x < count; x++)
		{
			if (z1 <= Depth[x])
				continue;

			uint8_t subD = Depth[x + depthDelta];

			if (subD == 0)
				sp[x] = color;
			else if (subD == 1)
				sp[x] = (blendMode <= LARGE_BLEND_ADD1_2) ? COLOR_ADD(color, fixedColor) : COLOR_SUB(color, fixedColor);
			else
			{
				uint16_t dst = sp[x + delta];

				switch (blendMode)
				{
					case LARGE_BLEND_ADD:
						sp[x] = COLOR_ADD(color, dst);
						break;
					case LARGE_BLEND_ADD1_2:
						sp[x] = COLOR_ADD1_2(color, dst);
						break;
					case LARGE_BLEND_SUB:
						sp[x] = COLOR_SUB(color, dst);
						break;
					default:
						sp[x] = COLOR_SUB1_2(color, dst);
						break;
				}
			}

			Depth[x] = z2;
		}
	}
}

void DrawLargePixel16         (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount) { RenderLargePixel16(Tile, Offset, StartPixel, Pixels, StartLine, LineCount, LARGE_BLEND_NONE,   false); }
void DrawLargePixel16HalfWidth(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount) { RenderLargePixel16(Tile, Offset, StartPixel, Pixels, StartLine, LineCount, LARGE_BLEND_NONE,   true);  }
void DrawLargePixel16Add      (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount) { RenderLargePixel16(Tile, Offset, StartPixel, Pixels, StartLine, LineCount, LARGE_BLEND_ADD,    false); }
void DrawLargePixel16Add1_2   (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount) { RenderLargePixel16(Tile, Offset, StartPixel, Pixels, StartLine, LineCount, LARGE_BLEND_ADD1_2, false); }
void DrawLargePixel16Sub      (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount) { RenderLargePixel16(Tile, Offset, StartPixel, Pixels, StartLine, LineCount, LARGE_BLEND_SUB,    false); }
void DrawLargePixel16Sub1_2   (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount) { RenderLargePixel16(Tile, Offset, StartPixel, Pixels, StartLine, LineCount, LARGE_BLEND_SUB1_2, false); }
