#ifndef CHISNES_PPU_H_
#define CHISNES_PPU_H_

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
	uint8_t  Count;
	uint8_t  DrawMode[6];
	uint16_t Left[6];
	uint16_t Right[6];
} ClipData;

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
	int16_t  HPos;
	uint16_t VPos;
	uint8_t  HFlip;
	uint8_t  VFlip;
	uint16_t Name;
	uint8_t  Priority;
	uint8_t  Palette;
	uint8_t  Size;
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

#include "gfx.h"
#include "memmap.h"

typedef struct
{
	uint8_t _5C77;
	uint8_t _5C78;
	uint8_t _5A22;
} SnesModel;

extern SnesModel* Model;
extern SnesModel  M1SNES;
extern SnesModel  M2SNES;

#define MAX_5C77_VERSION 0x01
#define MAX_5C78_VERSION 0x03
#define MAX_5A22_VERSION 0x02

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
	{
		PPU.VMA.Address += PPU.VMA.Increment;
	}
}

// PPU.VMA.FullGraphicCount != 0
//
// 00000100b Increment by 8 for 32 times (2-bit formation).
// 0000h, 0008h, 0010h, 0018h, 0020h, 0028h, 0030h, 0038h,
// 0040h, 0048h, 0050h, 0058h, 0060h, 0068h, 0070h, 0078h,
// 0080h, 0088h, 0090h, 0098h, 00A0h, 00A8h, 00B0h, 00B8h,
// 00C0h, 00C8h, 00D0h, 00D8h, 00E0h, 00E8h, 00F0h, 00F8h,
//
// 0001h, 0009h, 0011h, 0019h, 0021h, 0029h, 0031h, 0039h,
// 0041h, 0049h, 0051h, 0059h, 0061h, 0069h, 0071h, 0079h,
// 0081h, 0089h, 0091h, 0099h, 00A1h, 00A9h, 00B1h, 00B9h,
// 00C1h, 00C9h, 00D1h, 00D9h, 00E1h, 00E9h, 00F1h, 00F9h,
//
// 0002h, 000Ah, 0012h, 001Ah, 0022h, 002Ah, 0032h, 003Ah,
// 0042h, 004Ah, 0052h, 005Ah, 0062h, 006Ah, 0072h, 007Ah,
// 0082h, 008Ah, 0092h, 009Ah, 00A2h, 00AAh, 00B2h, 00BAh,
// 00C2h, 00CAh, 00D2h, 00DAh, 00E2h, 00EAh, 00F2h, 00FAh,
//
// 0003h, 000Bh, 0013h, 001Bh, 0023h, 002Bh, 0033h, 003Bh,
// 0043h, 004Bh, 0053h, 005Bh, 0063h, 006Bh, 0073h, 007Bh,
// 0083h, 008Bh, 0093h, 009Bh, 00A3h, 00ABh, 00B3h, 00BBh,
// 00C3h, 00CBh, 00D3h, 00DBh, 00E3h, 00EBh, 00F3h, 00FBh,
//
// 0004h, 000Ch, 0014h, 001Ch, 0024h, 002Ch, 0034h, 003Ch,
// 0044h, 004Ch, 0054h, 005Ch, 0064h, 006Ch, 0074h, 007Ch,
// 0084h, 008Ch, 0094h, 009Ch, 00A4h, 00ACh, 00B4h, 00BCh,
// 00CX4h, 00CCh, 00D4h, 00DCh, 00E4h, 00ECh, 00F4h, 00FCh,
//
// 0005h, 000Dh, 0015h, 001Dh, 0025h, 002Dh, 0035h, 003Dh,
// 0045h, 004Dh, 0055h, 005Dh, 0065h, 006Dh, 0075h, 007Dh,
// 0085h, 008Dh, 0095h, 009Dh, 00A5h, 00ADh, 00B5h, 00BDh,
// 00C5h, 00CDh, 00D5h, 00DDh, 00E5h, 00EDh, 00F5h, 00FDh,
//
// 0006h, 000Eh, 0016h, 001Eh, 0026h, 002Eh, 0036h, 003Eh,
// 0046h, 004Eh, 0056h, 005Eh, 0066h, 006Eh, 0076h, 007Eh,
// 0086h, 008Eh, 0096h, 009Eh, 00A6h, 00AEh, 00B6h, 00BEh,
// 00C6h, 00CEh, 00D6h, 00DEh, 00E6h, 00EEh, 00F6h, 00FEh,
//
// 0007h, 000Fh, 0017h, 001Fh, 0027h, 002Fh, 0037h, 003Fh,
// 0047h, 004Fh, 0057h, 005Fh, 0067h, 006Fh, 0077h, 007Fh,
// 0087h, 008Fh, 0097h, 009Fh, 00A7h, 00AFh, 00B7h, 00BFh,
// 00C7h, 00CFh, 00D7h, 00DFh, 00E7h, 00EFh, 00F7h, 00FFh,
//
//
// 0100h, 0108h, 0110h, 0118h, 0120h, 0128h, 0130h, 0138h,
// 0140h, 0148h, 0150h, 0158h, 0160h, 0168h, 0170h, 0178h,
// 0180h, 0188h, 0190h, 0198h, 01A0h, 01A8h, 01B0h, 01B8h,
// 01C0h, 01C8h, 01D0h, 01D8h, 01E0h, 01E8h, 01F0h, 01F8h,
//
// 0101h, 0109h, 0111h, 0119h, 0121h, 0129h, 0131h, 0139h,
// 0141h, 0149h, 0151h, 0159h, 0161h, 0169h, 0171h, 0179h,
// 0181h, 0189h, 0191h, 0199h, 01A1h, 01A9h, 01B1h, 01B9h,
// 01C1h, 01C9h, 01D1h, 01D9h, 01E1h, 01E9h, 01F1h, 01F9h,
//
// 0102h, 010Ah, 0112h, 011Ah, 0122h, 012Ah, 0132h, 013Ah,
// 0142h, 014Ah, 0152h, 015Ah, 0162h, 016Ah, 0172h, 017Ah,
// 0182h, 018Ah, 0192h, 019Ah, 01A2h, 01AAh, 01B2h, 01BAh,
// 01C2h, 01CAh, 01D2h, 01DAh, 01E2h, 01EAh, 01F2h, 01FAh,
//
// 0103h, 010Bh, 0113h, 011Bh, 0123h, 012Bh, 0133h, 013Bh,
// 0143h, 014Bh, 0153h, 015Bh, 0163h, 016Bh, 0173h, 017Bh,
// 0183h, 018Bh, 0193h, 019Bh, 01A3h, 01ABh, 01B3h, 01BBh,
// 01C3h, 01CBh, 01D3h, 01DBh, 01E3h, 01EBh, 01F3h, 01FBh,
//
// 0104h, 010Ch, 0114h, 011Ch, 0124h, 012Ch, 0134h, 013Ch,
// 0144h, 014Ch, 0154h, 015Ch, 0164h, 016Ch, 0174h, 017Ch,
// 0184h, 018Ch, 0194h, 019Ch, 01A4h, 01ACh, 01B4h, 01BCh,
// 01CX4h, 01CCh, 01D4h, 01DCh, 01E4h, 01ECh, 01F4h, 01FCh,
//
// 0105h, 010Dh, 0115h, 011Dh, 0125h, 012Dh, 0135h, 013Dh,
// 0145h, 014Dh, 0155h, 015Dh, 0165h, 016Dh, 0175h, 017Dh,
// 0185h, 018Dh, 0195h, 019Dh, 01A5h, 01ADh, 01B5h, 01BDh,
// 01C5h, 01CDh, 01D5h, 01DDh, 01E5h, 01EDh, 01F5h, 01FDh,
//
// 0106h, 010Eh, 0116h, 011Eh, 0126h, 012Eh, 0136h, 013Eh,
// 0146h, 014Eh, 0156h, 015Eh, 0166h, 016Eh, 0176h, 017Eh,
// 0186h, 018Eh, 0196h, 019Eh, 01A6h, 01AEh, 01B6h, 01BEh,
// 01C6h, 01CEh, 01D6h, 01DEh, 01E6h, 01EEh, 01F6h, 01FEh,
//
// 0107h, 010Fh, 0117h, 011Fh, 0127h, 012Fh, 0137h, 013Fh,
// 0147h, 014Fh, 0157h, 015Fh, 0167h, 016Fh, 0177h, 017Fh,
// 0187h, 018Fh, 0197h, 019Fh, 01A7h, 01AFh, 01B7h, 01BFh,
// 01C7h, 01CFh, 01D7h, 01DFh, 01E7h, 01EFh, 01F7h, 01FFh,
//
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

	if ((CPU.V_Counter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE) && (CPU.V_Counter < PPU.ScreenHeight + FIRST_VISIBLE_LINE + 3))
		byte = 1;
	if ((CPU.Cycles < Timings.HBlankEnd) || (CPU.Cycles >= Timings.HBlankStart))
		byte |= 0x40;
	if (CPU.V_Counter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE)
		byte |= 0x80;

	return (byte);
}

#endif
