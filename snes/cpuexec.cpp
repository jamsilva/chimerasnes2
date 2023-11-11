#include "snes9x.h"
#include "memmap.h"
#include "cpuops.h"
#include "dma.h"
#include "apu.h"
#include "snesapu.h"
#include "fxemu.h"
#include "snapshot.h"

static bool8 exit_loop;

//"HIOUDEN" "ZAN3 SFC"
void scpu_sync()
{
  if(APU.Cycles - CPU.Cycles <= ONE_CYCLE)
    return;

  APU.scpu_sync = TRUE;
  S9xMainLoop ();
  APU.scpu_sync = FALSE;
}

void S9xMainLoop (void)
{
  for (;;) {
    bool8 exec_int = FALSE;

    if (CPU.Flags)
      {
	if (CPU.Flags & SCAN_KEYS_FLAG)
	  {
	    CPU.Flags &= ~SCAN_KEYS_FLAG;
	    if(APU.scpu_sync)
	      exit_loop = TRUE;
	    else
	      break;
	  }

	if (CPU.Flags & NMI_FLAG)
	  {
	    if (Timings.NMITriggerPos <= CPU.Cycles)
	      {
		CPU.Flags &= ~NMI_FLAG;
		Timings.NMITriggerPos = 0xffff;
		if (CPU.WaitingForInterrupt)
		  {
		    CPU.WaitingForInterrupt = FALSE;
		    Registers.PCw++;
		  }
		S9xOpcode_NMI ();
		exec_int = TRUE;
	      }
	  }

	if (CPU.Flags & IRQ_FLAG)
	  {
	    if (CPU.IRQPending == 0)
	      {
		if (CPU.WaitingForInterrupt)
		  {
		    CPU.WaitingForInterrupt = FALSE;
		    Registers.PCw++;
		  }
		if (CPU.IRQActive)
		  {
		    if (!CheckFlag (IRQ) && !Settings.DisableIRQ)
		      {
			S9xOpcode_IRQ ();
			exec_int = TRUE;
		      }
		  }
		else
		  CPU.Flags &= ~IRQ_FLAG;
	      }
	    else if(--CPU.IRQPending == 0 && CheckFlag (IRQ))
	      {
#if 0
		// "Mystic Quest"
		if (CPU.WaitingForInterrupt)
		  {
		    CPU.WaitingForInterrupt = FALSE;
		    Registers.PCw++;
		  }
#endif
		CPU.IRQPending = 1;
	      }
	  }

      } // if (CPU.Flags)

    if(!exec_int && CPU.Cycles <= APU.Cycles)
      {
#ifdef CPU_SHUTDOWN
	CPU.PBPCAtOpcodeStart = Registers.PBPC;
#endif

	uint8				Op;
	struct	SOpcodes	*Opcodes;

	CPU.PrevCycles = CPU.Cycles;

	if (CPU.PCBase)
	  {
	    Op = CPU.PCBase[Registers.PCw];
	    CPU.Cycles += CPU.MemSpeed;
	    Opcodes = ICPU.S9xOpcodes;
	  }
	else
	  {
	    Op = S9xGetByte(Registers.PBPC);
	    OpenBus = Op;
	    Opcodes = S9xOpcodesSlow;
	  }

	if ((Registers.PCw & MEMMAP_MASK) + ICPU.S9xOpLengths[Op] >= MEMMAP_BLOCK_SIZE)
	  {
	    uint8	*oldPCBase = CPU.PCBase;

	    CPU.PCBase = S9xGetBasePointer(ICPU.ShiftedPB + ((uint16) (Registers.PCw + 4)));
	    if (oldPCBase != CPU.PCBase || (Registers.PCw & ~MEMMAP_MASK) == (0xffff & ~MEMMAP_MASK))
	      Opcodes = S9xOpcodesSlow;
	  }

	Registers.PCw++;
	(*Opcodes[Op].S9xOpcode)();
      }

    if (SA1.Executing)
      S9xSA1MainLoop ();

    if (CPU.Cycles >= CPU.NextEvent)
      S9xDoHEventProcessing ();

    if(APU.scpu_sync)
      return;

    S9xAPUMainLoop ();

    if(exit_loop)
      {
	exit_loop = FALSE;
	break;
      }
  } // for (;;)
}

