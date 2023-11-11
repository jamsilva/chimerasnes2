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

extern uint8_t* HDMAMemPointers[8];

static inline void LatchCounters(bool8 force)
{
	if (force || (Memory.FillRAM[0x4213] & 0x80))
	{
		PPU.HVBeamCounterLatched = 1;

		PPU.VBeamPosLatched = (uint16_t) V_COUNTER;

		// From byuu:
		// All dots are 4 cycles long, except dots 322 and 326. dots 322 and 326 are 6 cycles long.
		// This holds true for all scanlines except scanline 240 on non-interlace odd frames.
		// The reason for this is because this scanline is only 1360 cycles long,
		// instead of 1364 like all other scanlines.
		// This makes the effective range of hscan_pos 0-339 at all times.
		int32_t hc = CYCLES;

		if (Timings.H_Max == Timings.H_Max_Master) // 1364
		{
			if (hc >= 1292)
				hc -= (ONE_DOT_CYCLE / 2);
			if (hc >= 1308)
				hc -= (ONE_DOT_CYCLE / 2);
		}

		PPU.HBeamPosLatched = (uint16_t) (hc / ONE_DOT_CYCLE);

		Memory.FillRAM[0x213f] |= 0x40;
	}

	if (V_COUNTER > PPU.GunVLatch || (V_COUNTER == PPU.GunVLatch && CYCLES >= PPU.GunHLatch * ONE_DOT_CYCLE))
		PPU.GunVLatch = 1000;
}

static inline void TryGunLatch(bool8 force)
{
	if (V_COUNTER > PPU.GunVLatch || (V_COUNTER == PPU.GunVLatch && CYCLES >= PPU.GunHLatch * ONE_DOT_CYCLE))
	{
		if (force || (Memory.FillRAM[0x4213] & 0x80))
		{
			PPU.HVBeamCounterLatched = 1;
			PPU.VBeamPosLatched      = (uint16_t) PPU.GunVLatch;
			PPU.HBeamPosLatched      = (uint16_t) PPU.GunHLatch;
			Memory.FillRAM[0x213f] |= 0x40;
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
		else if (PPU.VTimerEnabled && CPU.V_Counter == PPU.VTimerPosition)
			SetIRQSource(PPU_IRQ_SOURCE);
	}
}

void CheckMissingHTimerHalt(int32_t hc_from, int32_t range)
{
	if (PPU.HTimerEnabled && (PPU.HTimerPosition >= hc_from) && (PPU.HTimerPosition < (hc_from + range)))
	{
		if (!PPU.VTimerEnabled)
			CPU.IRQPending = 1;
		else if (PPU.VTimerEnabled && CPU.V_Counter == PPU.VTimerPosition)
			CPU.IRQPending = 1;
	}
}

void CheckMissingHTimerRange(int32_t hc_from, int32_t range)
{
	if (PPU.HTimerEnabled && (PPU.HTimerPosition >= hc_from) && (PPU.HTimerPosition < (hc_from + range)))
	{
		if (!PPU.VTimerEnabled)
			SetIRQSource(PPU_IRQ_SOURCE);
		else if (PPU.VTimerEnabled && CPU.V_Counter == PPU.VTimerPosition)
			SetIRQSource(PPU_IRQ_SOURCE);
	}
}

static inline void DeleteHTimerEvent()
{
	switch (CPU.WhichEvent)
	{
	case HC_IRQ_1_3_EVENT:
		CPU.WhichEvent = HC_HDMA_START_EVENT;
		CPU.NextEvent  = Timings.HDMAStart;
		break;

	case HC_IRQ_3_5_EVENT:
		CPU.WhichEvent = HC_HCOUNTER_MAX_EVENT;
		CPU.NextEvent  = Timings.H_Max;
		break;

	case HC_IRQ_5_7_EVENT:
		CPU.WhichEvent = HC_HDMA_INIT_EVENT;
		CPU.NextEvent  = Timings.HDMAInit;
		break;

	case HC_IRQ_7_9_EVENT:
		CPU.WhichEvent = HC_RENDER_EVENT;
		CPU.NextEvent  = Timings.RenderPos;
		break;

	case HC_IRQ_9_A_EVENT:
		CPU.WhichEvent = HC_WRAM_REFRESH_EVENT;
		CPU.NextEvent  = Timings.WRAMRefreshPos;
		break;

	case HC_IRQ_A_1_EVENT:
		CPU.WhichEvent = HC_HBLANK_START_EVENT;
		CPU.NextEvent  = Timings.HBlankStart;
		break;
	}
}

void UpdateHVTimerPosition()
{
	// IRQ_read
	PPU.HTimerPosition = PPU.IRQHBeamPos * ONE_DOT_CYCLE;

	if (Timings.H_Max == Timings.H_Max_Master) // 1364
	{
		if (PPU.IRQHBeamPos > 322)
			PPU.HTimerPosition += (ONE_DOT_CYCLE / 2);
		if (PPU.IRQHBeamPos > 326)
			PPU.HTimerPosition += (ONE_DOT_CYCLE / 2);
	}

	PPU.VTimerPosition = PPU.IRQVBeamPos;

	if (PPU.HTimerEnabled)
	{
		if (!PPU.VTimerEnabled || (PPU.VTimerEnabled && V_COUNTER == PPU.VTimerPosition))
		{
			if (PPU.HTimerPosition >= CYCLES && PPU.HTimerPosition < CPU.NextEvent && PPU.HTimerPosition < Timings.H_Max)
			{
				CPU.NextEvent = PPU.HTimerPosition;

				switch (CPU.WhichEvent)
				{
				case HC_HDMA_START_EVENT:
					CPU.WhichEvent = HC_IRQ_1_3_EVENT;
					break;

				case HC_HCOUNTER_MAX_EVENT:
					CPU.WhichEvent = HC_IRQ_3_5_EVENT;
					break;

				case HC_HDMA_INIT_EVENT:
					CPU.WhichEvent = HC_IRQ_5_7_EVENT;
					break;

				case HC_RENDER_EVENT:
					CPU.WhichEvent = HC_IRQ_7_9_EVENT;
					break;

				case HC_WRAM_REFRESH_EVENT:
					CPU.WhichEvent = HC_IRQ_9_A_EVENT;
					break;

				case HC_HBLANK_START_EVENT:
					CPU.WhichEvent = HC_IRQ_A_1_EVENT;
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
	else if (!PPU.HTimerEnabled && PPU.VTimerEnabled && V_COUNTER == PPU.VTimerPosition && CYCLES < (Timings.H_Max - ONE_DOT_CYCLE * 3))
	{
		DeleteHTimerEvent();
		SetIRQSource(PPU_IRQ_SOURCE);
	}
	else
		DeleteHTimerEvent();
}

void FixColourBrightness()
{
	IPPU.XB = mul_brightness[PPU.Brightness];

	for (int i = 0; i < 256; i++)
	{
		IPPU.Red[i]          = IPPU.XB[(PPU.CGDATA[i]) & 0x1f];
		IPPU.Green[i]        = IPPU.XB[(PPU.CGDATA[i] >> 5) & 0x1f];
		IPPU.Blue[i]         = IPPU.XB[(PPU.CGDATA[i] >> 10) & 0x1f];
		IPPU.ScreenColors[i] = BUILD_PIXEL(IPPU.Red[i], IPPU.Green[i], IPPU.Blue[i]);
	}
}

void SetPPU(uint8_t Byte, uint16_t Address)
{
	// MAP_PPU: $2000-$3FFF

	if (CPU.InDMAorHDMA)
	{
		if (CPU.CurrentDMAorHDMAChannel >= 0 && DMA[CPU.CurrentDMAorHDMAChannel].ReverseTransfer)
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
		CPU.ssmp_sync = true;
		APUMainLoop();
		CPU.ssmp_sync = false;
		IAPU.RAM[0xf4 + (Address & 3)] = Byte;
	}
	else if (Address <= 0x2183)
	{
		switch (Address)
		{
		case 0x2100: // INIDISP
			if (Byte != Memory.FillRAM[0x2100])
			{
				FLUSH_REDRAW();

				if (PPU.Brightness != (Byte & 0xf))
				{
					IPPU.ColorsChanged               = true;
					IPPU.DirectColourMapsNeedRebuild = true;
					PPU.Brightness                   = Byte & 0xf;
					FixColourBrightness();
					if (PPU.Brightness > IPPU.MaxBrightness)
						IPPU.MaxBrightness = PPU.Brightness;
				}

				if ((Memory.FillRAM[0x2100] & 0x80) != (Byte & 0x80))
				{
					IPPU.ColorsChanged = true;
					PPU.ForcedBlanking = (Byte >> 7) & 1;
				}
			}

			if ((Memory.FillRAM[0x2100] & 0x80) && V_COUNTER == PPU.ScreenHeight + FIRST_VISIBLE_LINE)
			{
				PPU.OAMAddr = PPU.SavedOAMAddr;

				uint8_t tmp = 0;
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
			if (Byte != Memory.FillRAM[0x2101])
			{
				FLUSH_REDRAW();
				PPU.OBJNameBase   = (Byte & 3) << 14;
				PPU.OBJNameSelect = ((Byte >> 3) & 3) << 13;
				PPU.OBJSizeSelect = (Byte >> 5) & 7;
				IPPU.OBJChanged   = true;
			}

			break;

		case 0x2102: // OAMADDL
			PPU.OAMAddr      = ((Memory.FillRAM[0x2103] & 1) << 8) | Byte;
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
			PPU.OAMAddr             = ((Byte & 1) << 8) | Memory.FillRAM[0x2102];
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
			REGISTER_2104(Byte);
			break;

		case 0x2105: // BGMODE
			if (Byte != Memory.FillRAM[0x2105])
			{
				FLUSH_REDRAW();
				PPU.BG[0].BGSize = (Byte >> 4) & 1;
				PPU.BG[1].BGSize = (Byte >> 5) & 1;
				PPU.BG[2].BGSize = (Byte >> 6) & 1;
				PPU.BG[3].BGSize = (Byte >> 7) & 1;
				PPU.BGMode       = Byte & 7;
				// BJ: BG3Priority only takes effect if BGMode == 1 and the bit is set
				PPU.BG3Priority = ((Byte & 0x0f) == 0x09);
				if (PPU.BGMode == 5 || PPU.BGMode == 6)
					IPPU.Interlace = Memory.FillRAM[0x2133] & 1;
				else
					IPPU.Interlace = 0;
			}

			break;

		case 0x2106: // MOSAIC
			if (Byte != Memory.FillRAM[0x2106])
			{
				FLUSH_REDRAW();
				PPU.MosaicStart = V_COUNTER;
				if (PPU.MosaicStart > PPU.ScreenHeight)
					PPU.MosaicStart = 0;
				PPU.Mosaic      = (Byte >> 4) + 1;
				PPU.BGMosaic[0] = (Byte & 1);
				PPU.BGMosaic[1] = (Byte & 2);
				PPU.BGMosaic[2] = (Byte & 4);
				PPU.BGMosaic[3] = (Byte & 8);
			}

			break;

		case 0x2107: // BG1SC
			if (Byte != Memory.FillRAM[0x2107])
			{
				FLUSH_REDRAW();
				PPU.BG[0].SCSize = Byte & 3;
				PPU.BG[0].SCBase = (Byte & 0x7c) << 8;
			}

			break;

		case 0x2108: // BG2SC
			if (Byte != Memory.FillRAM[0x2108])
			{
				FLUSH_REDRAW();
				PPU.BG[1].SCSize = Byte & 3;
				PPU.BG[1].SCBase = (Byte & 0x7c) << 8;
			}

			break;

		case 0x2109: // BG3SC
			if (Byte != Memory.FillRAM[0x2109])
			{
				FLUSH_REDRAW();
				PPU.BG[2].SCSize = Byte & 3;
				PPU.BG[2].SCBase = (Byte & 0x7c) << 8;
			}

			break;

		case 0x210a: // BG4SC
			if (Byte != Memory.FillRAM[0x210a])
			{
				FLUSH_REDRAW();
				PPU.BG[3].SCSize = Byte & 3;
				PPU.BG[3].SCBase = (Byte & 0x7c) << 8;
			}

			break;

		case 0x210b: // BG12NBA
			if (Byte != Memory.FillRAM[0x210b])
			{
				FLUSH_REDRAW();
				PPU.BG[0].NameBase = (Byte & 7) << 12;
				PPU.BG[1].NameBase = ((Byte >> 4) & 7) << 12;
			}

			break;

		case 0x210c: // BG34NBA
			if (Byte != Memory.FillRAM[0x210c])
			{
				FLUSH_REDRAW();
				PPU.BG[2].NameBase = (Byte & 7) << 12;
				PPU.BG[3].NameBase = ((Byte >> 4) & 7) << 12;
			}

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
			PPU.VMA.High = (Byte & 0x80) == 0 ? false : true;
			switch (Byte & 3)
			{
			case 0:
				PPU.VMA.Increment = 1;
				break;
			case 1:
				PPU.VMA.Increment = 32;
				break;
			case 2:
				PPU.VMA.Increment = 128;
				break;
			case 3:
				PPU.VMA.Increment = 128;
				break;
			}

			if (Byte & 0x0c)
			{
				static uint16_t Shift[4]    = { 0, 5, 6, 7 };
				static uint16_t IncCount[4] = { 0, 32, 64, 128 };

				uint8_t i                  = (Byte & 0x0c) >> 2;
				PPU.VMA.FullGraphicCount = IncCount[i];
				PPU.VMA.Mask1            = IncCount[i] * 8 - 1;
				PPU.VMA.Shift            = Shift[i];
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
				IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
			}
			else
				IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));
			break;

		case 0x2117: // VMADDH
			PPU.VMA.Address &= 0x00ff;
			PPU.VMA.Address |= Byte << 8;

			if (PPU.VMA.FullGraphicCount)
			{
				uint32_t addr         = PPU.VMA.Address;
				uint32_t rem          = addr & PPU.VMA.Mask1;
				uint32_t address      = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
				IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
			}
			else
				IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));
			break;

		case 0x2118: // VMDATAL
			REGISTER_2118(Byte);
			break;

		case 0x2119: // VMDATAH
			REGISTER_2119(Byte);
			break;

		case 0x211a: // M7SEL
			if (Byte != Memory.FillRAM[0x211a])
			{
				FLUSH_REDRAW();
				PPU.Mode7Repeat = Byte >> 6;
				if (PPU.Mode7Repeat == 1)
					PPU.Mode7Repeat = 0;
				PPU.Mode7VFlip = (Byte & 2) >> 1;
				PPU.Mode7HFlip = Byte & 1;
			}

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
			REGISTER_2122(Byte);
			break;

		case 0x2123: // W12SEL
			if (Byte != Memory.FillRAM[0x2123])
			{
				FLUSH_REDRAW();
				PPU.ClipWindow1Enable[0] = !!(Byte & 0x02);
				PPU.ClipWindow1Enable[1] = !!(Byte & 0x20);
				PPU.ClipWindow2Enable[0] = !!(Byte & 0x08);
				PPU.ClipWindow2Enable[1] = !!(Byte & 0x80);
				PPU.ClipWindow1Inside[0] = !(Byte & 0x01);
				PPU.ClipWindow1Inside[1] = !(Byte & 0x10);
				PPU.ClipWindow2Inside[0] = !(Byte & 0x04);
				PPU.ClipWindow2Inside[1] = !(Byte & 0x40);
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2124: // W34SEL
			if (Byte != Memory.FillRAM[0x2124])
			{
				FLUSH_REDRAW();
				PPU.ClipWindow1Enable[2] = !!(Byte & 0x02);
				PPU.ClipWindow1Enable[3] = !!(Byte & 0x20);
				PPU.ClipWindow2Enable[2] = !!(Byte & 0x08);
				PPU.ClipWindow2Enable[3] = !!(Byte & 0x80);
				PPU.ClipWindow1Inside[2] = !(Byte & 0x01);
				PPU.ClipWindow1Inside[3] = !(Byte & 0x10);
				PPU.ClipWindow2Inside[2] = !(Byte & 0x04);
				PPU.ClipWindow2Inside[3] = !(Byte & 0x40);
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2125: // WOBJSEL
			if (Byte != Memory.FillRAM[0x2125])
			{
				FLUSH_REDRAW();
				PPU.ClipWindow1Enable[4] = !!(Byte & 0x02);
				PPU.ClipWindow1Enable[5] = !!(Byte & 0x20);
				PPU.ClipWindow2Enable[4] = !!(Byte & 0x08);
				PPU.ClipWindow2Enable[5] = !!(Byte & 0x80);
				PPU.ClipWindow1Inside[4] = !(Byte & 0x01);
				PPU.ClipWindow1Inside[5] = !(Byte & 0x10);
				PPU.ClipWindow2Inside[4] = !(Byte & 0x04);
				PPU.ClipWindow2Inside[5] = !(Byte & 0x40);
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2126: // WH0
			if (Byte != Memory.FillRAM[0x2126])
			{
				FLUSH_REDRAW();
				PPU.Window1Left          = Byte;
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2127: // WH1
			if (Byte != Memory.FillRAM[0x2127])
			{
				FLUSH_REDRAW();
				PPU.Window1Right         = Byte;
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2128: // WH2
			if (Byte != Memory.FillRAM[0x2128])
			{
				FLUSH_REDRAW();
				PPU.Window2Left          = Byte;
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2129: // WH3
			if (Byte != Memory.FillRAM[0x2129])
			{
				FLUSH_REDRAW();
				PPU.Window2Right         = Byte;
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x212a: // WBGLOG
			if (Byte != Memory.FillRAM[0x212a])
			{
				FLUSH_REDRAW();
				PPU.ClipWindowOverlapLogic[0] = (Byte & 0x03);
				PPU.ClipWindowOverlapLogic[1] = (Byte & 0x0c) >> 2;
				PPU.ClipWindowOverlapLogic[2] = (Byte & 0x30) >> 4;
				PPU.ClipWindowOverlapLogic[3] = (Byte & 0xc0) >> 6;
				PPU.RecomputeClipWindows      = true;
			}

			break;

		case 0x212b: // WOBJLOG
			if (Byte != Memory.FillRAM[0x212b])
			{
				FLUSH_REDRAW();
				PPU.ClipWindowOverlapLogic[4] = (Byte & 0x03);
				PPU.ClipWindowOverlapLogic[5] = (Byte & 0x0c) >> 2;
				PPU.RecomputeClipWindows      = true;
			}

			break;

		case 0x212c: // TM
			if (Byte != Memory.FillRAM[0x212c])
			{
				FLUSH_REDRAW();
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x212d: // TS
			if (Byte != Memory.FillRAM[0x212d])
			{
				FLUSH_REDRAW();
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x212e: // TMW
			if (Byte != Memory.FillRAM[0x212e])
			{
				FLUSH_REDRAW();
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x212f: // TSW
			if (Byte != Memory.FillRAM[0x212f])
			{
				FLUSH_REDRAW();
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2130: // CGWSEL
			if (Byte != Memory.FillRAM[0x2130])
			{
				FLUSH_REDRAW();
				PPU.RecomputeClipWindows = true;
			}

			break;

		case 0x2131: // CGADSUB
			if (Byte != Memory.FillRAM[0x2131])
			{
				FLUSH_REDRAW();
			}

			break;

		case 0x2132: // COLDATA
			if (Byte != Memory.FillRAM[0x2132])
			{
				FLUSH_REDRAW();
				if (Byte & 0x80)
					PPU.FixedColourBlue = Byte & 0x1f;
				if (Byte & 0x40)
					PPU.FixedColourGreen = Byte & 0x1f;
				if (Byte & 0x20)
					PPU.FixedColourRed = Byte & 0x1f;
			}

			break;

		case 0x2133: // SETINI
			if (Byte != Memory.FillRAM[0x2133])
			{
				if ((Memory.FillRAM[0x2133] ^ Byte) & 8)
				{
					FLUSH_REDRAW();
					IPPU.PseudoHires = Byte & 8;
				}

				if (Byte & 0x04)
				{
					uint16_t ScreenHeight = PPU.ScreenHeight;

					// Resolution changed?
					if (ScreenHeight == SNES_HEIGHT && V_COUNTER >= SNES_HEIGHT)
					{
						FLUSH_REDRAW();
						CLEAR_REDRAW();
					}

					PPU.ScreenHeight = SNES_HEIGHT_EXTENDED;
				}
				else
				{
					uint16_t ScreenHeight = PPU.ScreenHeight;

					// Resolution changed?
					if (ScreenHeight == SNES_HEIGHT_EXTENDED && V_COUNTER > SNES_HEIGHT)
						FLUSH_REDRAW();

					PPU.ScreenHeight = SNES_HEIGHT;
				}

				if ((Memory.FillRAM[0x2133] ^ Byte) & 3)
				{
					FLUSH_REDRAW();
					if ((Memory.FillRAM[0x2133] ^ Byte) & 2)
						IPPU.OBJChanged = true;
					if (PPU.BGMode == 5 || PPU.BGMode == 6)
						IPPU.Interlace = Byte & 1;
					IPPU.InterlaceOBJ = Byte & 2;
				}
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
			if (!CPU.InWRAMDMAorHDMA)
				REGISTER_2180(Byte);
			break;

		case 0x2181: // WMADDL
			if (!CPU.InWRAMDMAorHDMA)
			{
				PPU.WRAM &= 0x1ff00;
				PPU.WRAM |= Byte;
			}

			break;

		case 0x2182: // WMADDM
			if (!CPU.InWRAMDMAorHDMA)
			{
				PPU.WRAM &= 0x100ff;
				PPU.WRAM |= Byte << 8;
			}

			break;

		case 0x2183: // WMADDH
			if (!CPU.InWRAMDMAorHDMA)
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
				SetSA1(Byte, Address);
			else
				Memory.FillRAM[Address] = Byte;
			return;
		}
		else if ((Settings.Chip & BS) == BS && Address >= 0x2188 && Address <= 0x219f)
			SetBSXPPU(Byte, Address);
		else if ((Settings.Chip & S_RTC) == S_RTC && Address == 0x2801)
			SetSRTC(Byte, Address);
	}

	Memory.FillRAM[Address] = Byte;
}

uint8_t GetPPU(uint16_t Address)
{
	// MAP_PPU: $2000-$3FFF

	if (Address < 0x2100)
		return (ICPU.OpenBus);

	if (CPU.InDMAorHDMA)
	{
		if (CPU.CurrentDMAorHDMAChannel >= 0 && !DMA[CPU.CurrentDMAorHDMAChannel].ReverseTransfer)
		{
			// GetPPU() is called to read from DMA[].AAddress
			if ((Address & 0xff00) == 0x2100)
				// Cannot access to Address Bus B ($2100-$21FF) via (H)DMA
				// return (ICPU.OpenBus);
				// refer getset.h
				return 0x00; // Funaki Masakatsu Hybrid Wrestler - Tougi Denshou (J)

			else
				// $2200-$3FFF are connected to Address Bus A
				// SA1, SuperFX and SRTC are mapped here
				// I don't bother for now...
				return (ICPU.OpenBus);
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
			CPU.BranchSkip = true;
			break;
		case 2:
			break;
		case 3:
			CPU.BranchSkip = true;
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
		return (Memory.FillRAM[Address]);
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
				Memory.FillRAM[0x2134] = (uint8_t) r;
				Memory.FillRAM[0x2135] = (uint8_t) (r >> 8);
				Memory.FillRAM[0x2136] = (uint8_t) (r >> 16);
				PPU.Need16x8Mulitply   = false;
			}
			return (PPU.OpenBus1 = Memory.FillRAM[Address]);

		case 0x2137: // SLHV
			LatchCounters(0);
			return (ICPU.OpenBus);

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
			if (!BLANK_CHECK())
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
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
				}
				else
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));

				PPU.VMA.Address += PPU.VMA.Increment;
			}

			if (Settings.BlockInvalidVRAMAccess && !BLANK_CHECK())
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
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
				}
				else
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));

				PPU.VMA.Address += PPU.VMA.Increment;
			}

			if (Settings.BlockInvalidVRAMAccess && !BLANK_CHECK())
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
			FLUSH_REDRAW();
			byte = (PPU.OpenBus1 & 0x10) | PPU.RangeTimeOver | Model->_5C77;
			return (PPU.OpenBus1 = byte);

		case 0x213f: // STAT78
			TryGunLatch(false);
			PPU.VBeamFlip = PPU.HBeamFlip = 0;
			byte                          = (PPU.OpenBus2 & 0x20) | (Memory.FillRAM[0x213f] & 0xc0) | (Settings.PAL ? 0x10 : 0) | Model->_5C78;
			Memory.FillRAM[0x213f] &= ~0x40;
			return (PPU.OpenBus2 = byte);

		case 0x2180: // WMDATA
			if (!CPU.InWRAMDMAorHDMA)
			{
				byte = Memory.RAM[PPU.WRAM++];
				PPU.WRAM &= 0x1ffff;
			}
			else
				byte = ICPU.OpenBus;
			return (byte);

		default:
			return (ICPU.OpenBus);
		}
	}
	else
	{
		if ((Settings.Chip & GSU) == GSU && Address >= 0x3000 && Address <= 0x32ff)
			return (GetSuperFX(Address));
		else if (Settings.Chip == SA_1 && Address >= 0x2200)
			return (GetSA1(Address));
		else if ((Settings.Chip & BS) == BS && Address >= 0x2188 && Address <= 0x219f)
			return (GetBSXPPU(Address));
		else if ((Settings.Chip & S_RTC) == S_RTC && Address == 0x2800)
			return (GetSRTC(Address));
		else
			switch (Address)
			{
			case 0x21c2:
				if (Model->_5C77 == 2)
					return (0x20);
				return (ICPU.OpenBus);

			case 0x21c3:
				if (Model->_5C77 == 2)
					return (0);
				return (ICPU.OpenBus);

			case 0x22F1:
				return (ICPU.OpenBus);

			case 0x3303:
				return (ICPU.OpenBus);

			default:
				return (ICPU.OpenBus);
			}
	}
}

void SetCPU(uint8_t Byte, uint16_t Address)
{
	if (Address < 0x4200)
	{
		if (!CPU.InDMAorHDMA)
			CPU.Cycles += ONE_CYCLE; // XSlow

		switch (Address)
		{
		case 0x4016: // JOYSER0
			SetJoypadLatch(Byte & 1);
			break;

		case 0x4017: // JOYSER1
			return;

		default:
			break;
		}
	}
	else if ((Address & 0xff80) == 0x4300)
	{
		if (CPU.InDMAorHDMA)
			return;

		int d = (Address >> 4) & 0x7;

		switch (Address & 0xf)
		{
		case 0x0: // 0x43x0: DMAPx
			DMA[d].ReverseTransfer        = (Byte & 0x80) ? true : false;
			DMA[d].HDMAIndirectAddressing = (Byte & 0x40) ? true : false;
			DMA[d].UnusedBit43x0          = (Byte & 0x20) ? true : false;
			DMA[d].AAddressDecrement      = (Byte & 0x10) ? true : false;
			DMA[d].AAddressFixed          = (Byte & 0x08) ? true : false;
			DMA[d].TransferMode           = (Byte & 7);
			return;

		case 0x1: // 0x43x1: BBADx
			DMA[d].BAddress = Byte;
			return;

		case 0x2: // 0x43x2: A1TxL
			DMA[d].AAddress &= 0xff00;
			DMA[d].AAddress |= Byte;
			return;

		case 0x3: // 0x43x3: A1TxH
			DMA[d].AAddress &= 0xff;
			DMA[d].AAddress |= Byte << 8;
			return;

		case 0x4: // 0x43x4: A1Bx
			DMA[d].ABank       = Byte;
			HDMAMemPointers[d] = NULL;
			return;

		case 0x5: // 0x43x5: DASxL
			DMA[d].DMACount_Or_HDMAIndirectAddress &= 0xff00;
			DMA[d].DMACount_Or_HDMAIndirectAddress |= Byte;
			HDMAMemPointers[d] = NULL;
			return;

		case 0x6: // 0x43x6: DASxH
			DMA[d].DMACount_Or_HDMAIndirectAddress &= 0xff;
			DMA[d].DMACount_Or_HDMAIndirectAddress |= Byte << 8;
			HDMAMemPointers[d] = NULL;
			return;

		case 0x7: // 0x43x7: DASBx
			DMA[d].IndirectBank = Byte;
			HDMAMemPointers[d]  = NULL;
			return;

		case 0x8: // 0x43x8: A2AxL
			DMA[d].Address &= 0xff00;
			DMA[d].Address |= Byte;
			HDMAMemPointers[d] = NULL;
			return;

		case 0x9: // 0x43x9: A2AxH
			DMA[d].Address &= 0xff;
			DMA[d].Address |= Byte << 8;
			HDMAMemPointers[d] = NULL;
			return;

		case 0xa: // 0x43xa: NLTRx
			if (Byte & 0x7f)
			{
				DMA[d].LineCount = Byte & 0x7f;
				DMA[d].Repeat    = !(Byte & 0x80);
			}
			else
			{
				DMA[d].LineCount = 128;
				DMA[d].Repeat    = !!(Byte & 0x80);
			}

			return;

		case 0xb: // 0x43xb: ????x
		case 0xf: // 0x43xf: mirror of 0x43xb
			DMA[d].UnknownByte = Byte;
			return;

		default:
			break;
		}
	}
	else
	{
		uint16_t pos;

		switch (Address)
		{
		case 0x4200: // NMITIMEN
			if (Byte & 0x20)
			{
				PPU.VTimerEnabled = true;
			}
			else
				PPU.VTimerEnabled = false;

			if (Byte & 0x10)
			{
				PPU.HTimerEnabled = true;
			}
			else
				PPU.HTimerEnabled = false;

			if ((Memory.FillRAM[0x4200] ^ Byte) & 0x30)
				UpdateHVTimerPosition();

			// The case that IRQ will trigger in an instruction such as STA $4200.
			// FIXME: not true but good enough for Snes9x, I think.
			CheckMissingHTimerRange(CPU.PrevCycles, CYCLES - CPU.PrevCycles);

			if (!(Byte & 0x30))
				ClearIRQSource(PPU_IRQ_SOURCE);

			// NMI can trigger immediately during VBlank as long as NMI_read ($4210) wasn't cleard.
			if ((Byte & 0x80) && !(Memory.FillRAM[0x4200] & 0x80) && (V_COUNTER >= PPU.ScreenHeight + FIRST_VISIBLE_LINE) && (Memory.FillRAM[0x4210] & 0x80))
			{
				// FIXME: triggered at HC+=6, checked just before the final CPU cycle,
				// then, when to call OpcodeNMI()?
				CPU.Flags |= NMI_FLAG;
				Timings.NMITriggerPos = CYCLES + 6 + 6;
			}

			break;

		case 0x4201: // WRIO
			if ((Byte & 0x80) == 0 && (Memory.FillRAM[0x4213] & 0x80) == 0x80)
				LatchCounters(1);
			else
				TryGunLatch((Byte & 0x80) ? true : false);
			Memory.FillRAM[0x4201] = Memory.FillRAM[0x4213] = Byte;
			break;

		case 0x4202: // WRMPYA
			break;

		case 0x4203: // WRMPYB
		{
			uint32_t res = Memory.FillRAM[0x4202] * Byte;
			// FIXME: The update occurs 8 machine cycles after $4203 is set.
			Memory.FillRAM[0x4216] = (uint8_t) res;
			Memory.FillRAM[0x4217] = (uint8_t) (res >> 8);
			break;
		}

		case 0x4204: // WRDIVL
		case 0x4205: // WRDIVH
			break;

		case 0x4206: // WRDIVB
		{
			uint16_t a   = Memory.FillRAM[0x4204] + (Memory.FillRAM[0x4205] << 8);
			uint16_t div = Byte ? a / Byte : 0xffff;
			uint16_t rem = Byte ? a % Byte : a;
			// FIXME: The update occurs 16 machine cycles after $4206 is set.
			Memory.FillRAM[0x4214] = (uint8_t) div;
			Memory.FillRAM[0x4215] = div >> 8;
			Memory.FillRAM[0x4216] = (uint8_t) rem;
			Memory.FillRAM[0x4217] = rem >> 8;
			break;
		}

		case 0x4207: // HTIMEL
			pos             = PPU.IRQHBeamPos;
			PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff00) | Byte;
			if (PPU.IRQHBeamPos != pos && PPU.HTimerEnabled)
				UpdateHVTimerPosition();
			break;

		case 0x4208: // HTIMEH
			pos             = PPU.IRQHBeamPos;
			PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff) | ((Byte & 1) << 8);
			if (PPU.IRQHBeamPos != pos && PPU.HTimerEnabled)
				UpdateHVTimerPosition();
			break;

		case 0x4209: // VTIMEL
			pos             = PPU.IRQVBeamPos;
			PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff00) | Byte;
			if (PPU.IRQVBeamPos != pos && PPU.VTimerEnabled)
				UpdateHVTimerPosition();
			break;

		case 0x420a: // VTIMEH
			pos             = PPU.IRQVBeamPos;
			PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff) | ((Byte & 1) << 8);
			if (PPU.IRQVBeamPos != pos && PPU.VTimerEnabled)
				UpdateHVTimerPosition();
			break;

		case 0x420b: // MDMAEN
			if (CPU.InDMAorHDMA)
				return;
			// XXX: Not quite right...
			if (Byte)
				CPU.Cycles += Timings.DMACPUSync;
			if (Byte & 0x01)
				DoDMA(0);
			if (Byte & 0x02)
				DoDMA(1);
			if (Byte & 0x04)
				DoDMA(2);
			if (Byte & 0x08)
				DoDMA(3);
			if (Byte & 0x10)
				DoDMA(4);
			if (Byte & 0x20)
				DoDMA(5);
			if (Byte & 0x40)
				DoDMA(6);
			if (Byte & 0x80)
				DoDMA(7);
			break;

		case 0x420c: // HDMAEN
			if (CPU.InDMAorHDMA)
				return;
			Memory.FillRAM[0x420c] = Byte;
			// Yoshi's Island, Genjyu Ryodan, Mortal Kombat, Tales of Phantasia
			PPU.HDMA = Byte & ~PPU.HDMAEnded;
			break;

		case 0x420d: // MEMSEL
			if ((Byte & 1) != (Memory.FillRAM[0x420d] & 1))
			{
				if (Byte & 1)
					CPU.FastROMSpeed = ONE_CYCLE;
				else
					CPU.FastROMSpeed = SLOW_ONE_CYCLE;

				FixROMSpeed();
			}

			break;

		case 0x4210: // RDNMI
			return;

		case 0x4211: // TIMEUP
			return;

		case 0x4212: // HVBJOY
		case 0x4213: // RDIO
		case 0x4214: // RDDIVL
		case 0x4215: // RDDIVH
		case 0x4216: // RDMPYL
		case 0x4217: // RDMPYH
		case 0x4218: // JOY1L
		case 0x4219: // JOY1H
		case 0x421a: // JOY2L
		case 0x421b: // JOY2H
		case 0x421c: // JOY3L
		case 0x421d: // JOY3H
		case 0x421e: // JOY4L
		case 0x421f: // JOY4H
			return;

		default:
			if ((Settings.Chip & SPC7110) == SPC7110 && Address >= 0x4800)
				SetSPC7110(Byte, Address);
			else if (Settings.Chip == S_DD1 && Address >= 0x4804 && Address <= 0x4807)
				SetSDD1MemoryMap(Address - 0x4804, Byte & 7);

			break;
		}
	}

	Memory.FillRAM[Address] = Byte;
}

uint8_t GetCPU(uint16_t Address)
{
	if (Address < 0x4200)
	{
#ifdef SNES_JOY_READ_CALLBACKS
		extern bool8 pad_read;
		if (Address == 0x4016 || Address == 0x4017)
		{
			OnSNESPadRead();
			pad_read = true;
		}
#endif

		if (!CPU.InDMAorHDMA)
			CPU.Cycles += ONE_CYCLE; // XSlow

		switch (Address)
		{
		case 0x4016: // JOYSER0
		case 0x4017: // JOYSER1
			return (ReadJOYSERn(Address));

		default:
			return (ICPU.OpenBus);
		}
	}
	else if ((Address & 0xff80) == 0x4300)
	{
		if (CPU.InDMAorHDMA)
			return (ICPU.OpenBus);

		int d = (Address >> 4) & 0x7;

		switch (Address & 0xf)
		{
		case 0x0: // 0x43x0: DMAPx
			return ((DMA[d].ReverseTransfer ? 0x80 : 0) | (DMA[d].HDMAIndirectAddressing ? 0x40 : 0) | (DMA[d].UnusedBit43x0 ? 0x20 : 0) | (DMA[d].AAddressDecrement ? 0x10 : 0) | (DMA[d].AAddressFixed ? 0x08 : 0) | (DMA[d].TransferMode & 7));

		case 0x1: // 0x43x1: BBADx
			return (DMA[d].BAddress);

		case 0x2: // 0x43x2: A1TxL
			return (DMA[d].AAddress & 0xff);

		case 0x3: // 0x43x3: A1TxH
			return (DMA[d].AAddress >> 8);

		case 0x4: // 0x43x4: A1Bx
			return (DMA[d].ABank);

		case 0x5: // 0x43x5: DASxL
			return (DMA[d].DMACount_Or_HDMAIndirectAddress & 0xff);

		case 0x6: // 0x43x6: DASxH
			return (DMA[d].DMACount_Or_HDMAIndirectAddress >> 8);

		case 0x7: // 0x43x7: DASBx
			return (DMA[d].IndirectBank);

		case 0x8: // 0x43x8: A2AxL
			return (DMA[d].Address & 0xff);

		case 0x9: // 0x43x9: A2AxH
			return (DMA[d].Address >> 8);

		case 0xa: // 0x43xa: NLTRx
			return (DMA[d].LineCount ^ (DMA[d].Repeat ? 0x00 : 0x80));

		case 0xb: // 0x43xb: ????x
		case 0xf: // 0x43xf: mirror of 0x43xb
			return (DMA[d].UnknownByte);

		default:
			return (ICPU.OpenBus);
		}
	}
	else
	{
		uint8_t byte;

		switch (Address)
		{
		case 0x4210: // RDNMI
			CPU.WaitAddress        = CPU.PBPCAtOpcodeStart;
			byte                   = Memory.FillRAM[0x4210];
			Memory.FillRAM[0x4210] = Model->_5A22;
			return ((byte & 0x80) | (ICPU.OpenBus & 0x70) | Model->_5A22);

		case 0x4211: // TIMEUP
			byte = (CPU.IRQActive & PPU_IRQ_SOURCE) ? 0x80 : 0;
			ClearIRQSource(PPU_IRQ_SOURCE);
			return (byte | (ICPU.OpenBus & 0x7f));

		case 0x4212: // HVBJOY
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
			return (REGISTER_4212() | (ICPU.OpenBus & 0x3e));

		case 0x4213: // RDIO
			return (Memory.FillRAM[0x4213]);

		case 0x4214: // RDDIVL
		case 0x4215: // RDDIVH
		case 0x4216: // RDMPYL
		case 0x4217: // RDMPYH
			return (Memory.FillRAM[Address]);

		case 0x4218: // JOY1L
		case 0x4219: // JOY1H
		case 0x421a: // JOY2L
		case 0x421b: // JOY2H
		case 0x421c: // JOY3L
		case 0x421d: // JOY3H
		case 0x421e: // JOY4L
		case 0x421f: // JOY4H
#ifdef SNES_JOY_READ_CALLBACKS
			extern bool8 pad_read;
			if (Memory.FillRAM[0x4200] & 1)
			{
				OnSNESPadRead();
				pad_read = true;
			}
#endif
			return (Memory.FillRAM[Address]);

		default:
			if ((Settings.Chip & SPC7110) == SPC7110 && Address >= 0x4800)
				return (GetSPC7110(Address));
			if (Settings.Chip == S_DD1 && Address >= 0x4800 && Address <= 0x4807)
				return (Memory.FillRAM[Address]);

			return (ICPU.OpenBus);
		}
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

	PPU.OBJThroughMain = false;
	PPU.OBJThroughSub  = false;
	PPU.OBJAddition    = false;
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
	PPU.HTimerPosition = Timings.H_Max + 1;
	PPU.VTimerPosition = Timings.V_Max + 1;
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

	PPU.Mosaic      = 0;
	PPU.BGMosaic[0] = false;
	PPU.BGMosaic[1] = false;
	PPU.BGMosaic[2] = false;
	PPU.BGMosaic[3] = false;

	PPU.Window1Left          = 1;
	PPU.Window1Right         = 0;
	PPU.Window2Left          = 1;
	PPU.Window2Right         = 0;
	PPU.RecomputeClipWindows = true;

	for (int c = 0; c < 6; c++)
	{
		PPU.ClipCounts[c]             = 0;
		PPU.ClipWindowOverlapLogic[c] = CLIP_OR;
		PPU.ClipWindow1Enable[c]      = false;
		PPU.ClipWindow2Enable[c]      = false;
		PPU.ClipWindow1Inside[c]      = true;
		PPU.ClipWindow2Inside[c]      = true;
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
	IPPU.FrameCount                  = 0;
	IPPU.RenderedFramesCount         = 0;
	IPPU.DisplayedRenderedFrameCount = 0;
	IPPU.SkippedFrames               = 0;
	IPPU.FrameSkip                   = 0;

	FixColourBrightness();

	for (int c = 0; c < 0x8000; c += 0x100)
		memset(&Memory.FillRAM[c], c >> 8, 0x100);
	memset(&Memory.FillRAM[0x2100], 0, 0x100);
	memset(&Memory.FillRAM[0x4200], 0, 0x100);
	memset(&Memory.FillRAM[0x4000], 0, 0x100);

	Memory.FillRAM[0x4201] = Memory.FillRAM[0x4213] = 0xff;

	// uosnes added
	for (int y = 0; y < MAX_SNES_HEIGHT; y++)
		memset(GFX.Screen + y * GFX.RealPPL, 0, MAX_SNES_WIDTH * sizeof(uint16_t));

	memset(GFX.ZBuffer, 0, GFX.ScreenSize);
	memset(GFX.SubZBuffer, 0, GFX.ScreenSize);
}
