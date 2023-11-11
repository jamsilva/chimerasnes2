#ifndef CHISNES_APUMEMORY_H_
#define CHISNES_APUMEMORY_H_

#include "cpuexec.h"
#include "snesapu.h"

static inline uint8_t APUGetByte(uint16_t addr)
{
	uint8_t r;

	switch (addr)
	{
		case 0xf0: /* TEST */
		case 0xf1: /* CONTROL */
		case 0xfa: /* T0TARGET */
		case 0xfb: /* T1TARGET */
		case 0xfc: /* T2TARGET -- write-only registers */
			return 0x00;
		case 0xf2: /* DSPADDR */
		case 0xf4: /* CPUIO0 */
		case 0xf5: /* CPUIO1 */
		case 0xf6: /* CPUIO2 */
		case 0xf7: /* CPUIO3 */
		case 0xf8: /* RAM0 */
		case 0xf9: /* RAM1 */
			return IAPU.RAM[addr];
		case 0xf3: /* DSPDATA */
			return GetAPUDSP(IAPU.RAM[0xf2] & 0x7f); /* 0x80-0xff are read-only mirrors of 0x00-0x7f */
		case 0xfd: /* T0OUT */
		case 0xfe: /* T1OUT */
		case 0xff: /* T2OUT -- 4-bit counter values */
			r = IAPU.RAM[addr] & 15;
			IAPU.RAM[addr] = 0;
			return r;
		default:
			if (addr >= 0xffc0 && APU.ShowROM)
				return APUROM[addr & 0x3f];

			if (IAPU.RAM[0xf0] & 0x04) /* ram_disabled */
				return 0x5a;

			return IAPU.RAM[addr];
	}
}

static inline uint8_t APUGetByteDP(uint8_t addr)
{
	return APUGetByte((APUCheckDirectPage() ? 0x100 : 0) + addr);
}

static inline void APUSetByte(uint8_t byte, uint16_t addr)
{
	switch (addr)
	{
	case 0xf0: /* TEST */
		if (APUCheckDirectPage()) // writes only valid when P flag is clear
			break;

		IAPU.RAM[addr] = byte;
		t_sync_stage1(0);
		t_sync_stage1(1);
		t_sync_stage1(2);
		break;
	case 0xf1: /* CONTROL */
		SetAPUControl(byte);
		/* fall through */
	case 0xf2: /* DSPADDR */
	case 0xf8: /* RAM0 */
	case 0xf9: /* RAM1 */
		IAPU.RAM[addr] = byte;
		break;
	case 0xf3: /* DSPDATA */
		if (!(IAPU.RAM[0xf2] & 0x80)) /* 0x80-0xff is a read-only mirror of 0x00-0x7f */
			SetAPUDSP(IAPU.RAM[0xf2] & 0x7f, byte);

		IAPU.RAM[addr] = byte;
		break;
	case 0xf4: /* CPUIO0 */
	case 0xf5: /* CPUIO1 */
	case 0xf6: /* CPUIO2 */
	case 0xf7: /* CPUIO3 */
		if (!CPUExtra.SSMPSync && !CPUExtra.InDMAorHDMA)
			CPUSync(); /* "HIOUDEN" "ZAN3 SFC" */

		APU.OutPorts[addr - 0xf4] = byte;
		break;
	case 0xfa: /* T0TARGET */
	case 0xfb: /* T1TARGET */
	case 0xfc: /* T2TARGET */
		IAPU.RAM[addr] = byte;
		APU.TimerTarget[addr - 0xfa] = byte ? byte : 0x100;
		break;
	case 0xfd: /* T0OUT */
	case 0xfe: /* T1OUT */
	case 0xff: /* T2OUT -- read-only registers */
		break;
	default:
		if ((IAPU.RAM[0xf0] & 0x02) && !(IAPU.RAM[0xf0] & 0x04)) /* writes to $ffc0-$ffff always go to apuram, even if the iplrom is enabled */
			IAPU.RAM[addr] = byte;

		break;
	}
}

static inline void APUSetByteDP(uint8_t byte, uint8_t addr)
{
	APUSetByte(byte, (APUCheckDirectPage() ? 0x100 : 0) + addr);
}

#endif
