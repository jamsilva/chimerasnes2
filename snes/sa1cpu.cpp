#include "chisnes.h"
#include "memmap.h"
#include "sa1.h"

#define CPU                          SA1
#define ICPU                         SA1
#define Registers                    SA1Registers
#define OpenBus                      SA1OpenBus
#define GetByte                   SA1GetByte
#define GetWord                   SA1GetWord
#define SetByte                   SA1SetByte
#define SetWord                   SA1SetWord
#define SetPCBase                 SA1SetPCBase
#define OpcodesM1X1               SA1OpcodesM1X1
#define OpcodesM1X0               SA1OpcodesM1X0
#define OpcodesM0X1               SA1OpcodesM0X1
#define OpcodesM0X0               SA1OpcodesM0X0
#define OpcodesE1                 SA1OpcodesE1
#define OpcodesSlow               SA1OpcodesSlow
#define Opcode_IRQ                SA1Opcode_IRQ
#define Opcode_NMI                SA1Opcode_NMI
#define UnpackStatus              SA1UnpackStatus
#define PackStatus                SA1PackStatus
#define FixCycles                 SA1FixCycles
#define Immediate8                   SA1Immediate8
#define Immediate16                  SA1Immediate16
#define Relative                     SA1Relative
#define RelativeLong                 SA1RelativeLong
#define Absolute                     SA1Absolute
#define AbsoluteLong                 SA1AbsoluteLong
#define AbsoluteIndirect             SA1AbsoluteIndirect
#define AbsoluteIndirectLong         SA1AbsoluteIndirectLong
#define AbsoluteIndexedIndirect      SA1AbsoluteIndexedIndirect
#define Direct                       SA1Direct
#define DirectIndirectIndexed        SA1DirectIndirectIndexed
#define DirectIndirectIndexedLong    SA1DirectIndirectIndexedLong
#define DirectIndexedIndirect        SA1DirectIndexedIndirect
#define DirectIndexedX               SA1DirectIndexedX
#define DirectIndexedY               SA1DirectIndexedY
#define AbsoluteIndexedX             SA1AbsoluteIndexedX
#define AbsoluteIndexedY             SA1AbsoluteIndexedY
#define AbsoluteLongIndexedX         SA1AbsoluteLongIndexedX
#define DirectIndirect               SA1DirectIndirect
#define DirectIndirectLong           SA1DirectIndirectLong
#define StackRelative                SA1StackRelative
#define StackRelativeIndirectIndexed SA1StackRelativeIndirectIndexed

#define Immediate8_old                   SA1Immediate8_old
#define Immediate16_old                  SA1Immediate16_old
#define Relative_old                     SA1Relative_old
#define RelativeLong_old                 SA1RelativeLong_old
#define Absolute_old                     SA1Absolute_old
#define AbsoluteLong_old                 SA1AbsoluteLong_old
#define AbsoluteIndirect_old             SA1AbsoluteIndirect_old
#define AbsoluteIndirectLong_old         SA1AbsoluteIndirectLong_old
#define AbsoluteIndexedIndirect_old      SA1AbsoluteIndexedIndirect_old
#define Direct_old                       SA1Direct_old
#define DirectIndirectIndexed_old        SA1DirectIndirectIndexed_old
#define DirectIndirectIndexedLong_old    SA1DirectIndirectIndexedLong_old
#define DirectIndexedIndirect_old        SA1DirectIndexedIndirect_old
#define DirectIndexedX_old               SA1DirectIndexedX_old
#define DirectIndexedY_old               SA1DirectIndexedY_old
#define AbsoluteIndexedX_old             SA1AbsoluteIndexedX_old
#define AbsoluteIndexedY_old             SA1AbsoluteIndexedY_old
#define AbsoluteLongIndexedX_old         SA1AbsoluteLongIndexedX_old
#define DirectIndirect_old               SA1DirectIndirect_old
#define DirectIndirectLong_old           SA1DirectIndirectLong_old
#define StackRelative_old                SA1StackRelative_old
#define StackRelativeIndirectIndexed_old SA1StackRelativeIndirectIndexed_old

#define SA1_OPCODES

#include "cpuops.cpp"

void SA1MainLoop()
{
	for (int i = 0; i < 3 && SA1.Executing; i++)
	{
		if (SA1.Flags & IRQ_FLAG)
		{
			if (SA1.IRQActive)
			{
				if (SA1.WaitingForInterrupt)
				{
					SA1.WaitingForInterrupt = false;
					SA1Registers.PCw++;
				}

				if (!SA1CheckIRQ())
					SA1Opcode_IRQ();
			}
			else
				SA1.Flags &= ~IRQ_FLAG;
		}

		SA1.PBPCAtOpcodeStart = SA1Registers.PBPC;

		uint8_t     Op;
		SOpcodes* Opcodes;

		if (SA1.PCBase)
		{
			SA1OpenBus = Op = SA1.PCBase[Registers.PCw];
			Opcodes         = SA1.Opcodes;
		}
		else
		{
			Op      = SA1GetByte(Registers.PBPC);
			Opcodes = OpcodesSlow;
		}

		if ((SA1Registers.PCw & MEMMAP_MASK) + SA1.OpLengths[Op] >= MEMMAP_BLOCK_SIZE)
		{
			uint32_t oldPC = SA1Registers.PBPC;
			SA1SetPCBase(SA1Registers.PBPC);
			SA1Registers.PBPC = oldPC;
			Opcodes           = SA1OpcodesSlow;
		}

		Registers.PCw++;
		(*Opcodes[Op].Opcode)();
	}
}
