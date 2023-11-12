#include "new/cpu.h"

#include "new/config.h"
#include "new/ppu.h"
#include "new/sa1.h"

#include "apu.h"
#include "chisnes.h"
#include "ppu.h"
#include "dma.h"
#include "cpuexec.h"

void (*CPUMainLoop)(void);

/* MainLoopSFX */
#define SUFFIX SFX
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
