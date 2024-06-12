void CONCAT(DoHEventProcessing, SUFFIX)(void)
{
	CPU.WaitCounter = 1;

	switch (CPUExtra.WhichEvent)
	{
		case HC_HBLANK_START_EVENT:
			CheckMissingHTimerPosition(Timings.HBlankStart);
			break;
		case HC_HDMA_START_EVENT:
			CheckMissingHTimerPosition(Timings.HDMAStart);

			if (PPU.HDMA && CPUExtra.VCounter <= PPU.ScreenHeight)
				PPU.HDMA = DoHDMA(PPU.HDMA);

			break;
		case HC_HCOUNTER_MAX_EVENT:
			RUN_FX
			CPUExtra.Cycles -= Timings.HMax;
			APU.Cycles -= Timings.HMax;
			EXT.NextAPUTimerPos -= Timings.HMax;

			if ((Timings.NMITriggerPos != 0xffff) && (Timings.NMITriggerPos >= Timings.HMax))
				Timings.NMITriggerPos -= Timings.HMax;

			CheckMissingHTimerPosition(CPUExtra.NextEvent);
			CPUExtra.VCounter++;

			if (CPUExtra.VCounter == FIRST_VISIBLE_LINE)
			{
				StartScreenRefresh();
			}
			else if (CPUExtra.VCounter == PPU.ScreenHeight + FIRST_VISIBLE_LINE)
			{
				EndScreenRefresh(); /* Start of V-Blank */
				PPU.HDMA = 0;
				IPPU.MaxBrightness = PPU.Brightness;
				PPU.ForcedBlanking = (Memory->FillRAM[0x2100] >> 7) & 1; /* Bits 7 and 6 of $4212 are computed when read in GetPPU. */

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

				Memory->FillRAM[0x4210] = 0x80 | CPU_VER;

				if (Memory->FillRAM[0x4200] & 0x80)
				{
					CPU.Flags |= NMI_FLAG; /* FIXME: triggered at HC=6, checked just before the final CPU cycle, then, when to call OpcodeNMI()? */
					Timings.NMITriggerPos = 6 + 6;
				}
			}
			else if (CPUExtra.VCounter == PPU.ScreenHeight + 3)
			{
				if (Memory->FillRAM[0x4200] & 1)
					DoAutoJoypad();
			}
			else if (CPUExtra.VCounter >= Timings.VMax)
			{
				CPUExtra.VCounter = 0;
				Timings.InterlaceField = !Timings.InterlaceField;

				/* From byuu:
				 * [NTSC]
				 * interlace mode has 525 scanlines: 263 on the even frame, and 262 on the odd.
				 * non-interlace mode has 524 scanlines: 262 scanlines on both even and odd frames.
				 * [PAL] <PAL info is unverified on hardware>
				 * interlace mode has 625 scanlines: 313 on the even frame, and 312 on the odd.
				 * non-interlace mode has 624 scanlines: 312 scanlines on both even and odd frames. */
				if (IPPU.Interlace && !Timings.InterlaceField)
					Timings.VMax = Timings.VMaxMaster + 1; /* 263 (NTSC), 313?(PAL) */
				else
					Timings.VMax = Timings.VMaxMaster;     /* 262 (NTSC), 312?(PAL) */

				Memory->FillRAM[0x213f] = ((uint8_t) Timings.InterlaceField << 7) | (Memory->FillRAM[0x213f] & 0x7f);
				PPU.RangeTimeOver = 0;
				Memory->FillRAM[0x4210] = CPU_VER;
				CPU.Flags &= ~NMI_FLAG; /* FIXME: reading $4210 will wait 2 cycles, then perform reading, then wait 4 more cycles. */
				Timings.NMITriggerPos = 0xffff;
				CPU.Flags |= SCAN_KEYS_FLAG;
			}

			/* From byuu:
			 * In non-interlace mode, there are 341 dots per scanline, and 262 scanlines per frame.
			 * On odd frames, scanline 240 is one dot short.
			 * In interlace mode, there are always 341 dots per scanline. Even frames have 263 scanlines,
			 * and odd frames have 262 scanlines.
			 * Interlace mode scanline 240 on odd frames is not missing a dot. */
			if (CPUExtra.VCounter == 240 && !IPPU.Interlace && Timings.InterlaceField) /* V = 240 */
				Timings.HMax = SNES_CYCLES_PER_SCANLINE - ONE_DOT_CYCLE;               /* HC = 1360 */
			else
				Timings.HMax = SNES_CYCLES_PER_SCANLINE;                               /* HC = 1364 */

			if (CPUExtra.VCounter != 240 || IPPU.Interlace || !Timings.InterlaceField) /* V = 240 */
			{
				if (Timings.WRAMRefreshPos == SNES_WRAM_REFRESH_HC - ONE_DOT_CYCLE)    /* HC = 534 */
					Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC;                     /* HC = 538 */
				else
					Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC - ONE_DOT_CYCLE;     /* HC = 534 */
			}

			CheckMissingHTimerPosition(0);

			if (PPU.VTimerEnabled && !PPU.HTimerEnabled && CPUExtra.VCounter == PPU.VTimerPosition)
				CPUSetIRQSource(PPU_IRQ_SOURCE);

			CPUExtra.NextEvent = -1;
			break;
		case HC_HDMA_INIT_EVENT:
			CheckMissingHTimerPosition(SNES_HDMA_INIT_HC);

			if (CPUExtra.VCounter == 0)
				StartHDMA();

			break;
		case HC_RENDER_EVENT:
			CheckMissingHTimerPosition(SNES_RENDER_START_HC);

			if (CPUExtra.VCounter >= FIRST_VISIBLE_LINE && CPUExtra.VCounter < PPU.ScreenHeight + FIRST_VISIBLE_LINE)
				RenderLine((uint8_t) (CPUExtra.VCounter - FIRST_VISIBLE_LINE));

			break;
		case HC_WRAM_REFRESH_EVENT:
			CheckMissingHTimerRange(Timings.WRAMRefreshPos, SNES_WRAM_REFRESH_CYCLES);

			if (!CPUExtra.InDMAorHDMA)
				CPUAddCycles(SNES_WRAM_REFRESH_CYCLES);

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
