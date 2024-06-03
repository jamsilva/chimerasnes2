#include "new/ppu.h"

#include "apu.h"
#include "chisnes.h"
#include "fxemu.h"
#include "ppu.h"
#include "dma.h"

static inline void Reschedule(void)
{
	uint8_t next = 0;
	int32_t hpos = 0;

	switch (CPUExtra.WhichEvent)
	{
		case HC_HBLANK_START_EVENT:
		case HC_IRQ_1_3_EVENT:
			next = HC_HDMA_START_EVENT;
			hpos = Timings.HDMAStart;
			break;
		case HC_HDMA_START_EVENT:
		case HC_IRQ_3_5_EVENT:
			next = HC_HCOUNTER_MAX_EVENT;
			hpos = Timings.HMax;
			break;
		case HC_HCOUNTER_MAX_EVENT:
		case HC_IRQ_5_7_EVENT:
			next = HC_HDMA_INIT_EVENT;
			hpos = SNES_HDMA_INIT_HC;
			break;
		case HC_HDMA_INIT_EVENT:
		case HC_IRQ_7_9_EVENT:
			next = HC_RENDER_EVENT;
			hpos = SNES_RENDER_START_HC;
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

	if (PPU.HTimerEnabled && ((int32_t) PPU.HTimerPosition > CPUExtra.NextEvent) && ((int32_t) PPU.HTimerPosition < hpos) && (!PPU.VTimerEnabled || (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.IRQVBeamPos)))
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

	CPUExtra.NextEvent  = hpos;
	CPUExtra.WhichEvent = next;
}

static inline void SetVIRQ(int16_t VCounter)
{
	if (PPU.VTimerEnabled && !PPU.HTimerEnabled && VCounter == PPU.VTimerPosition)
		SetIRQSource(PPU_IRQ_SOURCE);
}

/* DoHEventProcessingNoSFX */
#define SUFFIX NoSFX
#define RUN_SFX
#include "event.i"

/* DoHEventProcessingSFX */
#undef  SUFFIX
#define SUFFIX SFX
#undef  RUN_SFX
#define RUN_SFX               \
	if (Settings.Chip == GSU) \
		SuperFXExec(false);
#include "event.i"
