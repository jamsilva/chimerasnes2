#include "new/apu.h"
#include "new/cpu.h"
#include "new/ppu.h"

#include "fxemu.h"
#include "ppu.h"
#include "dma.h"

static inline void Reschedule(void)
{
	uint8_t next;
	int32_t hpos;

	switch (CPUExtra.WhichEvent >> IRQ_BIT)
	{
		case HC_IRQ_1_3_EVENT >> IRQ_BIT:
			if (unlikely(Memory->FillRAM[0x420c]))
			{
				next = HC_HDMA_START_EVENT;
				hpos = Timings.HDMAStart;
			}
			else
			{
				next = HC_HCOUNTER_MAX_EVENT;
				hpos = Timings.HMax;
			}

			break;
		case HC_IRQ_3_5_EVENT >> IRQ_BIT:
			next = HC_HCOUNTER_MAX_EVENT;
			hpos = Timings.HMax;
			break;
		case HC_IRQ_5_7_EVENT >> IRQ_BIT:
			if (unlikely(CPUExtra.VCounter == 0))
			{
				next = HC_HDMA_INIT_EVENT;
				hpos = SNES_HDMA_INIT_HC;
			}
			else if (CPUExtra.VCounter >= FIRST_VISIBLE_LINE && CPUExtra.VCounter < PPU.ScreenHeight + FIRST_VISIBLE_LINE)
			{
				next = HC_RENDER_EVENT;
				hpos = SNES_RENDER_START_HC;
			}
			else
			{
				next = HC_WRAM_REFRESH_EVENT;
				hpos = Timings.WRAMRefreshPos;
			}

			break;
		case HC_IRQ_7_9_EVENT >> IRQ_BIT:
			if (CPUExtra.VCounter >= FIRST_VISIBLE_LINE && CPUExtra.VCounter < PPU.ScreenHeight + FIRST_VISIBLE_LINE)
			{
				next = HC_RENDER_EVENT;
				hpos = SNES_RENDER_START_HC;
			}
			else
			{
				next = HC_WRAM_REFRESH_EVENT;
				hpos = Timings.WRAMRefreshPos;
			}

			break;
		case HC_IRQ_9_A_EVENT >> IRQ_BIT:
			next = HC_WRAM_REFRESH_EVENT;
			hpos = Timings.WRAMRefreshPos;
			break;
		default:
			next = HC_HBLANK_START_EVENT;
			hpos = Timings.HBlankStart;
			break;
	}

	if (unlikely(PPU.HTimerEnabled) && ((int32_t) PPU.HTimerPosition > CPUExtra.NextEvent) && ((int32_t) PPU.HTimerPosition < hpos) && (!PPU.VTimerEnabled || CPUExtra.VCounter == PPU.IRQVBeamPos))
	{
		hpos = (int32_t) PPU.HTimerPosition;
		next = (next == HC_HBLANK_START_EVENT) ? HC_IRQ_A_1_EVENT : (next - 1);
	}

	CPUExtra.NextEvent  = hpos;
	CPUExtra.WhichEvent = next;
}

/* DoHEventProcessingNoFX */
#define SUFFIX NoFX
#define RUN_FX
#include "event.i"

/* DoHEventProcessingFX */
#undef  SUFFIX
#define SUFFIX FX
#undef  RUN_FX
#define RUN_FX \
	FXExecute(false);
#include "event.i"
