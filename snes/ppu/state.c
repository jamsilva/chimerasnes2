#include "utils/state.h"

#include "new/ppu.h"
#include "new/input.h"
#include "new/config.h"

#include "ppu.h"

static inline void IPPUReset()
{
	memset(IPPU.Clip, 0, sizeof(IPPU.Clip));
	IPPU.ColorsChanged = true;
	IPPU.OBJChanged = true;
	IPPU.DirectColorMapsNeedRebuild = true;
	memset(IPPU.TileCached[TILE_2BIT], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_8BIT], 0, MAX_8BIT_TILES);
	IPPU.FirstVRAMRead = false;
	IPPU.Interlace = false;
	IPPU.HalfWidthPixels = false;
	IPPU.DoubleWidthPixels = false;
	IPPU.DoubleHeightPixels = false;
	IPPU.CurrentLine = 0;
	IPPU.PreviousLine = 0;
	IPPU.XB = NULL;
	memset(IPPU.ScreenColors, 0, sizeof(IPPU.ScreenColors));
	IPPU.MaxBrightness = 0;
	IPPU.RenderThisFrame = true;
	IPPU.FinishedFrame = false;
	IPPU.RenderedScreenWidth = SNES_WIDTH;
	IPPU.RenderedScreenHeight = SNES_HEIGHT;
	FixColorBrightness();
}

void PPUReset(bool full)
{
	uint16_t c;
	ControlsReset(full);
	PPU.VMA.High = 0;
	PPU.VMA.Increment = 1;
	PPU.VMA.Address = 0;
	PPU.VMA.FullGraphicCount = 0;
	PPU.VMA.Shift = 0;
	PPU.WRAM = 0;
	PPU.BGMode = 0;
	PPU.BG3Priority = false;
	PPU.CGFLIP = false;
	PPU.CGFLIPRead = false;
	PPU.CGADD = 0;
	memset(PPU.BG, 0, sizeof(PPU.BG));

	for (c = 0; c < 256; c++)
	{
		IPPU.Red[c]   = (c & 7) << 2;
		IPPU.Green[c] = ((c >> 3) & 7) << 2;
		IPPU.Blue[c]  = ((c >> 6) & 2) << 3;
		PPU.CGDATA[c] = IPPU.Red[c] | (IPPU.Green[c] << 5) | (IPPU.Blue[c] << 10);
	}

	for (c = 0; c < 128; c++)
	{
		PPU.OBJ[c].HPos = 0;
		PPU.OBJ[c].VPos = 0;
		PPU.OBJ[c].HFlip = 0;
		PPU.OBJ[c].VFlip = 0;
		PPU.OBJ[c].Name = 0;
		PPU.OBJ[c].Priority = 0;
		PPU.OBJ[c].Palette = 0;
		PPU.OBJ[c].Size = 0;
	}

	PPU.OBJNameBase = 0;
	PPU.OBJNameSelect = 0;
	PPU.OBJSizeSelect = 0;
	PPU.OAMAddr = 0;
	PPU.SavedOAMAddr = 0;
	PPU.OAMPriorityRotation = 0;
	PPU.OAMFlip = 0;
	PPU.OAMWriteRegister = 0;
	memset(PPU.OAMData, 0, 512 + 32);
	PPU.FirstSprite = 0;
	PPU.RangeTimeOver = 0;
	PPU.HTimerEnabled = false;
	PPU.VTimerEnabled = false;
	PPU.HTimerPosition = Timings.HMax + 1;
	PPU.VTimerPosition = Timings.VMax + 1;
	PPU.IRQHBeamPos = 0x1ff;
	PPU.IRQVBeamPos = 0x1ff;
	PPU.HBeamFlip = 0;
	PPU.VBeamFlip = 0;
	PPU.HBeamPosLatched = 0;
	PPU.VBeamPosLatched = 0;
	PPU.GunHLatch = 0;
	PPU.GunVLatch = 1000;
	PPU.Mode7HFlip = false;
	PPU.Mode7VFlip = false;
	PPU.Mode7Repeat = 0;
	PPU.MatrixA = 0;
	PPU.MatrixB = 0;
	PPU.MatrixC = 0;
	PPU.MatrixD = 0;
	PPU.CentreX = 0;
	PPU.CentreY = 0;
	PPU.Mosaic = 0;
	PPU.BGMosaic = 0;
	PPU.Window1Left = 1;
	PPU.Window1Right = 0;
	PPU.Window2Left = 1;
	PPU.Window2Right = 0;
	PPU.RecomputeClipWindows = true;
	PPU.ClipWindow1Enable = 0;
	PPU.ClipWindow2Enable = 0;

	for (c = 0; c < 6; c++)
	{
		PPU.ClipWindowOverlapLogic[c] = CLIP_OR;
		PPU.ClipWindow1Inside |= BIT_AT(c);
		PPU.ClipWindow2Inside |= BIT_AT(c);
	}

	PPU.ForcedBlanking = true;
	PPU.FixedColorRed = 0;
	PPU.FixedColorGreen = 0;
	PPU.FixedColorBlue = 0;
	PPU.Brightness = 0;
	PPU.ScreenHeight = SNES_HEIGHT;
	PPU.Need16x8Multiply = false;
	PPU.BGnxOFSbyte = 0;
	PPU.HDMA = 0;
	PPU.HDMAEnded = 0;
	PPU.OpenBus1 = 0;
	PPU.OpenBus2 = 0;
	IPPUReset();

	for (c = 0; c < 0x8000; c += 0x100)
		memset(Memory->FillRAM + c, c >> 8, 0x100);

	memset(Memory->FillRAM + 0x2100, 0, 0x100);
	memset(Memory->FillRAM + 0x4200, 0, 0x100);
	memset(Memory->FillRAM + 0x4000, 0, 0x100);
	memset(Memory->FillRAM + 0x1000, 0, 0x1000);
	Memory->FillRAM[0x4201] = Memory->FillRAM[0x4213] = 0xff;
	Memory->FillRAM[0x2126] = Memory->FillRAM[0x2128] = 1;
	memset(GFX.ZBuffer,    0, GFX.Pitch / 2 * SNES_HEIGHT_EXTENDED * 2);
	memset(GFX.SubZBuffer, 0, GFX.Pitch / 2 * SNES_HEIGHT_EXTENDED * 2);

	if (full)
		PPU.M7byte = 0;
}

size_t PPUSaveSize(void)
{
	return sizeof(PPU);
}

void PPUSave(uint8_t** buffer)
{
	SaveToBuffer(buffer, &PPU, sizeof(PPU));
}

void PPULoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &PPU, sizeof(PPU));
	IPPUReset();
}
