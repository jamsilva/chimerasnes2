#include "chisnes.h"
#include "ppu.h"
#include "cpuexec.h"
#include "memmap.h"
#include "dma.h"
#include "apu.h" //uosnes
#include "fxemu.h"
#include "sdd1.h"
#include "srtc.h"
#include "controls.h"
#include "bsx.h"
#include "spc7110.h"
#include "display.h"
#include "utils/base.h"

#include "new/config.h"
#include "new/sa1.h"

extern uint8_t* HDMAMemPointers[8];

void LatchCounters(bool8 force)
{
	if (force || (Memory->FillRAM[0x4213] & 0x80))
	{
		PPU.HVBeamCounterLatched = 1;
		PPU.VBeamPosLatched = (uint16_t) CPUExtra.VCounter;

		// From byuu:
		// All dots are 4 cycles long, except dots 322 and 326. dots 322 and 326 are 6 cycles long.
		// This holds true for all scanlines except scanline 240 on non-interlace odd frames.
		// The reason for this is because this scanline is only 1360 cycles long,
		// instead of 1364 like all other scanlines.
		// This makes the effective range of hscan_pos 0-339 at all times.
		int32_t hc = CPUExtra.Cycles;

		if (Timings.HMax == SNES_CYCLES_PER_SCANLINE) // 1364
		{
			if (hc >= 1308)
				hc -= ONE_DOT_CYCLE;
			else if (hc >= 1292)
				hc -= ONE_DOT_CYCLE / 2;
		}

		PPU.HBeamPosLatched = (uint16_t) (hc / ONE_DOT_CYCLE);
		Memory->FillRAM[0x213f] |= 0x40;
	}

	if (CPUExtra.VCounter > PPU.GunVLatch || (CPUExtra.VCounter == PPU.GunVLatch && CPUExtra.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
		PPU.GunVLatch = 1000;
}

void TryGunLatch(bool8 force)
{
	if (CPUExtra.VCounter > PPU.GunVLatch || (CPUExtra.VCounter == PPU.GunVLatch && CPUExtra.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
	{
		if (force || (Memory->FillRAM[0x4213] & 0x80))
		{
			PPU.HVBeamCounterLatched = 1;
			PPU.VBeamPosLatched = (uint16_t) PPU.GunVLatch;
			PPU.HBeamPosLatched = (uint16_t) PPU.GunHLatch;
			Memory->FillRAM[0x213f] |= 0x40;
		}

		PPU.GunVLatch = 1000;
	}
}

void CheckMissingHTimerPosition(int32_t hc)
{
	if (!PPU.HTimerEnabled || PPU.HTimerPosition != hc)
		return;

	if (!PPU.VTimerEnabled)
		SetIRQSource(PPU_IRQ_SOURCE);
	else if (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

void CheckMissingHTimerHalt(int32_t hc_from, int32_t range)
{
	if (!PPU.HTimerEnabled || PPU.HTimerPosition < hc_from || PPU.HTimerPosition >= (hc_from + range))
		return;

	if (!PPU.VTimerEnabled || CPUExtra.VCounter == PPU.VTimerPosition)
		CPUExtra.IRQPending = 1;
}

void CheckMissingHTimerRange(int32_t hc_from, int32_t range)
{
	if (!PPU.HTimerEnabled || PPU.HTimerPosition < hc_from || PPU.HTimerPosition >= (hc_from + range))
		return;

	if (!PPU.VTimerEnabled || CPUExtra.VCounter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

static inline void DeleteHTimerEvent()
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

void UpdateHVTimerPosition()
{
	// IRQ_read
	PPU.HTimerPosition = PPU.IRQHBeamPos * ONE_DOT_CYCLE;

	if (Timings.HMax == SNES_CYCLES_PER_SCANLINE) // 1364
	{
		if (PPU.IRQHBeamPos > 322)
			PPU.HTimerPosition += (ONE_DOT_CYCLE / 2);
		if (PPU.IRQHBeamPos > 326)
			PPU.HTimerPosition += (ONE_DOT_CYCLE / 2);
	}

	PPU.VTimerPosition = PPU.IRQVBeamPos;

	if (!PPU.HTimerEnabled)
	{
		DeleteHTimerEvent();

		if (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition && CPUExtra.Cycles < (Timings.HMax - ONE_DOT_CYCLE * 3))
			SetIRQSource(PPU_IRQ_SOURCE);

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

	switch (CPUExtra.WhichEvent)
	{
		case HC_HDMA_START_EVENT:
			CPUExtra.WhichEvent = HC_IRQ_1_3_EVENT;
			break;
		case HC_HCOUNTER_MAX_EVENT:
			CPUExtra.WhichEvent = HC_IRQ_3_5_EVENT;
			break;
		case HC_HDMA_INIT_EVENT:
			CPUExtra.WhichEvent = HC_IRQ_5_7_EVENT;
			break;
		case HC_RENDER_EVENT:
			CPUExtra.WhichEvent = HC_IRQ_7_9_EVENT;
			break;
		case HC_WRAM_REFRESH_EVENT:
			CPUExtra.WhichEvent = HC_IRQ_9_A_EVENT;
			break;
		case HC_HBLANK_START_EVENT:
			CPUExtra.WhichEvent = HC_IRQ_A_1_EVENT;
			break;
	}
}

void FixColourBrightness()
{
	int32_t i;
	IPPU.XB = mul_brightness[PPU.Brightness];

	for (i = 0; i < 256; i++)
	{
		IPPU.Red[i] = IPPU.XB[PPU.CGDATA[i] & 0x1f];
		IPPU.Green[i] = IPPU.XB[(PPU.CGDATA[i] >> 5) & 0x1f];
		IPPU.Blue[i] = IPPU.XB[(PPU.CGDATA[i] >> 10) & 0x1f];
		IPPU.ScreenColors[i] = BUILD_PIXEL(IPPU.Red[i], IPPU.Green[i], IPPU.Blue[i]);
	}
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

	if ((Address & 0xffc0) == 0x2140) /* APUIO{0,1,2,3} */
	{
		CPUExtra.SSMPSync = true;
		APUMainLoop(); /* write_port will run the APU until given clock before writing value */
		CPUExtra.SSMPSync = false;
		IAPU.RAM[0xf4 + (Address & 3)] = Byte;
		Memory->FillRAM[Address] = Byte;
		return;
	}

	if (Address > 0x2183)
	{
		if (Settings.Chip == GSU && Address >= 0x3000 && Address <= 0x32ff)
		{
			SetSuperFX(Byte, Address);
			return;
		}
		else if (Settings.Chip == SA_1 && Address >= 0x2200 && Address <= 0x23ff)
		{
			SA1Set(Byte, Address);
			return;
		}
		else if ((Settings.Chip & BS) == BS && Address >= 0x2188 && Address <= 0x219f)
			SetBSXPPU(Byte, Address);
		else if (Settings.Chip == S_RTC && Address == 0x2801)
			SetSRTC(Byte, Address);

		Memory->FillRAM[Address] = Byte;
		return;
	}

	switch (Address)
	{
		case 0x2100: /* Brightness and screen blank bit */
			if (Byte != Memory->FillRAM[0x2100])
			{
				FlushRedraw();

				if (PPU.Brightness != (Byte & 0xf))
				{
					IPPU.ColorsChanged = true;
					IPPU.DirectColourMapsNeedRebuild = true;
					PPU.Brightness = Byte & 0xf;
					FixColourBrightness();

					if (PPU.Brightness > IPPU.MaxBrightness)
						IPPU.MaxBrightness = PPU.Brightness;
				}

				if ((Memory->FillRAM[0x2100] & 0x80) != (Byte & 0x80))
				{
					IPPU.ColorsChanged = true;
					PPU.ForcedBlanking = (Byte >> 7) & 1;
				}
			}

			if (!(Memory->FillRAM[0x2100] & 0x80) || CPUExtra.VCounter != PPU.ScreenHeight + FIRST_VISIBLE_LINE)
				break;

			uint8_t tmp = 0;
			PPU.OAMAddr = PPU.SavedOAMAddr;

			if (PPU.OAMPriorityRotation)
				tmp = (PPU.OAMAddr & 0xfe) >> 1;

			if ((PPU.OAMFlip & 1) || PPU.FirstSprite != tmp)
			{
				PPU.FirstSprite = tmp;
				IPPU.OBJChanged = true;
			}

			PPU.OAMFlip = 0;
			break;
		case 0x2101: /* Sprite (OBJ) tile address */
			if (Byte == Memory->FillRAM[0x2101])
				break;

			FlushRedraw();
			PPU.OBJNameBase = (Byte & 3) << 14;
			PPU.OBJNameSelect = ((Byte >> 3) & 3) << 13;
			PPU.OBJSizeSelect = (Byte >> 5) & 7;
			IPPU.OBJChanged = true;
			break;
		case 0x2102: /* Sprite write address (low) */
			PPU.OAMAddr = ((Memory->FillRAM[0x2103] & 1) << 8) | Byte;
			PPU.OAMFlip = 2;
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
		case 0x2105: /* Screen mode (0 - 7), background tile sizes and background 3 priority */
			if (Byte == Memory->FillRAM[0x2105])
				break;

			FlushRedraw();
			PPU.BG[0].BGSize = !!((Byte >> 4) & 1);
			PPU.BG[1].BGSize = !!((Byte >> 5) & 1);
			PPU.BG[2].BGSize = !!((Byte >> 6) & 1);
			PPU.BG[3].BGSize = !!((Byte >> 7) & 1);
			PPU.BGMode = Byte & 7;
			PPU.BG3Priority = !!((Byte & 0x0f) == 0x09); /* BJ: BG3Priority only takes effect if BGMode == 1 and the bit is set */

			if (PPU.BGMode == 5 || PPU.BGMode == 6 || PPU.BGMode == 7)
				IPPU.Interlace = !!(Memory->FillRAM[0x2133] & 1);
			else
				IPPU.Interlace = false;

			break;
		case 0x2106: /* Mosaic pixel size and enable */
			if (Byte == Memory->FillRAM[0x2106])
				break;

			FlushRedraw();
			PPU.MosaicStart = CPUExtra.VCounter;

			if (PPU.MosaicStart > PPU.ScreenHeight)
				PPU.MosaicStart = 0;

			PPU.Mosaic = (Byte >> 4) + 1;
			SET_VALUE_OF_BIT_AT(PPU.BGMosaic, 0, Byte & 1);
			SET_VALUE_OF_BIT_AT(PPU.BGMosaic, 1, Byte & 2);
			SET_VALUE_OF_BIT_AT(PPU.BGMosaic, 2, Byte & 4);
			SET_VALUE_OF_BIT_AT(PPU.BGMosaic, 3, Byte & 8);
			break;
		case 0x2107: /* BG1SC */
		case 0x2108: /* BG2SC */
		case 0x2109: /* BG3SC */
		case 0x210a: /* BG4SC */
			if (Byte == Memory->FillRAM[Address])
				break;

			FlushRedraw();
			PPU.BG[Address - 0x2107].SCSize = Byte & 3;
			PPU.BG[Address - 0x2107].SCBase = (Byte & 0x7c) << 8;
			break;
		case 0x210b: /* BG12NBA */
			if (Byte == Memory->FillRAM[0x210b])
				break;

			FlushRedraw();
			PPU.BG[0].NameBase = (Byte & 7);
			PPU.BG[1].NameBase = ((Byte >> 4) & 7);
			break;
		case 0x210c: /* BG34NBA */
			if (Byte == Memory->FillRAM[0x210c])
				break;

			FlushRedraw();
			PPU.BG[2].NameBase = (Byte & 7);
			PPU.BG[3].NameBase = ((Byte >> 4) & 7);
			break;
		case 0x210d: // BG1HOFS, M7HOFS
			PPU.BG[0].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[0].HOffset >> 8) & 7);
			PPU.M7HOFS = (Byte << 8) | PPU.M7byte;
			PPU.BGnxOFSbyte = Byte;
			PPU.M7byte = Byte;
			break;
		case 0x210e: // BG1VOFS, M7VOFS
			PPU.BG[0].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.M7VOFS = (Byte << 8) | PPU.M7byte;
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
				static uint16_t Shift[4] = {0, 5, 6, 7};
				static uint16_t IncCount[4] = {0, 32, 64, 128};
				uint8_t i = (Byte & 0x0c) >> 2;
				PPU.VMA.FullGraphicCount = IncCount[i];
				PPU.VMA.Mask1 = IncCount[i] * 8 - 1;
				PPU.VMA.Shift = Shift[i];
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
		case 0x211a: /* Mode 7 outside rotation area display mode and flipping */
			if (Byte == Memory->FillRAM[0x211a])
				break;

			FlushRedraw();
			PPU.Mode7Repeat = Byte >> 6;

			if (PPU.Mode7Repeat == 1)
				PPU.Mode7Repeat = 0;

			PPU.Mode7VFlip = !!(Byte & 2);
			PPU.Mode7HFlip = !!(Byte & 1);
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
			PPU.CentreX = PPU.M7byte | (Byte << 8);
			PPU.M7byte = Byte;
			break;
		case 0x2120: /* Mode 7 centre of rotation Y (low & high) */
			PPU.CentreY = PPU.M7byte | (Byte << 8);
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
		case 0x2123: /* Window 1 and 2 enable for backgrounds 1 and 2 */
			if (Byte == Memory->FillRAM[0x2123])
				break;

			FlushRedraw();
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 0, !!(Byte & 0x02));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 1, !!(Byte & 0x20));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 0, !!(Byte & 0x08));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 1, !!(Byte & 0x80));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 0,  !(Byte & 0x01));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 1,  !(Byte & 0x10));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 0,  !(Byte & 0x04));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 1,  !(Byte & 0x40));
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2124: /* Window 1 and 2 enable for backgrounds 3 and 4 */
			if (Byte == Memory->FillRAM[0x2124])
				break;

			FlushRedraw();
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 2, !!(Byte & 0x02));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 3, !!(Byte & 0x20));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 2, !!(Byte & 0x08));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 3, !!(Byte & 0x80));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 2,  !(Byte & 0x01));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 3,  !(Byte & 0x10));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 2,  !(Byte & 0x04));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 3,  !(Byte & 0x40));
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2125: /* Window 1 and 2 enable for objects and colour window */
			if (Byte == Memory->FillRAM[0x2125])
				break;

			FlushRedraw();
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 4, !!(Byte & 0x02));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 5, !!(Byte & 0x20));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 4, !!(Byte & 0x08));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 5, !!(Byte & 0x80));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 4,  !(Byte & 0x01));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 5,  !(Byte & 0x10));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 4,  !(Byte & 0x04));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 5,  !(Byte & 0x40));
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2126: /* Window 1 left position */
			if (Byte == Memory->FillRAM[0x2126])
				break;

			FlushRedraw();
			PPU.Window1Left = Byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2127: /* Window 1 right position */
			if (Byte == Memory->FillRAM[0x2127])
				break;

			FlushRedraw();
			PPU.Window1Right = Byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2128: /* Window 2 left position */
			if (Byte == Memory->FillRAM[0x2128])
				break;

			FlushRedraw();
			PPU.Window2Left = Byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2129: /* Window 2 right position */
			if (Byte == Memory->FillRAM[0x2129])
				break;

			FlushRedraw();
			PPU.Window2Right = Byte;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x212a: /* Windows 1 & 2 overlap logic for backgrounds 1 - 4 */
			if (Byte == Memory->FillRAM[0x212a])
				break;

			FlushRedraw();
			PPU.ClipWindowOverlapLogic[0] = (Byte & 0x03);
			PPU.ClipWindowOverlapLogic[1] = (Byte & 0x0c) >> 2;
			PPU.ClipWindowOverlapLogic[2] = (Byte & 0x30) >> 4;
			PPU.ClipWindowOverlapLogic[3] = (Byte & 0xc0) >> 6;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x212b: /* Windows 1 & 2 overlap logic for objects and colour window */
			if (Byte == Memory->FillRAM[0x212b])
				break;

			FlushRedraw();
			PPU.ClipWindowOverlapLogic[4] =  Byte & 0x03;
			PPU.ClipWindowOverlapLogic[5] = (Byte & 0x0c) >> 2;
			PPU.RecomputeClipWindows = true;
			break;
		case 0x212c: /* Main screen designation (backgrounds 1 - 4 and objects) */
		case 0x212d: /* Sub-screen designation (backgrounds 1 - 4 and objects) */
		case 0x212e: /* Window mask designation for main screen ? */
		case 0x212f: /* Window mask designation for sub-screen ? */
		case 0x2130: /* Fixed colour addition or screen addition */
			if (Byte == Memory->FillRAM[Address])
				break;

			FlushRedraw();
			PPU.RecomputeClipWindows = true;
			break;
		case 0x2131: /* Colour addition or subtraction select */
			if (Byte == Memory->FillRAM[0x2131])
				break;

			FlushRedraw();
			break;
		case 0x2132: /* COLDATA */
			if (Byte == Memory->FillRAM[0x2132])
				break;

			FlushRedraw();

			if (Byte & 0x80)
				PPU.FixedColourBlue = Byte & 0x1f;

			if (Byte & 0x40)
				PPU.FixedColourGreen = Byte & 0x1f;

			if (Byte & 0x20)
				PPU.FixedColourRed = Byte & 0x1f;

			break;
		case 0x2133: /* Screen settings */
			if (Byte == Memory->FillRAM[0x2133])
				break;

			if ((Memory->FillRAM[0x2133] ^ Byte) & 8)
			{
				FlushRedraw();
				IPPU.PseudoHiRes = Byte & 8;
			}

			if (Byte & 0x04)
			{
				if (PPU.ScreenHeight == SNES_HEIGHT && CPUExtra.VCounter >= SNES_HEIGHT) /* Resolution changed? */
				{
					FlushRedraw();
					ClearRedraw();
					PPU.ScreenHeight = SNES_HEIGHT_EXTENDED;
				}
			}
			else
			{
				if (PPU.ScreenHeight == SNES_HEIGHT_EXTENDED && CPUExtra.VCounter > SNES_HEIGHT) /* Resolution changed? */
				{
					FlushRedraw();
					PPU.ScreenHeight = SNES_HEIGHT;
				}
			}

			if (!((Memory->FillRAM[0x2133] ^ Byte) & 3))
				break;

			FlushRedraw();

			if ((Memory->FillRAM[0x2133] ^ Byte) & 2)
				IPPU.OBJChanged = true;

			if (PPU.BGMode == 5 || PPU.BGMode == 6)
				IPPU.Interlace = Byte & 1;

			IPPU.InterlaceOBJ = Byte & 2;
			break;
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
	{
		if (Settings.APUEnabled)
			return APU.OutPorts[Address & 3];

		CPUExtra.BranchSkip = true;
		return Memory->FillRAM[Address];
	}

	if (Address > 0x2183)
	{
		if (Settings.Chip == GSU && Address >= 0x3000 && Address <= 0x32ff)
			return GetSuperFX(Address);
		else if (Settings.Chip == SA_1 && Address >= 0x2200)
			return SA1Get(Address);
		else if ((Settings.Chip & BS) == BS && Address >= 0x2188 && Address <= 0x219f)
			return GetBSXPPU(Address);
		else if (Settings.Chip == S_RTC && Address == 0x2800)
			return GetSRTC(Address);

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
				Memory->FillRAM[0x2134] = (uint8_t) r;
				Memory->FillRAM[0x2135] = (uint8_t) (r >> 8);
				Memory->FillRAM[0x2136] = (uint8_t) (r >> 16);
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

void ResetPPU()
{
	SoftResetPPU();
	ControlsReset();
	PPU.M7HOFS = 0;
	PPU.M7VOFS = 0;
	PPU.M7byte = 0;
}

void SoftResetPPU()
{
	int32_t c;
	ControlsSoftReset();
	PPU.VMA.High = 0;
	PPU.VMA.Increment = 1;
	PPU.VMA.Address = 0;
	PPU.VMA.FullGraphicCount = 0;
	PPU.VMA.Shift = 0;
	PPU.WRAM = 0;

	for (c = 0; c < 4; c++)
	{
		PPU.BG[c].SCBase = 0;
		PPU.BG[c].HOffset = 0;
		PPU.BG[c].VOffset = 0;
		PPU.BG[c].BGSize = false;
		PPU.BG[c].NameBase = 0;
		PPU.BG[c].SCSize = 0;
	}

	PPU.BGMode = 0;
	PPU.BG3Priority = false;
	PPU.CGFLIP = false;
	PPU.CGFLIPRead = false;
	PPU.CGADD = 0;

	for (c = 0; c < 256; c++)
	{
		IPPU.Red[c] = (c & 7) << 2;
		IPPU.Green[c] = ((c >> 3) & 7) << 2;
		IPPU.Blue[c] = ((c >> 6) & 2) << 3;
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
	PPU.OAMTileAddress = 0;
	PPU.OAMWriteRegister = 0;
	memset(PPU.OAMData, 0, 512 + 32);
	PPU.FirstSprite = 0;
	PPU.LastSprite = 127;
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
	PPU.HVBeamCounterLatched = 0;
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
	PPU.FixedColourRed = 0;
	PPU.FixedColourGreen = 0;
	PPU.FixedColourBlue = 0;
	PPU.Brightness = 0;
	PPU.ScreenHeight = SNES_HEIGHT;
	PPU.Need16x8Multiply = false;
	PPU.BGnxOFSbyte = 0;
	PPU.HDMA = 0;
	PPU.HDMAEnded = 0;
	PPU.OpenBus1 = 0;
	PPU.OpenBus2 = 0;

	for (int c = 0; c < 2; c++)
		for (int i = 0; i < 6; i++)
			memset(&IPPU.Clip[c][i], 0, sizeof(ClipData));

	IPPU.ColorsChanged = true;
	IPPU.OBJChanged = true;
	IPPU.DirectColourMapsNeedRebuild = true;
	memset(IPPU.TileCached[TILE_2BIT], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_8BIT], 0, MAX_8BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_EVEN], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_ODD], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_EVEN], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_ODD], 0, MAX_4BIT_TILES);
	IPPU.FirstVRAMRead = false;
	IPPU.Interlace = false;
	IPPU.InterlaceOBJ = false;
	IPPU.DoubleWidthPixels = false;
	IPPU.DoubleHeightPixels = false;
	IPPU.CurrentLine = 0;
	IPPU.PreviousLine = 0;
	IPPU.XB = NULL;

	for (int c = 0; c < 256; c++)
		IPPU.ScreenColors[c] = c;

	IPPU.MaxBrightness = 0;
	IPPU.RenderThisFrame = true;
	IPPU.RenderedScreenWidth = SNES_WIDTH;
	IPPU.RenderedScreenHeight = SNES_HEIGHT;
	FixColourBrightness();

	for (int c = 0; c < 0x8000; c += 0x100)
		memset(&Memory->FillRAM[c], c >> 8, 0x100);

	memset(&Memory->FillRAM[0x2100], 0, 0x100);
	memset(&Memory->FillRAM[0x4200], 0, 0x100);
	memset(&Memory->FillRAM[0x4000], 0, 0x100);

	Memory->FillRAM[0x4201] = Memory->FillRAM[0x4213] = 0xff;

	// uosnes added
	for (int y = 0; y < MAX_SNES_HEIGHT; y++)
		memset(GFX.Screen + y * GFX.RealPPL, 0, MAX_SNES_WIDTH * sizeof(uint16_t));

	memset(GFX.ZBuffer, 0, GFX.ScreenSize);
	memset(GFX.SubZBuffer, 0, GFX.ScreenSize);
}
