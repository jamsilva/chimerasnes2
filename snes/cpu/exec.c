#include "new/cpu.h"

#include "new/config.h"
#include "new/ppu.h"
#include "new/sa1.h"

#include "chisnes.h"
#include "apu.h"
#include "ppu.h"
#include "dma.h"
#include "cpuexec.h"
#include "getset.h"

/* CPUMainLoopFX */
#define SUFFIX FX
#define HEVENT_PROCESSING \
	DoHEventProcessingFX();
#define RUN_SA1
#include "mainloop.i"

/* CPUMainLoopFast */
#undef  SUFFIX
#define SUFFIX Fast
#undef  HEVENT_PROCESSING
#define HEVENT_PROCESSING \
	DoHEventProcessingNoFX();
#include "mainloop.i"

/* CPUMainLoopSA1 */
#undef  SUFFIX
#define SUFFIX SA1
#undef  RUN_SA1
#define RUN_SA1        \
	if (SA1.Executing) \
		SA1MainLoop();
#include "mainloop.i"

void CPUSetMainLoop(void)
{
	if (Settings.Chip == SA_1)
		CPUMainLoop = &CPUMainLoopSA1;
	else if (Settings.Chip == GSU)
		CPUMainLoop = &CPUMainLoopFX;
	else
		CPUMainLoop = &CPUMainLoopFast;
}

void CPUSetIRQSourceExtra(void)
{
	CPUExtra.IRQPending = Timings.IRQPendCount;

	if (!CPUCheckIRQ() || !CPU.WaitingForInterrupt) /* Otherwise force IRQ to trigger immediately after WAI - Final Fantasy Mystic Quest crashes without this. */
		return;

	CPUExtra.IRQPending = 0;
	CPU.WaitingForInterrupt = false;
	CPU.Registers.PCw++;
}
