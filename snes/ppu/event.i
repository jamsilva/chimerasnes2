void CONCAT(DoHEventProcessing, SUFFIX)(void)
{
	CPU.WaitCounter++;

	switch (CPUExtra.WhichEvent)
	{
		case HBLANK_START_EVENT:
			if (PPU.HDMA && CPUExtra.VCounter <= PPU.ScreenHeight)
				PPU.HDMA = DoHDMA(PPU.HDMA);

			break;
		case HBLANK_END_EVENT:
			RUN_FX
			APUExecute();
			CPUExtra.Cycles -= Timings.HMax;
			APUSetReferenceTime(CPUExtra.Cycles);
			CPUExtra.VCounter++;

			if (CPUExtra.VCounter <= PPU.ScreenHeight)
				ApplyDeferredRegs();

			if (CPUExtra.VCounter == FIRST_VISIBLE_LINE)
			{
				StartScreenRefresh();
			}
			else if (CPUExtra.VCounter == PPU.ScreenHeight + FIRST_VISIBLE_LINE) /* Start of V-blank */
			{
				EndScreenRefresh();
				PPU.HDMA = 0;
				PPU.ForcedBlanking = (Memory->FillRAM[0x2100] >> 7) & 1; /* Bits 7 and 6 of $4212 are computed when read in GetPPU. */

				if (!PPU.ForcedBlanking)
				{
					uint8_t tmp = 0;
					PPU.OAMAddr = PPU.SavedOAMAddr;

					if (PPU.OAMPriorityRotation)
						tmp = (PPU.OAMAddr & 0xFE) >> 1;

					if ((PPU.OAMFlip & 1) || PPU.FirstSprite != tmp)
					{
						PPU.FirstSprite = tmp;
						IPPU.OBJChanged = true;
					}

					PPU.OAMFlip = 0;
				}

				Memory->FillRAM[0x4210] = 0x80 | CPU_VER;

				if (Memory->FillRAM[0x4200] & 0x80)
				{
					CPU.Flags |= NMI_FLAG;
					Timings.NMITriggerPos = TWO_CYCLES;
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
				Memory->FillRAM[0x213f] ^= 0x80;
				PPU.RangeTimeOver = 0;
				Memory->FillRAM[0x4210] = CPU_VER;
				CPU.Flags = (CPU.Flags | SCAN_KEYS_FLAG) & ~NMI_FLAG;
				Timings.NMITriggerPos = 0xffff;
				StartHDMA();
			}

			if (PPU.VTimerEnabled && !PPU.HTimerEnabled && CPUExtra.VCounter == PPU.IRQVBeamPos)
				CPUSetIRQSource(PPU_IRQ_SOURCE);

			CPUExtra.NextEvent = -1;

			if (CPUExtra.VCounter >= FIRST_VISIBLE_LINE && CPUExtra.VCounter < PPU.ScreenHeight + FIRST_VISIBLE_LINE)
				RenderLine(CPUExtra.VCounter - FIRST_VISIBLE_LINE);

			break;
		case HTIMER_BEFORE_EVENT:
		case HTIMER_AFTER_EVENT:
			if (PPU.HTimerEnabled && (!PPU.VTimerEnabled || CPUExtra.VCounter == PPU.IRQVBeamPos))
				CPUSetIRQSource(PPU_IRQ_SOURCE);

			break;
	}

	Reschedule();
}
