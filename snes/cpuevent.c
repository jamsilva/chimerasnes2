#include "chisnes.h"
#include "memmap.h"
#include "dma.h"
#include "soundux.h"
#include "apu.h"
#include "fxemu.h"
#include "ppu.h"
#include "cpuexec.h"

void SetIRQSource(uint32_t source)
{
	CPU.IRQActive |= source;
	CPU.Flags |= IRQ_FLAG;
	CPU.IRQPending = Timings.IRQPendCount;

	if (CheckIRQ() && CPU.WaitingForInterrupt)
	{
		// Force IRQ to trigger immediately after WAI -
		// Final Fantasy Mystic Quest crashes without this.
		CPU.IRQPending          = 0;
		CPU.WaitingForInterrupt = false;
		ICPU.Registers.PCw++;
	}
}

void ClearIRQSource(uint32_t source)
{
	CPU.IRQActive &= ~source;

	if (!CPU.IRQActive)
		CPU.Flags &= ~IRQ_FLAG;
}

static inline void Reschedule()
{
	uint8_t next = 0;
	int32_t hpos = 0;

	switch (CPU.WhichEvent)
	{
		case HC_HBLANK_START_EVENT:
		case HC_IRQ_1_3_EVENT:
			next = HC_HDMA_START_EVENT;
			hpos = Timings.HDMAStart;
			break;
		case HC_HDMA_START_EVENT:
		case HC_IRQ_3_5_EVENT:
			next = HC_HCOUNTER_MAX_EVENT;
			hpos = Timings.H_Max;
			break;
		case HC_HCOUNTER_MAX_EVENT:
		case HC_IRQ_5_7_EVENT:
			next = HC_HDMA_INIT_EVENT;
			hpos = Timings.HDMAInit;
			break;
		case HC_HDMA_INIT_EVENT:
		case HC_IRQ_7_9_EVENT:
			next = HC_RENDER_EVENT;
			hpos = Timings.RenderPos;
			break;
		case HC_RENDER_EVENT:
		case HC_IRQ_9_A_EVENT:
			next = HC_WRAM_REFRESH_EVENT;
			hpos = Timings.WRAMRefreshPos;
			break;
		case HC_WRAM_REFRESH_EVENT:
		case HC_IRQ_A_1_EVENT:
			next = HC_HBLANK_START_EVENT;
			hpos = Timings.HBlankStart;
			break;
	}

	if (PPU.HTimerEnabled && ((int32_t) PPU.HTimerPosition > CPU.NextEvent) && ((int32_t) PPU.HTimerPosition < hpos) && (!PPU.VTimerEnabled || (PPU.VTimerEnabled && CPU.V_Counter == PPU.IRQVBeamPos)))
	{
		hpos = (int32_t) PPU.HTimerPosition;

		switch (next)
		{
			case HC_HDMA_START_EVENT:
				next = HC_IRQ_1_3_EVENT;
				break;
			case HC_HCOUNTER_MAX_EVENT:
				next = HC_IRQ_3_5_EVENT;
				break;
			case HC_HDMA_INIT_EVENT:
				next = HC_IRQ_5_7_EVENT;
				break;
			case HC_RENDER_EVENT:
				next = HC_IRQ_7_9_EVENT;
				break;
			case HC_WRAM_REFRESH_EVENT:
				next = HC_IRQ_9_A_EVENT;
				break;
			case HC_HBLANK_START_EVENT:
				next = HC_IRQ_A_1_EVENT;
				break;
		}
	}

	CPU.NextEvent  = hpos;
	CPU.WhichEvent = next;
}

void DoHEventProcessing()
{
	CPU.WaitCounter = 1;

	switch (CPU.WhichEvent)
	{
		case HC_HBLANK_START_EVENT:
			CheckMissingHTimerPosition(Timings.HBlankStart);
			break;
		case HC_HDMA_START_EVENT:
			CheckMissingHTimerPosition(Timings.HDMAStart);

			if (PPU.HDMA && CPU.V_Counter <= PPU.ScreenHeight)
				PPU.HDMA = DoHDMA(PPU.HDMA);

			break;
		case HC_HCOUNTER_MAX_EVENT:
			if (Settings.Chip == GSU)
				SuperFXExec(false);

			CPU.Cycles -= Timings.H_Max;
			APU.Cycles -= Timings.H_Max;
			EXT.NextAPUTimerPos -= Timings.H_Max;

			if ((Timings.NMITriggerPos != 0xffff) && (Timings.NMITriggerPos >= Timings.H_Max))
				Timings.NMITriggerPos -= Timings.H_Max;

			CheckMissingHTimerPosition(CPU.NextEvent);
			CPU.V_Counter++;

			if (CPU.V_Counter == FIRST_VISIBLE_LINE)
			{
				StartScreenRefresh();
			}
			else if (CPU.V_Counter == PPU.ScreenHeight + FIRST_VISIBLE_LINE)
			{
				EndScreenRefresh();
				// Start of V-blank
				PPU.HDMA = 0;
				// Bits 7 and 6 of $4212 are computed when read in GetPPU.
				IPPU.MaxBrightness = PPU.Brightness;
				PPU.ForcedBlanking = (Memory.FillRAM[0x2100] >> 7) & 1;

				if (!PPU.ForcedBlanking)
				{
					PPU.OAMAddr = PPU.SavedOAMAddr;
					{
						uint8_t tmp = 0;
						if (PPU.OAMPriorityRotation)
							tmp = (PPU.OAMAddr & 0xFE) >> 1;
						if ((PPU.OAMFlip & 1) || PPU.FirstSprite != tmp)
						{
							PPU.FirstSprite = tmp;
							IPPU.OBJChanged = true;
						}
					}
					PPU.OAMFlip = 0;
				}

				Memory.FillRAM[0x4210] = 0x80 | Model->_5A22;
				if (Memory.FillRAM[0x4200] & 0x80)
				{
					// FIXME: triggered at HC=6, checked just before the final CPU cycle,
					// then, when to call OpcodeNMI()?
					CPU.Flags |= NMI_FLAG;
					Timings.NMITriggerPos = 6 + 6;
				}
			}
			else if (CPU.V_Counter == PPU.ScreenHeight + 3)
			{
				if (Memory.FillRAM[0x4200] & 1)
					DoAutoJoypad();
			}
			else if (CPU.V_Counter >= Timings.V_Max)
			{
				CPU.V_Counter = 0;
				Timings.InterlaceField ^= 1;

				// From byuu:
				// [NTSC]
				// interlace mode has 525 scanlines: 263 on the even frame, and 262 on the odd.
				// non-interlace mode has 524 scanlines: 262 scanlines on both even and odd frames.
				// [PAL] <PAL info is unverified on hardware>
				// interlace mode has 625 scanlines: 313 on the even frame, and 312 on the odd.
				// non-interlace mode has 624 scanlines: 312 scanlines on both even and odd frames.
				if (IPPU.Interlace && !Timings.InterlaceField)
					Timings.V_Max = Timings.V_Max_Master + 1; // 263 (NTSC), 313?(PAL)
				else
					Timings.V_Max = Timings.V_Max_Master; // 262 (NTSC), 312?(PAL)

				Memory.FillRAM[0x213f] = ((uint8_t) Timings.InterlaceField << 7) | (Memory.FillRAM[0x213f] & 0x7f);
				PPU.RangeTimeOver      = 0;

				// FIXME: reading $4210 will wait 2 cycles, then perform reading, then wait 4 more cycles.
				Memory.FillRAM[0x4210] = Model->_5A22;
				CPU.Flags &= ~NMI_FLAG;
				Timings.NMITriggerPos = 0xffff;

				ICPU.Frame++;
				PPU.HVBeamCounterLatched = 0;
				CPU.Flags |= SCAN_KEYS_FLAG;
				SyncSpeed();
			}

			// From byuu:
			// In non-interlace mode, there are 341 dots per scanline, and 262 scanlines per frame.
			// On odd frames, scanline 240 is one dot short.
			// In interlace mode, there are always 341 dots per scanline. Even frames have 263 scanlines,
			// and odd frames have 262 scanlines.
			// Interlace mode scanline 240 on odd frames is not missing a dot.
			if (CPU.V_Counter == 240 && !IPPU.Interlace && Timings.InterlaceField) // V=240
				Timings.H_Max = Timings.H_Max_Master - ONE_DOT_CYCLE;              // HC=1360
			else
				Timings.H_Max = Timings.H_Max_Master; // HC=1364

			if (Model->_5A22 == 2)
			{
				if (CPU.V_Counter != 240 || IPPU.Interlace || !Timings.InterlaceField) // V=240
				{
					if (Timings.WRAMRefreshPos == SNES_WRAM_REFRESH_HC_v2 - ONE_DOT_CYCLE) // HC=534
						Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2;                  // HC=538
					else
						Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2 - ONE_DOT_CYCLE; // HC=534
				}
			}
			else
				Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v1;

			EXT.Clock += Timings.H_Max;
			CheckMissingHTimerPosition(0);
			SetVIRQ(CPU.V_Counter);
			CPU.NextEvent = -1;
			// ICPU.Scanline++;
			break;
		case HC_HDMA_INIT_EVENT:
			CheckMissingHTimerPosition(Timings.HDMAInit);

			if (CPU.V_Counter == 0)
				StartHDMA();

			break;
		case HC_RENDER_EVENT:
			CheckMissingHTimerPosition(Timings.RenderPos);

			if (CPU.V_Counter >= FIRST_VISIBLE_LINE && CPU.V_Counter < PPU.ScreenHeight + FIRST_VISIBLE_LINE)
				RenderLine((uint8_t) (CPU.V_Counter - FIRST_VISIBLE_LINE));

			break;
		case HC_WRAM_REFRESH_EVENT:
			CheckMissingHTimerRange(Timings.WRAMRefreshPos, SNES_WRAM_REFRESH_CYCLES);

			if (!CPU.InDMAorHDMA)
				CPU.Cycles += SNES_WRAM_REFRESH_CYCLES;

			break;
		case HC_IRQ_1_3_EVENT:
		case HC_IRQ_3_5_EVENT:
		case HC_IRQ_5_7_EVENT:
		case HC_IRQ_7_9_EVENT:
		case HC_IRQ_9_A_EVENT:
		case HC_IRQ_A_1_EVENT:
			CheckMissingHTimerPosition(PPU.HTimerPosition);
			break;
	}

	Reschedule();
}
