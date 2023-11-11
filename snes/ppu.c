#include "chisnes.h"
#include "ppu.h"
#include "cpuexec.h"
#include "memmap.h"
#include "dma.h"
#include "apu.h" //uosnes
#include "fxemu.h"
#include "sa1.h"
#include "sdd1.h"
#include "srtc.h"
#include "controls.h"
#include "bsx.h"
#include "spc7110.h"
#include "display.h"
#include "utils/base.h"
#include "new/config.h"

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

		if (Timings.HMax == Timings.HMaxMaster) // 1364
		{
			if (hc >= 1292)
				hc -= (ONE_DOT_CYCLE / 2);

			if (hc >= 1308)
				hc -= (ONE_DOT_CYCLE / 2);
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
	if (PPU.HTimerEnabled && PPU.HTimerPosition == hc)
	{
		if (!PPU.VTimerEnabled)
			SetIRQSource(PPU_IRQ_SOURCE);
		else if (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition)
			SetIRQSource(PPU_IRQ_SOURCE);
	}
}

void CheckMissingHTimerHalt(int32_t hc_from, int32_t range)
{
	if (PPU.HTimerEnabled && (PPU.HTimerPosition >= hc_from) && (PPU.HTimerPosition < (hc_from + range)))
	{
		if (!PPU.VTimerEnabled)
			CPUExtra.IRQPending = 1;
		else if (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition)
			CPUExtra.IRQPending = 1;
	}
}

void CheckMissingHTimerRange(int32_t hc_from, int32_t range)
{
	if (PPU.HTimerEnabled && (PPU.HTimerPosition >= hc_from) && (PPU.HTimerPosition < (hc_from + range)))
	{
		if (!PPU.VTimerEnabled)
			SetIRQSource(PPU_IRQ_SOURCE);
		else if (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition)
			SetIRQSource(PPU_IRQ_SOURCE);
	}
}

static inline void DeleteHTimerEvent()
{
	switch (CPUExtra.WhichEvent)
	{
	case HC_IRQ_1_3_EVENT:
		CPUExtra.WhichEvent = HC_HDMA_START_EVENT;
		CPUExtra.NextEvent  = Timings.HDMAStart;
		break;

	case HC_IRQ_3_5_EVENT:
		CPUExtra.WhichEvent = HC_HCOUNTER_MAX_EVENT;
		CPUExtra.NextEvent  = Timings.HMax;
		break;

	case HC_IRQ_5_7_EVENT:
		CPUExtra.WhichEvent = HC_HDMA_INIT_EVENT;
		CPUExtra.NextEvent  = Timings.HDMAInit;
		break;

	case HC_IRQ_7_9_EVENT:
		CPUExtra.WhichEvent = HC_RENDER_EVENT;
		CPUExtra.NextEvent  = Timings.RenderPos;
		break;

	case HC_IRQ_9_A_EVENT:
		CPUExtra.WhichEvent = HC_WRAM_REFRESH_EVENT;
		CPUExtra.NextEvent  = Timings.WRAMRefreshPos;
		break;

	case HC_IRQ_A_1_EVENT:
		CPUExtra.WhichEvent = HC_HBLANK_START_EVENT;
		CPUExtra.NextEvent  = Timings.HBlankStart;
		break;
	}
}

void UpdateHVTimerPosition()
{
	// IRQ_read
	PPU.HTimerPosition = PPU.IRQHBeamPos * ONE_DOT_CYCLE;

	if (Timings.HMax == Timings.HMaxMaster) // 1364
	{
		if (PPU.IRQHBeamPos > 322)
			PPU.HTimerPosition += (ONE_DOT_CYCLE / 2);
		if (PPU.IRQHBeamPos > 326)
			PPU.HTimerPosition += (ONE_DOT_CYCLE / 2);
	}

	PPU.VTimerPosition = PPU.IRQVBeamPos;

	if (PPU.HTimerEnabled)
	{
		if (!PPU.VTimerEnabled || (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition))
		{
			if (PPU.HTimerPosition >= CPUExtra.Cycles && PPU.HTimerPosition < CPUExtra.NextEvent && PPU.HTimerPosition < Timings.HMax)
			{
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
			else
				DeleteHTimerEvent();
		}
		else
			DeleteHTimerEvent();
	}
	//"F-1 GRAND PRIX PART III"
	//"Mortal Kombat II - Kyuukyoku Shinken (J)"
	else if (!PPU.HTimerEnabled && PPU.VTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition && CPUExtra.Cycles < (Timings.HMax - ONE_DOT_CYCLE * 3))
	{
		DeleteHTimerEvent();
		SetIRQSource(PPU_IRQ_SOURCE);
	}
	else
		DeleteHTimerEvent();
}

void FixColourBrightness()
{
	int32_t i;
	IPPU.XB = mul_brightness[PPU.Brightness];

	for (i = 0; i < 256; i++)
	{
		IPPU.Red[i]          = IPPU.XB[PPU.CGDATA[i]         & 0x1f];
		IPPU.Green[i]        = IPPU.XB[(PPU.CGDATA[i] >> 5)  & 0x1f];
		IPPU.Blue[i]         = IPPU.XB[(PPU.CGDATA[i] >> 10) & 0x1f];
		IPPU.ScreenColors[i] = BUILD_PIXEL(IPPU.Red[i], IPPU.Green[i], IPPU.Blue[i]);
	}
}

void SetPPU(uint8_t Byte, uint16_t Address)
{
	// MAP_PPU: $2000-$3FFF

	if (CPUExtra.InDMAorHDMA)
	{
		if (CPUExtra.CurrentDMAorHDMAChannel >= 0 && DMA[CPUExtra.CurrentDMAorHDMAChannel].ReverseTransfer)
		{
			// SetPPU() is called to write to DMA[].AAddress
			if ((Address & 0xff00) == 0x2100)
			{
				// Cannot access to Address Bus B ($2100-$21ff) via (H)DMA
				return;
			}
			else
			{
				// 0x2000-0x3FFF is connected to Address Bus A
				// SA1, SuperFX and SRTC are mapped here
				// I don't bother for now...
				return;
			}
		}
		else
		{
			// SetPPU() is called to read from $21xx
			// Take care of DMA wrapping
			if (Address > 0x21ff)
				Address = 0x2100 + (Address & 0xff);
		}
	}

	if ((Address & 0xffc0) == 0x2140) // APUIO0, APUIO1, APUIO2, APUIO3
	{
		// write_port will run the APU until given clock before writing value
		CPUExtra.SSMPSync = true;
		APUMainLoop();
		CPUExtra.SSMPSync = false;
		IAPU.RAM[0xf4 + (Address & 3)] = Byte;
	}
	else if (Address <= 0x2183)
	{
		switch (Address)
		{
		case 0x2100: // INIDISP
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

			if ((Memory->FillRAM[0x2100] & 0x80) && CPUExtra.VCounter == PPU.ScreenHeight + FIRST_VISIBLE_LINE)
			{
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
			}

			break;

		case 0x2101: // OBSEL
			if (Byte == Memory->FillRAM[0x2101])
				break;

			FlushRedraw();
			PPU.OBJNameBase   = (Byte & 3) << 14;
			PPU.OBJNameSelect = ((Byte >> 3) & 3) << 13;
			PPU.OBJSizeSelect = (Byte >> 5) & 7;
			IPPU.OBJChanged   = true;
			break;

		case 0x2102: // OAMADDL
			PPU.OAMAddr      = ((Memory->FillRAM[0x2103] & 1) << 8) | Byte;
			PPU.OAMFlip      = 2;
			PPU.OAMReadFlip  = 0;
			PPU.SavedOAMAddr = PPU.OAMAddr;
			if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
			{
				PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
				IPPU.OBJChanged = true;
			}

			break;

		case 0x2103: // OAMADDH
			PPU.OAMAddr             = ((Byte & 1) << 8) | Memory->FillRAM[0x2102];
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

			PPU.OAMFlip      = 0;
			PPU.OAMReadFlip  = 0;
			PPU.SavedOAMAddr = PPU.OAMAddr;

			break;

		case 0x2104: // OAMDATA
			Register2104(Byte);
			break;

		case 0x2105: // BGMODE
			if (Byte == Memory->FillRAM[0x2105])
				break;

			FlushRedraw();
			PPU.BG[0].BGSize = (Byte >> 4) & 1;
			PPU.BG[1].BGSize = (Byte >> 5) & 1;
			PPU.BG[2].BGSize = (Byte >> 6) & 1;
			PPU.BG[3].BGSize = (Byte >> 7) & 1;
			PPU.BGMode       = Byte & 7;
			// BJ: BG3Priority only takes effect if BGMode == 1 and the bit is set
			PPU.BG3Priority = ((Byte & 0x0f) == 0x09);

			if (PPU.BGMode == 5 || PPU.BGMode == 6)
				IPPU.Interlace = Memory->FillRAM[0x2133] & 1;
			else
				IPPU.Interlace = 0;

			break;

		case 0x2106: // MOSAIC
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

		case 0x2107: // BG1SC
			if (Byte == Memory->FillRAM[0x2107])
				break;

			FlushRedraw();
			PPU.BG[0].SCSize = Byte & 3;
			PPU.BG[0].SCBase = (Byte & 0x7c) << 8;
			break;

		case 0x2108: // BG2SC
			if (Byte == Memory->FillRAM[0x2108])
				break;

			FlushRedraw();
			PPU.BG[1].SCSize = Byte & 3;
			PPU.BG[1].SCBase = (Byte & 0x7c) << 8;
			break;

		case 0x2109: // BG3SC
			if (Byte == Memory->FillRAM[0x2109])
				break;

			FlushRedraw();
			PPU.BG[2].SCSize = Byte & 3;
			PPU.BG[2].SCBase = (Byte & 0x7c) << 8;
			break;

		case 0x210a: // BG4SC
			if (Byte == Memory->FillRAM[0x210a])
				break;

			FlushRedraw();
			PPU.BG[3].SCSize = Byte & 3;
			PPU.BG[3].SCBase = (Byte & 0x7c) << 8;
			break;

		case 0x210b: // BG12NBA
			if (Byte == Memory->FillRAM[0x210b])
				break;

			FlushRedraw();
			PPU.BG[0].NameBase = (Byte & 7) << 12;
			PPU.BG[1].NameBase = ((Byte >> 4) & 7) << 12;
			break;

		case 0x210c: // BG34NBA
			if (Byte == Memory->FillRAM[0x210c])
				break;

			FlushRedraw();
			PPU.BG[2].NameBase = (Byte & 7) << 12;
			PPU.BG[3].NameBase = ((Byte >> 4) & 7) << 12;
			break;

		case 0x210d: // BG1HOFS, M7HOFS
			PPU.BG[0].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[0].HOffset >> 8) & 7);
			PPU.M7HOFS        = (Byte << 8) | PPU.M7byte;
			PPU.BGnxOFSbyte   = Byte;
			PPU.M7byte        = Byte;
			break;

		case 0x210e: // BG1VOFS, M7VOFS
			PPU.BG[0].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.M7VOFS        = (Byte << 8) | PPU.M7byte;
			PPU.BGnxOFSbyte   = Byte;
			PPU.M7byte        = Byte;
			break;

		case 0x210f: // BG2HOFS
			PPU.BG[1].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[1].HOffset >> 8) & 7);
			PPU.BGnxOFSbyte   = Byte;
			break;

		case 0x2110: // BG2VOFS
			PPU.BG[1].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.BGnxOFSbyte   = Byte;
			break;

		case 0x2111: // BG3HOFS
			PPU.BG[2].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[2].HOffset >> 8) & 7);
			PPU.BGnxOFSbyte   = Byte;
			break;

		case 0x2112: // BG3VOFS
			PPU.BG[2].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.BGnxOFSbyte   = Byte;
			break;

		case 0x2113: // BG4HOFS
			PPU.BG[3].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[3].HOffset >> 8) & 7);
			PPU.BGnxOFSbyte   = Byte;
			break;

		case 0x2114: // BG4VOFS
			PPU.BG[3].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
			PPU.BGnxOFSbyte   = Byte;
			break;

		case 0x2115: // VMAIN
			PPU.VMA.High = (bool) (Byte & 0x80);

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
				static uint16_t Shift[4]    = {0, 5, 6, 7};
				static uint16_t IncCount[4] = {0, 32, 64, 128};
				uint8_t         i           = (Byte & 0x0c) >> 2;
				PPU.VMA.FullGraphicCount    = IncCount[i];
				PPU.VMA.Mask1               = IncCount[i] * 8 - 1;
				PPU.VMA.Shift               = Shift[i];
			}
			else
				PPU.VMA.FullGraphicCount = 0;

			break;
		case 0x2116: // VMADDL
			PPU.VMA.Address &= 0xff00;
			PPU.VMA.Address |= Byte;

			if (PPU.VMA.FullGraphicCount)
			{
				uint32_t addr         = PPU.VMA.Address;
				uint32_t rem          = addr & PPU.VMA.Mask1;
				uint32_t address      = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
				IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((address << 1) & 0xffff));
			}
			else
				IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((PPU.VMA.Address << 1) & 0xffff));
			break;

		case 0x2117: // VMADDH
			PPU.VMA.Address &= 0x00ff;
			PPU.VMA.Address |= Byte << 8;

			if (PPU.VMA.FullGraphicCount)
			{
				uint32_t addr         = PPU.VMA.Address;
				uint32_t rem          = addr & PPU.VMA.Mask1;
				uint32_t address      = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
				IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((address << 1) & 0xffff));
			}
			else
				IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((PPU.VMA.Address << 1) & 0xffff));
			break;

		case 0x2118: // VMDATAL
			Register2118(Byte);
			break;

		case 0x2119: // VMDATAH
			Register2119(Byte);
			break;

		case 0x211a: // M7SEL
			if (Byte == Memory->FillRAM[0x211a])
				break;

			FlushRedraw();
			PPU.Mode7Repeat = Byte >> 6;

			if (PPU.Mode7Repeat == 1)
				PPU.Mode7Repeat = 0;

			PPU.Mode7VFlip = (Byte & 2) >> 1;
			PPU.Mode7HFlip = Byte & 1;
			break;

		case 0x211b: // M7A
			PPU.MatrixA          = PPU.M7byte | (Byte << 8);
			PPU.Need16x8Mulitply = true;
			PPU.M7byte           = Byte;
			break;

		case 0x211c: // M7B
			PPU.MatrixB          = PPU.M7byte | (Byte << 8);
			PPU.Need16x8Mulitply = true;
			PPU.M7byte           = Byte;
			break;

		case 0x211d: // M7C
			PPU.MatrixC = PPU.M7byte | (Byte << 8);
			PPU.M7byte  = Byte;
			break;

		case 0x211e: // M7D
			PPU.MatrixD = PPU.M7byte | (Byte << 8);
			PPU.M7byte  = Byte;
			break;

		case 0x211f: // M7X
			PPU.CentreX = PPU.M7byte | (Byte << 8);
			PPU.M7byte  = Byte;
			break;

		case 0x2120: // M7Y
			PPU.CentreY = PPU.M7byte | (Byte << 8);
			PPU.M7byte  = Byte;
			break;

		case 0x2121: // CGADD
			PPU.CGFLIP     = 0;
			PPU.CGFLIPRead = 0;
			PPU.CGADD      = Byte;
			break;

		case 0x2122: // CGDATA
			Register2122(Byte);
			break;

		case 0x2123: // W12SEL
			if (Byte == Memory->FillRAM[0x2123])
				break;

			FlushRedraw();
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 0,   Byte & 0x02);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 1,   Byte & 0x20);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 0,   Byte & 0x08);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 1,   Byte & 0x80);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 0, !(Byte & 0x01));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 1, !(Byte & 0x10));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 0, !(Byte & 0x04));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 1, !(Byte & 0x40));
			PPU.RecomputeClipWindows = true;
			break;

		case 0x2124: // W34SEL
			if (Byte == Memory->FillRAM[0x2124])
				break;

			FlushRedraw();
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 2,   Byte & 0x02);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 3,   Byte & 0x20);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 2,   Byte & 0x08);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 3,   Byte & 0x80);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 2, !(Byte & 0x01));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 3, !(Byte & 0x10));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 2, !(Byte & 0x04));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 3, !(Byte & 0x40));
			PPU.RecomputeClipWindows = true;
			break;

		case 0x2125: // WOBJSEL
			if (Byte == Memory->FillRAM[0x2125])
				break;

			FlushRedraw();
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 4,   Byte & 0x02);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Enable, 5,   Byte & 0x20);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 4,   Byte & 0x08);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Enable, 5,   Byte & 0x80);
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 4, !(Byte & 0x01));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow1Inside, 5, !(Byte & 0x10));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 4, !(Byte & 0x04));
			SET_VALUE_OF_BIT_AT(PPU.ClipWindow2Inside, 5, !(Byte & 0x40));
			PPU.RecomputeClipWindows = true;
			break;

		case 0x2126: // WH0
			if (Byte == Memory->FillRAM[0x2126])
				break;

			FlushRedraw();
			PPU.Window1Left = Byte;
			PPU.RecomputeClipWindows = true;
			break;

		case 0x2127: // WH1
			if (Byte == Memory->FillRAM[0x2127])
				break;

			FlushRedraw();
			PPU.Window1Right = Byte;
			PPU.RecomputeClipWindows = true;
			break;

		case 0x2128: // WH2
			if (Byte == Memory->FillRAM[0x2128])
				break;

			FlushRedraw();
			PPU.Window2Left = Byte;
			PPU.RecomputeClipWindows = true;
			break;

		case 0x2129: // WH3
			if (Byte == Memory->FillRAM[0x2129])
				break;

			FlushRedraw();
			PPU.Window2Right = Byte;
			PPU.RecomputeClipWindows = true;
			break;

		case 0x212a: // WBGLOG
			if (Byte == Memory->FillRAM[0x212a])
				break;

			FlushRedraw();
			PPU.ClipWindowOverlapLogic[0] = (Byte & 0x03);
			PPU.ClipWindowOverlapLogic[1] = (Byte & 0x0c) >> 2;
			PPU.ClipWindowOverlapLogic[2] = (Byte & 0x30) >> 4;
			PPU.ClipWindowOverlapLogic[3] = (Byte & 0xc0) >> 6;
			PPU.RecomputeClipWindows = true;
			break;

		case 0x212b: // WOBJLOG
			if (Byte == Memory->FillRAM[0x212b])
				break;

			FlushRedraw();
			PPU.ClipWindowOverlapLogic[4] = (Byte & 0x03);
			PPU.ClipWindowOverlapLogic[5] = (Byte & 0x0c) >> 2;
			PPU.RecomputeClipWindows = true;
			break;

		case 0x212c: // TM
		case 0x212d: // TS
		case 0x212e: // TMW
		case 0x212f: // TSW
		case 0x2130: // CGWSEL
			if (Byte == Memory->FillRAM[Address])
				break;

			FlushRedraw();
			PPU.RecomputeClipWindows = true;
			break;

		case 0x2131: // CGADSUB
			if (Byte == Memory->FillRAM[0x2131])
				break;

			FlushRedraw();
			break;

		case 0x2132: // COLDATA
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

		case 0x2133: // SETINI
			if (Byte == Memory->FillRAM[0x2133])
				break;

			if ((Memory->FillRAM[0x2133] ^ Byte) & 8)
			{
				FlushRedraw();
				IPPU.PseudoHiRes = Byte & 8;
			}

			if (Byte & 0x04)
			{
				uint16_t ScreenHeight = PPU.ScreenHeight;

				// Resolution changed?
				if (ScreenHeight == SNES_HEIGHT && CPUExtra.VCounter >= SNES_HEIGHT)
				{
					FlushRedraw();
					ClearRedraw();
				}

				PPU.ScreenHeight = SNES_HEIGHT_EXTENDED;
			}
			else
			{
				uint16_t ScreenHeight = PPU.ScreenHeight;

				// Resolution changed?
				if (ScreenHeight == SNES_HEIGHT_EXTENDED && CPUExtra.VCounter > SNES_HEIGHT)
					FlushRedraw();

				PPU.ScreenHeight = SNES_HEIGHT;
			}

			if ((Memory->FillRAM[0x2133] ^ Byte) & 3)
			{
				FlushRedraw();

				if ((Memory->FillRAM[0x2133] ^ Byte) & 2)
					IPPU.OBJChanged = true;

				if (PPU.BGMode == 5 || PPU.BGMode == 6)
					IPPU.Interlace = Byte & 1;

				IPPU.InterlaceOBJ = Byte & 2;
			}

			break;

		case 0x2134: // MPYL
		case 0x2135: // MPYM
		case 0x2136: // MPYH
		case 0x2137: // SLHV
		case 0x2138: // OAMDATAREAD
		case 0x2139: // VMDATALREAD
		case 0x213a: // VMDATAHREAD
		case 0x213b: // CGDATAREAD
		case 0x213c: // OPHCT
		case 0x213d: // OPVCT
		case 0x213e: // STAT77
		case 0x213f: // STAT78
			return;

		case 0x2180: // WMDATA
			if (!CPUExtra.InWRAMDMAorHDMA)
				Register2180(Byte);
			break;

		case 0x2181: // WMADDL
			if (!CPUExtra.InWRAMDMAorHDMA)
			{
				PPU.WRAM &= 0x1ff00;
				PPU.WRAM |= Byte;
			}

			break;

		case 0x2182: // WMADDM
			if (!CPUExtra.InWRAMDMAorHDMA)
			{
				PPU.WRAM &= 0x100ff;
				PPU.WRAM |= Byte << 8;
			}

			break;

		case 0x2183: // WMADDH
			if (!CPUExtra.InWRAMDMAorHDMA)
			{
				PPU.WRAM &= 0x0ffff;
				PPU.WRAM |= Byte << 16;
				PPU.WRAM &= 0x1ffff;
			}

			break;
		}
	}
	else
	{
		if ((Settings.Chip & GSU) == GSU && Address >= 0x3000 && Address <= 0x32ff)
		{
			SetSuperFX(Byte, Address);
			return;
		}
		else if (Settings.Chip == SA_1 && Address >= 0x2200)
		{
			if (Address <= 0x23ff)
				SA1Set(Byte, Address);
			else
				Memory->FillRAM[Address] = Byte;
			return;
		}
		else if ((Settings.Chip & BS) == BS && Address >= 0x2188 && Address <= 0x219f)
			SetBSXPPU(Byte, Address);
		else if ((Settings.Chip & S_RTC) == S_RTC && Address == 0x2801)
			SetSRTC(Byte, Address);
	}

	Memory->FillRAM[Address] = Byte;
}

uint8_t GetPPU(uint16_t Address)
{
	// MAP_PPU: $2000-$3FFF

	if (Address < 0x2100)
		return (CPU.OpenBus);

	if (CPUExtra.InDMAorHDMA)
	{
		if (CPUExtra.CurrentDMAorHDMAChannel >= 0 && !DMA[CPUExtra.CurrentDMAorHDMAChannel].ReverseTransfer)
		{
			// GetPPU() is called to read from DMA[].AAddress
			if ((Address & 0xff00) == 0x2100)
				// Cannot access to Address Bus B ($2100-$21FF) via (H)DMA
				// return (CPU.OpenBus);
				// refer getset.h
				return 0x00; // Funaki Masakatsu Hybrid Wrestler - Tougi Denshou (J)

			else
				// $2200-$3FFF are connected to Address Bus A
				// SA1, SuperFX and SRTC are mapped here
				// I don't bother for now...
				return (CPU.OpenBus);
		}
		else
		{
			// GetPPU() is called to write to $21xx
			// Take care of DMA wrapping
			if (Address > 0x21ff)
				Address = 0x2100 + (Address & 0xff);
		}
	}

	if ((Address & 0xffc0) == 0x2140) // APUIO0, APUIO1, APUIO2, APUIO3
	{
		if (Settings.APUEnabled)
			return APU.OutPorts[Address & 3];

		switch (Settings.SoundSkipMethod)
		{
		case 0:
		case 1:
			CPUExtra.BranchSkip = true;
			break;
		case 2:
			break;
		case 3:
			CPUExtra.BranchSkip = true;
			break;
		}
		if ((Address & 3) < 2)
		{
			int r = rand();

			if (r & 2)
			{
				if (r & 4)
					return ((Address & 3) == 1 ? 0xaa : 0xbb);
				else
					return ((r >> 3) & 0xff);
			}
		}
		else
		{
			int r = rand();
			if (r & 2)
				return ((r >> 3) & 0xff);
		}
		return (Memory->FillRAM[Address]);
	}
	else if (Address <= 0x2183)
	{
		uint8_t byte;

		switch (Address)
		{
		case 0x2104: // OAMDATA
		case 0x2105: // BGMODE
		case 0x2106: // MOSAIC
		case 0x2108: // BG2SC
		case 0x2109: // BG3SC
		case 0x210a: // BG4SC
		case 0x2114: // BG4VOFS
		case 0x2115: // VMAIN
		case 0x2116: // VMADDL
		case 0x2118: // VMDATAL
		case 0x2119: // VMDATAH
		case 0x211a: // M7SEL
		case 0x2124: // W34SEL
		case 0x2125: // WOBJSEL
		case 0x2126: // WH0
		case 0x2128: // WH2
		case 0x2129: // WH3
		case 0x212a: // WBGLOG
			return (PPU.OpenBus1);

		case 0x2134: // MPYL
		case 0x2135: // MPYM
		case 0x2136: // MPYH
			if (PPU.Need16x8Mulitply)
			{
				int32_t r                = (int32_t) PPU.MatrixA * (int32_t) (PPU.MatrixB >> 8);
				Memory->FillRAM[0x2134] = (uint8_t) r;
				Memory->FillRAM[0x2135] = (uint8_t) (r >> 8);
				Memory->FillRAM[0x2136] = (uint8_t) (r >> 16);
				PPU.Need16x8Mulitply   = false;
			}
			return (PPU.OpenBus1 = Memory->FillRAM[Address]);

		case 0x2137: // SLHV
			LatchCounters(0);
			return (CPU.OpenBus);

		case 0x2138: // OAMDATAREAD
			if (PPU.OAMAddr & 0x100)
			{
				if (!(PPU.OAMFlip & 1))
					byte = PPU.OAMData[(PPU.OAMAddr & 0x10f) << 1];
				else
				{
					byte        = PPU.OAMData[((PPU.OAMAddr & 0x10f) << 1) + 1];
					PPU.OAMAddr = (PPU.OAMAddr + 1) & 0x1ff;
					if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
					{
						PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
						IPPU.OBJChanged = true;
					}
				}
			}
			else
			{
				if (!(PPU.OAMFlip & 1))
					byte = PPU.OAMData[PPU.OAMAddr << 1];
				else
				{
					byte = PPU.OAMData[(PPU.OAMAddr << 1) + 1];
					++PPU.OAMAddr;
					if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
					{
						PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
						IPPU.OBJChanged = true;
					}
				}
			}

			PPU.OAMFlip ^= 1;
			if (!BlankCheck())
				byte = PPU.OAMData[0x218];
			return (PPU.OpenBus1 = byte);

		case 0x2139: // VMDATALREAD
			byte = IPPU.VRAMReadBuffer & 0xff;

			if (!PPU.VMA.High)
			{
				if (PPU.VMA.FullGraphicCount)
				{
					uint32_t addr         = PPU.VMA.Address;
					uint32_t rem          = addr & PPU.VMA.Mask1;
					uint32_t address      = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
					IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((address << 1) & 0xffff));
				}
				else
					IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((PPU.VMA.Address << 1) & 0xffff));

				PPU.VMA.Address += PPU.VMA.Increment;
			}

			if (Settings.BlockInvalidVRAMAccess && !BlankCheck())
				byte = 0x00;

			return (PPU.OpenBus1 = byte);

		case 0x213a: // VMDATAHREAD
			byte = (IPPU.VRAMReadBuffer >> 8) & 0xff;

			if (PPU.VMA.High)
			{
				if (PPU.VMA.FullGraphicCount)
				{
					uint32_t addr         = PPU.VMA.Address;
					uint32_t rem          = addr & PPU.VMA.Mask1;
					uint32_t address      = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
					IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((address << 1) & 0xffff));
				}
				else
					IPPU.VRAMReadBuffer = Read16u(Memory->VRAM + ((PPU.VMA.Address << 1) & 0xffff));

				PPU.VMA.Address += PPU.VMA.Increment;
			}

			if (Settings.BlockInvalidVRAMAccess && !BlankCheck())
				byte = 0x00;

			return (PPU.OpenBus1 = byte);

		case 0x213b: // CGDATAREAD
			if (PPU.CGFLIPRead)
				byte = (PPU.OpenBus2 & 0x80) | ((PPU.CGDATA[PPU.CGADD++] >> 8) & 0x7f);
			else
				byte = PPU.CGDATA[PPU.CGADD] & 0xff;
			PPU.CGFLIPRead ^= 1;
			return (PPU.OpenBus2 = byte);

		case 0x213c: // OPHCT
			TryGunLatch(false);
			if (PPU.HBeamFlip)
				byte = (PPU.OpenBus2 & 0xfe) | ((PPU.HBeamPosLatched >> 8) & 0x01);
			else
				byte = (uint8_t) PPU.HBeamPosLatched;
			PPU.HBeamFlip ^= 1;
			return (PPU.OpenBus2 = byte);

		case 0x213d: // OPVCT
			TryGunLatch(false);
			if (PPU.VBeamFlip)
				byte = (PPU.OpenBus2 & 0xfe) | ((PPU.VBeamPosLatched >> 8) & 0x01);
			else
				byte = (uint8_t) PPU.VBeamPosLatched;
			PPU.VBeamFlip ^= 1;
			return (PPU.OpenBus2 = byte);

		case 0x213e: // STAT77
			FlushRedraw();
			byte = (PPU.OpenBus1 & 0x10) | PPU.RangeTimeOver | PPU1_VER;
			return (PPU.OpenBus1 = byte);

		case 0x213f: // STAT78
			TryGunLatch(false);
			PPU.VBeamFlip = PPU.HBeamFlip = 0;
			byte                          = (PPU.OpenBus2 & 0x20) | (Memory->FillRAM[0x213f] & 0xc0) | (Settings.PAL ? 0x10 : 0) | PPU2_VER;
			Memory->FillRAM[0x213f] &= ~0x40;
			return (PPU.OpenBus2 = byte);

		case 0x2180: // WMDATA
			if (!CPUExtra.InWRAMDMAorHDMA)
			{
				byte = Memory->RAM[PPU.WRAM++];
				PPU.WRAM &= 0x1ffff;
			}
			else
				byte = CPU.OpenBus;

			return byte;

		default:
			return (CPU.OpenBus);
		}
	}
	else
	{
		if ((Settings.Chip & GSU) == GSU && Address >= 0x3000 && Address <= 0x32ff)
			return (GetSuperFX(Address));
		else if (Settings.Chip == SA_1 && Address >= 0x2200)
			return (SA1Get(Address));
		else if ((Settings.Chip & BS) == BS && Address >= 0x2188 && Address <= 0x219f)
			return (GetBSXPPU(Address));
		else if ((Settings.Chip & S_RTC) == S_RTC && Address == 0x2800)
			return (GetSRTC(Address));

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
	ControlsSoftReset();

	PPU.VMA.High             = 0;
	PPU.VMA.Increment        = 1;
	PPU.VMA.Address          = 0;
	PPU.VMA.FullGraphicCount = 0;
	PPU.VMA.Shift            = 0;

	PPU.WRAM = 0;

	for (int c = 0; c < 4; c++)
	{
		PPU.BG[c].SCBase   = 0;
		PPU.BG[c].HOffset  = 0;
		PPU.BG[c].VOffset  = 0;
		PPU.BG[c].BGSize   = 0;
		PPU.BG[c].NameBase = 0;
		PPU.BG[c].SCSize   = 0;
	}

	PPU.BGMode      = 0;
	PPU.BG3Priority = 0;

	PPU.CGFLIP     = 0;
	PPU.CGFLIPRead = 0;
	PPU.CGADD      = 0;

	for (int c = 0; c < 256; c++)
	{
		IPPU.Red[c]   = (c & 7) << 2;
		IPPU.Green[c] = ((c >> 3) & 7) << 2;
		IPPU.Blue[c]  = ((c >> 6) & 2) << 3;
		PPU.CGDATA[c] = IPPU.Red[c] | (IPPU.Green[c] << 5) | (IPPU.Blue[c] << 10);
	}

	for (int c = 0; c < 128; c++)
	{
		PPU.OBJ[c].HPos     = 0;
		PPU.OBJ[c].VPos     = 0;
		PPU.OBJ[c].HFlip    = 0;
		PPU.OBJ[c].VFlip    = 0;
		PPU.OBJ[c].Name     = 0;
		PPU.OBJ[c].Priority = 0;
		PPU.OBJ[c].Palette  = 0;
		PPU.OBJ[c].Size     = 0;
	}

	PPU.OBJNameBase    = 0;
	PPU.OBJNameSelect  = 0;
	PPU.OBJSizeSelect  = 0;

	PPU.OAMAddr             = 0;
	PPU.SavedOAMAddr        = 0;
	PPU.OAMPriorityRotation = 0;
	PPU.OAMFlip             = 0;
	PPU.OAMReadFlip         = 0;
	PPU.OAMTileAddress      = 0;
	PPU.OAMWriteRegister    = 0;
	memset(PPU.OAMData, 0, 512 + 32);

	PPU.FirstSprite   = 0;
	PPU.LastSprite    = 127;
	PPU.RangeTimeOver = 0;

	PPU.HTimerEnabled  = false;
	PPU.VTimerEnabled  = false;
	PPU.HTimerPosition = Timings.HMax + 1;
	PPU.VTimerPosition = Timings.VMax + 1;
	PPU.IRQHBeamPos    = 0x1ff;
	PPU.IRQVBeamPos    = 0x1ff;

	PPU.HBeamFlip            = 0;
	PPU.VBeamFlip            = 0;
	PPU.HBeamPosLatched      = 0;
	PPU.VBeamPosLatched      = 0;
	PPU.GunHLatch            = 0;
	PPU.GunVLatch            = 1000;
	PPU.HVBeamCounterLatched = 0;

	PPU.Mode7HFlip  = false;
	PPU.Mode7VFlip  = false;
	PPU.Mode7Repeat = 0;
	PPU.MatrixA     = 0;
	PPU.MatrixB     = 0;
	PPU.MatrixC     = 0;
	PPU.MatrixD     = 0;
	PPU.CentreX     = 0;
	PPU.CentreY     = 0;

	PPU.Mosaic   = 0;
	PPU.BGMosaic = 0;

	PPU.Window1Left          = 1;
	PPU.Window1Right         = 0;
	PPU.Window2Left          = 1;
	PPU.Window2Right         = 0;
	PPU.RecomputeClipWindows = true;
	PPU.ClipWindow1Enable    = 0;
	PPU.ClipWindow2Enable    = 0;

	for (int c = 0; c < 6; c++)
	{
		PPU.ClipWindowOverlapLogic[c] = CLIP_OR;
		PPU.ClipWindow1Inside        |= BIT_AT(c);
		PPU.ClipWindow2Inside        |= BIT_AT(c);
	}

	PPU.ForcedBlanking = true;

	PPU.FixedColourRed   = 0;
	PPU.FixedColourGreen = 0;
	PPU.FixedColourBlue  = 0;
	PPU.Brightness       = 0;
	PPU.ScreenHeight     = SNES_HEIGHT;

	PPU.Need16x8Mulitply = false;
	PPU.BGnxOFSbyte      = 0;

	PPU.HDMA      = 0;
	PPU.HDMAEnded = 0;

	PPU.OpenBus1 = 0;
	PPU.OpenBus2 = 0;

	for (int c = 0; c < 2; c++)
		for (int i = 0; i < 6; i++)
			memset(&IPPU.Clip[c][i], 0, sizeof(ClipData));
	IPPU.ColorsChanged               = true;
	IPPU.OBJChanged                  = true;
	IPPU.DirectColourMapsNeedRebuild = true;
	memset(IPPU.TileCached[TILE_2BIT], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_8BIT], 0, MAX_8BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_EVEN], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_ODD], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_EVEN], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_ODD], 0, MAX_4BIT_TILES);
	IPPU.VRAMReadBuffer = 0; // XXX: FIXME: anything better?
	IPPU.Interlace          = false;
	IPPU.InterlaceOBJ       = false;
	IPPU.DoubleWidthPixels  = false;
	IPPU.DoubleHeightPixels = false;
	IPPU.CurrentLine        = 0;
	IPPU.PreviousLine       = 0;
	IPPU.XB                 = NULL;

	for (int c = 0; c < 256; c++)
		IPPU.ScreenColors[c] = c;

	IPPU.MaxBrightness               = 0;
	IPPU.RenderThisFrame             = true;
	IPPU.RenderedScreenWidth         = SNES_WIDTH;
	IPPU.RenderedScreenHeight        = SNES_HEIGHT;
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
