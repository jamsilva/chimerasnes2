#ifndef CHISNES_PPU_H_
#define CHISNES_PPU_H_

#include <stdbool.h>

#include "port.h"
#include "gfx.h"
#include "memmap.h"

#define FIRST_VISIBLE_LINE 1

#define TILE_2BIT      0
#define TILE_4BIT      1
#define TILE_8BIT      2
#define TILE_2BIT_EVEN 3
#define TILE_2BIT_ODD  4
#define TILE_4BIT_EVEN 5
#define TILE_4BIT_ODD  6

#define MAX_2BIT_TILES 4096
#define MAX_4BIT_TILES 2048
#define MAX_8BIT_TILES 1024

#define CLIP_OR   0
#define CLIP_AND  1
#define CLIP_XOR  2
#define CLIP_XNOR 3

#define PPU_IRQ_SOURCE     (1 << 1)
#define GSU_IRQ_SOURCE     (1 << 2)
#define SA1_IRQ_SOURCE     (1 << 7)
#define SA1_DMA_IRQ_SOURCE (1 << 5)

typedef struct
{
	ClipData Clip[2][6];
	bool8    ColorsChanged;
	bool8    OBJChanged;
	bool8    DirectColourMapsNeedRebuild;
	uint8_t*   TileCache[7];
	uint8_t*   TileCached[7];
	uint16_t VRAMReadBuffer;
	bool8  Interlace;
	bool8  InterlaceOBJ; // new
	bool8  PseudoHires;  // new
	bool8  DoubleWidthPixels;
	bool8  DoubleHeightPixels;
	int    CurrentLine;
	int    PreviousLine;
	uint8_t* XB;
	uint32_t Red[256];
	uint32_t Green[256];
	uint32_t Blue[256];
	uint16_t ScreenColors[256];
	uint8_t  MaxBrightness;
	bool8  RenderThisFrame;
	int    RenderedScreenWidth;
	int    RenderedScreenHeight;
	uint32_t FrameCount;
	uint32_t RenderedFramesCount;
	uint32_t DisplayedRenderedFrameCount;
	uint32_t TotalEmulatedFrames; // new
	uint32_t SkippedFrames;
	uint32_t FrameSkip;
} InternalPPU;

typedef struct
{
	int8_t   _SOBJ_PAD1 : 8;
	uint8_t  Priority;
	uint8_t  Palette;
	uint8_t  Size;
	uint8_t  HFlip;
	uint8_t  VFlip;
	int16_t  HPos;
	uint16_t VPos;
	uint16_t Name;
} SOBJ;

typedef struct
{
	struct
	{
		bool8  High;
		uint8_t  Increment;
		uint16_t Address;
		uint16_t Mask1;
		uint16_t FullGraphicCount;
		uint16_t Shift;
	} VMA;

	uint32_t WRAM;

	struct
	{
		uint16_t SCBase;
		uint16_t HOffset;
		uint16_t VOffset;
		uint8_t  BGSize;
		uint16_t NameBase;
		uint16_t SCSize;
	} BG[4];

	uint8_t BGMode;
	uint8_t BG3Priority;

	bool8  CGFLIP;
	uint8_t  CGFLIPRead;
	uint8_t  CGADD;
	uint16_t CGDATA[256];

	SOBJ   OBJ[128];
	bool8  OBJThroughMain;
	bool8  OBJThroughSub;
	bool8  OBJAddition;
	uint16_t OBJNameBase;
	uint16_t OBJNameSelect;
	uint8_t  OBJSizeSelect;

	uint16_t OAMAddr;
	uint16_t SavedOAMAddr;
	uint8_t  OAMPriorityRotation;
	uint8_t  OAMFlip;
	uint8_t  OAMReadFlip;
	uint16_t OAMTileAddress;
	uint16_t OAMWriteRegister; // new
	uint8_t  OAMData[512 + 32];

	uint8_t FirstSprite;
	uint8_t LastSprite;
	uint8_t RangeTimeOver;

	bool8  HTimerEnabled;
	bool8  VTimerEnabled;
	short  HTimerPosition;
	short  VTimerPosition; // new
	uint16_t IRQHBeamPos;
	uint16_t IRQVBeamPos;

	uint8_t  HBeamFlip;
	uint8_t  VBeamFlip;
	uint16_t HBeamPosLatched;
	uint16_t VBeamPosLatched;
	uint16_t GunHLatch; // new
	uint16_t GunVLatch; // new
	uint8_t  HVBeamCounterLatched;

	bool8 Mode7HFlip;
	bool8 Mode7VFlip;
	uint8_t Mode7Repeat;
	short MatrixA;
	short MatrixB;
	short MatrixC;
	short MatrixD;
	short CentreX;
	short CentreY;
	short M7HOFS; // new
	short M7VOFS; // new

	uint8_t Mosaic;
	uint8_t MosaicStart; // new
	bool8 BGMosaic[4];

	uint8_t Window1Left;
	uint8_t Window1Right;
	uint8_t Window2Left;
	uint8_t Window2Right;
	bool8 RecomputeClipWindows;
	uint8_t ClipCounts[6];
	uint8_t ClipWindowOverlapLogic[6];
	uint8_t ClipWindow1Enable[6];
	uint8_t ClipWindow2Enable[6];
	bool8 ClipWindow1Inside[6];
	bool8 ClipWindow2Inside[6];

	bool8 ForcedBlanking;

	uint8_t  FixedColourRed;
	uint8_t  FixedColourGreen;
	uint8_t  FixedColourBlue;
	uint8_t  Brightness;
	uint16_t ScreenHeight;

	bool8 Need16x8Mulitply;
	// XXX Do these need to be added to snapshot.cpp?
	uint8_t BGnxOFSbyte;
	uint8_t M7byte; // new

	uint8_t HDMA;      // new
	uint8_t HDMAEnded; // new

	uint8_t OpenBus1;
	uint8_t OpenBus2;
} SPPU;

extern uint16_t      SignExtend[2];
extern SPPU        PPU;
extern InternalPPU IPPU;

void  ResetPPU();
void  SoftResetPPU();
void  SetPPU(uint8_t, uint16_t);
uint8_t GetPPU(uint16_t);
void  SetCPU(uint8_t, uint16_t);
uint8_t GetCPU(uint16_t);
void  UpdateHVTimerPosition();
void  CheckMissingHTimerPosition(int32_t);
void  CheckMissingHTimerRange(int32_t, int32_t);
void  CheckMissingHTimerHalt(int32_t, int32_t);
void  FixColourBrightness();
void  DoAutoJoypad();

typedef struct
{
	uint8_t _5C77;
	uint8_t _5C78;
	uint8_t _5A22;
} SnesModel;

extern SnesModel* Model;
extern SnesModel  M1SNES;
extern SnesModel  M2SNES;

enum
{
	MAX_5C77_VERSION = 0x01,
	MAX_5A22_VERSION = 0x02,
	MAX_5C78_VERSION = 0x03
};

#define V_COUNTER (CPU.V_Counter)
#define CYCLES    (CPU.Cycles)

#define BLANK_CHECK() (PPU.ForcedBlanking || (V_COUNTER >= PPU.ScreenHeight + FIRST_VISIBLE_LINE))

static inline void FLUSH_REDRAW()
{
	if (IPPU.PreviousLine != IPPU.CurrentLine)
		UpdateScreen();
}

static inline void CLEAR_REDRAW()
{
	if (IPPU.PreviousLine != V_COUNTER && V_COUNTER > SNES_HEIGHT && V_COUNTER <= SNES_HEIGHT_EXTENDED)
		UpdateClearScreen();
}

static inline void REGISTER_2104(uint8_t Byte)
{
	// OAM format
	// 4 bytes
	// 0byte X
	// 1byte Y
	//
	// 3-4 bytes
	// 0-8 bits pattern number
	// 9-11 bits palette number
	// 12-13 bits priority bits
	// 14 bit H-Flip
	// 15 bit V-Flip

	if (!BLANK_CHECK())
	{
		int addr = 0x218;
		if (Byte != PPU.OAMData[addr])
		{
			FLUSH_REDRAW();
			PPU.OAMData[addr] = Byte;
			IPPU.OBJChanged   = true;

			// X position high bit, and sprite size (x4)
			SOBJ* pObj   = &PPU.OBJ[(addr & 0x1f) * 4];
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 0) & 1];
			pObj++->Size = Byte & 2;
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 2) & 1];
			pObj++->Size = Byte & 8;
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 4) & 1];
			pObj++->Size = Byte & 32;
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 6) & 1];
			pObj->Size   = Byte & 128;
		}

		PPU.OAMFlip ^= 1;

		if (!(PPU.OAMFlip & 1))
		{
			++PPU.OAMAddr;
			PPU.OAMAddr &= 0x1ff;

			if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
			{
				PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
				IPPU.OBJChanged = true;
			}
		}
		else if (PPU.OAMPriorityRotation && (PPU.OAMAddr & 1))
			IPPU.OBJChanged = true;

		return;
	}

	if (PPU.OAMAddr & 0x100)
	{
		int addr = ((PPU.OAMAddr & 0x10f) << 1) + (PPU.OAMFlip & 1);
		if (Byte != PPU.OAMData[addr])
		{
			FLUSH_REDRAW();
			PPU.OAMData[addr] = Byte;
			IPPU.OBJChanged   = true;

			// X position high bit, and sprite size (x4)
			SOBJ* pObj   = &PPU.OBJ[(addr & 0x1f) * 4];
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 0) & 1];
			pObj++->Size = Byte & 2;
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 2) & 1];
			pObj++->Size = Byte & 8;
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 4) & 1];
			pObj++->Size = Byte & 32;
			pObj->HPos   = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 6) & 1];
			pObj->Size   = Byte & 128;
		}

		PPU.OAMFlip ^= 1;

		if (!(PPU.OAMFlip & 1))
		{
			++PPU.OAMAddr;
			PPU.OAMAddr &= 0x1ff;

			if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
			{
				PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
				IPPU.OBJChanged = true;
			}
		}
		else if (PPU.OAMPriorityRotation && (PPU.OAMAddr & 1))
			IPPU.OBJChanged = true;
	}
	else if (!(PPU.OAMFlip & 1))
	{
		PPU.OAMWriteRegister &= 0xff00;
		PPU.OAMWriteRegister |= Byte;
		PPU.OAMFlip |= 1;
		if (PPU.OAMPriorityRotation && (PPU.OAMAddr & 1))
			IPPU.OBJChanged = true;
	}
	else
	{
		PPU.OAMWriteRegister &= 0x00ff;
		uint8_t lowbyte  = (uint8_t) (PPU.OAMWriteRegister);
		uint8_t highbyte = Byte;
		PPU.OAMWriteRegister |= Byte << 8;

		int addr = (PPU.OAMAddr << 1);
		if (lowbyte != PPU.OAMData[addr] || highbyte != PPU.OAMData[addr + 1])
		{
			FLUSH_REDRAW();
			PPU.OAMData[addr]     = lowbyte;
			PPU.OAMData[addr + 1] = highbyte;
			IPPU.OBJChanged       = true;
			if (addr & 2)
			{
				// Tile
				PPU.OBJ[addr = PPU.OAMAddr >> 1].Name = PPU.OAMWriteRegister & 0x1ff;
				// priority, h and v flip.
				PPU.OBJ[addr].Palette  = (highbyte >> 1) & 7;
				PPU.OBJ[addr].Priority = (highbyte >> 4) & 3;
				PPU.OBJ[addr].HFlip    = (highbyte >> 6) & 1;
				PPU.OBJ[addr].VFlip    = (highbyte >> 7) & 1;
			}
			else
			{
				// X position (low)
				PPU.OBJ[addr = PPU.OAMAddr >> 1].HPos &= 0xff00;
				PPU.OBJ[addr].HPos |= lowbyte;
				// Sprite Y position
				PPU.OBJ[addr].VPos = highbyte;
			}
		}

		PPU.OAMFlip &= ~1;
		++PPU.OAMAddr;
		if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
		{
			PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
			IPPU.OBJChanged = true;
		}
	}
}

#define CHECK_INBLANK()                                                                                              \
	if (Settings.BlockInvalidVRAMAccess && !PPU.ForcedBlanking && V_COUNTER < PPU.ScreenHeight + FIRST_VISIBLE_LINE) \
		return;

static inline void REGISTER_2118(uint8_t Byte)
{
	uint32_t address;

	if (PPU.VMA.FullGraphicCount)
	{
		uint32_t rem = PPU.VMA.Address & PPU.VMA.Mask1;
		address    = (((PPU.VMA.Address & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3)) << 1) & 0xffff;
		if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
			Memory.VRAM[address] = Byte;
	}
	else
	{
		if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
			Memory.VRAM[address = (PPU.VMA.Address << 1) & 0xffff] = Byte;
		else
			address = (PPU.VMA.Address << 1) & 0xffff;
	}

	IPPU.TileCached[TILE_2BIT][address >> 4]                                     = false;
	IPPU.TileCached[TILE_4BIT][address >> 5]                                     = false;
	IPPU.TileCached[TILE_8BIT][address >> 6]                                     = false;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4]                                = false;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_2BIT_ODD][address >> 4]                                 = false;
	IPPU.TileCached[TILE_2BIT_ODD][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)]  = false;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5]                                = false;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_4BIT_ODD][address >> 5]                                 = false;
	IPPU.TileCached[TILE_4BIT_ODD][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)]  = false;

	if (!PPU.VMA.High)
	{
		PPU.VMA.Address += PPU.VMA.Increment;
	}
}

static inline void REGISTER_2119(uint8_t Byte)
{
	uint32_t address;

	if (PPU.VMA.FullGraphicCount)
	{
		uint32_t rem = PPU.VMA.Address & PPU.VMA.Mask1;
		address    = ((((PPU.VMA.Address & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3)) << 1) + 1) & 0xffff;
		if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
			Memory.VRAM[address] = Byte;
	}
	else
	{
		if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
			Memory.VRAM[address = ((PPU.VMA.Address << 1) + 1) & 0xffff] = Byte;
		else
			address = ((PPU.VMA.Address << 1) + 1) & 0xffff;
	}

	IPPU.TileCached[TILE_2BIT][address >> 4]                                     = false;
	IPPU.TileCached[TILE_4BIT][address >> 5]                                     = false;
	IPPU.TileCached[TILE_8BIT][address >> 6]                                     = false;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4]                                = false;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_2BIT_ODD][address >> 4]                                 = false;
	IPPU.TileCached[TILE_2BIT_ODD][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)]  = false;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5]                                = false;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_4BIT_ODD][address >> 5]                                 = false;
	IPPU.TileCached[TILE_4BIT_ODD][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)]  = false;

	if (PPU.VMA.High)
		PPU.VMA.Address += PPU.VMA.Increment;
}

static inline void REGISTER_2118_tile(uint8_t Byte)
{
	uint32_t rem     = PPU.VMA.Address & PPU.VMA.Mask1;
	uint32_t address = (((PPU.VMA.Address & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3)) << 1) & 0xffff;

	if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
		Memory.VRAM[address] = Byte;

	IPPU.TileCached[TILE_2BIT][address >> 4]                                     = false;
	IPPU.TileCached[TILE_4BIT][address >> 5]                                     = false;
	IPPU.TileCached[TILE_8BIT][address >> 6]                                     = false;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4]                                = false;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_2BIT_ODD][address >> 4]                                 = false;
	IPPU.TileCached[TILE_2BIT_ODD][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)]  = false;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5]                                = false;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_4BIT_ODD][address >> 5]                                 = false;
	IPPU.TileCached[TILE_4BIT_ODD][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)]  = false;

	if (!PPU.VMA.High)
		PPU.VMA.Address += PPU.VMA.Increment;
}

static inline void REGISTER_2119_tile(uint8_t Byte)
{
	uint32_t rem     = PPU.VMA.Address & PPU.VMA.Mask1;
	uint32_t address = ((((PPU.VMA.Address & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3)) << 1) + 1) & 0xffff;

	if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
		Memory.VRAM[address] = Byte;

	IPPU.TileCached[TILE_2BIT][address >> 4]                                     = false;
	IPPU.TileCached[TILE_4BIT][address >> 5]                                     = false;
	IPPU.TileCached[TILE_8BIT][address >> 6]                                     = false;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4]                                = false;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_2BIT_ODD][address >> 4]                                 = false;
	IPPU.TileCached[TILE_2BIT_ODD][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)]  = false;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5]                                = false;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_4BIT_ODD][address >> 5]                                 = false;
	IPPU.TileCached[TILE_4BIT_ODD][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)]  = false;

	if (PPU.VMA.High)
		PPU.VMA.Address += PPU.VMA.Increment;
}

static inline void REGISTER_2118_linear(uint8_t Byte)
{
	uint32_t address;

	if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
		Memory.VRAM[address = (PPU.VMA.Address << 1) & 0xffff] = Byte;
	else
		address = (PPU.VMA.Address << 1) & 0xffff;

	IPPU.TileCached[TILE_2BIT][address >> 4]                                     = false;
	IPPU.TileCached[TILE_4BIT][address >> 5]                                     = false;
	IPPU.TileCached[TILE_8BIT][address >> 6]                                     = false;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4]                                = false;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_2BIT_ODD][address >> 4]                                 = false;
	IPPU.TileCached[TILE_2BIT_ODD][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)]  = false;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5]                                = false;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_4BIT_ODD][address >> 5]                                 = false;
	IPPU.TileCached[TILE_4BIT_ODD][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)]  = false;

	if (!PPU.VMA.High)
		PPU.VMA.Address += PPU.VMA.Increment;
}

static inline void REGISTER_2119_linear(uint8_t Byte)
{
	uint32_t address;

	if (!Settings.BlockInvalidVRAMAccess || BLANK_CHECK())
		Memory.VRAM[address = ((PPU.VMA.Address << 1) + 1) & 0xffff] = Byte;
	else
		address = ((PPU.VMA.Address << 1) + 1) & 0xffff;

	IPPU.TileCached[TILE_2BIT][address >> 4]                                     = false;
	IPPU.TileCached[TILE_4BIT][address >> 5]                                     = false;
	IPPU.TileCached[TILE_8BIT][address >> 6]                                     = false;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4]                                = false;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_2BIT_ODD][address >> 4]                                 = false;
	IPPU.TileCached[TILE_2BIT_ODD][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)]  = false;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5]                                = false;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = false;
	IPPU.TileCached[TILE_4BIT_ODD][address >> 5]                                 = false;
	IPPU.TileCached[TILE_4BIT_ODD][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)]  = false;

	if (PPU.VMA.High)
		PPU.VMA.Address += PPU.VMA.Increment;
}

static inline void REGISTER_2122(uint8_t Byte)
{
	if (PPU.CGFLIP)
	{
		if ((Byte & 0x7f) != (PPU.CGDATA[PPU.CGADD] >> 8))
		{
			FLUSH_REDRAW();
			PPU.CGDATA[PPU.CGADD] &= 0x00ff;
			PPU.CGDATA[PPU.CGADD] |= (Byte & 0x7f) << 8;
			IPPU.ColorsChanged           = true;
			IPPU.Blue[PPU.CGADD]         = IPPU.XB[(Byte >> 2) & 0x1f];
			IPPU.Green[PPU.CGADD]        = IPPU.XB[(PPU.CGDATA[PPU.CGADD] >> 5) & 0x1f];
			IPPU.ScreenColors[PPU.CGADD] = (uint16_t) BUILD_PIXEL(IPPU.Red[PPU.CGADD], IPPU.Green[PPU.CGADD], IPPU.Blue[PPU.CGADD]);
		}

		PPU.CGADD++;
	}
	else
	{
		if (Byte != (uint8_t) (PPU.CGDATA[PPU.CGADD] & 0xff))
		{
			FLUSH_REDRAW();
			PPU.CGDATA[PPU.CGADD] &= 0x7f00;
			PPU.CGDATA[PPU.CGADD] |= Byte;
			IPPU.ColorsChanged           = true;
			IPPU.Red[PPU.CGADD]          = IPPU.XB[Byte & 0x1f];
			IPPU.Green[PPU.CGADD]        = IPPU.XB[(PPU.CGDATA[PPU.CGADD] >> 5) & 0x1f];
			IPPU.ScreenColors[PPU.CGADD] = (uint16_t) BUILD_PIXEL(IPPU.Red[PPU.CGADD], IPPU.Green[PPU.CGADD], IPPU.Blue[PPU.CGADD]);
		}
	}

	PPU.CGFLIP ^= 1;
}

static inline void REGISTER_2180(uint8_t Byte)
{
	Memory.RAM[PPU.WRAM++] = Byte;
	PPU.WRAM &= 0x1ffff;
}

static inline uint8_t REGISTER_4212()
{
	uint8_t byte = 0;

	if (CPU.V_Counter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE && CPU.V_Counter < PPU.ScreenHeight + FIRST_VISIBLE_LINE + 3)
		byte = 1;

	if (CPU.Cycles < Timings.HBlankEnd || CPU.Cycles >= Timings.HBlankStart)
		byte |= 0x40;

	if (CPU.V_Counter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE)
		byte |= 0x80;

	return byte;
}
#endif
