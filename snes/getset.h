#ifndef CHISNES_GETSET_H_
#define CHISNES_GETSET_H_

#include "cpuexec.h"
#include "dsp.h"
#include "sa1.h"
#include "spc7110.h"
#include "cx4.h"
#include "obc1.h"
#include "seta.h"
#include "bsx.h"
#include "xband.h" //uosnes code

extern uint8_t OpenBus;

inline uint8_t GetByte(uint32_t Address)
{
	int    block;
	uint8_t* GetAddress = Memory.Map[block = ((Address & 0xffffff) >> MEMMAP_SHIFT)];

	if (!CPU.InDMAorHDMA)
		CPU.Cycles += Memory.MemorySpeed[block];

	if (GetAddress >= (uint8_t*) MAP_LAST)
	{
		if (Memory.BlockIsRAM[block])
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;

		return (*(GetAddress + (Address & 0xffff)));
	}

	switch ((intptr_t) GetAddress)
	{
	case MAP_CPU:
		//$[00-3f|80-bf]:[4000-41ff]
		//$[00-3f|80-bf]:[4200-421f]
		//$[00-3f|80-bf]:[4300-437f]
		if (CPU.InDMAorHDMA && ((Address & 0xfe00) == 0x4000 || (Address & 0xffe0) == 0x4200 || (Address & 0xff80) == 0x4300))
			return 0x00;

		return (GetCPU(Address & 0xffff));
	case MAP_PPU:
		//$[00-3f|80-bf]:[2100-21ff]
		if (CPU.InDMAorHDMA && (Address & 0xff00) == 0x2100) // new code
			// return (OpenBus);
			return 0x00; // Funaki Masakatsu Hybrid Wrestler - Tougi Denshou (J)

		return (GetPPU(Address & 0xffff));
	case MAP_LOROM_SRAM:
	case MAP_SA1RAM:
		// Address & 0x7fff   : offset into bank
		// Address & 0xff0000 : bank
		// bank >> 1 | offset : SRAM address, unbound
		// unbound & SRAMMask : SRAM offset
		return (*(Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask)));
	case MAP_LOROM_SRAM_B: // new code
		return (*(Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB)));
	case MAP_HIROM_SRAM:
	case MAP_RONLY_SRAM:
		return (*(Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask)));
	case MAP_BWRAM:
		return (*(Memory.BWRAM + ((Address & 0x7fff) - 0x6000)));
	case MAP_DSP:
		return (GetDSP(Address & 0xffff));
	case MAP_SPC7110_ROM:
		return (GetSPC7110Byte(Address));
	case MAP_SPC7110_DRAM:
		return (GetSPC7110(0x4800));
	case MAP_CX4:
		return (GetCX4(Address & 0xffff));
	case MAP_OBC_RAM:
		return (GetOBC1(Address & 0xffff));
	case MAP_SETA_DSP:
		return (GetSetaDSP(Address));
	case MAP_SETA_RISC:
		return (GetST018(Address));
	case MAP_BSX:
		return (GetBSX(Address));
	case MAP_XBAND:
		return GetXBAND(Address);
	case MAP_NONE:
	default:
		return (OpenBus);
	}
}

inline uint16_t GetWord(uint32_t Address, s9xwrap_t w)
{
	uint16_t ret;
	uint32_t mask = MEMMAP_MASK & (w == WRAP_PAGE ? 0xff : (w == WRAP_BANK ? 0xffff : 0xffffff));

	if ((Address & mask) == mask)
	{
		PC_t a;
		OpenBus = GetByte(Address);

		switch (w)
		{
		case WRAP_PAGE:
			a.xPBPC = Address;
			a.B.xPCl++;
			return (OpenBus | (GetByte(a.xPBPC) << 8));
		case WRAP_BANK:
			a.xPBPC = Address;
			a.W.xPC++;
			return (OpenBus | (GetByte(a.xPBPC) << 8));
		case WRAP_NONE:
		default:
			return (OpenBus | (GetByte(Address + 1) << 8));
		}
	}

	int    block;
	uint8_t* GetAddress = Memory.Map[block = ((Address & 0xffffff) >> MEMMAP_SHIFT)];

	if (!CPU.InDMAorHDMA)
		CPU.Cycles += (Memory.MemorySpeed[block] << 1);

	if (GetAddress >= (uint8_t*) MAP_LAST)
	{
		if (Memory.BlockIsRAM[block])
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;

		return (READ_WORD(GetAddress + (Address & 0xffff)));
	}

	switch ((intptr_t) GetAddress)
	{
	case MAP_CPU:
		if (CPU.InDMAorHDMA)
		{
			OpenBus = GetByte(Address);
			return (OpenBus | (GetByte(Address + 1) << 8));
		}

		ret = GetCPU(Address & 0xffff);
		return (ret | (GetCPU((Address + 1) & 0xffff) << 8));
	case MAP_PPU:
		if (CPU.InDMAorHDMA)
		{
			OpenBus = GetByte(Address);
			return (OpenBus | (GetByte(Address + 1) << 8));
		}

		ret = GetPPU(Address & 0xffff);
		return (ret | (GetPPU((Address + 1) & 0xffff) << 8));
	case MAP_LOROM_SRAM:
	case MAP_SA1RAM:
		if (Memory.SRAMMask >= MEMMAP_MASK)
			return (READ_WORD(Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask)));
		else
			return ((*(Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask))) | ((*(Memory.SRAM + (((((Address + 1) & 0xff0000) >> 1) | ((Address + 1) & 0x7fff)) & Memory.SRAMMask))) << 8));
	case MAP_LOROM_SRAM_B:
		if (Multi.sramMaskB >= MEMMAP_MASK)
			return (READ_WORD(Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB)));
		else
			return ((*(Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB))) | ((*(Multi.sramB + (((((Address + 1) & 0xff0000) >> 1) | ((Address + 1) & 0x7fff)) & Multi.sramMaskB))) << 8));
	case MAP_HIROM_SRAM:
	case MAP_RONLY_SRAM:
		if (Memory.SRAMMask >= MEMMAP_MASK)
			return (READ_WORD(Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask)));
		else
			return ((*(Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask)) | (*(Memory.SRAM + ((((Address + 1) & 0x7fff) - 0x6000 + (((Address + 1) & 0xf0000) >> 3)) & Memory.SRAMMask)) << 8)));
	case MAP_BWRAM:
		return (READ_WORD(Memory.BWRAM + ((Address & 0x7fff) - 0x6000)));
	case MAP_DSP:
		ret = GetDSP(Address & 0xffff);
		return (ret | (GetDSP((Address + 1) & 0xffff) << 8));
	case MAP_SPC7110_ROM:
		ret = GetSPC7110Byte(Address);
		return (ret | (GetSPC7110Byte(Address + 1) << 8));
	case MAP_SPC7110_DRAM:
		ret = GetSPC7110(0x4800);
		return (ret | (GetSPC7110(0x4800) << 8));
	case MAP_CX4:
		ret = GetCX4(Address & 0xffff);
		return (ret | (GetCX4((Address + 1) & 0xffff) << 8));
	case MAP_OBC_RAM:
		ret = GetOBC1(Address & 0xffff);
		return (ret | (GetOBC1((Address + 1) & 0xffff) << 8));
	case MAP_SETA_DSP:
		ret = GetSetaDSP(Address);
		return (ret | (GetSetaDSP(Address + 1) << 8));
	case MAP_SETA_RISC:
		ret = GetST018(Address);
		return (ret | (GetST018(Address + 1) << 8));
	case MAP_BSX:
		ret = GetBSX(Address);
		return (ret | (GetBSX(Address + 1) << 8));
	case MAP_XBAND:
		return (GetXBAND(Address) | (GetXBAND(Address + 1) << 8));
	case MAP_NONE:
	default:
		return (OpenBus | (OpenBus << 8));
	}
}

inline void SetByte(uint8_t Byte, uint32_t Address)
{
	int    block;
	uint8_t* SetAddress = Memory.WriteMap[block = ((Address & 0xffffff) >> MEMMAP_SHIFT)];
	CPU.WaitAddress   = 0xffffffff;
	CPU.WaitCounter   = 1;

	if (!CPU.InDMAorHDMA)
		CPU.Cycles += Memory.MemorySpeed[block];

	if (SetAddress >= (uint8_t*) MAP_LAST)
	{
		SetAddress += (Address & 0xffff);
		*SetAddress = Byte;

		if (Settings.Chip == SA_1)
		{
			if (SetAddress == SA1.WaitByteAddress1 || SetAddress == SA1.WaitByteAddress2)
			{
				SA1.Executing   = SA1.Opcodes != NULL;
				SA1.WaitCounter = 0;
			}
		}

		return;
	}

	switch ((intptr_t) SetAddress)
	{
	case MAP_CPU:
		SetCPU(Byte, Address & 0xffff);
		return;
	case MAP_PPU:
		if (CPU.InDMAorHDMA && (Address & 0xff00) == 0x2100)
			return;

		SetPPU(Byte, Address & 0xffff);
		return;
	case MAP_LOROM_SRAM:
		if (Memory.SRAMMask)
		{
			*(Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask)) = Byte;
			CPU.SRAMModified                                                                        = true;
		}

		return;
	case MAP_LOROM_SRAM_B:
		if (Multi.sramMaskB)
		{
			*(Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB)) = Byte;
			CPU.SRAMModified                                                                        = true;
		}

		return;
	case MAP_HIROM_SRAM:
		if (Memory.SRAMMask)
		{
			*(Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask)) = Byte;
			CPU.SRAMModified                                                                                = true;
		}

		return;
	case MAP_BWRAM:
		*(Memory.BWRAM + ((Address & 0x7fff) - 0x6000)) = Byte;
		CPU.SRAMModified                                = true;
		return;
	case MAP_SA1RAM:
		*(Memory.SRAM + (Address & 0xffff)) = Byte;
		SA1.Executing                       = !SA1.Waiting;
		return;
	case MAP_DSP:
		SetDSP(Byte, Address & 0xffff);
		return;
	case MAP_CX4:
		SetCX4(Byte, Address & 0xffff);
		return;
	case MAP_OBC_RAM:
		SetOBC1(Byte, Address & 0xffff);
		return;
	case MAP_SETA_DSP:
		SetSetaDSP(Byte, Address);
		return;
	case MAP_SETA_RISC:
		SetST018(Byte, Address);
		return;
	case MAP_BSX:
		SetBSX(Byte, Address);
		return;
	case MAP_XBAND:
		SetXBAND(Byte, Address);
		return;
	case MAP_NONE:
	default:
		return;
	}
}

inline void SetWord(uint16_t Word, uint32_t Address, s9xwrap_t w, s9xwriteorder_t o)
{
	uint32_t mask = MEMMAP_MASK & (w == WRAP_PAGE ? 0xff : (w == WRAP_BANK ? 0xffff : 0xffffff));

	if ((Address & mask) == mask)
	{
		PC_t a;

		if (!o)
			SetByte((uint8_t) Word, Address);

		switch (w)
		{
		case WRAP_PAGE:
			a.xPBPC = Address;
			a.B.xPCl++;
			SetByte(Word >> 8, a.xPBPC);
			break;
		case WRAP_BANK:
			a.xPBPC = Address;
			a.W.xPC++;
			SetByte(Word >> 8, a.xPBPC);
			break;
		case WRAP_NONE:
		default:
			SetByte(Word >> 8, Address + 1);
			break;
		}

		if (o)
			SetByte((uint8_t) Word, Address);

		return;
	}

	int    block;
	uint8_t* SetAddress = Memory.WriteMap[block = ((Address & 0xffffff) >> MEMMAP_SHIFT)];
	CPU.WaitAddress   = 0xffffffff;
	CPU.WaitCounter   = 1;

	if (!CPU.InDMAorHDMA)
		CPU.Cycles += (Memory.MemorySpeed[block] << 1);

	if (SetAddress >= (uint8_t*) MAP_LAST)
	{
		SetAddress += (Address & 0xffff);
		WRITE_WORD(SetAddress, Word);

		if (Settings.Chip == SA_1)
		{
			if (SetAddress == SA1.WaitByteAddress1 || SetAddress == SA1.WaitByteAddress2)
			{
				SA1.Executing   = SA1.Opcodes != NULL;
				SA1.WaitCounter = 0;
			}
		}

		return;
	}

	switch ((intptr_t) SetAddress)
	{
	case MAP_CPU:
		if (o)
		{
			SetCPU(Word >> 8, (Address + 1) & 0xffff);
			SetCPU((uint8_t) Word, Address & 0xffff);
		}
		else
		{
			SetCPU((uint8_t) Word, Address & 0xffff);
			SetCPU(Word >> 8, (Address + 1) & 0xffff);
		}

		return;
	case MAP_PPU:
		if (CPU.InDMAorHDMA)
		{
			if ((Address & 0xff00) != 0x2100)
				SetPPU((uint8_t) Word, Address & 0xffff);
			if (((Address + 1) & 0xff00) != 0x2100)
				SetPPU(Word >> 8, (Address + 1) & 0xffff);

			return;
		}

		if (o)
		{
			SetPPU(Word >> 8, (Address + 1) & 0xffff);
			SetPPU((uint8_t) Word, Address & 0xffff);
		}
		else
		{
			SetPPU((uint8_t) Word, Address & 0xffff);
			SetPPU(Word >> 8, (Address + 1) & 0xffff);
		}

		return;
	case MAP_LOROM_SRAM:
		if (Memory.SRAMMask)
		{
			if (Memory.SRAMMask >= MEMMAP_MASK)
				WRITE_WORD(Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask), Word);
			else
			{
				*(Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask))             = (uint8_t) Word;
				*(Memory.SRAM + (((((Address + 1) & 0xff0000) >> 1) | ((Address + 1) & 0x7fff)) & Memory.SRAMMask)) = Word >> 8;
			}

			CPU.SRAMModified = true;
		}

		return;
	case MAP_LOROM_SRAM_B:
		if (Multi.sramMaskB)
		{
			if (Multi.sramMaskB >= MEMMAP_MASK)
				WRITE_WORD(Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB), Word);
			else
			{
				*(Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB))             = (uint8_t) Word;
				*(Multi.sramB + (((((Address + 1) & 0xff0000) >> 1) | ((Address + 1) & 0x7fff)) & Multi.sramMaskB)) = Word >> 8;
			}

			CPU.SRAMModified = true;
		}

		return;
	case MAP_HIROM_SRAM:
		if (Memory.SRAMMask)
		{
			if (Memory.SRAMMask >= MEMMAP_MASK)
				WRITE_WORD(Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask), Word);
			else
			{
				*(Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask))             = (uint8_t) Word;
				*(Memory.SRAM + ((((Address + 1) & 0x7fff) - 0x6000 + (((Address + 1) & 0xf0000) >> 3)) & Memory.SRAMMask)) = Word >> 8;
			}

			CPU.SRAMModified = true;
		}

		return;
	case MAP_BWRAM:
		WRITE_WORD(Memory.BWRAM + ((Address & 0x7fff) - 0x6000), Word);
		CPU.SRAMModified = true;
		return;
	case MAP_SA1RAM:
		WRITE_WORD(Memory.SRAM + (Address & 0xffff), Word);
		SA1.Executing = !SA1.Waiting;
		return;
	case MAP_DSP:
		if (o)
		{
			SetDSP(Word >> 8, (Address + 1) & 0xffff);
			SetDSP((uint8_t) Word, Address & 0xffff);
		}
		else
		{
			SetDSP((uint8_t) Word, Address & 0xffff);
			SetDSP(Word >> 8, (Address + 1) & 0xffff);
		}

		return;
	case MAP_CX4:
		if (o)
		{
			SetCX4(Word >> 8, (Address + 1) & 0xffff);
			SetCX4((uint8_t) Word, Address & 0xffff);
		}
		else
		{
			SetCX4((uint8_t) Word, Address & 0xffff);
			SetCX4(Word >> 8, (Address + 1) & 0xffff);
		}

		return;
	case MAP_OBC_RAM:
		if (o)
		{
			SetOBC1(Word >> 8, (Address + 1) & 0xffff);
			SetOBC1((uint8_t) Word, Address & 0xffff);
		}
		else
		{
			SetOBC1((uint8_t) Word, Address & 0xffff);
			SetOBC1(Word >> 8, (Address + 1) & 0xffff);
		}

		return;
	case MAP_SETA_DSP:
		if (o)
		{
			SetSetaDSP(Word >> 8, Address + 1);
			SetSetaDSP((uint8_t) Word, Address);
		}
		else
		{
			SetSetaDSP((uint8_t) Word, Address);
			SetSetaDSP(Word >> 8, Address + 1);
		}

		return;
	case MAP_SETA_RISC:
		if (o)
		{
			SetST018(Word >> 8, Address + 1);
			SetST018((uint8_t) Word, Address);
		}
		else
		{
			SetST018((uint8_t) Word, Address);
			SetST018(Word >> 8, Address + 1);
		}

		return;
	case MAP_BSX:
		if (o)
		{
			SetBSX(Word >> 8, Address + 1);
			SetBSX((uint8_t) Word, Address);
		}
		else
		{
			SetBSX((uint8_t) Word, Address);
			SetBSX(Word >> 8, Address + 1);
		}

		return;
	case MAP_XBAND:
		if (o)
		{
			SetXBAND((uint8_t) (Word >> 8), (Address + 1));
			SetXBAND((uint8_t) Word, Address);
		}
		else
		{
			SetXBAND((uint8_t) Word, Address);
			SetXBAND((uint8_t) (Word >> 8), (Address + 1));
		}

		return;
	case MAP_NONE:
	default:
		return;
	}
}

inline void SetPCBase(uint32_t Address)
{
	Registers.PBPC = Address & 0xffffff; // new
	ICPU.ShiftedPB = Address & 0xff0000; // new

	int    block;
	uint8_t* GetAddress = Memory.Map[block = ((Address & 0xffffff) >> MEMMAP_SHIFT)];

	CPU.MemSpeed   = Memory.MemorySpeed[block];
	CPU.MemSpeedx2 = CPU.MemSpeed << 1;

	if (GetAddress >= (uint8_t*) MAP_LAST)
	{
		CPU.PCBase = GetAddress;
		return;
	}

	switch ((intptr_t) GetAddress)
	{
	case MAP_LOROM_SRAM:
		if ((Memory.SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			CPU.PCBase = NULL;
		else
			CPU.PCBase = Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask) - (Address & 0xffff);

		return;
	case MAP_LOROM_SRAM_B:
		if ((Multi.sramMaskB & MEMMAP_MASK) != MEMMAP_MASK)
			CPU.PCBase = NULL;
		else
			CPU.PCBase = Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB) - (Address & 0xffff);

		return;
	case MAP_HIROM_SRAM:
		if ((Memory.SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			CPU.PCBase = NULL;
		else
			CPU.PCBase = Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask) - (Address & 0xffff);

		return;
	case MAP_BWRAM:
		CPU.PCBase = Memory.BWRAM - 0x6000 - (Address & 0x8000);
		return;
	case MAP_SA1RAM:
		CPU.PCBase = Memory.SRAM;
		return;
	case MAP_SPC7110_ROM:
		CPU.PCBase = GetBasePointerSPC7110(Address);
		return;
	case MAP_CX4:
		CPU.PCBase = GetBasePointerCX4(Address & 0xffff);
		return;
	case MAP_OBC_RAM:
		CPU.PCBase = GetBasePointerOBC1(Address & 0xffff);
		return;
	case MAP_BSX:
		CPU.PCBase = GetBasePointerBSX(Address);
		return;
	case MAP_XBAND:
		CPU.PCBase = GetBasePointerXBAND(Address);
		return;
	case MAP_NONE:
	default:
		CPU.PCBase = NULL;
		return;
	}
}

inline uint8_t* GetBasePointer(uint32_t Address)
{
	uint8_t* GetAddress = Memory.Map[(Address & 0xffffff) >> MEMMAP_SHIFT];

	if (GetAddress >= (uint8_t*) MAP_LAST)
		return (GetAddress);

	switch ((intptr_t) GetAddress)
	{
	case MAP_CPU:
		// fixes Ogre Battle's green lines
		//		return (Memory.FillRAM);
		//		return (Memory.FillRAM - 0x4000);
		return (NULL);
	case MAP_PPU:
		// just a guess, but it looks like this should match the CPU as a source.
		//		return (Memory.FillRAM);
		//		return (Memory.FillRAM - 0x2000);
		return (NULL);
	case MAP_DSP:
		return (NULL);
	case MAP_LOROM_SRAM:
		if ((Memory.SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			return (NULL);

		return (Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask) - (Address & 0xffff));
	case MAP_LOROM_SRAM_B:
		if ((Multi.sramMaskB & MEMMAP_MASK) != MEMMAP_MASK)
			return (NULL);

		return (Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB) - (Address & 0xffff));
	case MAP_HIROM_SRAM:
		if ((Memory.SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			return (NULL);

		return (Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask) - (Address & 0xffff));
	case MAP_BWRAM:
		return (Memory.BWRAM - 0x6000 - (Address & 0x8000));
	case MAP_SA1RAM:
		return (Memory.SRAM);
	case MAP_SPC7110_ROM:
		return (GetBasePointerSPC7110(Address));
	case MAP_CX4:
		return (GetBasePointerCX4(Address & 0xffff));
	case MAP_OBC_RAM:
		return (GetBasePointerOBC1(Address & 0xffff));
	case MAP_XBAND:
		return GetBasePointerXBAND(Address);
	case MAP_NONE:
	default:
		return (NULL);
	}
}

inline uint8_t* GetMemPointer(uint32_t Address)
{
	uint8_t* GetAddress = Memory.Map[(Address & 0xffffff) >> MEMMAP_SHIFT];

	if (GetAddress >= (uint8_t*) MAP_LAST)
		return (GetAddress + (Address & 0xffff));

	switch ((intptr_t) GetAddress)
	{
	case MAP_LOROM_SRAM:
		if ((Memory.SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			return (NULL);

		return (Memory.SRAM + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Memory.SRAMMask));
	case MAP_LOROM_SRAM_B:
		if ((Multi.sramMaskB & MEMMAP_MASK) != MEMMAP_MASK)
			return (NULL);

		return (Multi.sramB + ((((Address & 0xff0000) >> 1) | (Address & 0x7fff)) & Multi.sramMaskB));
	case MAP_HIROM_SRAM:
		if ((Memory.SRAMMask & MEMMAP_MASK) != MEMMAP_MASK)
			return (NULL);

		return (Memory.SRAM + (((Address & 0x7fff) - 0x6000 + ((Address & 0xf0000) >> 3)) & Memory.SRAMMask));
	case MAP_BWRAM:
		return (Memory.BWRAM - 0x6000 + (Address & 0x7fff));
	case MAP_SA1RAM:
		return (Memory.SRAM + (Address & 0xffff));
	case MAP_SPC7110_ROM:
		return (GetBasePointerSPC7110(Address) + (Address & 0xffff));
	case MAP_CX4:
		return (GetMemPointerCX4(Address & 0xffff));
	case MAP_OBC_RAM:
		return (GetMemPointerOBC1(Address & 0xffff));
	case MAP_XBAND:
		return GetMemPointerXBAND(Address);
	case MAP_NONE:
	default:
		return (NULL);
	}
}

#endif
