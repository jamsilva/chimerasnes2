#include "new/cpu.h"

#include "new/config.h"
#include "new/ppu.h"
#include "new/sa1.h"

#include "chisnes.h"
#include "ppu.h"
#include "dma.h"
#include "cpuexec.h"
#include "getset.h"

#include "opcodes.i"

static inline void CPUFixCyclesSA1(void);
static inline void CPUFixCyclesFX(void);
static inline void CPUFixCyclesFast(void);

static noinline void CPUDispatchSlow(uint8_t op)
{
	DISPATCH_OPCODE_SLOW(op);
}

/* CPUMainLoopFX */
#define SUFFIX FX
#define HEVENT_PROCESSING \
	DoHEventProcessingFX();
#define RUN_SA1
#define TAB E1
#include "mainloop.i"
#undef TAB
#define TAB M0X0
#include "mainloop.i"
#undef TAB
#define TAB M0X1
#include "mainloop.i"
#undef TAB
#define TAB M1X0
#include "mainloop.i"
#undef TAB
#define TAB M1X1
#include "mainloop.i"
#undef TAB

/* CPUMainLoopFast */
#undef  SUFFIX
#define SUFFIX Fast
#undef  HEVENT_PROCESSING
#define HEVENT_PROCESSING \
	DoHEventProcessingNoFX();
#define TAB E1
#include "mainloop.i"
#undef TAB
#define TAB M0X0
#include "mainloop.i"
#undef TAB
#define TAB M0X1
#include "mainloop.i"
#undef TAB
#define TAB M1X0
#include "mainloop.i"
#undef TAB
#define TAB M1X1
#include "mainloop.i"
#undef TAB

/* CPUMainLoopSA1 */
#undef  SUFFIX
#define SUFFIX SA1
#undef  RUN_SA1
#define RUN_SA1             \
	if (SA1Extra.Executing) \
		SA1MainLoop(0);
#define TAB E1
#include "mainloop.i"
#undef TAB
#define TAB M0X0
#include "mainloop.i"
#undef TAB
#define TAB M0X1
#include "mainloop.i"
#undef TAB
#define TAB M1X0
#include "mainloop.i"
#undef TAB
#define TAB M1X1
#include "mainloop.i"
#undef TAB

static bool (*CPUMainLoopPtr)(void);

static inline void CPUFixCyclesSA1(void)
{
	if (CPUCheckEmulation())
	{
		CPUMainLoopPtr = &CPUMainLoopE1SA1;
		return;
	}

	if (CPUCheckMemory())
	{
		if (CPUCheckIndex())
			CPUMainLoopPtr = &CPUMainLoopM1X1SA1;
		else
			CPUMainLoopPtr = &CPUMainLoopM1X0SA1;

		return;
	}

	if (CPUCheckIndex())
		CPUMainLoopPtr = &CPUMainLoopM0X1SA1;
	else
		CPUMainLoopPtr = &CPUMainLoopM0X0SA1;
}

static inline void CPUFixCyclesFX(void)
{
	if (CPUCheckEmulation())
	{
		CPUMainLoopPtr = &CPUMainLoopE1FX;
		return;
	}

	if (CPUCheckMemory())
	{
		if (CPUCheckIndex())
			CPUMainLoopPtr = &CPUMainLoopM1X1FX;
		else
			CPUMainLoopPtr = &CPUMainLoopM1X0FX;

		return;
	}

	if (CPUCheckIndex())
		CPUMainLoopPtr = &CPUMainLoopM0X1FX;
	else
		CPUMainLoopPtr = &CPUMainLoopM0X0FX;
}

static inline void CPUFixCyclesFast(void)
{
	if (CPUCheckEmulation())
	{
		CPUMainLoopPtr = &CPUMainLoopE1Fast;
		return;
	}

	if (CPUCheckMemory())
	{
		if (CPUCheckIndex())
			CPUMainLoopPtr = &CPUMainLoopM1X1Fast;
		else
			CPUMainLoopPtr = &CPUMainLoopM1X0Fast;

		return;
	}

	if (CPUCheckIndex())
		CPUMainLoopPtr = &CPUMainLoopM0X1Fast;
	else
		CPUMainLoopPtr = &CPUMainLoopM0X0Fast;
}

void CPUFixCycles(void)
{
	if (Settings.Chip == SA_1)
		CPUFixCyclesSA1();
	else if (Settings.Chip == GSU)
		CPUFixCyclesFX();
	else
		CPUFixCyclesFast();
}

void CPUSetMainLoop(void)
{
	if (Settings.Chip == SA_1)
		CPUMainLoopPtr = &CPUMainLoopE1SA1;
	else if (Settings.Chip == GSU)
		CPUMainLoopPtr = &CPUMainLoopE1FX;
	else
		CPUMainLoopPtr = &CPUMainLoopE1Fast;
}

void CPUMainLoop(void)
{
	while (CPUMainLoopPtr());
}

void CPUSetIRQSourceExtra(void)
{
	CPUExtra.IRQPending = Timings.IRQPendCount;

	if (!CPUCheckIRQ() || !CPU.WaitingForInterrupt) /* Force IRQ to trigger immediately after WAI - Final Fantasy Mystic Quest crashes without this. */
		return;

	CPUExtra.IRQPending = 0;
	CPU.WaitingForInterrupt = false;
	CPU.Registers.PCw++;
}
