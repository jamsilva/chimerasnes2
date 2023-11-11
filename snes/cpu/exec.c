#include "new/cpu.h"

#include "new/config.h"
#include "new/sa1.h"

#include "apu.h"
#include "chisnes.h"
#include "ppu.h"
#include "dma.h"
#include "cpuexec.h"
#include "fxemu.h"
#include "sa1.h"

void (*CPUMainLoop)(void);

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

/* DoHEventProcessingNoSFX */
#define SUFFIX NoSFX
#define RUN_SFX
#include "hevent.i"

/* DoHEventProcessingSFX */
#undef  SUFFIX
#define SUFFIX SFX
#undef  RUN_SFX
#define RUN_SFX               \
	if (Settings.Chip == GSU) \
		SuperFXExec(false);
#include "hevent.i"

/* MainLoopSFX */
#define HEVENT_PROCESSING \
	DoHEventProcessingSFX();
#define RUN_SA1
#include "mainloop.i"

/* MainLoopFast */
#undef  SUFFIX
#define SUFFIX Fast
#undef  HEVENT_PROCESSING
#define HEVENT_PROCESSING \
	DoHEventProcessingNoSFX();
#include "mainloop.i"

/* MainLoopSA1 */
#undef  SUFFIX
#define SUFFIX SA1
#undef  RUN_SA1
#define RUN_SA1        \
	if (SA1.Executing) \
		SA1MainLoop();
#include "mainloop.i"

void HEventProcessingLoop(void)
{
	if (Settings.Chip == GSU)
	{
		while (CPUExtra.Cycles >= CPUExtra.NextEvent)
			DoHEventProcessingSFX();
	}
	else
	{
		while (CPUExtra.Cycles >= CPUExtra.NextEvent)
			DoHEventProcessingNoSFX();
	}
}

void CPUSetMainLoop(void)
{
	if (Settings.Chip == SA_1)
		CPUMainLoop = &CPUMainLoopSA1;
	else if (Settings.Chip == GSU)
		CPUMainLoop = &CPUMainLoopSFX;
	else
		CPUMainLoop = &CPUMainLoopFast;
}

void CPUSync(void)
{
	if (APU.Cycles - CPUExtra.Cycles <= Timings.OneCycle)
		return;

	APU.CPUSync = true;
	CPUMainLoop();
	APU.CPUSync = false;
}

void SetIRQSource(uint8_t source)
{
	CPU.IRQActive |= source;
	CPU.Flags |= IRQ_FLAG;
	CPUExtra.IRQPending = Timings.IRQPendCount;

	if (!CPUCheckIRQ() || !CPU.WaitingForInterrupt) /* Otherwise force IRQ to trigger immediately after WAI - Final Fantasy Mystic Quest crashes without this. */
		return;

	CPUExtra.IRQPending = 0;
	CPU.WaitingForInterrupt = false;
	CPU.Registers.PCw++;
}

void ClearIRQSource(uint8_t source)
{
	CPU.IRQActive &= ~source;

	if (!CPU.IRQActive)
		CPU.Flags &= ~IRQ_FLAG;
}
