#include "new/sa1.h"

#include "opcodes.i"

DEFINE_DISPATCH_FUNCS()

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

void SA1FixCycles(void)
{
	if (SA1CheckEmulation())
	{
		SA1MainLoop = &SA1MainLoopE1;
		return;
	}

	if (SA1CheckMemory())
	{
		if (SA1CheckIndex())
			SA1MainLoop = &SA1MainLoopM1X1;
		else
			SA1MainLoop = &SA1MainLoopM1X0;

		return;
	}

	if (SA1CheckIndex())
		SA1MainLoop = &SA1MainLoopM0X1;
	else
		SA1MainLoop = &SA1MainLoopM0X0;
}

void SA1SetMainLoop(void)
{
	SA1MainLoop = &SA1MainLoopE1;
}
