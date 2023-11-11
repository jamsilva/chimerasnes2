#ifndef CHISNES_GFX_H_
#define CHISNES_GFX_H_

#include "utils/base.h"
#include "chisnes.h"

typedef struct
{
	uint8_t  Count;
	uint8_t  DrawMode[6];
	uint16_t Left[6];
	uint16_t Right[6];
} ClipData;

typedef struct
{
	uint16_t* Screen;
	uint16_t* SubScreen;
	uint8_t*  ZBuffer;
	uint8_t*  SubZBuffer;
	uint32_t  Pitch;
	uint32_t  ScreenSize;
	uint16_t* S;
	uint8_t*  DB;
	uint16_t* X2;
	uint16_t* ZERO;
	uint32_t  RealPPL;          // true PPL of Screen buffer
	uint32_t  PPL;              // number of pixels on each of Screen buffer
	uint32_t  LinesPerTile;     // number of lines in 1 tile (4 or 8 due to interlace)
	uint16_t* ScreenColors;     // screen colors for rendering main
	uint16_t* RealScreenColors; // screen colors, ignoring color window clipping
	uint8_t   Z1;               // depth for comparison
	uint8_t   Z2;               // depth to save
	uint32_t  FixedColour;
	uint8_t   DoInterlace;
	uint8_t   InterlaceFrame;
	uint32_t  StartY;
	uint32_t  EndY;
	bool8   ClipColors;
	uint8_t   OBJWidths[128];
	uint8_t   OBJVisibleTiles[128];

	ClipData* Clip;

	struct
	{
		uint8_t RTOFlags;
		int16_t Tiles;

		struct
		{
			int8_t  Sprite;
			uint8_t Line;
		} OBJ[32];
	} OBJLines[SNES_HEIGHT_EXTENDED];

	uint32_t PixelFormat;
	uint32_t (*BuildPixel)(uint32_t, uint32_t, uint32_t);
	uint32_t (*BuildPixel2)(uint32_t, uint32_t, uint32_t);
	void (*DrawBackdropMath)(uint32_t, uint32_t, uint32_t);
	void (*DrawBackdropNomath)(uint32_t, uint32_t, uint32_t);
	void (*DrawTileMath)(uint32_t, uint32_t, uint32_t, uint32_t);
	void (*DrawTileNomath)(uint32_t, uint32_t, uint32_t, uint32_t);
	void (*DrawClippedTileMath)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
	void (*DrawClippedTileNomath)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
	void (*DrawMosaicPixelMath)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
	void (*DrawMosaicPixelNomath)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
	void (*DrawMode7BG1Math)(uint32_t, uint32_t, int);
	void (*DrawMode7BG1Nomath)(uint32_t, uint32_t, int);
	void (*DrawMode7BG2Math)(uint32_t, uint32_t, int);
	void (*DrawMode7BG2Nomath)(uint32_t, uint32_t, int);
} SGFX;

typedef struct
{
	uint8_t (*ConvertTile)(uint8_t*, uint32_t, uint32_t);
	uint8_t (*ConvertTileFlip)(uint8_t*, uint32_t, uint32_t);

	uint32_t TileSizeH;
	uint32_t TileSizeV;
	uint32_t OffsetSizeH;
	uint32_t OffsetSizeV;
	uint32_t TileShift;
	uint32_t TileAddress;
	uint32_t NameSelect;
	uint32_t SCBase;

	uint32_t StartPalette;
	uint32_t PaletteShift;
	uint32_t PaletteMask;
	uint8_t  EnableMath;
	uint8_t  InterlaceLine;

	uint8_t* Buffer;
	uint8_t* BufferFlip;
	uint8_t* Buffered;
	uint8_t* BufferedFlip;
	bool8  DirectColourMode;
} SBG;

typedef struct
{
	struct
	{
		uint16_t VOffset;
		uint16_t HOffset;
	} BG[4];
} SLineData;

typedef struct
{
	short MatrixA;
	short MatrixB;
	short MatrixC;
	short MatrixD;
	short CentreX;
	short CentreY;
	short M7HOFS;
	short M7VOFS;
} SLineMatrixData;

extern uint16_t BlackColourMap[256];
extern uint16_t DirectColourMaps[8][256];
extern uint8_t  mul_brightness[16][32];
extern SBG    BG;
extern SGFX   GFX;

#define H_FLIP     0x4000
#define V_FLIP     0x8000
#define BLANK_TILE 2

#define COLOR_ADD1_2(C1, C2) ((((((C1) &RGB_REMOVE_LOW_BITS_MASK) + ((C2) &RGB_REMOVE_LOW_BITS_MASK)) >> 1) + ((C1) & (C2) &RGB_LOW_BITS_MASK)) | ALPHA_BITS_MASK)

#define COLOR_ADD(C1, C2) (GFX.X2[((((C1) &RGB_REMOVE_LOW_BITS_MASK) + ((C2) &RGB_REMOVE_LOW_BITS_MASK)) >> 1) + ((C1) & (C2) &RGB_LOW_BITS_MASK)] | (((C1) ^ (C2)) & RGB_LOW_BITS_MASK))

#define COLOR_SUB1_2(C1, C2) GFX.ZERO[(((C1) | RGB_HI_BITS_MASKx2) - ((C2) &RGB_REMOVE_LOW_BITS_MASK)) >> 1]

static inline uint16_t COLOR_SUB(uint16_t C1, uint16_t C2)
{
	uint16_t mC1, mC2, v = ALPHA_BITS_MASK;

	mC1 = C1 & FIRST_COLOR_MASK;
	mC2 = C2 & FIRST_COLOR_MASK;
	if (mC1 > mC2)
		v += (mC1 - mC2);

	mC1 = C1 & SECOND_COLOR_MASK;
	mC2 = C2 & SECOND_COLOR_MASK;
	if (mC1 > mC2)
		v += (mC1 - mC2);

	mC1 = C1 & THIRD_COLOR_MASK;
	mC2 = C2 & THIRD_COLOR_MASK;
	if (mC1 > mC2)
		v += (mC1 - mC2);

	return (v);
}

void StartScreenRefresh();
void EndScreenRefresh();
void UpdateScreen();
void UpdateClearScreen(); // uosnes
void BuildDirectColourMaps();
void RenderLine(uint8_t);
void ComputeClipWindows();
bool8 SetRenderPixelFormat(int);

// external port interface which must be implemented or initialised for each port
bool8 GraphicsInit();
void  GraphicsDeinit();
bool8 InitUpdate();
bool8 DeinitUpdate(int, int);
bool  ContinueUpdate(int, int);
void  ReRefresh();
void  SetPalette();
void  SyncSpeed();

#endif
