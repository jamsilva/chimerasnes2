#include "controls.h"
#include "cpuexec.h"
#include "dma.h"
#include "ppu.h"
#include "sdd1.h"
#include "spc7110.h"

/* TODO - make this a common function */
static inline void CPUAddCycles(int32_t cycles)
{
	CPU.Cycles += cycles;
}

uint8_t CPUGet(uint16_t Address)
{
	uint8_t byte;
	int32_t d;

	if (Address < 0x4200)
	{
		if (!CPU.InDMAorHDMA)
			CPUAddCycles(Timings.OneCycle); /* XSlow */

		if ((Address & ~0x1) == 0x4016) /* JOYSER{0,1} */
			return ReadJOYSERn(Address);

		return CPU.OpenBus;
	}

	if ((Address & 0xff80) == 0x4300)
	{
		if (CPU.InDMAorHDMA)
			return CPU.OpenBus;

		d = (Address >> 4) & 0x7;

		switch (Address & 0xf)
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

	if (Address >= 0x4213 && Address <= 0x421f)
		return Memory->FillRAM[Address];

	switch (Address)
	{
		case 0x4210: /* RDNMI */
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
			byte = Memory->FillRAM[0x4210];
			Memory->FillRAM[0x4210] = Model->_5A22;
			return (byte & 0x80) | (CPU.OpenBus & 0x70) | Model->_5A22;
		case 0x4211: /* TIMEUP */
			byte = (CPU.IRQActive & PPU_IRQ_SOURCE) ? 0x80 : 0;
			ClearIRQSource(PPU_IRQ_SOURCE);
			return byte | (CPU.OpenBus & 0x7f);
		case 0x4212: /* HVBJOY */
			CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
			return Register4212() | (CPU.OpenBus & 0x3e);
		default:
			if ((Settings.Chip & SPC7110) == SPC7110 && Address >= 0x4800)
				return GetSPC7110(Address);
			else if (Settings.Chip == S_DD1 && Address >= 0x4800 && Address <= 0x4807)
				return Memory->FillRAM[Address];

			return CPU.OpenBus;
	}
}

void CPUSet(uint8_t Byte, uint16_t Address)
{
	int32_t  d;
	uint16_t pos, a, div, rem;
	uint32_t res;

	if (Address < 0x4200)
	{
		if (!CPU.InDMAorHDMA)
			CPUAddCycles(Timings.OneCycle); /* XSlow */

		if (Address == 0x4017) /* JOYSER1 */
			return;

		if (Address == 0x4016) /* JOYSER0 */
			SetJoypadLatch(Byte & 1);

		Memory->FillRAM[Address] = Byte;
		return;
	}

	if ((Address & 0xff80) == 0x4300)
	{
		if (CPU.InDMAorHDMA)
			return;

		d = (Address >> 4) & 0x7;

		switch (Address & 0xf)
		{
			case 0x0: /* 0x43x0: DMAPx */
				DMA[d].ReverseTransfer        = (bool) (Byte & 0x80);
				DMA[d].HDMAIndirectAddressing = (bool) (Byte & 0x40);
				DMA[d].UnusedBit43x0          = (bool) (Byte & 0x20);
				DMA[d].AAddressDecrement      = (bool) (Byte & 0x10);
				DMA[d].AAddressFixed          = (bool) (Byte & 0x08);
				DMA[d].TransferMode           =         Byte & 7;
				return;
			case 0x1: /* 0x43x1: BBADx */
				DMA[d].BAddress = Byte;
				return;
			case 0x2: /* 0x43x2: A1TxL */
				DMA[d].AAddress &= 0xff00;
				DMA[d].AAddress |= Byte;
				return;
			case 0x3: /* 0x43x3: A1TxH */
				DMA[d].AAddress &= 0xff;
				DMA[d].AAddress |= Byte << 8;
				return;
			case 0x4: /* 0x43x4: A1Bx */
				DMA[d].ABank = Byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x5: /* 0x43x5: DASxL */
				DMA[d].DMACountOrHDMAIndirectAddress &= 0xff00;
				DMA[d].DMACountOrHDMAIndirectAddress |= Byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x6: /* 0x43x6: DASxH */
				DMA[d].DMACountOrHDMAIndirectAddress &= 0xff;
				DMA[d].DMACountOrHDMAIndirectAddress |= Byte << 8;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x7: /* 0x43x7: DASBx */
				DMA[d].IndirectBank = Byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x8: /* 0x43x8: A2AxL */
				DMA[d].Address &= 0xff00;
				DMA[d].Address |= Byte;
				HDMAMemPointers[d] = NULL;
				return;
			case 0x9: /* 0x43x9: A2AxH */
				DMA[d].Address &= 0xff;
				DMA[d].Address |= Byte << 8;
				HDMAMemPointers[d] = NULL;
				return;
			case 0xa: /* 0x43xa: NLTRx */
				if (Byte & 0x7f)
				{
					DMA[d].LineCount = Byte & 0x7f;
					DMA[d].Repeat = !(Byte & 0x80);
				}
				else
				{
					DMA[d].LineCount = 128;
					DMA[d].Repeat = (bool) (Byte & 0x80);
				}

				return;
			case 0xb: /* 0x43xb: ????x */
			case 0xf: /* 0x43xf: mirror of 0x43xb */
				DMA[d].UnknownByte = Byte;
				return;
			default:
				Memory->FillRAM[Address] = Byte;
				return;
		}
	}

	if (Address >= 0x4213 && Address <= 0x421f)
		return;

	switch (Address)
	{
		case 0x4200: /* NMITIMEN */
			PPU.VTimerEnabled = (bool) (Byte & 0x20);
			PPU.HTimerEnabled = (bool) (Byte & 0x10);

			if ((Memory->FillRAM[Address] ^ Byte) & 0x30)
				UpdateHVTimerPosition();

			/* The case that IRQ will trigger in an instruction such as STA $4200.
			 * FIXME: not true but good enough for Snes9x, I think. */
			CheckMissingHTimerRange(CPU.PrevCycles, CPU.Cycles - CPU.PrevCycles);

			if (!(Byte & 0x30))
				ClearIRQSource(PPU_IRQ_SOURCE);

			/* NMI can trigger immediately during VBlank as long as NMI_read ($4210) wasn't cleared. */
			if ((Byte & 0x80) && !(Memory->FillRAM[Address] & 0x80) && (CPU.VCounter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE) && (Memory->FillRAM[0x4210] & 0x80))
			{
				/* FIXME: triggered at HC+=6, checked just before the final CPU cycle, then, when to call CPUOpcodeNMI()? */
				CPU.Flags |= NMI_FLAG;
				Timings.NMITriggerPos = CPU.Cycles + 6 + 6;
			}

			Memory->FillRAM[Address] = Byte;
			return;
		case 0x4201: /* WRIO */
			if (!(Byte & 0x80) && (Memory->FillRAM[0x4213] & 0x80) == 0x80)
				LatchCounters(1);
			else
				TryGunLatch((bool) (Byte & 0x80));

			Memory->FillRAM[Address] = Memory->FillRAM[0x4213] = Byte;
			return;
		case 0x4202: /* WRMPYA */
		case 0x4204: /* WRDIVL */
		case 0x4205: /* WRDIVH */
			Memory->FillRAM[Address] = Byte;
			return;
		case 0x4203: /* WRMPYB */
			/* FIXME: The update occurs 8 machine cycles after $4203 is set. */
			res = Memory->FillRAM[0x4202] * Byte;
			Memory->FillRAM[0x4216] = (uint8_t) res;
			Memory->FillRAM[0x4217] = (uint8_t) (res >> 8);
			Memory->FillRAM[Address] = Byte;
			return;
		case 0x4206: /* WRDIVB */
			/* FIXME: The update occurs 16 machine cycles after $4206 is set. */
			a = Memory->FillRAM[0x4204] + (Memory->FillRAM[0x4205] << 8);
			div = Byte ? a / Byte : 0xffff;
			rem = Byte ? a % Byte : a;
			Memory->FillRAM[0x4214] = (uint8_t) div;
			Memory->FillRAM[0x4215] = div >> 8;
			Memory->FillRAM[0x4216] = (uint8_t) rem;
			Memory->FillRAM[0x4217] = rem >> 8;
			Memory->FillRAM[Address] = Byte;
			return;
		case 0x4207: /* HTIMEL */
		case 0x4208: /* HTIMEH */
			pos = PPU.IRQHBeamPos;

			if (Address == 0x4207)
				PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff00) | Byte;
			else
				PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff) | ((Byte & 1) << 8);

			if (PPU.IRQHBeamPos != pos && PPU.HTimerEnabled)
				UpdateHVTimerPosition();

			Memory->FillRAM[Address] = Byte;
			return;
		case 0x4209: /* VTIMEL */
		case 0x420a: /* VTIMEH */
			pos = PPU.IRQVBeamPos;

			if (Address == 0x4209)
				PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff00) | Byte;
			else
				PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff) | ((Byte & 1) << 8);

			if (PPU.IRQVBeamPos != pos && PPU.VTimerEnabled)
				UpdateHVTimerPosition();

			Memory->FillRAM[Address] = Byte;
			return;
		case 0x420b: /* MDMAEN */
			if (CPU.InDMAorHDMA)
				return;

			if (Byte) /* XXX: Not quite right... */
				CPUAddCycles(Timings.DMACPUSync);

			for (pos = 0, a = 0x01 ; pos < 8 ; pos++, a <<= 1)
				if (Byte & a)
					DoDMA(pos);

			Memory->FillRAM[Address] = Byte;
			return;
		case 0x420c: /* HDMAEN */
			if (CPU.InDMAorHDMA)
				return;

			Memory->FillRAM[Address] = Byte;
			PPU.HDMA = Byte & ~PPU.HDMAEnded;
			return;
		case 0x420d: // MEMSEL
			if ((Byte & 1) != (Memory->FillRAM[Address] & 1))
			{
				CPU.FastROMSpeed = (Byte & 1) ? Timings.OneCycle : Timings.SlowOneCycle;
				FixROMSpeed();
			}

			Memory->FillRAM[Address] = Byte;
			return;
		default:
			if ((Settings.Chip & SPC7110) == SPC7110 && Address >= 0x4800)
				SetSPC7110(Byte, Address);
			else if (Settings.Chip == S_DD1 && Address >= 0x4804 && Address <= 0x4807)
				SetSDD1MemoryMap(Address - 0x4804, Byte & 7);

			Memory->FillRAM[Address] = Byte;
			return;
	}
}
