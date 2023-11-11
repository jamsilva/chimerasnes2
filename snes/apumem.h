#ifndef CHISNES_APUMEMORY_H_
#define CHISNES_APUMEMORY_H_

#include "cpuexec.h"
#include "snesapu.h"

static inline uint8_t APU_GETBYTE(uint16_t addr)
{
	uint8_t r;
	switch (addr)
	{
	case 0xf0: // TEST -- write-only register
		r = 0x00;
		break;

	case 0xf1: // CONTROL -- write-only register
		r = 0x00;
		break;

	case 0xf2: // DSPADDR
		r = IAPU.RAM[addr];
		break;

	case 0xf3: // DSPDATA
		// 0x80-0xff are read-only mirrors of 0x00-0x7f
		r = GetAPUDSP(IAPU.RAM[0xf2] & 0x7f);
		break;

	case 0xf4: // CPUIO0
	case 0xf5: // CPUIO1
	case 0xf6: // CPUIO2
	case 0xf7: // CPUIO3
	case 0xf8: // RAM0
	case 0xf9: // RAM1
		r = IAPU.RAM[addr];
		break;

	case 0xfa: // T0TARGET
	case 0xfb: // T1TARGET
	case 0xfc: // T2TARGET -- write-only registers
		r = 0x00;
		break;

	case 0xfd: // T0OUT -- 4-bit counter value
	case 0xfe: // T1OUT -- 4-bit counter value
	case 0xff: // T2OUT -- 4-bit counter value
		r              = IAPU.RAM[addr] & 15;
		IAPU.RAM[addr] = 0;
		break;

	default:
		if (addr >= 0xffc0 && APU.ShowROM)
			r = APUROM[addr & 0x3f];
		else if (IAPU.RAM[0xf0] & 0x04) // ram_disabled
			r = 0x5a;                   // 0xff on mini-SNES
		else
			r = IAPU.RAM[addr];
		break;
	}
	return r;
}

static inline uint8_t APUGetByte(uint16_t Address)
{
	return APU_GETBYTE(Address);
}

static inline uint8_t APUGetByteDP(uint8_t Address)
{
	return APU_GETBYTE((APUCheckDirectPage() ? 0x100 : 0) + Address);
}

static inline void APU_SETBYTE(uint8_t data, uint16_t addr)
{
	switch (addr)
	{
	case 0xf0:                    // TEST
		if (APUCheckDirectPage()) // writes only valid when P flag is clear
			break;
		IAPU.RAM[addr] = data;
		t_sync_stage1(0);
		t_sync_stage1(1);
		t_sync_stage1(2);
		break;

	case 0xf1: // CONTROL
		SetAPUControl(data);
		IAPU.RAM[addr] = data;
		break;

	case 0xf2: // DSPADDR
		IAPU.RAM[addr] = data;
		break;

	case 0xf3: // DSPDATA
		// 0x80-0xff is a read-only mirror of 0x00-0x7f
		if (!(IAPU.RAM[0xf2] & 0x80))
			SetAPUDSP(IAPU.RAM[0xf2] & 0x7f, data);
		IAPU.RAM[addr] = data;
		break;

	case 0xf4: // CPUIO0
	case 0xf5: // CPUIO1
	case 0xf6: // CPUIO2
	case 0xf7: // CPUIO3
		if (!CPU.ssmp_sync && !CPU.InDMAorHDMA)
			scpu_sync(); //"HIOUDEN" "ZAN3 SFC"

		APU.OutPorts[addr - 0xf4] = data;
		break;

	case 0xf8: // RAM0
	case 0xf9: // RAM1
		IAPU.RAM[addr] = data;
		break;

	case 0xfa: // T0TARGET
	case 0xfb: // T1TARGET
	case 0xfc: // T2TARGET
		IAPU.RAM[addr]               = data;
		APU.TimerTarget[addr - 0xfa] = data == 0 ? 0x100 : data;
		break;

	case 0xfd: // T0OUT
	case 0xfe: // T1OUT
	case 0xff: // T2OUT -- read-only registers
		break;

	default:
		// writes to $ffc0-$ffff always go to apuram, even if the iplrom is enabled
		if ((IAPU.RAM[0xf0] & 0x02) && !(IAPU.RAM[0xf0] & 0x04))
			IAPU.RAM[addr] = data;
		break;
	}
}

static inline void APUSetByte(uint8_t byte, uint16_t Address)
{
	APU_SETBYTE(byte, Address);
}

static inline void APUSetByteDP(uint8_t byte, uint8_t Address)
{
	APU_SETBYTE(byte, (APUCheckDirectPage() ? 0x100 : 0) + Address);
}

#endif
