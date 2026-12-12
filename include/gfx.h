#pragma once

#include "utils/base.h"

#include "chisnes.h"
#include "pixform.h"

enum
{
	SUB_SCREEN_DEPTH  = 0,
	MAIN_SCREEN_DEPTH = 32,
	H_FLIP            = 0x4000,
	V_FLIP            = 0x8000,
	BLANK_TILE        = 2
};

typedef struct
{
	uint8_t  Count[6];
	uint16_t Left[6][6];
	uint16_t Right[6][6];
} ClipData;

typedef struct
{
	BIT(      Pseudo);
	BIT(      ReducedSpriteFlicker);
	uint8_t   Z1;        /* Depth for comparison */
	uint8_t   Z2;        /* Depth to save */
	uint8_t   ZBase;     /* Epoch base for ZBuffer (0, 64, 128, 192) */
	uint8_t   OBJVisibleTiles[128];
	uint8_t   OBJWidths[128];
	uint8_t   r212c;
	uint8_t   r212d;
	uint8_t   r2130;
	uint8_t   r2131;
	int32_t   Delta;
	uint32_t  FixedColor;
	uint32_t  Mode7Mask;
	uint32_t  Mode7PriorityMask;
	uint32_t  PixSize;
	uint32_t  PPL;       /* Number of pixels on each of Screen buffers */
	uint32_t  PPLx2;
	uint32_t  StartY;
	uint32_t  EndY;
	uint32_t  Pitch;
	uint32_t  RealPPL;   /* True pitch of Screen buffer. */
	uint32_t  ZPitch;    /* Pitch of ZBuffer */
	ptrdiff_t DepthDelta;
	ClipData  Clip[2];

	struct
	{
		uint8_t RTOFlags;
		int8_t  Tiles;

		struct
		{
			int8_t  Sprite;
			uint8_t Line;
		} OBJ[127];
	} OBJLines[SNES_HEIGHT_EXTENDED];

	uint8_t*  DB;
	uint8_t*  S;
	uint8_t*  Screen;
	uint8_t*  SubScreen;
	uint8_t*  SubZBuffer;
	uint8_t*  ZBuffer;
	ClipData* CurrentClip;
} SGFX;

extern SGFX GFX;

typedef struct
{
	struct
	{
		uint16_t HOffset;
		uint16_t VOffset;
	} BG[4];
} SLineData;

typedef struct
{
	BIT(     DirectColorMode);
	BITS(3,  PaletteMask);  /* At most 7 */
	BITS(3,  PaletteShift); /* At most 4 */
	BITS(3,  TileShift);    /* At most 6 */
	BITS(5,  TileSize);     /* At most 16 */
	BITS(4,  BitShift);     /* At most 8 */
	uint8_t  StartPalette;
	uint16_t NameSelect;
	uint16_t SCBase;
	uint16_t TileAddress;
	uint8_t* Buffer;
	uint8_t* Buffered;
} SBG;

typedef struct
{
	int16_t CenterX;
	int16_t CenterY;
	int16_t MatrixA;
	int16_t MatrixB;
	int16_t MatrixC;
	int16_t MatrixD;
} SLineMatrixData;

extern SBG      BG;
extern uint16_t DirectColorMaps[8][256];
extern uint8_t  mul_brightness[16][32];

typedef void (*NormalTileRenderer) (uint32_t Tile, int32_t Offset, uint32_t StartLine,  uint32_t LineCount);
typedef void (*ClippedTileRenderer)(uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount);
typedef void (*LargePixelRenderer) (uint32_t Tile, int32_t Offset, uint32_t StartPixel, uint32_t Pixels, uint32_t StartLine, uint32_t LineCount);

void StartScreenRefresh  (void);
void DrawScanLine        (uint8_t Line);
void EndScreenRefresh    (void);
void SetupOBJ            (void);
void UpdateScreen        (void);
void RenderLine          (uint8_t line);
void BuildDirectColorMaps(void);
bool GraphicsInit        (void);
void GraphicsDeinit      (void);

#include "ppu.h"

static inline uint16_t COLOR_ADD(uint16_t C1, uint16_t C2)
{
	const int32_t RED_MASK = 0x1F << RED_SHIFT_BITS;
	const int32_t GREEN_MASK = 0x1F << GREEN_SHIFT_BITS;
	const int32_t BLUE_MASK = 0x1F;
	int32_t rb = (C1 & (RED_MASK | BLUE_MASK)) + (C2 & (RED_MASK | BLUE_MASK));
	int32_t rbcarry = rb & ((0x20 << RED_SHIFT_BITS) | (0x20 << 0));
	int32_t g = (C1 & (GREEN_MASK)) + (C2 & (GREEN_MASK));
	int32_t rgbsaturate = (((g & (0x20 << GREEN_SHIFT_BITS)) | rbcarry) >> 5) * 0x1f;
	uint16_t retval = (rb & (RED_MASK | BLUE_MASK)) | (g & GREEN_MASK) | rgbsaturate;
	return retval | (retval & 0x0400) >> 5;
}

static inline uint16_t COLOR_ADD1_2(uint16_t C1, uint16_t C2)
{
	return ((((C1 & RGB_REMOVE_LOW_BITS_MASK) +
	          (C2 & RGB_REMOVE_LOW_BITS_MASK)) >> 1) +
	         ((C1 & C2 & RGB_LOW_BITS_MASK) | ALPHA_BITS_MASK));
}

static inline uint16_t COLOR_SUB(uint16_t C1, uint16_t C2)
{
	int32_t diff, low_bits, borrows, modulo, clamp;

	if (C1 == 0)
		return 0;

	if (C2 == 0)
		return C1;

	diff =  C1 - C2  + 0x10820;
	low_bits = (C1 ^ C2) & 0x10820;
	borrows = (diff - low_bits) & 0x10820;
	modulo = diff - borrows;
	clamp = borrows - (borrows >> 5);
	return modulo & clamp;
}

static inline uint16_t COLOR_SUB1_2(uint16_t C1, uint16_t C2)
{
	return (COLOR_SUB(C1, C2) & 0xf79e) >> 1;
}
