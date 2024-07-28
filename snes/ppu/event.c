#include "new/apu.h"
#include "new/ppu.h"

#include "chisnes.h"
#include "fxemu.h"
#include "ppu.h"
#include "dma.h"

static inline void Reschedule(void)
{
	uint8_t which;
	int32_t max;

	if (CPUExtra.WhichEvent == HBLANK_START_EVENT || CPUExtra.WhichEvent == HTIMER_AFTER_EVENT)
	{
		which = HBLANK_END_EVENT;
		max = Timings.HMax;
	}
	else
	{
		which = HBLANK_START_EVENT;
		max   = Timings.HBlankStart;
	}

	if (PPU.HTimerEnabled && (int32_t) PPU.HTimerPosition < max && (int32_t) PPU.HTimerPosition > CPUExtra.NextEvent && (!PPU.VTimerEnabled || (PPU.VTimerEnabled && CPUExtra.VCounter == PPU.IRQVBeamPos)))
	{
		which = (int32_t) PPU.HTimerPosition < Timings.HBlankStart ? HTIMER_BEFORE_EVENT : HTIMER_AFTER_EVENT;
		max   = PPU.HTimerPosition;
	}

	CPUExtra.NextEvent = max;
	CPUExtra.WhichEvent = which;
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
