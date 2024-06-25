#include "new/cpu.h"

#include "new/config.h"
#include "new/cx4.h"
#include "new/input.h"
#include "new/obc1.h"
#include "new/sa1.h"
#include "new/seta.h"
#include "new/xband.h"

#include "dma.h"
#include "memmap.h"
#include "ppu.h"
#include "spc7110.h"
#include "sdd1.h"
#include "dsp.h"
#include "bsx.h"
#include "getset.h"

uint8_t CPUGet(uint16_t address)
{
	uint8_t byte;

	if (address < 0x4200)
	{
		if (!CPUExtra.InDMAorHDMA)
			CPUAddCycles(Timings.OneCycle); /* XSlow */

		if ((address & ~0x1) == 0x4016) /* JOYSER{0,1} */
			return ReadJOYSERn(address & 0x1);

		return CPU.OpenBus;
	}

	if ((address & 0xff80) == 0x4300)
	{
		int8_t d = (address >> 4) & 0x7;

		if (CPUExtra.InDMAorHDMA)
			return CPU.OpenBus;

		switch (address & 0xf)
		{
			case 0x0: /* 0x43x0: DMAPx */
				return (DMA[d].ReverseTransfer        ? 0x80 : 0) |
				       (DMA[d].HDMAIndirectAddressing ? 0x40 : 0) |
				       (DMA[d].UnusedBit43x0          ? 0x20 : 0) |
				       (DMA[d].AAddressDecrement      ? 0x10 : 0) |
				       (DMA[d].AAddressFixed          ? 0x08 : 0) |
				       (DMA[d].TransferMode           & 7);
			case 0x1: /* 0x43x1: BBADx */
				return DMA[d].BAddress;
			case 0x2: /* 0x43x2: A1TxL */
				return (uint8_t) DMA[d].AAddress;
			case 0x3: /* 0x43x3: A1TxH */
				return DMA[d].AAddress >> 8;
			case 0x4: /* 0x43x4: A1Bx */
				return DMA[d].ABank;
			case 0x5: /* 0x43x5: DASxL */
				return (uint8_t) DMA[d].DMACountOrHDMAIndirectAddress;
			case 0x6: /* 0x43x6: DASxH */
				return DMA[d].DMACountOrHDMAIndirectAddress >> 8;
			case 0x7: /* 0x43x7: DASBx */
				return DMA[d].IndirectBank;
			case 0x8: /* 0x43x8: A2AxL */
				return (uint8_t) DMA[d].Address;
			case 0x9: /* 0x43x9: A2AxH */
				return DMA[d].Address >> 8;
			case 0xa: /* 0x43xa: NLTRx */
				return DMA[d].LineCount ^ (DMA[d].Repeat ? 0x00 : 0x80);
			case 0xb: /* 0x43xb: ????x */
			case 0xf: /* 0x43xf: mirror of 0x43xb */
				return DMA[d].UnknownByte;
			default:
				return CPU.OpenBus;
		}
	}

	if (address >= 0x4213 && address <= 0x421f) /* RDIO, RDDIV{L,H}, RDMPY{L,H}, JOY{1,2,3,4}{L,H} */
		return Memory->FillRAM[address];

	switch (address)
	{
		case 0x4210: /* RDNMI */
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
			byte = Memory->FillRAM[0x4210];
			Memory->FillRAM[0x4210] = CPU_VER;
			return (byte & 0x80) | (CPU.OpenBus & 0x70) | CPU_VER;
		case 0x4211: /* TIMEUP */
			byte = CPUCheckIRQSource(PPU_IRQ_SOURCE) ? 0x80 : 0;
			CPUClearIRQSource(PPU_IRQ_SOURCE);
			return byte | (CPU.OpenBus & 0x7f);
		case 0x4212: /* HVBJOY */
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
			return Register4212() | (CPU.OpenBus & 0x3e);
		default:
			if ((Settings.Chip & SPC7110) == SPC7110)
			{
				if (address >= 0x4800)
					return GetSPC7110(address);
			}
			else if (Settings.Chip == S_DD1)
			{
				if (address >= 0x4800 && address <= 0x4807)
					return Memory->FillRAM[address];
			}

			return CPU.OpenBus;
	}
}

void CPUSet(uint8_t byte, uint16_t address)
{
	uint8_t  i, shift;
	uint16_t pos, a, div, rem;
	uint32_t res;

	if (address < 0x4200)
	{
		if (!CPUExtra.InDMAorHDMA)
			CPUAddCycles(Timings.OneCycle); /* XSlow */

		if (address == 0x4016) /* JOYSER0 */
			SetJoypadLatch(byte & 1);

		if (address != 0x4017) /* not JOYSER1 */
			Memory->FillRAM[address] = byte;

		return;
	}

	if ((address & 0xff80) == 0x4300)
	{
		int8_t d = (address >> 4) & 0x7;

		if (CPUExtra.InDMAorHDMA)
			return;

		switch (address & 0xf)
		{
			case 0x0: /* 0x43x0: DMAPx */
				DMA[d].ReverseTransfer        = !!(byte & 0x80);
				DMA[d].HDMAIndirectAddressing = !!(byte & 0x40);
				DMA[d].UnusedBit43x0          = !!(byte & 0x20);
				DMA[d].AAddressDecrement      = !!(byte & 0x10);
				DMA[d].AAddressFixed          = !!(byte & 0x08);
				DMA[d].TransferMode           =    byte & 7;
				return;
			case 0x1: /* 0x43x1: BBADx */
				DMA[d].BAddress = byte;
				return;
			case 0x2: /* 0x43x2: A1TxL */
				DMA[d].AAddress &= 0xff00;
				DMA[d].AAddress |= byte;
				return;
			case 0x3: /* 0x43x3: A1TxH */
				DMA[d].AAddress &= 0xff;
				DMA[d].AAddress |= byte << 8;
				return;
			case 0x4: /* 0x43x4: A1Bx */
				DMA[d].ABank = byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x5: /* 0x43x5: DASxL */
				DMA[d].DMACountOrHDMAIndirectAddress &= 0xff00;
				DMA[d].DMACountOrHDMAIndirectAddress |= byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x6: /* 0x43x6: DASxH */
				DMA[d].DMACountOrHDMAIndirectAddress &= 0xff;
				DMA[d].DMACountOrHDMAIndirectAddress |= byte << 8;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x7: /* 0x43x7: DASBx */
				DMA[d].IndirectBank = byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x8: /* 0x43x8: A2AxL */
				DMA[d].Address &= 0xff00;
				DMA[d].Address |= byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x9: /* 0x43x9: A2AxH */
				DMA[d].Address &= 0xff;
				DMA[d].Address |= byte << 8;
				HDMAMemPointers[d] = NULL;
				return;
			case 0xa: /* 0x43xa: NLTRx */
				if (byte & 0x7f)
				{
					DMA[d].LineCount = byte & 0x7f;
					DMA[d].Repeat = !(byte & 0x80);
				}
				else
				{
					DMA[d].LineCount = 128;
					DMA[d].Repeat = !!(byte & 0x80);
				}

				return;
			case 0xb: /* 0x43xb: ????x */
			case 0xf: /* 0x43xf: mirror of 0x43xb */
				DMA[d].UnknownByte = byte;
				return;
			default:
				Memory->FillRAM[address] = byte;
				return;
		}
	}

	if (address >= 0x4210 && address <= 0x421f)
		return;

	switch (address)
	{
		case 0x4200: /* NMITIMEN */
			PPU.VTimerEnabled = !!(byte & 0x20);
			PPU.HTimerEnabled = !!(byte & 0x10);

			if ((Memory->FillRAM[address] ^ byte) & 0x30)
				UpdateHVTimerPosition();

			/* The case that IRQ will trigger in an instruction such as STA $4200.
			 * FIXME: not true but good enough for this emulator, I think. */
			CheckMissingHTimerRange(CPUExtra.PrevCycles, CPUExtra.Cycles - CPUExtra.PrevCycles);

			if (!(byte & 0x30))
				CPUClearIRQSource(PPU_IRQ_SOURCE);

			/* NMI can trigger immediately during VBlank as long as NMIRead ($4210) wasn't cleared. */
			if ((byte & 0x80) && !(Memory->FillRAM[address] & 0x80) && (CPUExtra.VCounter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE) && (Memory->FillRAM[0x4210] & 0x80))
			{
				/* FIXME: triggered at HC+=6, checked just before the final CPU cycle, then, when to call CPUOpcodeNMI()? */
				CPU.Flags |= NMI_FLAG;
				Timings.NMITriggerPos = CPUExtra.Cycles + 6 + 6;
			}

			Memory->FillRAM[address] = byte;
			return;
		case 0x4201: /* WRIO */
			if (!(byte & 0x80) && (Memory->FillRAM[0x4213] & 0x80) == 0x80)
				LatchCounters(1);
			else
				TryGunLatch(!!(byte & 0x80));

			Memory->FillRAM[address] = Memory->FillRAM[0x4213] = byte;
			return;
		case 0x4202: /* WRMPYA */
		case 0x4204: /* WRDIVL */
		case 0x4205: /* WRDIVH */
			Memory->FillRAM[address] = byte;
			return;
		case 0x4203: /* WRMPYB */
			/* FIXME: The update occurs 8 machine cycles after $4203 is set. */
			res = Memory->FillRAM[0x4202] * byte;
			Memory->FillRAM[0x4216] = (uint8_t) res;
			Memory->FillRAM[0x4217] = (uint8_t) (res >> 8);
			Memory->FillRAM[address] = byte;
			return;
		case 0x4206: /* WRDIVB */
			/* FIXME: The update occurs 16 machine cycles after $4206 is set. */
			a = Memory->FillRAM[0x4204] + (Memory->FillRAM[0x4205] << 8);
			div = byte ? a / byte : 0xffff;
			rem = byte ? a % byte : a;
			Memory->FillRAM[0x4214] = (uint8_t) div;
			Memory->FillRAM[0x4215] = div >> 8;
			Memory->FillRAM[0x4216] = (uint8_t) rem;
			Memory->FillRAM[0x4217] = rem >> 8;
			Memory->FillRAM[address] = byte;
			return;
		case 0x4207: /* HTIMEL */
		case 0x4208: /* HTIMEH */
			pos = PPU.IRQHBeamPos;

			if (address == 0x4207)
				PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff00) | byte;
			else
				PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff) | ((byte & 1) << 8);

			if (PPU.IRQHBeamPos != pos && PPU.HTimerEnabled)
				UpdateHVTimerPosition();

			Memory->FillRAM[address] = byte;
			return;
		case 0x4209: /* VTIMEL */
		case 0x420a: /* VTIMEH */
			pos = PPU.IRQVBeamPos;

			if (address == 0x4209)
				PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff00) | byte;
			else
				PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff) | ((byte & 1) << 8);

			if (PPU.IRQVBeamPos != pos && PPU.VTimerEnabled)
				UpdateHVTimerPosition();

			Memory->FillRAM[address] = byte;
			return;
		case 0x420b: /* MDMAEN */
			if (CPUExtra.InDMAorHDMA)
				return;

			if (byte) /* XXX: Not quite right... */
				CPUAddCycles(Timings.DMACPUSync);

			for (i = 0, shift = 1; i <= 7; i++, shift <<= 1)
				if (byte & shift)
					DoDMA(i);

			Memory->FillRAM[address] = byte;
			return;
		case 0x420c: /* HDMAEN */
			if (CPUExtra.InDMAorHDMA)
				return;

			Memory->FillRAM[address] = byte;
			PPU.HDMA = byte & ~PPU.HDMAEnded;
			return;
		case 0x420d: /* MEMSEL */
			if ((byte & 1) ^ (Memory->FillRAM[address] & 1))
			{
				CPUExtra.FastROMSpeed = (byte & 1) ? Timings.OneCycle : Timings.SlowOneCycle;
				CPUSetPCBase(CPU.Registers.PBPC); /* will update CPU.MemSpeed and CPU.MemSpeedx2 */
			}

			Memory->FillRAM[address] = byte;
			return;
		default:
			if ((Settings.Chip & SPC7110) == SPC7110)
			{
				if (address >= 0x4800)
					SetSPC7110(byte, address);
			}
			else if (Settings.Chip == S_DD1)
			{
				if (address >= 0x4804 && address <= 0x4807)
					SetSDD1MemoryMap(address & ~0x4804, byte & 7);
			}

			Memory->FillRAM[address] = byte;
			return;
	}
}

static inline int32_t MemorySpeed(uint32_t address)
{
	if (address & 0x408000)
	{
		if (address & 0x800000)
			return CPUExtra.FastROMSpeed;

		return Timings.SlowOneCycle;
	}

	if ((address + 0x6000) & 0x4000)
		return Timings.SlowOneCycle;

	if ((address - 0x4000) & 0x7e00)
		return Timings.OneCycle;

	return Timings.TwoCycles;
}

static inline void AddNumCyclesInMemAccess(int32_t cycles)
{
	if (!CPUExtra.InDMAorHDMA)
		CPUAddCycles(cycles);
}

static inline void AddCyclesInMemAccess(uint32_t address)
{
	AddNumCyclesInMemAccess(MemorySpeed(address));
}

static inline void AddCyclesX2InMemAccess(uint32_t address)
{
	AddNumCyclesInMemAccess(MemorySpeed(address) << 1);
}

uint8_t CPUGetByte(uint32_t address)
{
	uint8_t  byte;
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* getAddress = Memory->Map[block];

	if (getAddress >= (uint8_t*) MAP_LAST)
	{
		if (Memory->BlockMapType[block] == MAP_TYPE_RAM)
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;

		byte = getAddress[address & 0xffff];
		AddCyclesInMemAccess(address);
		return byte;
	}

	switch ((intptr_t) getAddress)
	{
		case MAP_CPU:
			byte = CPUGet(address & 0xffff);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_PPU:
			if (CPUExtra.InDMAorHDMA && (address & 0xff00) == 0x2100)
				return CPU.OpenBus;

			byte = GetPPU(address & 0xffff);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_LOROM_SRAM:
		case MAP_SA1RAM:
			byte = Memory->SRAM[(((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask];
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_HIROM_SRAM:
		case MAP_RONLY_SRAM:
			byte = Memory->SRAM[((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask];
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_BWRAM:
			byte = Memory->BWRAM[(address & 0x7fff) - 0x6000];
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_DSP:
			byte = GetDSP(address & 0xffff);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_SPC7110_ROM:
			byte = GetSPC7110Byte(address);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_SPC7110_DRAM:
			byte = GetSPC7110(0x4800);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_CX4:
			byte = Cx4Get(address & 0xffff);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_OBC_RAM:
			byte = OBC1Get(address & 0xffff);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_SETA_DSP:
			byte = SETAGet(address);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_BSX:
			byte = GetBSX(address);
			AddCyclesInMemAccess(address);
			return byte;
		case MAP_XBAND:
			byte = XBANDGet(address);
			AddCyclesInMemAccess(address);
			return byte;
		default:
			byte = CPU.OpenBus;
			AddCyclesInMemAccess(address);
			return byte;
	}
}

uint16_t CPUGetWord(uint32_t address, wrap_t w)
{
	uint16_t word;
	int32_t  block;
	uint8_t* getAddress;
	uint32_t mask = MEMMAP_MASK & (w == WRAP_PAGE ? 0xff : (w == WRAP_BANK ? 0xffff : 0xffffff));

	if ((address & mask) == mask)
	{
		PC_t a;
		CPU.OpenBus = CPUGetByte(address);

		switch (w)
		{
			case WRAP_PAGE:
				a.xPBPC = address;
				a.B.xPCl++;
				return CPU.OpenBus | (CPUGetByte(a.xPBPC) << 8);
			case WRAP_BANK:
				a.xPBPC = address;
				a.W.xPC++;
				return CPU.OpenBus | (CPUGetByte(a.xPBPC) << 8);
			case WRAP_NONE:
			default:
				return CPU.OpenBus | (CPUGetByte(address + 1) << 8);
		}
	}

	block = (address & 0xffffff) >> MEMMAP_SHIFT;
	getAddress = Memory->Map[block];

	if (getAddress >= (uint8_t*) MAP_LAST)
	{
		if (Memory->BlockMapType[block] == MAP_TYPE_RAM)
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;

		word = Read16u(getAddress + (address & 0xffff));
		AddCyclesX2InMemAccess(address);
		return word;
	}

	switch ((intptr_t) getAddress)
	{
		case MAP_CPU:
			word  = CPUGet(address & 0xffff);
			AddCyclesInMemAccess(address);
			word |= CPUGet((address + 1) & 0xffff) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_PPU:
			if (CPUExtra.InDMAorHDMA)
			{
				word = CPU.OpenBus = CPUGetByte(address);
				return word | (CPUGetByte(address + 1) << 8);
			}

			word  = GetPPU(address & 0xffff);
			AddCyclesInMemAccess(address);
			word |= GetPPU((address + 1) & 0xffff) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_LOROM_SRAM:
		case MAP_SA1RAM:
			if (Memory->SRAMMask >= MEMMAP_MASK)
				word = Read16u(Memory->SRAM + ((((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask));
			else
				word = Memory->SRAM[(((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask] | (Memory->SRAM[((((address + 1) & 0xff0000) >> 1) | ((address + 1) & 0x7fff)) & Memory->SRAMMask] << 8);

			AddCyclesX2InMemAccess(address);
			return word;
		case MAP_HIROM_SRAM:
		case MAP_RONLY_SRAM:
			if (Memory->SRAMMask >= MEMMAP_MASK)
				word = Read16u(Memory->SRAM + (((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask));
			else
				word = Memory->SRAM[((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask] | (Memory->SRAM[(((address + 1) & 0x7fff) - 0x6000 + (((address + 1) & 0xf0000) >> 3)) & Memory->SRAMMask] << 8);

			AddCyclesX2InMemAccess(address);
			return word;
		case MAP_BWRAM:
			word = Read16u(Memory->BWRAM + (address & 0x7fff) - 0x6000);
			AddCyclesX2InMemAccess(address);
			return word;
		case MAP_DSP:
			word  = GetDSP(address & 0xffff);
			AddCyclesInMemAccess(address);
			word |= GetDSP((address + 1) & 0xffff) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_SPC7110_ROM:
			word  = GetSPC7110Byte(address);
			AddCyclesInMemAccess(address);
			word |= GetSPC7110Byte(address + 1) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_SPC7110_DRAM:
			word  = GetSPC7110(0x4800);
			AddCyclesInMemAccess(address);
			word |= GetSPC7110(0x4800) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_CX4:
			word  = Cx4Get(address & 0xffff);
			AddCyclesInMemAccess(address);
			word |= Cx4Get((address + 1) & 0xffff) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_OBC_RAM:
			word  = OBC1Get(address & 0xffff);
			AddCyclesInMemAccess(address);
			word |= OBC1Get((address + 1) & 0xffff) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_SETA_DSP:
			word  = SETAGet(address);
			AddCyclesInMemAccess(address);
			word |= SETAGet(address + 1) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_BSX:
			word  = GetBSX(address);
			AddCyclesInMemAccess(address);
			word |= GetBSX(address + 1) << 8;
			AddCyclesInMemAccess(address);
			return word;
		case MAP_XBAND:
			word  = XBANDGet(address);
			AddCyclesInMemAccess(address);
			word |= XBANDGet(address + 1) << 8;
			AddCyclesInMemAccess(address);
			return word;
		default:
			word = CPU.OpenBus | (CPU.OpenBus << 8);
			AddCyclesX2InMemAccess(address);
			return word;
	}
}

void CPUSetByte(uint8_t byte, uint32_t address)
{
	int32_t  block = (address & 0xffffff) >> MEMMAP_SHIFT;
	uint8_t* setAddress;
	CPUResetWait();

	if (Memory->BlockMapType[block] == MAP_TYPE_ROM)
	{
		AddCyclesInMemAccess(address);
		return;
	}

	setAddress = Memory->Map[block];

	if (setAddress >= (uint8_t*) MAP_LAST)
	{
		setAddress += address & 0xffff;

		if ((Settings.Chip == SA_1) && (setAddress == SA1Extra.WaitByteAddress1 || setAddress == SA1Extra.WaitByteAddress2))
		{
			SA1.Executing = !!SA1.Opcodes;
			SA1.WaitCounter = 0;
		}

		*setAddress = byte;
		AddCyclesInMemAccess(address);
		return;
	}

	switch ((intptr_t) setAddress)
	{
		case MAP_CPU:
			CPUSet(byte, address & 0xffff);
			AddCyclesInMemAccess(address);
			return;
		case MAP_PPU:
			if (CPUExtra.InDMAorHDMA && (address & 0xff00) == 0x2100)
				return;

			AddCyclesInMemAccess(address);
			SetPPU(byte, address & 0xffff);
			return;
		case MAP_LOROM_SRAM:
			if (Memory->SRAMMask)
			{
				Memory->SRAM[(((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask] = byte;
				CPUExtra.SRAMModified = true;
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_HIROM_SRAM:
			if (Memory->SRAMMask)
			{
				Memory->SRAM[((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask] = byte;
				CPUExtra.SRAMModified = true;
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_BWRAM:
			Memory->BWRAM[(address & 0x7fff) - 0x6000] = byte;
			CPUExtra.SRAMModified = true;
			AddCyclesInMemAccess(address);
			return;
		case MAP_SA1RAM:
			Memory->SRAM[address & 0xffff] = byte;
			SA1.Executing = !SA1Extra.Waiting;
			AddCyclesInMemAccess(address);
			return;
		case MAP_DSP:
			SetDSP(byte, address & 0xffff);
			AddCyclesInMemAccess(address);
			return;
		case MAP_CX4:
			Cx4Set(byte, address & 0xffff);
			AddCyclesInMemAccess(address);
			return;
		case MAP_OBC_RAM:
			OBC1Set(byte, address & 0xffff);
			AddCyclesInMemAccess(address);
			return;
		case MAP_SETA_DSP:
			SETASet(byte, address);
			AddCyclesInMemAccess(address);
			return;
		case MAP_BSX:
			SetBSX(byte, address);
			AddCyclesInMemAccess(address);
			return;
		case MAP_XBAND:
			XBANDSet(byte, address);
			AddCyclesInMemAccess(address);
			return;
		default:
			AddCyclesInMemAccess(address);
			return;
	}
}

void CPUSetWord(uint16_t word, uint32_t address, wrap_t w, writeorder_t o)
{
	int32_t  block;
	uint8_t* setAddress;
	uint32_t mask = MEMMAP_MASK & (w == WRAP_PAGE ? 0xff : (w == WRAP_BANK ? 0xffff : 0xffffff));

	if ((address & mask) == mask)
	{
		PC_t a;

		if (!o)
			CPUSetByte((uint8_t) word, address);

		switch (w)
		{
			case WRAP_PAGE:
				a.xPBPC = address;
				a.B.xPCl++;
				CPUSetByte(word >> 8, a.xPBPC);
				break;
			case WRAP_BANK:
				a.xPBPC = address;
				a.W.xPC++;
				CPUSetByte(word >> 8, a.xPBPC);
				break;
			case WRAP_NONE:
			default:
				CPUSetByte(word >> 8, address + 1);
				break;
		}

		if (o)
			CPUSetByte((uint8_t) word, address);

		return;
	}

	CPUResetWait();
	block = (address & 0xffffff) >> MEMMAP_SHIFT;

	if (Memory->BlockMapType[block] == MAP_TYPE_ROM)
	{
		AddCyclesX2InMemAccess(address);
		return;
	}

	setAddress = Memory->Map[block];

	if (setAddress >= (uint8_t*) MAP_LAST)
	{
		setAddress += address & 0xffff;

		if ((Settings.Chip == SA_1) && (setAddress == SA1Extra.WaitByteAddress1 || setAddress == SA1Extra.WaitByteAddress2))
		{
			SA1.Executing = !!SA1.Opcodes;
			SA1.WaitCounter = 0;
		}

		Write16u(setAddress, word);
		AddCyclesX2InMemAccess(address);
		return;
	}

	switch ((intptr_t) setAddress)
	{
		case MAP_CPU:
			if (o)
			{
				CPUSet(word >> 8, (address + 1) & 0xffff);
				AddCyclesInMemAccess(address);
				CPUSet((uint8_t) word, address & 0xffff);
			}
			else
			{
				AddCyclesInMemAccess(address); /* We do this a bit early here, fixes Cho Aniki */
				CPUSet((uint8_t) word, address & 0xffff);
				CPUSet(word >> 8, (address + 1) & 0xffff);
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_PPU:
			if (CPUExtra.InDMAorHDMA)
			{
				if ((address & 0xff00) != 0x2100)
					SetPPU((uint8_t) word, address & 0xffff);

				if (((address + 1) & 0xff00) != 0x2100)
					SetPPU(word >> 8, (address + 1) & 0xffff);

				return;
			}

			AddCyclesX2InMemAccess(address); /* We do this a bit early here, fixes Circuit USA */

			if (o)
			{
				SetPPU(word >> 8, (address + 1) & 0xffff);
				SetPPU((uint8_t) word, address & 0xffff);
			}
			else
			{
				SetPPU((uint8_t) word, address & 0xffff);
				SetPPU(word >> 8, (address + 1) & 0xffff);
			}

			return;
		case MAP_LOROM_SRAM:
			if (Memory->SRAMMask)
			{
				if (Memory->SRAMMask < MEMMAP_MASK)
				{
					Memory->SRAM[(((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask] = (uint8_t) word;
					Memory->SRAM[((((address + 1) & 0xff0000) >> 1) | ((address + 1) & 0x7fff)) & Memory->SRAMMask] = word >> 8;
				}
				else
					Write16u(Memory->SRAM + ((((address & 0xff0000) >> 1) | (address & 0x7fff)) & Memory->SRAMMask), word);

				CPUExtra.SRAMModified = true;
			}

			AddCyclesX2InMemAccess(address);
			return;
		case MAP_HIROM_SRAM:
			if (Memory->SRAMMask)
			{
				if (Memory->SRAMMask < MEMMAP_MASK)
				{
					Memory->SRAM[((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask] = (uint8_t) word;
					Memory->SRAM[(((address + 1) & 0x7fff) - 0x6000 + (((address + 1) & 0xf0000) >> 3)) & Memory->SRAMMask] = word >> 8;
				}
				else
					Write16u(Memory->SRAM + (((address & 0x7fff) - 0x6000 + ((address & 0xf0000) >> 3)) & Memory->SRAMMask), word);

				CPUExtra.SRAMModified = true;
			}

			AddCyclesX2InMemAccess(address);
			return;
		case MAP_BWRAM:
			Write16u(Memory->BWRAM + (address & 0x7fff) - 0x6000, word);
			CPUExtra.SRAMModified = true;
			AddCyclesX2InMemAccess(address);
			return;
		case MAP_SA1RAM:
			Write16u(Memory->SRAM + (address & 0xffff), word);
			SA1.Executing = !SA1Extra.Waiting;
			AddCyclesX2InMemAccess(address);
			return;
		case MAP_DSP:
			if (o)
			{
				SetDSP(word >> 8, (address + 1) & 0xffff);
				AddCyclesInMemAccess(address);
				SetDSP((uint8_t) word, address & 0xffff);
			}
			else
			{
				SetDSP((uint8_t) word, address & 0xffff);
				AddCyclesInMemAccess(address);
				SetDSP(word >> 8, (address + 1) & 0xffff);
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_CX4:
			if (o)
			{
				Cx4Set(word >> 8, (address + 1) & 0xffff);
				AddCyclesInMemAccess(address);
				Cx4Set((uint8_t) word, address & 0xffff);
			}
			else
			{
				Cx4Set((uint8_t) word, address & 0xffff);
				AddCyclesInMemAccess(address);
				Cx4Set(word >> 8, (address + 1) & 0xffff);
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_OBC_RAM:
			if (o)
			{
				OBC1Set(word >> 8, (address + 1) & 0xffff);
				AddCyclesInMemAccess(address);
				OBC1Set((uint8_t) word, address & 0xffff);
			}
			else
			{
				OBC1Set((uint8_t) word, address & 0xffff);
				AddCyclesInMemAccess(address);
				OBC1Set(word >> 8, (address + 1) & 0xffff);
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_SETA_DSP:
			if (o)
			{
				SETASet(word >> 8, address + 1);
				AddCyclesInMemAccess(address);
				SETASet((uint8_t) word, address);
			}
			else
			{
				SETASet((uint8_t) word, address);
				AddCyclesInMemAccess(address);
				SETASet(word >> 8, address + 1);
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_BSX:
			if (o)
			{
				SetBSX(word >> 8, address + 1);
				AddCyclesInMemAccess(address);
				SetBSX((uint8_t) word, address);
			}
			else
			{
				SetBSX((uint8_t) word, address);
				AddCyclesInMemAccess(address);
				SetBSX(word >> 8, address + 1);
			}

			AddCyclesInMemAccess(address);
			return;
		case MAP_XBAND:
			if (o)
			{
				XBANDSet((uint8_t) (word >> 8), address + 1);
				AddCyclesInMemAccess(address);
				XBANDSet((uint8_t) word, address);
			}
			else
			{
				XBANDSet((uint8_t) word, address);
				AddCyclesInMemAccess(address);
				XBANDSet((uint8_t) (word >> 8), address + 1);
			}

			AddCyclesInMemAccess(address);
			return;
		default:
			AddCyclesX2InMemAccess(address);
			return;
	}
}

void CPUSetPCBase(uint32_t address)
{
	CPU.Registers.PBPC = address & 0xffffff;
	CPU.ShiftedPB = address & 0xff0000;
	CPUExtra.MemSpeed = MemorySpeed(address);
	CPUExtra.MemSpeedX2 = CPUExtra.MemSpeed << 1;
	CPU.PCBase = GetPCBasePointer(address);
}
