#include "chisnes.h"
#include "ppu.h"
#include "cpuexec.h"
#include "memmap.h"
#include "dma.h"
#include "fxemu.h"
#include "sdd1.h"
#include "srtc.h"
#include "bsx.h"
#include "spc7110.h"

#include "new/apu.h"
#include "new/config.h"
#include "new/input.h"
#include "new/msu1.h"
#include "new/sa1.h"

extern uint8_t* HDMAMemPointers[8];

void LatchCounters(bool force)
{
	if (force || (Memory->FillRAM[0x4213] & 0x80))
	{
		PPU.VBeamPosLatched = (uint16_t) CPUExtra.VCounter;

		/* From byuu:
		 * All dots are 4 cycles long, except dots 322 and 326. dots 322 and 326 are 6 cycles long.
		 * This holds true for all scanlines except scanline 240 on non-interlace odd frames.
		 * The reason for this is because this scanline is only 1360 cycles long,
		 * instead of 1364 like all other scanlines.
		 * This makes the effective range of hscan_pos 0-339 at all times. */
		int32_t hc = CPUExtra.Cycles;

		if (Timings.HMax == SNES_CYCLES_PER_SCANLINE) /* 1364 */
		{
			if (hc >= 1308)
				hc -= ONE_DOT_CYCLE;
			else if (hc >= 1292)
				hc -= ONE_DOT_CYCLE >> 1;
		}

		PPU.HBeamPosLatched = (uint16_t) (hc / ONE_DOT_CYCLE);
		Memory->FillRAM[0x213f] |= 0x40;
	}

	if (CPUExtra.VCounter > PPU.GunVLatch || (CPUExtra.VCounter == PPU.GunVLatch && CPUExtra.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
		PPU.GunVLatch = 1000;
}

void TryGunLatch(bool force)
{
	if (CPUExtra.VCounter <= PPU.GunVLatch && (CPUExtra.VCounter != PPU.GunVLatch || CPUExtra.Cycles < PPU.GunHLatch * ONE_DOT_CYCLE))
		return;

	if (force || (Memory->FillRAM[0x4213] & 0x80))
	{
		PPU.VBeamPosLatched = (uint16_t) PPU.GunVLatch;
		PPU.HBeamPosLatched = (uint16_t) PPU.GunHLatch;
		Memory->FillRAM[0x213f] |= 0x40;
	}

	PPU.GunVLatch = 1000;
}

void CheckMissingHTimerPosition(int32_t hc)
{
	if (!PPU.HTimerEnabled || PPU.HTimerPosition != hc)
		return;

	if (!PPU.VTimerEnabled || CPUExtra.VCounter == PPU.VTimerPosition)
		CPUSetIRQSource(PPU_IRQ_SOURCE);
}

void CheckMissingHTimerRange(int32_t hc_from, int32_t range)
{
	if (!PPU.HTimerEnabled || PPU.HTimerPosition < hc_from || PPU.HTimerPosition >= (hc_from + range))
		return;

	if (!PPU.VTimerEnabled || CPUExtra.VCounter == PPU.VTimerPosition)
		CPUSetIRQSource(PPU_IRQ_SOURCE);
}

static inline void DeleteHTimerEvent(void)
{
	switch (CPUExtra.WhichEvent)
	{
		case HC_IRQ_1_3_EVENT:
			CPUExtra.WhichEvent = HC_HDMA_START_EVENT;
			CPUExtra.NextEvent = Timings.HDMAStart;
			break;
		case HC_IRQ_3_5_EVENT:
			CPUExtra.WhichEvent = HC_HCOUNTER_MAX_EVENT;
			CPUExtra.NextEvent = Timings.HMax;
			break;
		case HC_IRQ_5_7_EVENT:
			CPUExtra.WhichEvent = HC_HDMA_INIT_EVENT;
			CPUExtra.NextEvent = SNES_HDMA_INIT_HC;
			break;
		case HC_IRQ_7_9_EVENT:
			CPUExtra.WhichEvent = HC_RENDER_EVENT;
			CPUExtra.NextEvent = SNES_RENDER_START_HC;
			break;
		case HC_IRQ_9_A_EVENT:
			CPUExtra.WhichEvent = HC_WRAM_REFRESH_EVENT;
			CPUExtra.NextEvent = Timings.WRAMRefreshPos;
			break;
		case HC_IRQ_A_1_EVENT:
			CPUExtra.WhichEvent = HC_HBLANK_START_EVENT;
			CPUExtra.NextEvent = Timings.HBlankStart;
			break;
	}
}

void UpdateHVTimerPosition(void)
{
	PPU.HTimerPosition = PPU.IRQHBeamPos * ONE_DOT_CYCLE; /* IRQ_read */

	if (Timings.HMax == SNES_CYCLES_PER_SCANLINE) /* 1364 */
	{
		if (PPU.IRQHBeamPos > 326)
			PPU.HTimerPosition += ONE_DOT_CYCLE;
		else if (PPU.IRQHBeamPos > 322)
			PPU.HTimerPosition += ONE_DOT_CYCLE >> 1;
	}

	PPU.VTimerPosition = PPU.IRQVBeamPos;

	if (!PPU.HTimerEnabled)
	{
		DeleteHTimerEvent();

		if (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition && CPUExtra.Cycles < (Timings.HMax - ONE_DOT_CYCLE * 3))
			CPUSetIRQSource(PPU_IRQ_SOURCE);

		return;
	}

	if (PPU.VTimerEnabled && CPUExtra.VCounter != PPU.VTimerPosition)
	{
		DeleteHTimerEvent();
		return;
	}

	if (PPU.HTimerPosition < CPUExtra.Cycles || PPU.HTimerPosition >= CPUExtra.NextEvent || PPU.HTimerPosition >= Timings.HMax)
		return;

	CPUExtra.NextEvent = PPU.HTimerPosition;
	CPUExtra.WhichEvent = (CPUExtra.WhichEvent == HC_HBLANK_START_EVENT) ? HC_IRQ_A_1_EVENT : (CPUExtra.WhichEvent - 1);
}

void FixColorBrightness(void)
{
	int32_t i;
	IPPU.XB = mul_brightness[PPU.Brightness];

	for (i = 0; i < 256; i++)
		IPPU.ScreenColors[i] = BUILD_PIXEL(
			IPPU.XB[ PPU.CGDATA[i]        & 0x1f],
			IPPU.XB[(PPU.CGDATA[i] >> 5)  & 0x1f],
			IPPU.XB[(PPU.CGDATA[i] >> 10) & 0x1f]
		);
}

static inline uint8_t DeferredPPURegIndex(uint16_t address)
{
	return (uint8_t) (address & 0x3f);
}

static inline uint16_t DeferredPPURegAddress(uint8_t index)
{
	return 0x2100 | index;
}

static inline void HandleReg(uint16_t reg, uint8_t byte)
{
	switch (reg)
	{
		case 0x2101: /* Sprite (OBJ) tile address */
			PPU.OBJNameBase   =  (byte       & 3) << 14;
			PPU.OBJNameSelect = ((byte >> 3) & 3) << 13;
			PPU.OBJSizeSelect =  (byte >> 5) & 7;
			IPPU.OBJChanged = true;
			break;
		case 0x2105: /* Screen mode (0 - 7), background tile sizes and background 3 priority */
			PPU.BG[0].BGSize = !!(byte & BIT_AT(4));
			PPU.BG[1].BGSize = !!(byte & BIT_AT(5));
			PPU.BG[2].BGSize = !!(byte & BIT_AT(6));
			PPU.BG[3].BGSize = !!(byte & BIT_AT(7));
			PPU.BGMode = byte & 7;
			PPU.BG3Priority = ((byte & 0x0f) == 0x09); /* BJ: BG3Priority only takes effect if BGMode == 1 and the bit is set */

			if (PPU.BGMode == 5 || PPU.BGMode == 6 || PPU.BGMode == 7)
				IPPU.Interlace = !!(Memory->FillRAM[0x2133] & 1);
			else
				IPPU.Interlace = false;

			break;
		case 0x2106: /* Mosaic pixel size and enable */
			PPU.Mosaic = (byte >> 4) + 1;
			ASSIGN_BIT(PPU.BGMosaic, byte & BIT_AT(0), BIT_AT(0));
			ASSIGN_BIT(PPU.BGMosaic, byte & BIT_AT(1), BIT_AT(1));
			ASSIGN_BIT(PPU.BGMosaic, byte & BIT_AT(2), BIT_AT(2));
			ASSIGN_BIT(PPU.BGMosaic, byte & BIT_AT(3), BIT_AT(3));
			break;
		case 0x2107: /* BG1SC */
		case 0x2108: /* BG2SC */
		case 0x2109: /* BG3SC */
		case 0x210a: /* BG4SC */
			PPU.BG[reg - 0x2107].SCSize =  byte & 3;
			PPU.BG[reg - 0x2107].SCBase = (byte & 0x7c) << 8;
			break;
		case 0x210b: /* BG12NBA */
			PPU.BG[0].NameBaseS12 =  byte       & 7;
			PPU.BG[1].NameBaseS12 = (byte >> 4) & 7;
			break;
		case 0x210c: /* BG34NBA */
			PPU.BG[2].NameBaseS12 =  byte       & 7;
			PPU.BG[3].NameBaseS12 = (byte >> 4) & 7;
			break;
		case 0x211a: /* Mode 7 outside rotation area display mode and flipping */
			PPU.Mode7Repeat = byte >> 6;

			if (PPU.Mode7Repeat == 1)
				PPU.Mode7Repeat = 0;

			PPU.Mode7VFlip = !!(byte & 2);
			PPU.Mode7HFlip = !!(byte & 1);
			break;
		case 0x2122: /* CGDATA */
			for (uint8_t c = 0; c < IPPU.DeferredCGCount; c++)
			{
				uint8_t cgadd = IPPU.DeferredCGADD[c];
				uint16_t color = IPPU.DeferredCGDATA[c];
				PPU.CGDATA[cgadd] = color;
				IPPU.ScreenColors[cgadd] = (uint16_t) BUILD_PIXEL(
					IPPU.XB[ color        & 0x1f],
					IPPU.XB[(color >> 5)  & 0x1f],
					IPPU.XB[(color >> 10) & 0x1f]
				);
			}

			IPPU.ColorsChanged = true;
			IPPU.DeferredCGCount = 0;
			return;
		case 0x2123: /* Window 1 and 2 enable for backgrounds 1 and 2 */
			ASSIGN_BIT(PPU.ClipWindow1Enable, !!(byte & 0x02), BIT_AT(0));
			ASSIGN_BIT(PPU.ClipWindow1Enable, !!(byte & 0x20), BIT_AT(1));
			ASSIGN_BIT(PPU.ClipWindow2Enable, !!(byte & 0x08), BIT_AT(0));
			ASSIGN_BIT(PPU.ClipWindow2Enable, !!(byte & 0x80), BIT_AT(1));
			ASSIGN_BIT(PPU.ClipWindow1Inside,  !(byte & 0x01), BIT_AT(0));
			ASSIGN_BIT(PPU.ClipWindow1Inside,  !(byte & 0x10), BIT_AT(1));
			ASSIGN_BIT(PPU.ClipWindow2Inside,  !(byte & 0x04), BIT_AT(0));
			ASSIGN_BIT(PPU.ClipWindow2Inside,  !(byte & 0x40), BIT_AT(1));
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2124: /* Window 1 and 2 enable for backgrounds 3 and 4 */
			ASSIGN_BIT(PPU.ClipWindow1Enable, !!(byte & 0x02), BIT_AT(2));
			ASSIGN_BIT(PPU.ClipWindow1Enable, !!(byte & 0x20), BIT_AT(3));
			ASSIGN_BIT(PPU.ClipWindow2Enable, !!(byte & 0x08), BIT_AT(2));
			ASSIGN_BIT(PPU.ClipWindow2Enable, !!(byte & 0x80), BIT_AT(3));
			ASSIGN_BIT(PPU.ClipWindow1Inside,  !(byte & 0x01), BIT_AT(2));
			ASSIGN_BIT(PPU.ClipWindow1Inside,  !(byte & 0x10), BIT_AT(3));
			ASSIGN_BIT(PPU.ClipWindow2Inside,  !(byte & 0x04), BIT_AT(2));
			ASSIGN_BIT(PPU.ClipWindow2Inside,  !(byte & 0x40), BIT_AT(3));
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2125: /* Window 1 and 2 enable for objects and color window */
			ASSIGN_BIT(PPU.ClipWindow1Enable, !!(byte & 0x02), BIT_AT(4));
			ASSIGN_BIT(PPU.ClipWindow1Enable, !!(byte & 0x20), BIT_AT(5));
			ASSIGN_BIT(PPU.ClipWindow2Enable, !!(byte & 0x08), BIT_AT(4));
			ASSIGN_BIT(PPU.ClipWindow2Enable, !!(byte & 0x80), BIT_AT(5));
			ASSIGN_BIT(PPU.ClipWindow1Inside,  !(byte & 0x01), BIT_AT(4));
			ASSIGN_BIT(PPU.ClipWindow1Inside,  !(byte & 0x10), BIT_AT(5));
			ASSIGN_BIT(PPU.ClipWindow2Inside,  !(byte & 0x04), BIT_AT(4));
			ASSIGN_BIT(PPU.ClipWindow2Inside,  !(byte & 0x40), BIT_AT(5));
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2126: /* Window 1 left position */
			PPU.Window1Left = byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2127: /* Window 1 right position */
			PPU.Window1Right = byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2128: /* Window 2 left position */
			PPU.Window2Left = byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2129: /* Window 2 right position */
			PPU.Window2Right = byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x212a: /* Windows 1 & 2 overlap logic for backgrounds 1 - 4 */
			PPU.ClipWindowOverlapLogic[0] =  byte & 0x03;
			PPU.ClipWindowOverlapLogic[1] = (byte & 0x0c) >> 2;
			PPU.ClipWindowOverlapLogic[2] = (byte & 0x30) >> 4;
			PPU.ClipWindowOverlapLogic[3] = (byte & 0xc0) >> 6;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x212b: /* Windows 1 & 2 overlap logic for objects and color window */
			PPU.ClipWindowOverlapLogic[4] =  byte & 0x03;
			PPU.ClipWindowOverlapLogic[5] = (byte & 0x0c) >> 2;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x212c: /* Main screen designation (backgrounds 1 - 4 and objects) */
		case 0x212d: /* Sub-screen designation (backgrounds 1 - 4 and objects) */
		case 0x212e: /* Window mask designation for main screen ? */
		case 0x212f: /* Window mask designation for sub-screen ? */
		case 0x2130: /* Fixed color addition or screen addition */
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2131: /* Color addition or subtraction select */
			break;
		case 0x2132: /* COLDATA */
			PPU.FixedColorRed = IPPU.DeferredFixedColor & 0x1f;
			PPU.FixedColorGreen = (IPPU.DeferredFixedColor >> 5) & 0x1f;
			PPU.FixedColorBlue = (IPPU.DeferredFixedColor >> 10) & 0x1f;
			IPPU.DeferredFixedColor = 0;
			return;
		case 0x2133: /* Screen settings */
			if ((Memory->FillRAM[reg] ^ byte) & 8)
				GFX.Pseudo = byte & 8;

			if (byte & 0x04)
				PPU.ScreenHeight = SNES_HEIGHT_EXTENDED;
			else
				PPU.ScreenHeight = SNES_HEIGHT;

			if (IPPU.DoubleHeightPixels)
				IPPU.RenderedScreenHeight = PPU.ScreenHeight << 1;
			else
				IPPU.RenderedScreenHeight = PPU.ScreenHeight;

			if (!((Memory->FillRAM[reg] ^ byte) & 3))
				break;

			if ((Memory->FillRAM[reg] ^ byte) & 2)
				IPPU.OBJChanged = true;

			if (PPU.BGMode == 5 || PPU.BGMode == 6)
				IPPU.Interlace = byte & 1;

			break;
		default:
			return;
	}

	Memory->FillRAM[reg] = byte;
}

static inline void DeferReg(uint16_t reg, uint8_t byte)
{
	uint8_t index = DeferredPPURegIndex(reg);
	IPPU.DeferredRegisterWrite[index] = byte;
	IPPU.DeferredRegisterDirty |= BIT_AT(index);
}

void SetPPU(uint8_t Byte, uint16_t Address)
{
	if (CPUExtra.InDMAorHDMA)
	{
		if (CPUExtra.CurrentDMAorHDMAChannel >= 0 && DMA[CPUExtra.CurrentDMAorHDMAChannel].ReverseTransfer)
			return;

		if (Address > 0x21ff) /* Take care of DMA wrapping */
			Address = 0x2100 | (Address & 0xff);
	}

	if (Settings.MSU && (Address & 0xfff8) == 0x2000)
	{
		MSU1SetByte(Byte, Address);
		Memory->FillRAM[Address] = Byte;
		return;
	}

	if ((Address & 0xffc0) == 0x2140) /* APUIO{0,1,2,3} */
	{
		APUWritePort(Address & 3, Byte);
		Memory->FillRAM[Address] = Byte;
		return;
	}

	if (Address >= 0x2188)
	{
		switch (Settings.Chip)
		{
			case GSU:
				if (Address < 0x3000 || Address > 0x32ff)
					break;

				FXSet(Byte, Address);
				return;
			case SA_1:
				if (Address < 0x2200)
					break;

				SA1Set(Byte, Address);
				return;
			case BS:
			case BSFW:
				if (Address > 0x219f)
					break;

				SetBSXPPU(Byte, Address);
				break;
			case S_RTC:
				if (Address != 0x2801)
					break;

				SetSRTC(Byte, Address);
				break;
			default:
				break;
		}

		Memory->FillRAM[Address] = Byte;
		return;
	}

	switch (Address)
	{
		case 0x2101: /* Sprite (OBJ) tile address */
		case 0x2105: /* Screen mode (0 - 7), background tile sizes and background 3 priority */
		case 0x2106: /* Mosaic pixel size and enable */
		case 0x2107: /* BG1SC */
		case 0x2108: /* BG2SC */
		case 0x2109: /* BG3SC */
		case 0x210a: /* BG4SC */
		case 0x210b: /* BG12NBA */
		case 0x210c: /* BG34NBA */
		case 0x211a: /* Mode 7 outside rotation area display mode and flipping */
		case 0x2123: /* Window 1 and 2 enable for backgrounds 1 and 2 */
		case 0x2124: /* Window 1 and 2 enable for backgrounds 3 and 4 */
		case 0x2125: /* Window 1 and 2 enable for objects and color window */
		case 0x2126: /* Window 1 left position */
		case 0x2127: /* Window 1 right position */
		case 0x2128: /* Window 2 left position */
		case 0x2129: /* Window 2 right position */
		case 0x212a: /* Windows 1 & 2 overlap logic for backgrounds 1 - 4 */
		case 0x212b: /* Windows 1 & 2 overlap logic for objects and color window */
		case 0x212c: /* Main screen designation (backgrounds 1 - 4 and objects) */
		case 0x212d: /* Sub-screen designation (backgrounds 1 - 4 and objects) */
		case 0x212e: /* Window mask designation for main screen ? */
		case 0x212f: /* Window mask designation for sub-screen ? */
		case 0x2130: /* Fixed color addition or screen addition */
		case 0x2131: /* Color addition or subtraction select */
		case 0x2133: /* Screen settings */
			DeferReg(Address, Byte);
			return;
		case 0x2100: /* Brightness and screen blank bit */
			if (Byte == Memory->FillRAM[Address])
				break;

			FlushRedraw();

			if (PPU.Brightness != (Byte & 0xf))
			{
				IPPU.ColorsChanged = true;
				IPPU.DirectColorMapsNeedRebuild = true;
				PPU.Brightness = Byte & 0xf;
				FixColorBrightness();
			}

			if ((Memory->FillRAM[Address] & 0x80) != (Byte & 0x80))
			{
				IPPU.ColorsChanged = true;
				PPU.ForcedBlanking = !!(Byte & BIT_AT(7));
			}

			break;
		case 0x2102: /* Sprite write address (low) */
			PPU.OAMAddr = ((Memory->FillRAM[0x2103] & 1) << 8) | Byte;
			PPU.OAMFlip = 0;
			PPU.SavedOAMAddr = PPU.OAMAddr;

			if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
			{
				PPU.FirstSprite = (PPU.OAMAddr & 0xFE) >> 1;
				IPPU.OBJChanged = true;
			}

			break;
		case 0x2103: /* Sprite register write address (high), sprite priority rotation bit. */
			PPU.OAMAddr = ((Byte & 1) << 8) | Memory->FillRAM[0x2102];
			PPU.OAMPriorityRotation = (Byte & 0x80) ? 1 : 0;

			if (PPU.OAMPriorityRotation)
			{
				if (PPU.FirstSprite != (PPU.OAMAddr >> 1))
				{
					PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
					IPPU.OBJChanged = true;
				}
			}
			else
			{
				if (PPU.FirstSprite != 0)
				{
					PPU.FirstSprite = 0;
					IPPU.OBJChanged = true;
				}
			}

			PPU.OAMFlip = 0;
			PPU.SavedOAMAddr = PPU.OAMAddr;
			break;
		case 0x2104: /* Sprite register write */
			Register2104(Byte);
			break;
		case 0x210d: // BG1HOFS, M7HOFS
			PPU.BG[0].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[0].HOffset >> 8) & 7);
			PPU.BGnxOFSbyte = Byte;
			PPU.M7byte = Byte;
			break;
		case 0x210e: // BG1VOFS, M7VOFS
			PPU.BG[0].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.BGnxOFSbyte = Byte;
			PPU.M7byte = Byte;
			break;
		case 0x210f: // BG2HOFS
			PPU.BG[1].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[1].HOffset >> 8) & 7);
			PPU.BGnxOFSbyte = Byte;
			break;
		case 0x2110: // BG2VOFS
			PPU.BG[1].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.BGnxOFSbyte = Byte;
			break;
		case 0x2111: // BG3HOFS
			PPU.BG[2].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[2].HOffset >> 8) & 7);
			PPU.BGnxOFSbyte = Byte;
			break;
		case 0x2112: // BG3VOFS
			PPU.BG[2].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.BGnxOFSbyte = Byte;
			break;
		case 0x2113: // BG4HOFS
			PPU.BG[3].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[3].HOffset >> 8) & 7);
			PPU.BGnxOFSbyte = Byte;
			break;
		case 0x2114: // BG4VOFS
			PPU.BG[3].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.BGnxOFSbyte = Byte;
			break;
		case 0x2115: /* VRAM byte/word access flag and increment */
			PPU.VMA.High = !!(Byte & 0x80);

			switch (Byte & 3)
			{
				case 0:
					PPU.VMA.Increment = 1;
					break;
				case 1:
					PPU.VMA.Increment = 32;
					break;
				case 2:
				case 3:
					PPU.VMA.Increment = 128;
					break;
			}

			if (Byte & 0x0c)
			{
				uint8_t i = (Byte & 0x0c) >> 2;

				switch (i)
				{
					case 0:
						PPU.VMA.Shift = 0;
						PPU.VMA.FullGraphicCount = 0;
						PPU.VMA.Mask1 = ~0;
						break;
					default:
						PPU.VMA.Shift = 4 | i;
						PPU.VMA.FullGraphicCount = 16 << i;
						PPU.VMA.Mask1 = (128 << i) - 1;
						break;
				}
			}
			else
				PPU.VMA.FullGraphicCount = 0;

			break;
		case 0x2116: /* VRAM read/write address (low) */
			PPU.VMA.Address &= 0xff00;
			PPU.VMA.Address |= Byte;
			IPPU.FirstVRAMRead = true;
			break;
		case 0x2117: /* VRAM read/write address (high) */
			PPU.VMA.Address &= 0x00ff;
			PPU.VMA.Address |= Byte << 8;
			IPPU.FirstVRAMRead = true;
			break;
		case 0x2118: /* VRAM write data (low) */
			IPPU.FirstVRAMRead = true;
			Register2118(Byte);
			break;
		case 0x2119: /* VRAM write data (high) */
			IPPU.FirstVRAMRead = true;
			Register2119(Byte);
			break;
		case 0x211b: /* Mode 7 matrix A (low & high) */
			PPU.MatrixA = PPU.M7byte | (Byte << 8);
			PPU.Need16x8Multiply = true;
			PPU.M7byte = Byte;
			break;
		case 0x211c: /* Mode 7 matrix B (low & high) */
			PPU.MatrixB = PPU.M7byte | (Byte << 8);
			PPU.Need16x8Multiply = true;
			PPU.M7byte = Byte;
			break;
		case 0x211d: /* Mode 7 matrix C (low & high) */
			PPU.MatrixC = PPU.M7byte | (Byte << 8);
			PPU.M7byte = Byte;
			break;
		case 0x211e: /* Mode 7 matrix D (low & high) */
			PPU.MatrixD = PPU.M7byte | (Byte << 8);
			PPU.M7byte = Byte;
			break;
		case 0x211f: /* Mode 7 centre of rotation X (low & high) */
			PPU.CenterX = PPU.M7byte | (Byte << 8);
			PPU.M7byte = Byte;
			break;
		case 0x2120: /* Mode 7 centre of rotation Y (low & high) */
			PPU.CenterY = PPU.M7byte | (Byte << 8);
			PPU.M7byte = Byte;
			break;
		case 0x2121: /* CG-RAM address */
			PPU.CGFLIP = false;
			PPU.CGFLIPRead = false;
			PPU.CGADD = Byte;
			break;
		case 0x2122: /* CGDATA */
			Register2122(Byte);
			break;
		case 0x2132: /* COLDATA */
		{
			uint16_t pending = (IPPU.DeferredRegisterDirty & BIT_AT(0x32))
				? IPPU.DeferredFixedColor
				: (PPU.FixedColorRed | (PPU.FixedColorGreen << 5) | (PPU.FixedColorBlue << 10));
			uint8_t val = Byte & 0x1f;

			if (Byte & 0x80)
				pending = (pending & ~(0x1f << 10)) | (val << 10);

			if (Byte & 0x40)
				pending = (pending & ~(0x1f << 5)) | (val << 5);

			if (Byte & 0x20)
				pending = (pending & ~0x1f) | val;

			if (pending != (PPU.FixedColorRed | (PPU.FixedColorGreen << 5) | (PPU.FixedColorBlue << 10)))
			{
				IPPU.DeferredFixedColor = pending;
				IPPU.DeferredRegisterDirty |= BIT_AT(0x32);
			}
			else
				IPPU.DeferredRegisterDirty &= ~BIT_AT(0x32);

			break;
		}
		case 0x2134: /* MPYL */
		case 0x2135: /* MPYM */
		case 0x2136: /* Matrix 16bit x 8bit multiply result (read-only) */
		case 0x2137: /* Software latch for horizontal and vertical timers (read-only) */
		case 0x2138: /* OAM read data (read-only) */
		case 0x2139: /* VMDATALREAD */
		case 0x213a: /* VRAM read data (read-only) */
		case 0x213b: /* CG-RAM read data (read-only) */
		case 0x213c: /* OPHCT */
		case 0x213d: /* Horizontal and vertical (low/high) read counter (read-only) */
		case 0x213e: /* PPU status (time over and range over) */
		case 0x213f: /* NTSC/PAL select and field (read-only) */
			return;
		case 0x2180: // WMDATA
			if (CPUExtra.InWRAMDMAorHDMA)
				break;

			Register2180(Byte);
			break;
		case 0x2181: // WMADDL
			if (CPUExtra.InWRAMDMAorHDMA)
				break;

			PPU.WRAM &= 0x1ff00;
			PPU.WRAM |= Byte;
			break;
		case 0x2182: // WMADDM
			if (CPUExtra.InWRAMDMAorHDMA)
				break;

			PPU.WRAM &= 0x100ff;
			PPU.WRAM |= Byte << 8;
			break;
		case 0x2183: // WMADDH
			if (CPUExtra.InWRAMDMAorHDMA)
				break;

			PPU.WRAM &= 0x0ffff;
			PPU.WRAM |= Byte << 16;
			PPU.WRAM &= 0x1ffff;
			break;
	}

	Memory->FillRAM[Address] = Byte;
}

uint8_t GetPPU(uint16_t Address)
{
	uint8_t byte;

	if (Settings.MSU && (Address & 0xfff8) == 0x2000)
		return MSU1GetByte(Address);

	if (Address < 0x2100) /* not a real PPU reg */
		return PPU.OpenBus1;  /* treat as unmapped memory returning last byte on the bus */

	if (CPUExtra.InDMAorHDMA)
	{
		if (CPUExtra.CurrentDMAorHDMAChannel >= 0 && !DMA[CPUExtra.CurrentDMAorHDMAChannel].ReverseTransfer)
			return CPU.OpenBus;

		if (Address > 0x21ff) /* Take care of DMA wrapping */
			Address = 0x2100 | (Address & 0xff);
	}

	if ((Address & 0xffc0) == 0x2140) /* APUIO{0,1,2,3} */
		return APUReadPort(Address & 3);

	if (Address >= 0x2188)
	{
		switch (Settings.Chip)
		{
			case GSU:
				if (Address < 0x3000 || Address > 0x32ff)
					break;

				return FXGet(Address);
			case SA_1:
				if (Address < 0x2200)
					break;

				return SA1Get(Address);
			case BS:
			case BSFW:
				if (Address > 0x219f)
					break;

				return GetBSXPPU(Address);
			case S_RTC:
				if (Address != 0x2800)
					break;

				return GetSRTC(Address);
			default:
				break;
		}

		return CPU.OpenBus;
	}

	switch (Address)
	{
		case 0x2104: /* OAMDATA */
		case 0x2105: /* BGMODE */
		case 0x2106: /* MOSAIC */
		case 0x2108: /* BG2SC */
		case 0x2109: /* BG3SC */
		case 0x210a: /* BG4SC */
		case 0x2114: /* BG4VOFS */
		case 0x2115: /* VMAIN */
		case 0x2116: /* VMADDL */
		case 0x2118: /* VMDATAL */
		case 0x2119: /* VMDATAH */
		case 0x211a: /* M7SEL */
		case 0x2124: /* W34SEL */
		case 0x2125: /* WOBJSEL */
		case 0x2126: /* WH0 */
		case 0x2128: /* WH2 */
		case 0x2129: /* WH3 */
		case 0x212a: /* WBGLOG */
			return PPU.OpenBus1;
		case 0x2134: /* MPYL */
		case 0x2135: /* MPYM */
		case 0x2136: /* MPYH */
			if (PPU.Need16x8Multiply)
			{
				int32_t r = (int32_t) PPU.MatrixA * (int32_t) (PPU.MatrixB >> 8);
				Write24u(Memory->FillRAM + 0x2134, r);
				PPU.Need16x8Multiply = false;
			}

			PPU.OpenBus1 = Memory->FillRAM[Address];
			return PPU.OpenBus1;
		case 0x2137: /* SLHV */
			LatchCounters(0);
			return CPU.OpenBus;
		case 0x2138: /* Read OAM (sprite) control data */
			if (PPU.OAMAddr & 0x100)
			{
				if (PPU.OAMFlip & 1)
				{
					byte = PPU.OAMData[((PPU.OAMAddr & 0x10f) << 1) + 1];
					PPU.OAMAddr = (PPU.OAMAddr + 1) & 0x1ff;

					if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
					{
						PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
						IPPU.OBJChanged = true;
					}
				}
				else
					byte = PPU.OAMData[(PPU.OAMAddr & 0x10f) << 1];
			}
			else if (PPU.OAMFlip & 1)
			{
				byte = PPU.OAMData[(PPU.OAMAddr << 1) + 1];
				++PPU.OAMAddr;

				if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
				{
					PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
					IPPU.OBJChanged = true;
				}
			}
			else
				byte = PPU.OAMData[PPU.OAMAddr << 1];

			PPU.OAMFlip ^= 1;

			if (!BlankCheck())
				byte = PPU.OAMData[0x218];

			PPU.OpenBus1 = byte;
			return PPU.OpenBus1;
		case 0x2139: /* Read VRAM low byte */
			if (IPPU.FirstVRAMRead)
			{
				byte = Memory->VRAM[(PPU.VMA.Address << 1) & 0xffff];
			}
			else if (PPU.VMA.FullGraphicCount)
			{
				uint32_t addr = PPU.VMA.Address - 1;
				uint32_t rem = addr & PPU.VMA.Mask1;
				uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
				byte = Memory->VRAM[((address << 1) - 2) & 0xffff];
			}
			else
				byte = Memory->VRAM[((PPU.VMA.Address << 1) - 2) & 0xffff];

			if (!PPU.VMA.High)
			{
				PPU.VMA.Address += PPU.VMA.Increment;
				IPPU.FirstVRAMRead = false;
			}

			if (Settings.BlockInvalidVRAMAccess && !BlankCheck())
				byte = 0x00;

			PPU.OpenBus1 = byte;
			return PPU.OpenBus1;
		case 0x213a: /* Read VRAM high byte */
			if (IPPU.FirstVRAMRead)
			{
				byte = Memory->VRAM[((PPU.VMA.Address << 1) + 1) & 0xffff];
			}
			else if (PPU.VMA.FullGraphicCount)
			{
				uint32_t addr = PPU.VMA.Address - 1;
				uint32_t rem = addr & PPU.VMA.Mask1;
				uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
				byte = Memory->VRAM[((address << 1) - 1) & 0xffff];
			}
			else
				byte = Memory->VRAM[((PPU.VMA.Address << 1) - 1) & 0xffff];

			if (PPU.VMA.High)
			{
				PPU.VMA.Address += PPU.VMA.Increment;
				IPPU.FirstVRAMRead = false;
			}

			if (Settings.BlockInvalidVRAMAccess && !BlankCheck())
				byte = 0x00;

			PPU.OpenBus1 = byte;
			return PPU.OpenBus1;
		case 0x213b: /* Read palette data */
			if (IPPU.DeferredRegisterDirty & BIT_AT(0x22))
				ApplyDeferredRegs();

			if (PPU.CGFLIPRead)
				byte = (PPU.OpenBus2 & 0x80) | ((PPU.CGDATA[PPU.CGADD++] >> 8) & 0x7f);
			else
				byte = PPU.CGDATA[PPU.CGADD] & 0xff;

			PPU.CGFLIPRead = !PPU.CGFLIPRead;
			PPU.OpenBus2 = byte;
			return PPU.OpenBus2;
		case 0x213c: /* Horizontal counter value 0-339 */
			TryGunLatch(false);

			if (PPU.HBeamFlip)
				byte = (PPU.OpenBus2 & 0xfe) | ((PPU.HBeamPosLatched >> 8) & 0x01);
			else
				byte = (uint8_t) PPU.HBeamPosLatched;

			PPU.HBeamFlip = !PPU.HBeamFlip;
			PPU.OpenBus2 = byte;
			return PPU.OpenBus2;
		case 0x213d: /* Vertical counter value 0-262 */
			TryGunLatch(false);

			if (PPU.VBeamFlip)
				byte = (PPU.OpenBus2 & 0xfe) | ((PPU.VBeamPosLatched >> 8) & 0x01);
			else
				byte = (uint8_t) PPU.VBeamPosLatched;

			PPU.VBeamFlip = !PPU.VBeamFlip;
			PPU.OpenBus2 = byte;
			return PPU.OpenBus2;
		case 0x213e: /* PPU time and range over flags */
			FlushRedraw();
			PPU.OpenBus1 = (PPU.OpenBus1 & 0x10) | PPU.RangeTimeOver | PPU1_VER;
			return PPU.OpenBus1;
		case 0x213f: /* NTSC/PAL and which field flags */
			TryGunLatch(false);
			PPU.VBeamFlip = PPU.HBeamFlip = 0;
			byte = (PPU.OpenBus2 & 0x20) | (Memory->FillRAM[0x213f] & 0xc0) | (Settings.PAL ? 0x10 : 0) | PPU2_VER;
			Memory->FillRAM[0x213f] &= ~0x40;
			PPU.OpenBus2 = byte;
			return PPU.OpenBus2;
		case 0x2180: /* WMDATA */
			if (CPUExtra.InWRAMDMAorHDMA)
				return CPU.OpenBus;

			byte = Memory->RAM[PPU.WRAM++];
			PPU.WRAM &= 0x1ffff;
			return byte;
		default:
			return CPU.OpenBus;
	}
}

void ApplyDeferredRegs(void)
{
	if (IPPU.DeferredRegisterDirty == 0)
		return;

	FlushRedraw();

	while (IPPU.DeferredRegisterDirty)
	{
		uint8_t i = FindLowestSetBit(IPPU.DeferredRegisterDirty);
		HandleReg(DeferredPPURegAddress(i), IPPU.DeferredRegisterWrite[i]);
		IPPU.DeferredRegisterDirty &= ~BIT_AT(i);
	}
}
