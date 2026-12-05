#include "utils/base.h"

#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "cpuexec.h"
#include "gfx.h"
#include "cheats.h"
#include "pixform.h"
#include "tile.h"

#include "new/input.h"

enum
{
	BLACK = 0,
	M7 = 19,
	SAFETY = 32,
	NUM_SPRITE_OBJS = 32,
	NUM_SPRITE_TILES = 34,
	NUM_SPRITE_HACK = 127
};

void ComputeClipWindows(void);

static const uint8_t BitShifts[8][4] =
{{2, 2, 2, 2},  /* 0 */
 {4, 4, 2, 0},  /* 1 */
 {4, 4, 0, 0},  /* 2 */
 {8, 4, 0, 0},  /* 3 */
 {8, 2, 0, 0},  /* 4 */
 {4, 2, 0, 0},  /* 5 */
 {4, 0, 0, 0},  /* 6 */
 {8, 0, 0, 0}}; /* 7 */

static const uint8_t TileShifts[8][4] =
{{4, 4, 4, 4},  /* 0 */
 {5, 5, 4, 0},  /* 1 */
 {5, 5, 0, 0},  /* 2 */
 {6, 5, 0, 0},  /* 3 */
 {6, 4, 0, 0},  /* 4 */
 {5, 4, 0, 0},  /* 5 */
 {5, 0, 0, 0},  /* 6 */
 {6, 0, 0, 0}}; /* 7 */

static const uint8_t PaletteShifts[8][4] =
{{2, 2, 2, 2},  /* 0 */
 {4, 4, 2, 0},  /* 1 */
 {4, 4, 0, 0},  /* 2 */
 {0, 4, 0, 0},  /* 3 */
 {0, 2, 0, 0},  /* 4 */
 {4, 2, 0, 0},  /* 5 */
 {4, 0, 0, 0},  /* 6 */
 {0, 0, 0, 0}}; /* 7 */

static const uint8_t PaletteMasks[8][4] =
{{7, 7, 7, 7},  /* 0 */
 {7, 7, 7, 0},  /* 1 */
 {7, 7, 0, 0},  /* 2 */
 {0, 7, 0, 0},  /* 3 */
 {0, 7, 0, 0},  /* 4 */
 {7, 7, 0, 0},  /* 5 */
 {7, 0, 0, 0},  /* 6 */
 {0, 0, 0, 0}}; /* 7 */

static const uint8_t Depths[8][4] =
{{TILE_2BIT, TILE_2BIT, TILE_2BIT, TILE_2BIT}, /* 0 */
 {TILE_4BIT, TILE_4BIT, TILE_2BIT, 0},         /* 1 */
 {TILE_4BIT, TILE_4BIT, 0,         0},         /* 2 */
 {TILE_8BIT, TILE_4BIT, 0,         0},         /* 3 */
 {TILE_8BIT, TILE_2BIT, 0,         0},         /* 4 */
 {TILE_4BIT, TILE_2BIT, 0,         0},         /* 5 */
 {TILE_4BIT, 0,         0,         0},         /* 6 */
 {0,         0,         0,         0}};        /* 7 */

NormalTileRenderer DrawTilePtr = NULL;
ClippedTileRenderer DrawClippedTilePtr = NULL;
NormalTileRenderer DrawHiResTilePtr = NULL;
ClippedTileRenderer DrawHiResClippedTilePtr = NULL;
LargePixelRenderer DrawLargePixelPtr = NULL;

extern SBG BG;

extern SLineData LineData[240];
extern SLineMatrixData LineMatrixData[240];

uint8_t Mode7Depths[2];

static inline int32_t Clip10BitSigned(int32_t a)
{
	return (a & (BIT_AT(10) - 1)) + ((((a & BIT_AT(13)) ^ BIT_AT(13)) - BIT_AT(13)) >> 3);
}

static inline bool OnMainBit(uint8_t bit)
{
	return GFX.r212c & BIT_AT(bit);
}

static inline bool SubOrAdd(uint8_t bit)
{
	return GFX.r2131 & BIT_AT(bit);
}

static inline bool OnSubBit(uint8_t bit)
{
	return (GFX.r2130 & 0x30) != 0x30 && (GFX.r2130 & 2) && (GFX.r212d & BIT_AT(bit));
}

static inline bool AnythingOnSub(void)
{
	return (GFX.r2130 & 0x30) != 0x30 && (GFX.r2130 & 2) && (GFX.r212d & 0x1f);
}

static inline bool AddOrSubOnAnything(void)
{
	return GFX.r2131 & 0x3f;
}

static inline void FixInterlace(void)
{
	uint32_t y;

	if (!IPPU.DoubleHeightPixels || ((PPU.BGMode == 5 || PPU.BGMode == 6) && IPPU.Interlace))
		return;

	for (y = GFX.StartY; y <= GFX.EndY; y++)
		memcpy(GFX.Screen + (y * 2 + 1) * GFX.RealPPL, GFX.Screen + y * 2 * GFX.RealPPL, GFX.RealPPL); /* memmove converted: Same malloc, non-overlapping addresses [Neb] */
}

void DrawTile16 (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawTile16x2 (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16x2 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawTile16x2x2 (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16x2x2 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawLargePixel16 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount);
void DrawTile16Add (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16Add (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawTile16Add1_2 (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16Add1_2 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawTile16FixedAdd1_2 (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16FixedAdd1_2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawTile16Sub (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16Sub (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawTile16Sub1_2 (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16Sub1_2 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawTile16FixedSub1_2 (uint32_t Tile, int32_t Offset, uint32_t StartLine, uint32_t LineCount);
void DrawClippedTile16FixedSub1_2(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
void DrawLargePixel16Add (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount);
void DrawLargePixel16Add1_2 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount);
void DrawLargePixel16Sub (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount);
void DrawLargePixel16Sub1_2 (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount);

static inline uint8_t* AllocWithSafety(size_t size)
{
	uint8_t* alloc8 = calloc(1, size + SAFETY);

	if (alloc8)
		alloc8 += SAFETY;

	return alloc8;
}

static inline void FreeWithSafety(uint8_t** alloc)
{
	uint8_t* alloc8 = *alloc;

	if (!alloc8)
		return;

	alloc8 -= SAFETY;
	free(alloc8);
	*alloc = NULL;
}

bool GraphicsInit(void)
{
	GFX.Screen = AllocWithSafety(EXT_PITCH * EXT_HEIGHT);
	GFX.SubScreen = AllocWithSafety(EXT_PITCH * EXT_HEIGHT);
	GFX.ZBuffer = AllocWithSafety((EXT_PITCH >> 1) * EXT_HEIGHT);
	GFX.SubZBuffer = AllocWithSafety((EXT_PITCH >> 1) * EXT_HEIGHT);

	if (!GFX.Screen || !GFX.SubScreen || !GFX.ZBuffer || !GFX.SubZBuffer)
	{
		GraphicsDeinit();
		return false;
	}

	GFX.Pitch = EXT_PITCH;
	GFX.RealPPL = GFX.Pitch;
	GFX.ZPitch = GFX.Pitch;
	GFX.ZPitch >>= 1;
	GFX.Delta = (GFX.SubScreen - GFX.Screen) >> 1;
	GFX.DepthDelta = GFX.SubZBuffer - GFX.ZBuffer;
	IPPU.OBJChanged = true;
	IPPU.DirectColorMapsNeedRebuild = true;
	GFX.PixSize = 1;
	DrawTilePtr = DrawTile16;
	DrawClippedTilePtr = DrawClippedTile16;
	DrawLargePixelPtr = DrawLargePixel16;
	DrawHiResTilePtr = DrawTile16;
	DrawHiResClippedTilePtr = DrawClippedTile16;
	GFX.PPL = GFX.Pitch >> 1;
	GFX.PPLx2 = GFX.Pitch;
	FixColorBrightness();
	return true;
}

void GraphicsDeinit(void) /* Free any memory allocated in GraphicsInit */
{
	FreeWithSafety(&GFX.Screen);
	FreeWithSafety(&GFX.SubScreen);
	FreeWithSafety(&GFX.ZBuffer);
	FreeWithSafety(&GFX.SubZBuffer);
}

void BuildDirectColorMaps(void)
{
	uint32_t p, c;
	IPPU.XB = mul_brightness[PPU.Brightness];

	for (p = 0; p < 8; p++)
		for (c = 0; c < 256; c++)
			DirectColorMaps[p][c] = BUILD_PIXEL(IPPU.XB[((c & 7) << 2) | ((p & 1) << 1)], IPPU.XB[((c & 0x38) >> 1) | (p & 2)], IPPU.XB[((c & 0xc0) >> 3) | (p & 4)]);

	IPPU.DirectColorMapsNeedRebuild = false;
}

void StartScreenRefresh(void)
{
	if (!IPPU.RenderThisFrame)
		return;

	IPPU.PreviousLine = IPPU.CurrentLine = 0;

	if (PPU.BGMode == 5 || PPU.BGMode == 6)
		IPPU.Interlace = Memory->FillRAM[0x2133] & 1;

	if (PPU.BGMode == 5 || PPU.BGMode == 6 || IPPU.Interlace)
	{
		IPPU.RenderedScreenWidth = SNES_WIDTH << 1;
		IPPU.DoubleWidthPixels = true;

		if (IPPU.Interlace)
		{
			IPPU.RenderedScreenHeight = PPU.ScreenHeight << 1;
			IPPU.DoubleHeightPixels = true;
			GFX.Pitch = GFX.RealPPL * 2;
			GFX.PPL = GFX.PPLx2 = GFX.RealPPL;
		}
		else
		{
			IPPU.RenderedScreenHeight = PPU.ScreenHeight;
			GFX.Pitch = GFX.RealPPL;
			IPPU.DoubleHeightPixels = false;
			GFX.PPL = GFX.Pitch >> 1;
			GFX.PPLx2 = GFX.PPL << 1;
		}
	}
	else
	{
		IPPU.RenderedScreenWidth = SNES_WIDTH;
		IPPU.RenderedScreenHeight = PPU.ScreenHeight;
		IPPU.DoubleWidthPixels = false;
		IPPU.DoubleHeightPixels = false;
		GFX.Pitch = GFX.RealPPL;
		GFX.PPL = GFX.PPLx2 >> 1;
		GFX.ZPitch = GFX.RealPPL;
		GFX.ZPitch >>= 1;
	}

	PPU.RecomputeClipWindows = true;
	GFX.DepthDelta = GFX.SubZBuffer - GFX.ZBuffer;
	GFX.Delta = (GFX.SubScreen - GFX.Screen) >> 1;
}

void EndScreenRefresh(void)
{
	if (IPPU.RenderThisFrame)
	{
		FlushRedraw();

		if (IPPU.ColorsChanged)
		{
			uint32_t saved = PPU.CGDATA[0];
			IPPU.ColorsChanged = false;
			PPU.CGDATA[0] = saved;
		}

		GFX.Pitch = GFX.RealPPL;
		GFX.PPL = GFX.PPLx2 >> 1;
	}

	IPPU.FinishedFrame = true;
	ControlEOF();
	ApplyCheats();
}

void RenderLine(uint8_t C)
{
	if (!IPPU.RenderThisFrame)
	{
		if (IPPU.OBJChanged) /* We still need to update this */
			SetupOBJ();

		PPU.RangeTimeOver |= GFX.OBJLines[C].RTOFlags;
		return;
	}

	LineData[C].BG[0].VOffset = PPU.BG[0].VOffset + 1;
	LineData[C].BG[0].HOffset = PPU.BG[0].HOffset;
	LineData[C].BG[1].VOffset = PPU.BG[1].VOffset + 1;
	LineData[C].BG[1].HOffset = PPU.BG[1].HOffset;

	if (PPU.BGMode == 7)
	{
		SLineMatrixData* p = LineMatrixData + C;
		p->MatrixA = PPU.MatrixA;
		p->MatrixB = PPU.MatrixB;
		p->MatrixC = PPU.MatrixC;
		p->MatrixD = PPU.MatrixD;
		p->CenterX = PPU.CenterX;
		p->CenterY = PPU.CenterY;
	}
	else
	{
		LineData[C].BG[2].VOffset = PPU.BG[2].VOffset + 1;
		LineData[C].BG[2].HOffset = PPU.BG[2].HOffset;
		LineData[C].BG[3].VOffset = PPU.BG[3].VOffset + 1;
		LineData[C].BG[3].HOffset = PPU.BG[3].HOffset;
	}

	IPPU.CurrentLine = C + 1;
}

static inline void SelectTileRenderer(bool normal)
{
	if (normal)
	{
		DrawTilePtr = DrawTile16;
		DrawClippedTilePtr = DrawClippedTile16;
		DrawLargePixelPtr = DrawLargePixel16;
		return;
	}

	switch (GFX.r2131 & 0xC0)
	{
		case 0x00:
			DrawTilePtr = DrawTile16Add;
			DrawClippedTilePtr = DrawClippedTile16Add;
			DrawLargePixelPtr = DrawLargePixel16Add;
			break;
		case 0x40:
			if (GFX.r2130 & 2)
			{
				DrawTilePtr = DrawTile16Add1_2;
				DrawClippedTilePtr = DrawClippedTile16Add1_2;
			}
			else
			{
				/* Fixed color addition */
				DrawTilePtr = DrawTile16FixedAdd1_2;
				DrawClippedTilePtr = DrawClippedTile16FixedAdd1_2;
			}

			DrawLargePixelPtr = DrawLargePixel16Add1_2;
			break;
		case 0x80:
			DrawTilePtr = DrawTile16Sub;
			DrawClippedTilePtr = DrawClippedTile16Sub;
			DrawLargePixelPtr = DrawLargePixel16Sub;
			break;
		case 0xC0:
			if (GFX.r2130 & 2)
			{
				DrawTilePtr = DrawTile16Sub1_2;
				DrawClippedTilePtr = DrawClippedTile16Sub1_2;
			}
			else
			{
				/* Fixed color substraction */
				DrawTilePtr = DrawTile16FixedSub1_2;
				DrawClippedTilePtr = DrawClippedTile16FixedSub1_2;
			}

			DrawLargePixelPtr = DrawLargePixel16Sub1_2;
			break;
	}
}

void SetupOBJ(void)
{
	uint8_t S, FirstSprite;
	int32_t Height, SmallWidth, SmallHeight, LargeWidth, LargeHeight, HPos;

	switch (PPU.OBJSizeSelect)
	{
		case 0:
			SmallWidth = SmallHeight = 8;
			LargeWidth = LargeHeight = 16;
			break;
		case 1:
			SmallWidth = SmallHeight = 8;
			LargeWidth = LargeHeight = 32;
			break;
		case 2:
			SmallWidth = SmallHeight = 8;
			LargeWidth = LargeHeight = 64;
			break;
		case 3:
			SmallWidth = SmallHeight = 16;
			LargeWidth = LargeHeight = 32;
			break;
		case 4:
			SmallWidth = SmallHeight = 16;
			LargeWidth = LargeHeight = 64;
			break;
		case 5:
			SmallWidth = SmallHeight = 32;
			LargeWidth = LargeHeight = 64;
			break;
		case 6:
			SmallWidth = 16;
			SmallHeight = 32;
			LargeWidth = 32;
			LargeHeight = 64;
			break;
		case 7:
			SmallWidth = 16;
			SmallHeight = 32;
			LargeWidth = LargeHeight = 32;
			break;
		default:
			unreachable();
	}

	/* OK, we have three cases here. Either there's no priority, priority is
	 * normal FirstSprite, or priority is FirstSprite+Y. The first two are
	 * easy, the last is somewhat more... interesting. So we split them up. */
	if (!PPU.OAMPriorityRotation || !(PPU.OAMFlip & PPU.OAMAddr & 1)) /* normal case */
	{
		uint8_t Y;
		int32_t line, i;
		uint8_t LineOBJ[SNES_HEIGHT_EXTENDED];
		const int32_t maxTiles = GFX.ReducedSpriteFlicker ? NUM_SPRITE_HACK : NUM_SPRITE_TILES;
		memset(LineOBJ, 0, sizeof(LineOBJ));

		for (i = 0; i < SNES_HEIGHT_EXTENDED; i++)
		{
			GFX.OBJLines[i].RTOFlags = 0;
			GFX.OBJLines[i].Tiles = maxTiles;
		}

		FirstSprite = PPU.FirstSprite;
		S = FirstSprite;

		do
		{
			if (PPU.OBJ[S].Size)
			{
				GFX.OBJWidths[S] = LargeWidth;
				Height = LargeHeight;
			}
			else
			{
				GFX.OBJWidths[S] = SmallWidth;
				Height = SmallHeight;
			}

			HPos = PPU.OBJ[S].HPos;

			if (HPos == -256)
				HPos = 0;

			if (HPos > -GFX.OBJWidths[S] && HPos <= 256)
			{
				if (HPos < 0)
					GFX.OBJVisibleTiles[S] = (GFX.OBJWidths[S] + HPos + 7) >> 3;
				else if (HPos + GFX.OBJWidths[S] > 255)
					GFX.OBJVisibleTiles[S] = (256 - HPos + 7) >> 3;
				else
					GFX.OBJVisibleTiles[S] = GFX.OBJWidths[S] >> 3;

				for (line = 0, Y = (uint8_t) (PPU.OBJ[S].VPos & 0xff); line < Height; Y++, line++)
				{
					if (Y >= SNES_HEIGHT_EXTENDED)
						continue;

					if (LineOBJ[Y] >= 32)
					{
						GFX.OBJLines[Y].RTOFlags |= 0x40;
						continue;
					}

					GFX.OBJLines[Y].Tiles -= GFX.OBJVisibleTiles[S];

					if (GFX.OBJLines[Y].Tiles < 0)
						GFX.OBJLines[Y].RTOFlags |= 0x80;

					GFX.OBJLines[Y].OBJ[LineOBJ[Y]].Sprite = S;

					if (PPU.OBJ[S].VFlip) /* Yes, Width not Height. It so happens that the sprites with H = 2 * W flip as two W * W sprites. */
						GFX.OBJLines[Y].OBJ[LineOBJ[Y]].Line = line ^ (GFX.OBJWidths[S] - 1);
					else
						GFX.OBJLines[Y].OBJ[LineOBJ[Y]].Line = line;

					LineOBJ[Y]++;
				}
			}

			S = (S + 1) & 0x7f;
		} while (S != FirstSprite);

		const uint8_t maxObjs = (GFX.ReducedSpriteFlicker ? NUM_SPRITE_HACK : NUM_SPRITE_OBJS);

		if (LineOBJ[0] < maxObjs)
			GFX.OBJLines[0].OBJ[LineOBJ[0]].Sprite = -1;

		for (Y = 1; Y < SNES_HEIGHT_EXTENDED; Y++)
		{
			if (LineOBJ[Y] < maxObjs)
				GFX.OBJLines[Y].OBJ[LineOBJ[Y]].Sprite = -1;

			GFX.OBJLines[Y].RTOFlags |= GFX.OBJLines[Y - 1].RTOFlags;
		}
	}
	else /* evil FirstSprite+Y case */
	{
		int32_t line, Y;
		uint8_t OBJOnLine[SNES_HEIGHT_EXTENDED][128];

		/* We only initialise this per line, as needed. [Neb] - Bonus: We can quickly avoid looping if a line has no OBJs. */
		bool AnyOBJOnLine[SNES_HEIGHT_EXTENDED];
		memset(AnyOBJOnLine, false, sizeof(AnyOBJOnLine));

		for (S = 0; S < 128; S++) /* First, find out which sprites are on which lines */
		{
			HPos = PPU.OBJ[S].HPos;

			if (PPU.OBJ[S].Size)
			{
				GFX.OBJWidths[S] = LargeWidth;
				Height = LargeHeight;
			}
			else
			{
				GFX.OBJWidths[S] = SmallWidth;
				Height = SmallHeight;
			}

			if (HPos == -256)
				HPos = 256;

			if (HPos > -GFX.OBJWidths[S] && HPos <= 256)
			{
				if (HPos < 0)
					GFX.OBJVisibleTiles[S] = (GFX.OBJWidths[S] + HPos + 7) >> 3;
				else if (HPos + GFX.OBJWidths[S] >= 257)
					GFX.OBJVisibleTiles[S] = (257 - HPos + 7) >> 3;
				else
					GFX.OBJVisibleTiles[S] = GFX.OBJWidths[S] >> 3;

				for (line = 0, Y = (uint8_t) (PPU.OBJ[S].VPos & 0xff); line < Height; Y++, line++)
				{
					if (Y >= SNES_HEIGHT_EXTENDED)
						continue;

					if (!AnyOBJOnLine[Y])
					{
						memset(OBJOnLine[Y], 0, 128);
						AnyOBJOnLine[Y] = true;
					}

					if (PPU.OBJ[S].VFlip) /* Yes, Width not Height. It so happens that the sprites with H=2*W flip as two WxW sprites. */
						OBJOnLine[Y][S] = (line ^ (GFX.OBJWidths[S] - 1)) | 0x80;
					else
						OBJOnLine[Y][S] = line | 0x80;
				}
			}
		}

		for (Y = 0; Y < SNES_HEIGHT_EXTENDED; Y++) /* Now go through and pull out those OBJ that are actually visible. */
		{
			int32_t j = 0;
			GFX.OBJLines[Y].RTOFlags = Y ? GFX.OBJLines[Y - 1].RTOFlags : 0;
			GFX.OBJLines[Y].Tiles = (GFX.ReducedSpriteFlicker ? NUM_SPRITE_HACK : NUM_SPRITE_TILES);

			if (AnyOBJOnLine[Y])
			{
				FirstSprite = (PPU.FirstSprite + Y) & 0x7F;
				S = FirstSprite;

				do
				{
					if (OBJOnLine[Y][S])
					{
						if (j >= (GFX.ReducedSpriteFlicker ? NUM_SPRITE_HACK : NUM_SPRITE_OBJS))
						{
							GFX.OBJLines[Y].RTOFlags |= 0x40;
							break;
						}

						GFX.OBJLines[Y].Tiles -= GFX.OBJVisibleTiles[S];

						if (GFX.OBJLines[Y].Tiles < 0)
							GFX.OBJLines[Y].RTOFlags |= 0x80;

						GFX.OBJLines[Y].OBJ[j].Sprite = S;
						GFX.OBJLines[Y].OBJ[j++].Line = OBJOnLine[Y][S] & ~0x80;
					}

					S = (S + 1) & 0x7F;
				} while (S != FirstSprite);
			}

			if (j < (GFX.ReducedSpriteFlicker ? NUM_SPRITE_HACK : NUM_SPRITE_OBJS))
				GFX.OBJLines[Y].OBJ[j].Sprite = -1;
		}
	}

	IPPU.OBJChanged = false;
}

static struct
{
	BIT(     Value);
	uint16_t Pos;
} OBJWindows[7];

static bool OBJWindowsDirty = true;

static void DrawOBJS(bool OnMain, uint8_t D)
{
	static const ClipData* LastOBJClip = NULL;
	int32_t clipcount;
	uint32_t Y, Offset;
	BG.BitShift = 4;
	SelectConvertTile();
	BG.TileShift = 5;
	BG.TileAddress = PPU.OBJNameBase;
	BG.StartPalette = 128;
	BG.PaletteShift = 4;
	BG.PaletteMask = 7;
	BG.Buffer = IPPU.TileCache[TILE_4BIT];
	BG.Buffered = IPPU.TileCached[TILE_4BIT];
	BG.NameSelect = PPU.OBJNameSelect;
	BG.DirectColorMode = false;
	GFX.PixSize = 1;

	if (OBJWindowsDirty || LastOBJClip != GFX.CurrentClip)
	{
		clipcount = GFX.CurrentClip->Count[4];
		OBJWindowsDirty = false;
		LastOBJClip = GFX.CurrentClip;

		if (!clipcount)
		{
			OBJWindows[0].Pos = 0;
			OBJWindows[0].Value = true;
			OBJWindows[1].Pos = 256;
			OBJWindows[1].Value = false;
			OBJWindows[2].Pos = 1000;
			OBJWindows[2].Value = false;
		}
		else
		{
			int32_t clip, i;
			OBJWindows[0].Pos = 1000;
			OBJWindows[0].Value = false;

			for (clip = 0, i = 1; clip < clipcount; clip++)
			{
				int32_t j;

				if (GFX.CurrentClip->Right[clip][4] <= GFX.CurrentClip->Left[clip][4])
					continue;

				for (j = 0; j < i && OBJWindows[j].Pos < GFX.CurrentClip->Left[clip][4]; j++);

				if (j < i && OBJWindows[j].Pos == GFX.CurrentClip->Left[clip][4])
				{
					OBJWindows[j].Value = true;
				}
				else
				{
					if (j < i) /* memmove required: Overlapping addresses [Neb] */
						memmove(OBJWindows + j + 1, OBJWindows + j, sizeof(OBJWindows[0]) * (i - j));

					OBJWindows[j].Pos = GFX.CurrentClip->Left[clip][4];
					OBJWindows[j].Value = true;
					i++;
				}

				for (j = 0; j < i && OBJWindows[j].Pos < GFX.CurrentClip->Right[clip][4]; j++);

				if (j < i && OBJWindows[j].Pos == GFX.CurrentClip->Right[clip][4])
					continue;

				if (j < i) /* memmove required: Overlapping addresses [Neb] */
					memmove(OBJWindows + j + 1, OBJWindows + j, sizeof(OBJWindows[0]) * (i - j));

				OBJWindows[j].Pos = GFX.CurrentClip->Right[clip][4];
				OBJWindows[j].Value = false;
				i++;
			}
		}
	}

	if (PPU.BGMode == 5 || PPU.BGMode == 6)
	{
		/* Bah, OnMain is never used except to determine if calling
		 * SelectTileRenderer is necessary. So let's hack it to false here
		 * to stop SelectTileRenderer from being called when it causes
		 * problems. */
		OnMain = false;
		GFX.PixSize = 2;

		if (IPPU.DoubleHeightPixels)
		{
			DrawTilePtr = DrawTile16x2x2;
			DrawClippedTilePtr = DrawClippedTile16x2x2;
		}
		else
		{
			DrawTilePtr = DrawTile16x2;
			DrawClippedTilePtr = DrawClippedTile16x2;
		}
	}
	else
	{
		DrawTilePtr = DrawTile16;
		DrawClippedTilePtr = DrawClippedTile16;
	}

	GFX.Z1 = D + 2;

	for (Y = GFX.StartY, Offset = Y * GFX.PPL; Y <= GFX.EndY; Y++, Offset += GFX.PPL)
	{
		int32_t I, tiles = GFX.OBJLines[Y].Tiles;

		for (I = 0; I < (GFX.ReducedSpriteFlicker ? NUM_SPRITE_HACK : NUM_SPRITE_OBJS); I++)
		{
			int32_t TileInc = 1;
			int32_t TileLine;
			int32_t TileX;
			int32_t BaseTile;
			bool WinStat = true;
			int32_t WinIdx = 0, NextPos = -1000;
			int32_t t, O;
			int32_t X;
			int32_t S = GFX.OBJLines[Y].OBJ[I].Sprite;

			if (S < 0)
				break;

			tiles += GFX.OBJVisibleTiles[S];

			if (tiles <= 0)
				continue;

			if (OnMain && SubOrAdd(4))
				SelectTileRenderer(!GFX.Pseudo && PPU.OBJ[S].Palette < 4);

			BaseTile = (((GFX.OBJLines[Y].OBJ[I].Line << 1) + (PPU.OBJ[S].Name & 0xf0)) & 0xf0) | (PPU.OBJ[S].Name & 0x100) | (PPU.OBJ[S].Palette << 10);
			TileX = PPU.OBJ[S].Name & 0x0f;
			TileLine = (GFX.OBJLines[Y].OBJ[I].Line & 7) * 8;

			if (PPU.OBJ[S].HFlip)
			{
				TileX = (TileX + (GFX.OBJWidths[S] >> 3) - 1) & 0x0f;
				BaseTile |= H_FLIP;
				TileInc = -1;
			}

			GFX.Z2 = (PPU.OBJ[S].Priority + 1) * 4 + D;
			X = PPU.OBJ[S].HPos;

			if (X == -256)
				X = 256;

			for (t = tiles, O = Offset + X * GFX.PixSize; X <= 256 && X < PPU.OBJ[S].HPos + GFX.OBJWidths[S]; TileX = (TileX + TileInc) & 0x0f, X += 8, O += 8 * GFX.PixSize)
			{
				if (X < -7 || --t < 0 || X == 256)
					continue;

				if (X >= NextPos)
				{
					for (; WinIdx < 7 && OBJWindows[WinIdx].Pos <= X; WinIdx++);

					if (WinIdx == 0)
						WinStat = false;
					else
						WinStat = OBJWindows[WinIdx - 1].Value;

					NextPos = (WinIdx < 7) ? OBJWindows[WinIdx].Pos : 1000;
				}

				if (X + 8 >= NextPos)
				{
					int32_t x = X;

					while (x < X + 8)
					{
						if (WinStat)
							DrawClippedTilePtr(BaseTile | TileX, O, x - X, NextPos - x, TileLine, 1);

						x = NextPos;

						for (; WinIdx < 7 && OBJWindows[WinIdx].Pos <= x; WinIdx++);

						if (WinIdx == 0)
							WinStat = false;
						else
							WinStat = OBJWindows[WinIdx - 1].Value;

						NextPos = (WinIdx < 7) ? OBJWindows[WinIdx].Pos : 1000;

						if (NextPos > X + 8)
							NextPos = X + 8;
					}
				}
				else if (WinStat)
					DrawTilePtr(BaseTile | TileX, O, TileLine, 1);
			}
		}
	}
}

static void DrawBackgroundMosaic(uint32_t BGMode, uint32_t bg, uint8_t Z1, uint8_t Z2)
{
	const uint8_t depths[2] = {Z1, Z2};
	uint32_t Lines;
	uint32_t OffsetMask;
	uint32_t OffsetShift;
	uint32_t Y;
	int32_t m5;
	uint32_t Tile;
	uint16_t* SC0;
	uint16_t* SC1;
	uint16_t* SC2;
	uint16_t* SC3;

	if (BGMode == 0)
		BG.StartPalette = bg << 5;
	else
		BG.StartPalette = 0;

	SC0 = (uint16_t*) (Memory->VRAM + (PPU.BG[bg].SCBase << 1));
	SC1 = SC0 + ((PPU.BG[bg].SCSize & 1) << 10);

	if (((uint8_t*) SC1 - Memory->VRAM) >= 0x10000)
		SC1 -= 0x08000;

	if (PPU.BG[bg].SCSize & 2)
		SC2 = SC1 + 1024;
	else
		SC2 = SC0;

	if (((uint8_t*) SC2 - Memory->VRAM) >= 0x10000)
		SC2 -= 0x08000;

	SC3 = SC2 + ((PPU.BG[bg].SCSize & 1) << 10);

	if (((uint8_t*) SC3 - Memory->VRAM) >= 0x10000)
		SC3 -= 0x08000;

	OffsetMask = 0x1ff | ((BG.TileSize >> 4) << 9);
	OffsetShift = 3 + (BG.TileSize >> 4);
	m5 = BGMode == 5 || BGMode == 6;

	for (Y = GFX.StartY; Y <= GFX.EndY; Y += Lines)
	{
		const uint16_t* t;
		uint16_t* b1;
		uint16_t* b2;
		uint32_t MosaicLine;
		uint32_t VirtAlign;
		uint32_t ScreenLine, Rem16;
		uint32_t Left = 0;
		uint32_t Right;
		uint32_t clip;
		uint32_t ClipCount, HPos, PixWidth;
		uint32_t VOffset = LineData[Y].BG[bg].VOffset;
		uint32_t HOffset = LineData[Y].BG[bg].HOffset;
		uint32_t quotient = QDIV(uint32_t, Y, PPU.Mosaic);
		uint32_t MosaicOffset = Y - quotient * PPU.Mosaic;

		for (Lines = 1; Lines < PPU.Mosaic - MosaicOffset; Lines++)
			if ((VOffset != LineData[Y + Lines].BG[bg].VOffset) || (HOffset != LineData[Y + Lines].BG[bg].HOffset))
				break;

		MosaicLine = VOffset + Y - MosaicOffset;

		if (Y + Lines > GFX.EndY)
			Lines = GFX.EndY + 1 - Y;

		VirtAlign = (MosaicLine & 7) << 3;
		ScreenLine = MosaicLine >> OffsetShift;
		Rem16 = MosaicLine & 15;

		if (ScreenLine & 0x20)
		{
			b1 = SC2;
			b2 = SC3;
		}
		else
		{
			b1 = SC0;
			b2 = SC1;
		}

		b1 += (ScreenLine & 0x1f) << 5;
		b2 += (ScreenLine & 0x1f) << 5;
		Right = 256 << m5;
		HOffset <<= m5;
		ClipCount = GFX.CurrentClip->Count[bg];
		HPos = HOffset;
		PixWidth = (PPU.Mosaic << m5);

		if (!ClipCount)
			ClipCount = 1;

		for (clip = 0; clip < ClipCount; clip++)
		{
			uint32_t s, x;

			if (GFX.CurrentClip->Count[bg])
			{
				uint32_t r, divisor, quotient;
				Left = GFX.CurrentClip->Left[clip][bg] << m5;
				Right = GFX.CurrentClip->Right[clip][bg] << m5;
				divisor = PPU.Mosaic << m5;
				quotient = QDIV(uint32_t, Left, divisor);
				r = Left - quotient * divisor;
				HPos = HOffset + Left;
				PixWidth = (PPU.Mosaic << m5) - r;
			}

			s = Y * GFX.PPL + Left * GFX.PixSize;

			for (x = Left; x < Right; x += PixWidth, s += PixWidth * GFX.PixSize, HPos += PixWidth, PixWidth = (PPU.Mosaic << m5))
			{
				uint32_t Quot = (HPos & OffsetMask) >> 3;

				if (x + PixWidth >= Right)
					PixWidth = Right - x;

				if (BG.TileSize == 8 && !m5)
				{
					if (Quot > 31)
						t = b2 + (Quot & 0x1f);
					else
						t = b1 + Quot;
				}
				else
				{
					if (Quot > 63)
						t = b2 + ((Quot >> 1) & 0x1f);
					else
						t = b1 + (Quot >> 1);
				}

				Tile = Read32u(t);
				GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

				if (BG.TileSize == 8) /* Draw tile... */
				{
					DrawLargePixelPtr(Tile + (Quot & 1) * m5, s, HPos & 7, PixWidth, VirtAlign, Lines);
					continue;
				}

				if (Tile & H_FLIP)
				{
					if (Tile & V_FLIP) /* Horizontal flip, but what about vertical flip ? */
					{
						if (Rem16 < 8) /* Both horizontal & vertical flip */
							DrawLargePixelPtr(Tile + 17 - (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
						else
							DrawLargePixelPtr(Tile + 1 - (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
					}
					else
					{
						if (Rem16 > 7) /* Horizontal flip only */
							DrawLargePixelPtr(Tile + 17 - (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
						else
							DrawLargePixelPtr(Tile + 1 - (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
					}
				}
				else
				{
					if (Tile & V_FLIP) /* No horizontal flip, but is there a vertical flip ? */
					{
						if (Rem16 < 8) /* Vertical flip only */
							DrawLargePixelPtr(Tile + 16 + (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
						else
							DrawLargePixelPtr(Tile + (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
					}
					else
					{
						if (Rem16 > 7) /* Normal unflipped */
							DrawLargePixelPtr(Tile + 16 + (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
						else
							DrawLargePixelPtr(Tile + (Quot & 1), s, HPos & 7, PixWidth, VirtAlign, Lines);
					}
				}
			}
		}
	}
}

static void DrawBackgroundOffset(uint32_t BGMode, uint32_t bg, uint8_t Z1, uint8_t Z2)
{
	const uint8_t depths[2] = {Z1, Z2};
	uint32_t Tile;
	uint16_t* SC0;
	uint16_t* SC1;
	uint16_t* SC2;
	uint16_t* SC3;
	uint16_t* BPS0;
	uint16_t* BPS1;
	uint16_t* BPS2;
	uint16_t* BPS3;
	uint32_t Width;
	uint32_t Y;
	int32_t OffsetEnableMask;
	int32_t OffsetMask;
	int32_t OffsetShift;
	int32_t VOffsetOffset = BGMode == 4 ? 0 : 32;
	BG.StartPalette = 0;
	BPS0 = (uint16_t*) (Memory->VRAM + (PPU.BG[2].SCBase << 1));
	BPS1 = BPS0 + ((PPU.BG[2].SCSize & 1) << 10);

	if (PPU.BG[2].SCSize & 2)
		BPS2 = BPS1 + 1024;
	else
		BPS2 = BPS0;

	BPS3 = BPS2 + ((PPU.BG[2].SCSize & 1) << 10);
	SC0 = (uint16_t*) (Memory->VRAM + (PPU.BG[bg].SCBase << 1));
	SC1 = SC0 + ((PPU.BG[bg].SCSize & 1) << 10);

	if (((uint8_t*) SC1 - Memory->VRAM) >= 0x10000)
		SC1 -= 0x08000;

	if (PPU.BG[bg].SCSize & 2)
		SC2 = SC1 + 1024;
	else
		SC2 = SC0;

	if (((uint8_t*) SC2 - Memory->VRAM) >= 0x10000)
		SC2 -= 0x08000;

	SC3 = SC2 + ((PPU.BG[bg].SCSize & 1) << 10);

	if (((uint8_t*) SC3 - Memory->VRAM) >= 0x10000)
		SC3 -= 0x08000;

	OffsetEnableMask = BIT_AT(bg + 13);
	OffsetMask = 0x1ff | ((BG.TileSize >> 4) << 9);
	OffsetShift = 3 + (BG.TileSize >> 4);

	for (Y = GFX.StartY; Y <= GFX.EndY; Y++)
	{
		const uint16_t* s0;
		uint32_t VOff = LineData[Y].BG[2].VOffset - 1;
		uint32_t HOff = LineData[Y].BG[2].HOffset;
		int32_t VirtAlign;
		int32_t ScreenLine = VOff >> 3;
		int32_t t1;
		int32_t t2;
		uint16_t* s1;
		uint16_t* s2;
		int32_t clipcount;
		int32_t clip;

		if (ScreenLine & 0x20)
		{
			s1 = BPS2;
			s2 = BPS3;
		}
		else
		{
			s1 = BPS0;
			s2 = BPS1;
		}

		s1 += (ScreenLine & 0x1f) << 5;
		s2 += (ScreenLine & 0x1f) << 5;

		if (BGMode != 4)
		{
			if ((ScreenLine & 0x1f) != 0x1f)
				VOffsetOffset = 32;
			else if (ScreenLine & 0x20)
				VOffsetOffset = BPS0 - BPS2 - 0x1f * 32;
			else
				VOffsetOffset = BPS2 - BPS0 - 0x1f * 32;
		}

		clipcount = GFX.CurrentClip->Count[bg];

		if (!clipcount)
			clipcount = 1;

		for (clip = 0; clip < clipcount; clip++)
		{
			const uint16_t* t;
			uint32_t Left, Right, HOffset, VOffset, VCellOffset, HCellOffset;
			uint16_t* b1;
			uint16_t* b2;
			uint32_t TotalCount = 0;
			uint32_t MaxCount = 8;
			uint32_t LineHOffset, s;
			bool left_hand_edge;

			if (!GFX.CurrentClip->Count[bg])
			{
				Left = 0;
				Right = 256;
			}
			else
			{
				Left = GFX.CurrentClip->Left[clip][bg];
				Right = GFX.CurrentClip->Right[clip][bg];

				if (Right <= Left)
					continue;
			}

			LineHOffset = LineData[Y].BG[bg].HOffset;
			s = Left * GFX.PixSize + Y * GFX.PPL;
			left_hand_edge = (Left == 0);
			Width = Right - Left;

			if (Left & 7)
				MaxCount = 8 - (Left & 7);

			while (Left < Right)
			{
				uint32_t HPos, Offset, Quot, Count;

				if (left_hand_edge)
				{
					/* The SNES offset-per-tile background mode has a
					 * hardware limitation that the offsets cannot be set
					 * for the tile at the left-hand edge of the screen. */
					VOffset = LineData[Y].BG[bg].VOffset;
					HOffset = LineHOffset;
					left_hand_edge = false;
				}
				else
				{
					/* All subsequent offset tile data is shifted left by one,
					 * hence the - 1 below. */
					uint32_t Quot2 = ((HOff + Left - 1) & OffsetMask) >> 3;

					if (Quot2 > 31)
						s0 = s2 + (Quot2 & 0x1f);
					else
						s0 = s1 + Quot2;

					HCellOffset = Read32u(s0);

					if (BGMode == 4)
					{
						VOffset = LineData[Y].BG[bg].VOffset;
						HOffset = LineHOffset;

						if (HCellOffset & OffsetEnableMask)
						{
							if (HCellOffset & 0x8000)
								VOffset = HCellOffset + 1;
							else
								HOffset = HCellOffset;
						}
					}
					else
					{
						VCellOffset = Read32u(s0 + VOffsetOffset);

						if (VCellOffset & OffsetEnableMask)
							VOffset = VCellOffset + 1;
						else
							VOffset = LineData[Y].BG[bg].VOffset;

						if (HCellOffset & OffsetEnableMask)
							HOffset = (HCellOffset & ~7) | (LineHOffset & 7);
						else
							HOffset = LineHOffset;
					}
				}

				VirtAlign = ((VOffset + Y) & 7) << 3;
				ScreenLine = (VOffset + Y) >> OffsetShift;

				if (((VOffset + Y) & 15) > 7)
				{
					t1 = 16;
					t2 = 0;
				}
				else
				{
					t1 = 0;
					t2 = 16;
				}

				if (ScreenLine & 0x20)
				{
					b1 = SC2;
					b2 = SC3;
				}
				else
				{
					b1 = SC0;
					b2 = SC1;
				}

				b1 += (ScreenLine & 0x1f) << 5;
				b2 += (ScreenLine & 0x1f) << 5;
				HPos = (HOffset + Left) & OffsetMask;
				Quot = HPos >> 3;

				if (BG.TileSize == 8)
				{
					if (Quot > 31)
						t = b2 + (Quot & 0x1f);
					else
						t = b1 + Quot;
				}
				else
				{
					if (Quot > 63)
						t = b2 + ((Quot >> 1) & 0x1f);
					else
						t = b1 + (Quot >> 1);
				}

				if (MaxCount + TotalCount > Width)
					MaxCount = Width - TotalCount;

				Offset = HPos & 7;
				Count = 8 - Offset;

				if (Count > MaxCount)
					Count = MaxCount;

				s -= Offset * GFX.PixSize;
				Tile = Read32u(t);
				GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

				if (BG.TileSize != 8)
				{
					if (!(Tile & (V_FLIP | H_FLIP))) /* Normal, unflipped */
						DrawClippedTilePtr(Tile + t1 + (Quot & 1), s, Offset, Count, VirtAlign, 1);
					else if (Tile & H_FLIP)
					{
						if (Tile & V_FLIP) /* H & V flip */
							DrawClippedTilePtr(Tile + t2 + 1 - (Quot & 1), s, Offset, Count, VirtAlign, 1);
						else /* H flip only */
							DrawClippedTilePtr(Tile + t1 + 1 - (Quot & 1), s, Offset, Count, VirtAlign, 1);
					}
					else /* V flip only */
						DrawClippedTilePtr(Tile + t2 + (Quot & 1), s, Offset, Count, VirtAlign, 1);
				}
				else
					DrawClippedTilePtr(Tile, s, Offset, Count, VirtAlign, 1);

				Left += Count;
				TotalCount += Count;
				s += (Offset + Count) * GFX.PixSize;
				MaxCount = 8;
			}
		}
	}
}

static void DrawBackgroundMode5(uint32_t bg, uint8_t Z1, uint8_t Z2)
{
	const uint8_t depths[2] = {Z1, Z2};
	uint32_t Tile;
	uint16_t* SC0;
	uint16_t* SC1;
	uint16_t* SC2;
	uint16_t* SC3;
	uint32_t Width;
	int32_t Lines;
	int32_t VOffsetShift;
	int32_t Y;
	int32_t endy;

	if (IPPU.Interlace)
	{
		GFX.Pitch = GFX.RealPPL;
		GFX.PPL = GFX.PPLx2 >> 1;
	}

	GFX.PixSize = 1;
	BG.StartPalette = 0;

	SC0 = (uint16_t*) (Memory->VRAM + (PPU.BG[bg].SCBase << 1));
	SC1 = SC0 + ((PPU.BG[bg].SCSize & 1) << 10);

	if ((SC1 - (uint16_t*) Memory->VRAM) > 0x10000)
		SC1 = (uint16_t*) (Memory->VRAM + ((((uint8_t*) SC1) - Memory->VRAM) & 0xffff));

	if ((PPU.BG[bg].SCSize & 2))
		SC2 = SC1 + 1024;
	else
		SC2 = SC0;

	if (((uint8_t*) SC2 - Memory->VRAM) >= 0x10000)
		SC2 -= 0x08000;

	SC3 = SC2 + ((PPU.BG[bg].SCSize & 1) << 10);

	if (((uint8_t*) SC3 - Memory->VRAM) >= 0x10000)
		SC3 -= 0x08000;

	VOffsetShift = 3 + (BG.TileSize >> 4);
	endy = (GFX.EndY << IPPU.Interlace) | IPPU.Interlace;

	for (Y = GFX.StartY << IPPU.Interlace; Y <= endy; Y += Lines)
	{
		int32_t ScreenLine;
		int32_t t1;
		int32_t t2;
		uint16_t* b1;
		uint16_t* b2;
		int32_t clipcount;
		int32_t clip;
		int32_t y = IPPU.Interlace ? (Y >> 1) : Y;
		uint32_t VOffset = LineData[y].BG[bg].VOffset;
		uint32_t HOffset = LineData[y].BG[bg].HOffset;
		int32_t VirtAlign = (Y + VOffset) & 7;

		for (Lines = 1; Lines < 8 - VirtAlign; Lines++)
			if ((VOffset != LineData[y + Lines].BG[bg].VOffset) || (HOffset != LineData[y + Lines].BG[bg].HOffset))
				break;

		if (Y + Lines > endy)
			Lines = endy + 1 - Y;

		HOffset <<= 1;
		VirtAlign <<= 3;
		ScreenLine = (VOffset + Y) >> VOffsetShift;

		if (((VOffset + Y) & 15) > 7)
		{
			t1 = 16;
			t2 = 0;
		}
		else
		{
			t1 = 0;
			t2 = 16;
		}

		if (ScreenLine & 0x20)
		{
			b1 = SC2;
			b2 = SC3;
		}
		else
		{
			b1 = SC0;
			b2 = SC1;
		}

		b1 += (ScreenLine & 0x1f) << 5;
		b2 += (ScreenLine & 0x1f) << 5;
		clipcount = GFX.CurrentClip->Count[bg];

		if (!clipcount)
			clipcount = 1;

		for (clip = 0; clip < clipcount; clip++)
		{
			int32_t C;
			uint32_t Count = 0;
			uint16_t* t;
			int32_t Left;
			int32_t Right;
			uint32_t s;
			int32_t Middle;
			uint32_t HPos, Quot;

			if (!GFX.CurrentClip->Count[bg])
			{
				Left = 0;
				Right = 512;
			}
			else
			{
				Left = GFX.CurrentClip->Left[clip][bg] * 2;
				Right = GFX.CurrentClip->Right[clip][bg] * 2;

				if (Right <= Left)
					continue;
			}

			s = Left * GFX.PixSize + Y * GFX.PPL;
			HPos = (HOffset + Left * GFX.PixSize) & 0x3ff;
			Quot = HPos >> 3;

			if (Quot > 63)
				t = b2 + ((Quot >> 1) & 0x1f);
			else
				t = b1 + (Quot >> 1);

			Width = Right - Left;

			/* Left hand edge clipped tile */
			if (HPos & 7)
			{
				int32_t Offset = (HPos & 7);
				Count = 8 - Offset;

				if (Count > Width)
					Count = Width;

				s -= Offset;
				Tile = Read32u(t);
				GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

				if (BG.TileSize != 8)
				{
					if (!(Tile & (V_FLIP | H_FLIP))) /* Normal, unflipped */
						DrawHiResClippedTilePtr(Tile + t1 + (Quot & 1), s, Offset, Count, VirtAlign, Lines);
					else if (Tile & H_FLIP)
					{
						if (Tile & V_FLIP) /* H & V flip */
							DrawHiResClippedTilePtr(Tile + t2 + 1 - (Quot & 1), s, Offset, Count, VirtAlign, Lines);
						else /* H flip only */
							DrawHiResClippedTilePtr(Tile + t1 + 1 - (Quot & 1), s, Offset, Count, VirtAlign, Lines);
					}
					else /* V flip only */
						DrawHiResClippedTilePtr(Tile + t2 + (Quot & 1), s, Offset, Count, VirtAlign, Lines);
				}
				else if (!(Tile & H_FLIP)) /* Normal, unflipped */
					DrawHiResClippedTilePtr(Tile + (Quot & 1), s, Offset, Count, VirtAlign, Lines);
				else /* H flip */
					DrawHiResClippedTilePtr(Tile + 1 - (Quot & 1), s, Offset, Count, VirtAlign, Lines);

				t += Quot & 1;

				if (Quot == 63)
					t = b2;
				else if (Quot == 127)
					t = b1;

				Quot++;
				s += 8;
			}

			/* Middle, unclipped tiles */
			Count = Width - Count;
			Middle = Count >> 3;
			Count &= 7;

			for (C = Middle; C > 0; s += 8, Quot++, C--)
			{
				Tile = Read32u(t);
				GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

				if (BG.TileSize == 8)
				{
					if (!(Tile & H_FLIP)) /* Normal, unflipped */
						DrawHiResTilePtr(Tile + (Quot & 1), s, VirtAlign, Lines);
					else /* H flip */
						DrawHiResTilePtr(Tile + 1 - (Quot & 1), s, VirtAlign, Lines);
				}
				else
				{
					if (!(Tile & (V_FLIP | H_FLIP))) /* Normal, unflipped */
						DrawHiResTilePtr(Tile + t1 + (Quot & 1), s, VirtAlign, Lines);
					else if (Tile & H_FLIP)
					{
						if (Tile & V_FLIP) /* H & V flip */
							DrawHiResTilePtr(Tile + t2 + 1 - (Quot & 1), s, VirtAlign, Lines);
						else /* H flip only */
							DrawHiResTilePtr(Tile + t1 + 1 - (Quot & 1), s, VirtAlign, Lines);
					}
					else /* V flip only */
						DrawHiResTilePtr(Tile + t2 + (Quot & 1), s, VirtAlign, Lines);
				}

				t += Quot & 1;

				if (Quot == 63)
					t = b2;
				else if (Quot == 127)
					t = b1;
			}

			/* Right-hand edge clipped tiles */
			if (!Count)
				continue;

			Tile = Read32u(t);
			GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

			if (BG.TileSize == 8)
			{
				if (!(Tile & H_FLIP)) /* Normal, unflipped */
					DrawHiResClippedTilePtr(Tile + (Quot & 1), s, 0, Count, VirtAlign, Lines);
				else /* H flip */
					DrawHiResClippedTilePtr(Tile + 1 - (Quot & 1), s, 0, Count, VirtAlign, Lines);
			}
			else
			{
				if (!(Tile & (V_FLIP | H_FLIP))) /* Normal, unflipped */
					DrawHiResClippedTilePtr(Tile + t1 + (Quot & 1), s, 0, Count, VirtAlign, Lines);
				else if (Tile & H_FLIP)
				{
					if (Tile & V_FLIP) /* H & V flip */
						DrawHiResClippedTilePtr(Tile + t2 + 1 - (Quot & 1), s, 0, Count, VirtAlign, Lines);
					else /* H flip only */
						DrawHiResClippedTilePtr(Tile + t1 + 1 - (Quot & 1), s, 0, Count, VirtAlign, Lines);
				}
				else /* V flip only */
					DrawHiResClippedTilePtr(Tile + t2 + (Quot & 1), s, 0, Count, VirtAlign, Lines);
			}
		}
	}

	GFX.Pitch = IPPU.DoubleHeightPixels ? GFX.RealPPL * 2 : GFX.RealPPL;
	GFX.PPL = IPPU.DoubleHeightPixels ? GFX.PPLx2 : (GFX.PPLx2 >> 1);
}

static void DrawBackground(uint32_t BGMode, uint32_t bg, uint8_t Z1, uint8_t Z2)
{
	const uint8_t depths[2] = {Z1, Z2};
	uint32_t Tile;
	uint16_t* SC0;
	uint16_t* SC1;
	uint16_t* SC2;
	uint16_t* SC3;
	uint32_t Width;
	uint32_t Y;
	int32_t Lines;
	int32_t OffsetMask;
	int32_t OffsetShift;
	GFX.PixSize = 1;
	BG.TileSize = 8 << PPU.BG[bg].BGSize;
	BG.BitShift = BitShifts[BGMode][bg];
	SelectConvertTile();
	BG.TileShift = TileShifts[BGMode][bg];
	BG.TileAddress = PPU.BG[bg].NameBaseS12 << 13;
	BG.NameSelect = 0;
	BG.Buffer = IPPU.TileCache[Depths[BGMode][bg]];
	BG.Buffered = IPPU.TileCached[Depths[BGMode][bg]];
	BG.PaletteShift = PaletteShifts[BGMode][bg];
	BG.PaletteMask = PaletteMasks[BGMode][bg];
	BG.DirectColorMode = (BGMode == 3 || BGMode == 4) && bg == 0 && (GFX.r2130 & 1);

	if ((PPU.BGMosaic & BIT_AT(bg)) && PPU.Mosaic > 1)
	{
		DrawBackgroundMosaic(BGMode, bg, Z1, Z2);
		return;
	}

	switch (BGMode)
	{
		case 2:
		case 4: /* Used by Puzzle Bobble */
			DrawBackgroundOffset(BGMode, bg, Z1, Z2);
			return;
		case 5:
		case 6: /* XXX: is also offset per tile. */
			DrawBackgroundMode5(bg, Z1, Z2);
			return;
	}

	if (BGMode == 0)
		BG.StartPalette = bg << 5;
	else
		BG.StartPalette = 0;

	SC0 = (uint16_t*) (Memory->VRAM + (PPU.BG[bg].SCBase << 1));
	SC1 = SC0 + ((PPU.BG[bg].SCSize & 1) << 10);

	if (SC1 >= (uint16_t*) (Memory->VRAM + 0x10000))
		SC1 = (uint16_t*) (Memory->VRAM + (((uint8_t*) SC1 - Memory->VRAM) & 0xffff));

	if (PPU.BG[bg].SCSize & 2)
		SC2 = SC1 + 1024;
	else
		SC2 = SC0;

	if (((uint8_t*) SC2 - Memory->VRAM) >= 0x10000)
		SC2 -= 0x08000;

	SC3 = SC2 + ((PPU.BG[bg].SCSize & 1) << 10);

	if (((uint8_t*) SC3 - Memory->VRAM) >= 0x10000)
		SC3 -= 0x08000;

	OffsetMask = 0x1ff | ((BG.TileSize >> 4) << 9);
	OffsetShift = 3 + (BG.TileSize >> 4);

	for (Y = GFX.StartY; Y <= GFX.EndY; Y += Lines)
	{
		uint32_t ScreenLine;
		uint32_t t1;
		uint32_t t2;
		uint16_t* b1;
		uint16_t* b2;
		int32_t clip;
		int32_t clipcount;
		uint32_t VOffset = LineData[Y].BG[bg].VOffset;
		uint32_t HOffset = LineData[Y].BG[bg].HOffset;
		int32_t VirtAlign = (Y + VOffset) & 7;

		for (Lines = 1; Lines < 8 - VirtAlign; Lines++)
			if ((VOffset != LineData[Y + Lines].BG[bg].VOffset) || (HOffset != LineData[Y + Lines].BG[bg].HOffset))
				break;

		if (Y + Lines > GFX.EndY)
			Lines = GFX.EndY + 1 - Y;

		VirtAlign <<= 3;
		ScreenLine = (VOffset + Y) >> OffsetShift;

		if (((VOffset + Y) & 15) > 7)
		{
			t1 = 16;
			t2 = 0;
		}
		else
		{
			t1 = 0;
			t2 = 16;
		}

		if (ScreenLine & 0x20)
		{
			b1 = SC2;
			b2 = SC3;
		}
		else
		{
			b1 = SC0;
			b2 = SC1;
		}

		b1 += (ScreenLine & 0x1f) << 5;
		b2 += (ScreenLine & 0x1f) << 5;
		clipcount = GFX.CurrentClip->Count[bg];

		if (!clipcount)
			clipcount = 1;

		for (clip = 0; clip < clipcount; clip++)
		{
			uint32_t Left;
			uint32_t Right;
			uint32_t Count = 0;
			uint16_t* t;
			uint32_t s, HPos, Quot;
			int32_t C;
			int32_t Middle;

			if (!GFX.CurrentClip->Count[bg])
			{
				Left = 0;
				Right = 256;
			}
			else
			{
				Left = GFX.CurrentClip->Left[clip][bg];
				Right = GFX.CurrentClip->Right[clip][bg];

				if (Right <= Left)
					continue;
			}

			s = Left * GFX.PixSize + Y * GFX.PPL;
			HPos = (HOffset + Left) & OffsetMask;
			Quot = HPos >> 3;

			if (BG.TileSize == 8)
			{
				if (Quot > 31)
					t = b2 + (Quot & 0x1f);
				else
					t = b1 + Quot;
			}
			else
			{
				if (Quot > 63)
					t = b2 + ((Quot >> 1) & 0x1f);
				else
					t = b1 + (Quot >> 1);
			}

			Width = Right - Left;

			/* Left hand edge clipped tile */
			if (HPos & 7)
			{
				uint32_t Offset = (HPos & 7);
				Count = 8 - Offset;

				if (Count > Width)
					Count = Width;

				s -= Offset * GFX.PixSize;
				Tile = Read32u(t);
				GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

				if (BG.TileSize == 8)
					DrawClippedTilePtr(Tile, s, Offset, Count, VirtAlign, Lines);
				else if (!(Tile & (V_FLIP | H_FLIP))) /* Normal, unflipped */
					DrawClippedTilePtr(Tile + t1 + (Quot & 1), s, Offset, Count, VirtAlign, Lines);
				else if (Tile & H_FLIP)
				{
					if (Tile & V_FLIP) /* H & V flip */
						DrawClippedTilePtr(Tile + t2 + 1 - (Quot & 1), s, Offset, Count, VirtAlign, Lines);
					else /* H flip only */
						DrawClippedTilePtr(Tile + t1 + 1 - (Quot & 1), s, Offset, Count, VirtAlign, Lines);
				}
				else /* V flip only */
					DrawClippedTilePtr(Tile + t2 + (Quot & 1), s, Offset, Count, VirtAlign, Lines);

				if (BG.TileSize == 8)
				{
					t++;

					if (Quot == 31)
						t = b2;
					else if (Quot == 63)
						t = b1;
				}
				else
				{
					t += Quot & 1;

					if (Quot == 63)
						t = b2;
					else if (Quot == 127)
						t = b1;
				}

				Quot++;
				s += 8 * GFX.PixSize;
			}

			/* Middle, unclipped tiles */
			Count = Width - Count;
			Middle = Count >> 3;
			Count &= 7;

			for (C = Middle; C > 0; s += 8 * GFX.PixSize, Quot++, C--)
			{
				Tile = Read32u(t);
				GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

				if (BG.TileSize != 8)
				{
					if (Tile & H_FLIP) /* Horizontal flip, but what about vertical flip? */
					{
						if (Tile & V_FLIP) /* Both horizontal & vertical flip */
							DrawTilePtr(Tile + t2 + 1 - (Quot & 1), s, VirtAlign, Lines);
						else /* Horizontal flip only */
							DrawTilePtr(Tile + t1 + 1 - (Quot & 1), s, VirtAlign, Lines);
					}
					else if (Tile & V_FLIP) /* Vertical flip only */
						DrawTilePtr(Tile + t2 + (Quot & 1), s, VirtAlign, Lines);
					else /* Normal unflipped */
						DrawTilePtr(Tile + t1 + (Quot & 1), s, VirtAlign, Lines);
				}
				else
					DrawTilePtr(Tile, s, VirtAlign, Lines);

				if (BG.TileSize == 8)
				{
					t++;

					if (Quot == 31)
						t = b2;
					else if (Quot == 63)
						t = b1;
				}
				else
				{
					t += Quot & 1;

					if (Quot == 63)
						t = b2;
					else if (Quot == 127)
						t = b1;
				}
			}

			if (!Count) /* Right-hand edge clipped tiles */
				continue;

			Tile = Read32u(t);
			GFX.Z1 = GFX.Z2 = depths[(Tile & 0x2000) >> 13];

			if (BG.TileSize != 8)
			{
				if (!(Tile & (V_FLIP | H_FLIP))) /* Normal, unflipped */
					DrawClippedTilePtr(Tile + t1 + (Quot & 1), s, 0, Count, VirtAlign, Lines);
				else if (Tile & H_FLIP)
				{
					if (Tile & V_FLIP) /* H & V flip */
						DrawClippedTilePtr(Tile + t2 + 1 - (Quot & 1), s, 0, Count, VirtAlign, Lines);
					else /* H flip only */
						DrawClippedTilePtr(Tile + t1 + 1 - (Quot & 1), s, 0, Count, VirtAlign, Lines);
				}
				else /* V flip only */
					DrawClippedTilePtr(Tile + t2 + (Quot & 1), s, 0, Count, VirtAlign, Lines);
			}
			else
				DrawClippedTilePtr(Tile, s, 0, Count, VirtAlign, Lines);
		}
	}
}

enum
{
	M7_BLEND_NONE    = 0,
	M7_BLEND_ADD     = 1,
	M7_BLEND_ADD1_2  = 2,
	M7_BLEND_SUB     = 3,
	M7_BLEND_SUB1_2  = 4
};

static always_inline uint16_t BlendMode7Pixel(uint8_t blendMode, const uint16_t* p, uint16_t color, uint8_t depth, ptrdiff_t delta, uint16_t fixedColor)
{
	switch (blendMode)
	{
		case M7_BLEND_ADD:
			return depth == 0 ? color : (depth == 1 ? COLOR_ADD(color, fixedColor)    : COLOR_ADD(color, p[delta]));
		case M7_BLEND_ADD1_2:
			return depth == 0 ? color : (depth == 1 ? COLOR_ADD(color, fixedColor)    : COLOR_ADD1_2(color, p[delta]));
		case M7_BLEND_SUB:
			return depth == 0 ? color : (depth == 1 ? COLOR_SUB(color, fixedColor)    : COLOR_SUB(color, p[delta]));
		case M7_BLEND_SUB1_2:
			return depth == 0 ? color : (depth == 1 ? COLOR_SUB(color, fixedColor)    : COLOR_SUB1_2(color, p[delta]));
		case M7_BLEND_NONE:
		default:
			(void) p;
			(void) depth;
			(void) delta;
			(void) fixedColor;
			return color;
	}
}

static always_inline uint32_t BlendMode7Pair(
	uint8_t blendMode, const uint16_t* p,
	uint16_t c0, uint16_t c1,
	uint8_t d0, uint8_t d1,
	ptrdiff_t delta, uint16_t fixedColor)
{
	const uint16_t srcArr[2] = { c0, c1 };
	uint32_t src;
	Copy32(&src, srcArr);

	if (blendMode == M7_BLEND_NONE)
		return src;

	if (d0 >= 2 && d1 >= 2)
	{
		uint32_t dst;
		Copy32(&dst, p + delta);

		switch (blendMode)
		{
			case M7_BLEND_ADD:
				return COLOR_ADD_PAIR(src, dst);
			case M7_BLEND_ADD1_2:
				return COLOR_ADD1_2_PAIR(src, dst);
			case M7_BLEND_SUB:
				return COLOR_SUB_PAIR(src, dst);
			default:
				return COLOR_SUB1_2_PAIR(src, dst);
		}
	}

	const uint16_t resArr[2] = {
		BlendMode7Pixel(blendMode, p,     c0, d0, delta, fixedColor),
		BlendMode7Pixel(blendMode, p + 1, c1, d1, delta, fixedColor)
	};
	uint32_t res;
	Copy32(&res, resArr);
	return res;
}

static always_inline void RenderMode7Span(
	uint16_t* p, uint8_t* d,
	int32_t x, int32_t dir, uint32_t count,
	int32_t AA, int32_t CC, int32_t aa, int32_t cc,
	int32_t HOffset, int32_t yy, int32_t CenterY,
	const uint8_t* VRAM, const uint8_t* VRAM1,
	const uint16_t* ScreenColors,
	ptrdiff_t depthDelta, ptrdiff_t delta,
	uint16_t fixedColor, uint32_t m7Mask, uint32_t m7PrioMask,
	uint8_t repeatMode, uint8_t blendMode)
{
	const uint8_t* wrapRow = VRAM1 + (((yy + CenterY) & 7) << 4);

	while (count >= 2)
	{
		int32_t X0 = AA >> 8;
		int32_t Y0 = CC >> 8;
		int32_t AA1 = AA + aa;
		int32_t CC1 = CC + cc;
		int32_t X1 = AA1 >> 8;
		int32_t Y1 = CC1 >> 8;

		bool inBounds = (repeatMode == 0) || (((X0 | Y0 | X1 | Y1) & ~0x3ff) == 0);

		if (inBounds)
		{
			uint32_t uX0 = (uint32_t) X0 & 0x3ff;
			uint32_t uY0 = (uint32_t) Y0 & 0x3ff;
			uint32_t uX1 = (uint32_t) X1 & 0x3ff;
			uint32_t uY1 = (uint32_t) Y1 & 0x3ff;

			const uint8_t* TileData0 = VRAM1 + (VRAM[((uY0 & ~7) << 5) + ((uX0 >> 2) & ~1)] << 7);
			const uint8_t* TileData1 = VRAM1 + (VRAM[((uY1 & ~7) << 5) + ((uX1 >> 2) & ~1)] << 7);
			uint8_t b0 = TileData0[((uY0 & 7) << 4) + ((uX0 & 7) << 1)];
			uint8_t b1 = TileData1[((uY1 & 7) << 4) + ((uX1 & 7) << 1)];
			uint8_t z0 = Mode7Depths[(b0 & m7PrioMask) >> 7];
			uint8_t z1 = Mode7Depths[(b1 & m7PrioMask) >> 7];
			b0 &= m7Mask;
			b1 &= m7Mask;

			bool draw0 = (b0 != 0) && (z0 > d[0]);
			bool draw1 = (b1 != 0) && (z1 > d[1]);

			if (draw0 && draw1)
			{
				uint32_t pair = BlendMode7Pair(
					blendMode, p, ScreenColors[b0], ScreenColors[b1],
					d[depthDelta], d[depthDelta + 1], delta, fixedColor);
				const uint8_t zPair[2] = { z0, z1 };
				Copy32(p, &pair);
				Copy16(d, zPair);
			}
			else
			{
				if (draw0)
				{
					p[0] = BlendMode7Pixel(blendMode, p, ScreenColors[b0], d[depthDelta], delta, fixedColor);
					d[0] = z0;
				}

				if (draw1)
				{
					p[1] = BlendMode7Pixel(blendMode, p + 1, ScreenColors[b1], d[depthDelta + 1], delta, fixedColor);
					d[1] = z1;
				}
			}

			AA = AA1 + aa;
			CC = CC1 + cc;
			x += dir * 2;
			p += 2;
			d += 2;
			count -= 2;
			continue;
		}

		if (((X0 | Y0) & ~0x3ff) == 0) /* Boundary transition or out-of-bounds: step 1 pixel and retry pair */
		{
			const uint8_t* TileData0 = VRAM1 + (VRAM[((Y0 & ~7) << 5) + ((X0 >> 2) & ~1)] << 7);
			uint8_t b0 = TileData0[((Y0 & 7) << 4) + ((X0 & 7) << 1)];
			uint8_t z0 = Mode7Depths[(b0 & m7PrioMask) >> 7];
			b0 &= m7Mask;

			if (b0 && z0 > *d)
			{
				*p = BlendMode7Pixel(blendMode, p, ScreenColors[b0], d[depthDelta], delta, fixedColor);
				*d = z0;
			}
		}
		else if (repeatMode == 3)
		{
			uint8_t b0 = wrapRow[((x + HOffset) & 7) << 1];
			uint8_t z0 = Mode7Depths[(b0 & m7PrioMask) >> 7];
			b0 &= m7Mask;

			if (b0 && z0 > *d)
			{
				*p = BlendMode7Pixel(blendMode, p, ScreenColors[b0], d[depthDelta], delta, fixedColor);
				*d = z0;
			}
		}

		AA = AA1;
		CC = CC1;
		x += dir;
		p++;
		d++;
		count--;
	}

	while (count--)
	{
		int32_t X = AA >> 8;
		int32_t Y = CC >> 8;
		uint8_t b;

		if (repeatMode == 0 || ((X | Y) & ~0x3ff) == 0)
		{
			uint32_t uX = (uint32_t) X & 0x3ff;
			uint32_t uY = (uint32_t) Y & 0x3ff;
			const uint8_t* TileData = VRAM1 + (VRAM[((uY & ~7) << 5) + ((uX >> 2) & ~1)] << 7);
			b = TileData[((uY & 7) << 4) + ((uX & 7) << 1)];
		}
		else if (repeatMode != 3)
		{
			AA += aa;
			CC += cc;
			x += dir;
			p++;
			d++;
			continue;
		}
		else
			b = wrapRow[((x + HOffset) & 7) << 1];

		uint8_t z1 = Mode7Depths[(b & m7PrioMask) >> 7];
		b &= m7Mask;

		if (b && z1 > *d)
		{
			*p = BlendMode7Pixel(blendMode, p, ScreenColors[b], d[depthDelta], delta, fixedColor);
			*d = z1;
		}

		AA += aa;
		CC += cc;
		x += dir;
		p++;
		d++;
	}
}

static always_inline void RenderMode7Background(uint8_t* screen, int32_t bg, uint8_t blendMode)
{
	uint32_t Left = 0;
	uint32_t Right = 256;
	uint32_t ClipCount = GFX.CurrentClip->Count[bg];
	const uint16_t* ScreenColors = IPPU.ScreenColors;
	const uint8_t* VRAM = Memory->VRAM;
	const uint8_t* VRAM1 = VRAM + 1;
	const ptrdiff_t depthDelta = GFX.DepthDelta;
	const ptrdiff_t delta = GFX.Delta;
	const uint16_t fixedColor = (uint16_t) GFX.FixedColor;
	const uint32_t m7Mask = GFX.Mode7Mask;
	const uint32_t m7PrioMask = GFX.Mode7PriorityMask;
	const bool hasClip = (ClipCount != 0);

	if (!hasClip)
		ClipCount = 1;

	if (GFX.r2130 & 1)
	{
		if (IPPU.DirectColorMapsNeedRebuild)
			BuildDirectColorMaps();

		ScreenColors = DirectColorMaps[0];
	}

	screen += GFX.StartY * GFX.Pitch;
	uint8_t* Depth = GFX.DB + GFX.StartY * GFX.PPL;
	const SLineMatrixData* l = LineMatrixData + GFX.StartY;

	for (uint32_t Line = GFX.StartY; Line <= GFX.EndY; Line++, screen += GFX.Pitch, Depth += GFX.PPL, l++)
	{
		int32_t HOffset = ShiftRight32s(ShiftLeft32s(LineData[Line].BG[0].HOffset, M7), M7);
		int32_t VOffset = ShiftRight32s(ShiftLeft32s(LineData[Line].BG[0].VOffset, M7), M7);
		int32_t CenterX = ShiftRight32s(ShiftLeft32s(l->CenterX, M7), M7);
		int32_t CenterY = ShiftRight32s(ShiftLeft32s(l->CenterY, M7), M7);
		int32_t yy = PPU.Mode7VFlip ? (255 - (int32_t) Line) : (int32_t) Line;

		yy += Clip10BitSigned(VOffset - CenterY);
		int32_t BB = l->MatrixB * yy + ShiftLeft32s(CenterX, 8);
		int32_t DD = l->MatrixD * yy + ShiftLeft32s(CenterY, 8);

		for (uint32_t clip = 0; clip < ClipCount; clip++)
		{
			if (hasClip)
			{
				Left = GFX.CurrentClip->Left[clip][bg];
				Right = GFX.CurrentClip->Right[clip][bg];

				if (Right <= Left)
					continue;
			}

			uint16_t* p = (uint16_t*) screen + Left;
			uint8_t* d = Depth + Left;
			int32_t startx, dir, aa, cc;

			if (PPU.Mode7HFlip)
			{
				startx = (int32_t) Right - 1;
				dir = -1;
				aa = -l->MatrixA;
				cc = -l->MatrixC;
			}
			else
			{
				startx = (int32_t) Left;
				dir = 1;
				aa = l->MatrixA;
				cc = l->MatrixC;
			}

			int32_t xx = startx + Clip10BitSigned(HOffset - CenterX);
			int32_t AA = l->MatrixA * xx + BB;
			int32_t CC = l->MatrixC * xx + DD;
			uint32_t count = Right - Left;

			if (!PPU.Mode7Repeat)
				RenderMode7Span(p, d, startx, dir, count, AA, CC, aa, cc, HOffset, yy, CenterY, VRAM, VRAM1, ScreenColors, depthDelta, delta, fixedColor, m7Mask, m7PrioMask, 0, blendMode);
			else if (PPU.Mode7Repeat == 3)
				RenderMode7Span(p, d, startx, dir, count, AA, CC, aa, cc, HOffset, yy, CenterY, VRAM, VRAM1, ScreenColors, depthDelta, delta, fixedColor, m7Mask, m7PrioMask, 3, blendMode);
			else
				RenderMode7Span(p, d, startx, dir, count, AA, CC, aa, cc, HOffset, yy, CenterY, VRAM, VRAM1, ScreenColors, depthDelta, delta, fixedColor, m7Mask, m7PrioMask, 2, blendMode);
		}
	}
}

static void DrawBGMode7Background16      (uint8_t* screen, int32_t bg) { RenderMode7Background(screen, bg, M7_BLEND_NONE);   }
static void DrawBGMode7Background16Add   (uint8_t* screen, int32_t bg) { RenderMode7Background(screen, bg, M7_BLEND_ADD);    }
static void DrawBGMode7Background16Add1_2(uint8_t* screen, int32_t bg) { RenderMode7Background(screen, bg, M7_BLEND_ADD1_2); }
static void DrawBGMode7Background16Sub   (uint8_t* screen, int32_t bg) { RenderMode7Background(screen, bg, M7_BLEND_SUB);    }
static void DrawBGMode7Background16Sub1_2(uint8_t* screen, int32_t bg) { RenderMode7Background(screen, bg, M7_BLEND_SUB1_2); }

static void RenderScreen(uint8_t* screen, bool sub, bool force_no_add, uint8_t D)
{
	bool BG0, BG1, BG2, BG3, OBJ;
	int32_t bg;
	GFX.S = screen;

	if (!sub)
	{
		GFX.CurrentClip = GFX.Clip;
		BG0 = OnMainBit(0);
		BG1 = OnMainBit(1);
		BG2 = OnMainBit(2);
		BG3 = OnMainBit(3);
		OBJ = OnMainBit(4);
	}
	else
	{
		GFX.CurrentClip = GFX.Clip + 1;
		BG0 = OnSubBit(0);
		BG1 = OnSubBit(1);
		BG2 = OnSubBit(2);
		BG3 = OnSubBit(3);
		OBJ = OnSubBit(4);
	}

	sub |= force_no_add;

	switch (PPU.BGMode)
	{
		case 0:
		case 1:
			if (OBJ)
			{
				SelectTileRenderer(sub || !SubOrAdd(4));
				DrawOBJS(!sub, D);
			}

			if (BG0)
			{
				SelectTileRenderer(sub || !SubOrAdd(0));
				DrawBackground(PPU.BGMode, 0, D + 10, D + 14);
			}

			if (BG1)
			{
				SelectTileRenderer(sub || !SubOrAdd(1));
				DrawBackground(PPU.BGMode, 1, D + 9, D + 13);
			}

			if (BG2)
			{
				SelectTileRenderer(sub || !SubOrAdd(2));
				DrawBackground(PPU.BGMode, 2, D + 3, PPU.BG3Priority ? D + 17 : D + 6);
			}

			if (BG3 && PPU.BGMode == 0)
			{
				SelectTileRenderer(sub || !SubOrAdd(3));
				DrawBackground(PPU.BGMode, 3, D + 2, D + 5);
			}

			break;
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			if (OBJ)
			{
				SelectTileRenderer(sub || !SubOrAdd(4));
				DrawOBJS(!sub, D);
			}

			if (BG0)
			{
				SelectTileRenderer(sub || !SubOrAdd(0));
				DrawBackground(PPU.BGMode, 0, D + 5, D + 13);
			}

			if (BG1 && PPU.BGMode != 6)
			{
				SelectTileRenderer(sub || !SubOrAdd(1));
				DrawBackground(PPU.BGMode, 1, D + 2, D + 9);
			}

			break;
		case 7:
			if (OBJ)
			{
				SelectTileRenderer(sub || !SubOrAdd(4));
				DrawOBJS(!sub, D);
			}

			if (!BG0 && !((Memory->FillRAM[0x2133] & 0x40) && BG1))
				break;

			if ((Memory->FillRAM[0x2133] & 0x40) && BG1)
			{
				GFX.Mode7Mask = 0x7f;
				GFX.Mode7PriorityMask = 0x80;
				Mode7Depths[0] = (BG0 ? 5 : 1) + D;
				Mode7Depths[1] = 9 + D;
				bg = 1;
			}
			else
			{
				GFX.Mode7Mask = 0xff;
				GFX.Mode7PriorityMask = 0;
				Mode7Depths[0] = 5 + D;
				Mode7Depths[1] = 5 + D;
				bg = 0;
			}

			if (sub || !SubOrAdd(0))
			{
				DrawBGMode7Background16(screen, bg);
				break;
			}

			if (GFX.r2131 & 0x80)
			{
				if (GFX.r2131 & 0x40)
					DrawBGMode7Background16Sub1_2(screen, bg);
				else
					DrawBGMode7Background16Sub(screen, bg);
			}
			else
			{
				if (GFX.r2131 & 0x40)
					DrawBGMode7Background16Add1_2(screen, bg);
				else
					DrawBGMode7Background16Add(screen, bg);
			}

			break;
		default:
			unreachable();
	}
}

static always_inline void FillBackdropSpan(
	uint16_t* p, const uint8_t* d, const uint8_t* e,
	uint16_t back, const uint16_t backPair[2])
{
	while (d < e && ((uintptr_t) d & 3))
	{
		if (*d == 0)
			*p = back;

		d++;
		p++;
	}

	const uint32_t* d32 = (const uint32_t*) d;
	const uint32_t* e32 = (const uint32_t*) ((uintptr_t) e & ~(uintptr_t) 3);
	uint32_t* p32 = (uint32_t*) p;

	while (d32 < e32)
	{
		uint32_t z = *d32++;

		if (z == 0)
		{
			Copy32(p32, backPair);
			Copy32(p32 + 1, backPair);
		}
		else if (((z - 0x01010101U) & ~z & 0x80808080U) != 0)
		{
			uint16_t* p16 = (uint16_t*) p32;

			if (!(z & 0x000000ffU))
				p16[0] = back;

			if (!(z & 0x0000ff00U))
				p16[1] = back;

			if (!(z & 0x00ff0000U))
				p16[2] = back;

			if (!(z & 0xff000000U))
				p16[3] = back;
		}

		p32 += 2;
	}

	d = (const uint8_t*) d32;
	p = (uint16_t*) p32;

	while (d < e)
	{
		if (*d == 0)
			*p = back;

		d++;
		p++;
	}
}

void UpdateScreen(void)
{
	int32_t x2 = 1;
	uint32_t starty, endy;

	if (!IPPU.RenderThisFrame)
		return;

	GFX.S = GFX.Screen;
	GFX.r2131 = Memory->FillRAM[0x2131];
	GFX.r212c = Memory->FillRAM[0x212c];
	GFX.r212d = Memory->FillRAM[0x212d];
	GFX.r2130 = Memory->FillRAM[0x2130];
	GFX.Pseudo = Memory->FillRAM[0x2133] & 8;

	if (IPPU.OBJChanged)
		SetupOBJ();

	if (PPU.RecomputeClipWindows)
	{
		ComputeClipWindows();
		OBJWindowsDirty = true;
		PPU.RecomputeClipWindows = false;
	}

	GFX.EndY = IPPU.CurrentLine - 1;

	if (GFX.EndY >= PPU.ScreenHeight)
		return;

	GFX.StartY = IPPU.PreviousLine;
	PPU.RangeTimeOver |= GFX.OBJLines[GFX.EndY].RTOFlags;
	starty = GFX.StartY;
	endy = GFX.EndY;

	if (PPU.BGMode == 5 || PPU.BGMode == 6 || IPPU.Interlace || IPPU.DoubleHeightPixels)
	{
		if (PPU.BGMode == 5 || PPU.BGMode == 6 || IPPU.Interlace)
		{
			IPPU.RenderedScreenWidth = SNES_WIDTH << 1;
			x2 = 2;
		}

		if (IPPU.DoubleHeightPixels)
		{
			starty = GFX.StartY * 2;
			endy = GFX.EndY * 2 + 1;
		}

		if ((PPU.BGMode == 5 || PPU.BGMode == 6) && !IPPU.DoubleWidthPixels) /* The game has switched from lo-res to hi-res mode part way down the screen. Scale any existing lo-res pixels on screen */
		{
			uint32_t y;

			for (y = 0; y < starty; y++)
			{
				int32_t x;
				uint16_t* p = (uint16_t*) (GFX.Screen + y * GFX.RealPPL) + 255;
				uint16_t* q = (uint16_t*) p + 255;

				for (x = 255; x >= 0; x--, p--, q -= 2)
				{
					const uint16_t pair[2] = { p[0], p[0] };
					Copy32(q, pair);
				}
			}

			IPPU.DoubleWidthPixels = true;
		}

		if (IPPU.Interlace && !IPPU.DoubleHeightPixels) /* BJ: And we have to change the height if Interlace gets set, too. */
		{
			int32_t y;
			starty = GFX.StartY * 2;
			endy = GFX.EndY * 2 + 1;
			IPPU.RenderedScreenHeight = PPU.ScreenHeight << 1;
			IPPU.DoubleHeightPixels = true;
			GFX.Pitch = GFX.RealPPL * 2;
			GFX.PPL = GFX.RealPPL;
			GFX.PPLx2 = GFX.RealPPL;

			/* The game has switched from non-interlaced to interlaced mode part way down the screen. Scale everything. */
			for (y = (int32_t) GFX.StartY - 1; y >= 0; y--)
			{
				/* memmove converted: Same malloc, different addresses, and identical addresses at line 0 [Neb] */
				memcpy(GFX.Screen + y * 2 * GFX.RealPPL, GFX.Screen + y * GFX.RealPPL, GFX.RealPPL);
				/* memmove converted: Same malloc, different addresses [Neb] */
				memcpy(GFX.Screen + (y * 2 + 1) * GFX.RealPPL, GFX.Screen + y * GFX.RealPPL, GFX.RealPPL);
			}
		}
	}

	if (GFX.Pseudo)
	{
		GFX.r2131 = 0x5f;
		GFX.r212c &= (Memory->FillRAM[0x212d] | 0xf0);
		GFX.r212d |= (Memory->FillRAM[0x212c] & 0x0f);
		GFX.r2130 |= 2;
	}

	if (!PPU.ForcedBlanking && AddOrSubOnAnything() && (GFX.r2130 & 0x30) != 0x30 && !((GFX.r2130 & 0x30) == 0x10 && GFX.Clip[1].Count[5] == 0))
	{
		ClipData* pClip;
		GFX.FixedColor = BUILD_PIXEL(IPPU.XB[PPU.FixedColorRed], IPPU.XB[PPU.FixedColorGreen], IPPU.XB[PPU.FixedColorBlue]);

		/* Clear the z-buffer, marking areas 'covered' by the fixed color as depth 1. */
		pClip = GFX.Clip + 1;

		if (pClip->Count[5]) /* Color window enabled. */
		{
			uint32_t y, c;

			for (y = starty; y <= endy; y++)
			{
				memset(GFX.SubZBuffer + y * GFX.ZPitch, 0, IPPU.RenderedScreenWidth);
				memset(GFX.ZBuffer + y * GFX.ZPitch, 0, IPPU.RenderedScreenWidth);

				if (GFX.Clip[0].Count[5])
				{
					uint32_t* p = (uint32_t*) (GFX.SubScreen + y * GFX.RealPPL);
					const uint32_t* q = (uint32_t*) ((uint16_t*) p + IPPU.RenderedScreenWidth);

					while (p < q)
						*p++ = BLACK;
				}

				for (c = 0; c < pClip->Count[5]; c++)
				{
					const uint16_t* q;
					uint16_t* p;

					if (pClip->Right[c][5] <= pClip->Left[c][5])
						continue;

					memset(GFX.SubZBuffer + y * GFX.ZPitch + pClip->Left[c][5] * x2, 1, (pClip->Right[c][5] - pClip->Left[c][5]) * x2);

					if (!GFX.Clip[0].Count[5])
						continue;

					/* Blast, have to clear the sub-screen to the fixed-color because there is a color window in effect clipping
					 * the main screen that will allow the sub-screen 'underneath' to show through. */
					p = (uint16_t*) (GFX.SubScreen + y * GFX.RealPPL);
					q = p + pClip->Right[c][5] * x2;
					p += pClip->Left[c][5] * x2;

					while (p < q)
						*p++ = (uint16_t) GFX.FixedColor;
				}
			}
		}
		else
		{
			uint32_t y, b;

			for (y = starty; y <= endy; y++)
			{
				const uint32_t* q;
				uint32_t* p;
				memset(GFX.ZBuffer + y * GFX.ZPitch, 0, IPPU.RenderedScreenWidth);
				memset(GFX.SubZBuffer + y * GFX.ZPitch, 1, IPPU.RenderedScreenWidth);

				if (!GFX.Clip[0].Count[5])
					continue;

				/* Blast, have to clear the sub-screen to the fixed-color because there is a color window in effect clipping
				 * the main screen that will allow the sub-screen 'underneath' to show through. */
				b = GFX.FixedColor | (GFX.FixedColor << 16);
				p = (uint32_t*) (GFX.SubScreen + y * GFX.RealPPL);
				q = (uint32_t*) ((uint16_t*) p + IPPU.RenderedScreenWidth);

				while (p < q)
					*p++ = b;
			}
		}

		if (AnythingOnSub())
		{
			GFX.DB = GFX.SubZBuffer;
			RenderScreen(GFX.SubScreen, true, true, SUB_SCREEN_DEPTH);
		}

		if (GFX.Clip[0].Count[5])
		{
			const ptrdiff_t delta = GFX.Delta;
			uint32_t y;

			for (y = starty; y <= endy; y++)
			{
				uint16_t* p = (uint16_t*) (GFX.Screen + y * GFX.RealPPL);
				const uint8_t* d = GFX.SubZBuffer + y * GFX.ZPitch;
				const uint8_t* e = d + IPPU.RenderedScreenWidth;

				while (d + 4 <= e && !((uintptr_t) d & 3))
				{
					uint32_t z = *(const uint32_t*) d;

					if ((((z | 0x80808080U) - 0x02020202U) & 0x80808080U) == 0x80808080U) /* Fast path 1: All 4 pixels have SubZBuffer > 1 (subscreen active) */
					{
						Copy32(p, p + delta);
						Copy32(p + 2, p + delta + 2);
					}
					else if ((((z | 0x80808080U) - 0x02020202U) & 0x80808080U) == 0) /* Fast path 2: All 4 pixels have SubZBuffer <= 1 (fixed color or empty) */
					{
						const uint16_t blackPair[2] = { BLACK, BLACK };
						Copy32(p, blackPair);
						Copy32(p + 2, blackPair);
					}
					else /* Mixed span */
					{
						p[0] = (d[0] > 1) ? p[delta + 0] : BLACK;
						p[1] = (d[1] > 1) ? p[delta + 1] : BLACK;
						p[2] = (d[2] > 1) ? p[delta + 2] : BLACK;
						p[3] = (d[3] > 1) ? p[delta + 3] : BLACK;
					}

					d += 4;
					p += 4;
				}

				while (d < e)
				{
					*p = (*d > 1) ? p[delta] : BLACK;
					d++;
					p++;
				}
			}
		}

		GFX.DB = GFX.ZBuffer;
		RenderScreen(GFX.Screen, false, false, MAIN_SCREEN_DEPTH);

		if (SubOrAdd(5))
		{
			uint32_t y, b;
			uint32_t back = IPPU.ScreenColors[0];
			uint32_t Left = 0;
			uint32_t Right = 256;
			const uint16_t fixedColor = (uint16_t) GFX.FixedColor;
			const ptrdiff_t delta = GFX.Delta;
			const uint8_t blendOp = GFX.r2131 & 0xC0;
			const uint16_t back_fixed = (blendOp & 0x80)
				? COLOR_SUB((uint16_t) back, fixedColor)
				: COLOR_ADD((uint16_t) back, fixedColor);
			pClip = GFX.Clip;

			for (y = starty; y <= endy; y++)
			{
				uint32_t Count = pClip->Count[5];

				if (!Count)
				{
					Left = 0;
					Right = 256 * x2;
					Count = 1;
				}

				for (b = 0; b < Count; b++)
				{
					if (pClip->Count[5])
					{
						Left = pClip->Left[b][5] * x2;
						Right = pClip->Right[b][5] * x2;

						if (Right <= Left)
							continue;
					}

					if (blendOp || back != 0)
					{
						uint16_t* p = (uint16_t*) (GFX.Screen + y * GFX.RealPPL) + Left;
						uint8_t* d = GFX.ZBuffer + y * GFX.ZPitch + Left;
						uint8_t* s = GFX.SubZBuffer + y * GFX.ZPitch + Left;
						const uint8_t* e = GFX.ZBuffer + y * GFX.ZPitch + Right;

						while (d + 4 <= e && !((uintptr_t) d & 3))
						{
							uint32_t z = *(const uint32_t*) d;

							/* Fast skip: all 4 pixels already covered by an opaque layer (no zero byte) */
							if (((z - 0x01010101U) & ~z & 0x80808080U) == 0)
							{
								d += 4;
								p += 4;
								s += 4;
								continue;
							}

							for (uint8_t i = 0; i < 4; i++, d++, p++, s++)
							{
								if (!*d)
								{
									if (!*s)
										*p = (uint16_t) back;
									else if (*s == 1)
										*p = back_fixed;
									else
									{
										uint16_t subCol = p[delta];

										switch (blendOp)
										{
											case 0x00:
												*p = COLOR_ADD((uint16_t) back, subCol);
												break;
											case 0x40:
												*p = COLOR_ADD1_2((uint16_t) back, subCol);
												break;
											case 0x80:
												*p = COLOR_SUB((uint16_t) back, subCol);
												break;
											default:
												*p = COLOR_SUB1_2((uint16_t) back, subCol);
												break;
										}
									}
								}
							}
						}

						while (d < e)
						{
							if (!*d)
							{
								if (!*s)
									*p = (uint16_t) back;
								else if (*s == 1)
									*p = back_fixed;
								else
								{
									uint16_t subCol = p[delta];

									switch (blendOp)
									{
										case 0x00:
											*p = COLOR_ADD((uint16_t) back, subCol);
											break;
										case 0x40:
											*p = COLOR_ADD1_2((uint16_t) back, subCol);
											break;
										case 0x80:
											*p = COLOR_SUB((uint16_t) back, subCol);
											break;
										default:
											*p = COLOR_SUB1_2((uint16_t) back, subCol);
											break;
									}
								}
							}

							d++;
							p++;
							s++;
						}
					}
					else if (!pClip->Count[5])
					{
						/* The backdrop has not been cleared yet - so copy the sub-screen to the main screen
						 * or fill it with the back-drop color if the sub-screen is clear. */
						uint16_t* p = (uint16_t*) (GFX.Screen + y * GFX.RealPPL) + Left;
						uint8_t* d = GFX.ZBuffer + y * GFX.ZPitch + Left;
						uint8_t* s = GFX.SubZBuffer + y * GFX.ZPitch + Left;
						const uint8_t* e = GFX.ZBuffer + y * GFX.ZPitch + Right;

						while (d + 4 <= e && !((uintptr_t) d & 3))
						{
							uint32_t z = *(const uint32_t*) d;

							/* Fast skip: all 4 pixels already covered by an opaque main-screen layer */
							if (((z - 0x01010101U) & ~z & 0x80808080U) == 0)
							{
								d += 4;
								p += 4;
								s += 4;
								continue;
							}

							for (uint8_t i = 0; i < 4; i++, d++, p++, s++)
							{
								if (!*d)
								{
									if (!*s)
										*p = (uint16_t) back;
									else if (*s != 1)
										*p = GFX.Delta[p];
									else
										*p = GFX.FixedColor;
								}
							}
						}

						while (d < e)
						{
							if (!*d)
							{
								if (!*s)
									*p = (uint16_t) back;
								else if (*s != 1)
									*p = GFX.Delta[p];
								else
									*p = GFX.FixedColor;
							}

							d++;
							p++;
							s++;
						}
					}
				}
			}
		}
		else
		{
			uint32_t y, back = IPPU.ScreenColors[0] | ((uint32_t) IPPU.ScreenColors[0] << 16); /* Subscreen not being added to back */
			pClip = GFX.Clip;

			if (pClip->Count[5])
			{
				for (y = starty; y <= endy; y++)
				{
					uint32_t b;

					for (b = 0; b < pClip->Count[5]; b++)
					{
						uint32_t Left = pClip->Left[b][5] * x2;
						uint32_t Right = pClip->Right[b][5] * x2;

						if (Right <= Left)
							continue;

						uint16_t* p = (uint16_t*) (GFX.Screen + y * GFX.RealPPL) + Left;
						const uint8_t* d = GFX.ZBuffer + y * GFX.ZPitch + Left;
						const uint8_t* e = GFX.ZBuffer + y * GFX.ZPitch + Right;
						const uint16_t backPair[2] = { (uint16_t) back, (uint16_t) back };
						FillBackdropSpan(p, d, e, (uint16_t) back, backPair);
					}
				}
			}
			else
			{
				for (y = starty; y <= endy; y++)
				{
					uint16_t* p = (uint16_t*) (GFX.Screen + y * GFX.RealPPL);
					const uint8_t* d = GFX.ZBuffer + y * GFX.ZPitch;
					const uint8_t* e = d + 256 * x2;
					const uint16_t backPair[2] = { (uint16_t) back, (uint16_t) back };
					FillBackdropSpan(p, d, e, (uint16_t) back, backPair);
				}
			}
		}
	}
	else /* 16bit and transparency but currently no transparency effects in operation. */
	{
		uint32_t y, back = IPPU.ScreenColors[0] | ((uint32_t) IPPU.ScreenColors[0] << 16);

		if (PPU.ForcedBlanking)
			back = BLACK;

		if (GFX.Clip[0].Count[5] && back != BLACK)
		{
			for (y = starty; y <= endy; y++)
			{
				uint32_t c;
				uint32_t* p = (uint32_t*) (GFX.Screen + y * GFX.RealPPL);
				const uint32_t* q = (uint32_t*) ((uint16_t*) p + IPPU.RenderedScreenWidth);

				while (p < q)
					*p++ = BLACK;

				for (c = 0; c < GFX.Clip[0].Count[5]; c++)
				{
					uint16_t* p16;
					const uint16_t* q16;

					if (GFX.Clip[0].Right[c][5] <= GFX.Clip[0].Left[c][5])
						continue;

					p16 = (uint16_t*) (GFX.Screen + y * GFX.RealPPL);
					q16 = p16 + GFX.Clip[0].Right[c][5] * x2;
					p16 += GFX.Clip[0].Left[c][5] * x2;

					while (p16 < q16)
						*p16++ = (uint16_t) back;
				}
			}
		}
		else
		{
			for (y = starty; y <= endy; y++)
			{
				uint32_t* p = (uint32_t*) (GFX.Screen + y * GFX.RealPPL);
				const uint32_t* q = (uint32_t*) ((uint16_t*) p + IPPU.RenderedScreenWidth);

				while (p < q)
					*p++ = back;
			}
		}

		if (!PPU.ForcedBlanking)
		{
			for (y = starty; y <= endy; y++)
				memset(GFX.ZBuffer + y * GFX.ZPitch, 0, IPPU.RenderedScreenWidth);

			GFX.DB = GFX.ZBuffer;
			RenderScreen(GFX.Screen, false, true, SUB_SCREEN_DEPTH);
		}
	}

	if (PPU.BGMode != 5 && PPU.BGMode != 6 && IPPU.DoubleWidthPixels) /* Mixture of background modes used on screen - scale width of all non-mode 5 and 6 pixels. */
	{
		uint32_t y;

		for (y = starty; y <= endy; y++)
		{
			const uint16_t* p = (uint16_t*) (GFX.Screen + y * GFX.RealPPL) + 255;
			uint16_t* q = ((uint16_t*) p) + 255;
			int32_t x;

			for (x = 255; x >= 0; x--, p--, q -= 2)
			{
				const uint16_t pair[2] = { p[0], p[0] };
				Copy32(q, pair);
			}
		}
	}

	/* Double the height of the pixels just drawn */
	FixInterlace();
	IPPU.PreviousLine = IPPU.CurrentLine;
}
