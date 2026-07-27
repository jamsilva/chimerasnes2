#include <time.h>

#include "utils/state.h"

#include "spc7110.h"
#include "spc7110dec.h"
#include "memmap.h"
#include "new/config.h"

enum
{
	MINUTETICKS =  60,
	HOURTICKS   = (60 * MINUTETICKS),
	DAYTICKS    = (24 * HOURTICKS)
};

enum
{
	DATA_ROM_OFFSET = 0x100000
};

SPC7110Regs s7r;    /* SPC7110 registers, about 33KB */
S7RTC       rtc_f9; /* FEOEZ (and Shounen Jump no Shou) RTC */

static inline void WriteBCD(uint8_t* reg, uint8_t value)
{
	uint32_t tmp;
	divmod(value, 10, &tmp, reg);
	reg[1] = (uint8_t) tmp;
}

static inline uint8_t ReadBCD(const uint8_t* reg)
{
	return reg[0] + 10 * reg[1];
}

static inline uint32_t spc7110_leap_check(uint8_t month, uint16_t year)
{
	uint32_t y_div4 = !(year & 3);
	uint32_t cent_q;
	uint8_t  y_div100;
	divmod(year, 100, &cent_q, &y_div100);
	y_div100 ^= 1;
	uint32_t y_div400 = (!(cent_q & 3)) & y_div100;
	return (month == 2) & (y_div400 ^ y_div100 ^ y_div4);
}

static inline uint8_t spc7110_days_in_month(uint8_t month, uint16_t year)
{
	static const uint8_t days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	return days[month - 1] + spc7110_leap_check(month, year);
}

static inline uint64_t spc7110_rtc_get_system_time(void)
{
	return (uint64_t) time(NULL);
}

static void SetSPC7110SRAMMap(uint8_t newstate)
{
	if (newstate & 0x80)
	{
		Memory->Map[0x006] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x007] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x306] = (uint8_t*) MAP_HIROM_SRAM;
		Memory->Map[0x307] = (uint8_t*) MAP_HIROM_SRAM;
	}
	else
	{
		Memory->Map[0x006] = (uint8_t*) MAP_RONLY_SRAM;
		Memory->Map[0x007] = (uint8_t*) MAP_RONLY_SRAM;
		Memory->Map[0x306] = (uint8_t*) MAP_RONLY_SRAM;
		Memory->Map[0x307] = (uint8_t*) MAP_RONLY_SRAM;
	}
}

void UpdateRTC(void) /* Advance the RTC time */
{
	if (!rtc_f9.init || (rtc_f9.reg[0x0D] & 0x01) != 0 || (rtc_f9.reg[0x0F] & 0x03) != 0)
		return;

	uint64_t now = spc7110_rtc_get_system_time();
	uint64_t diff = now - rtc_f9.last_used;
	rtc_f9.last_used = now;

	if (diff <= 0)
		return;

	uint32_t tmp;
	uint8_t rem;
	diff += ReadBCD(rtc_f9.reg) + 60 * (ReadBCD(rtc_f9.reg + 2) + 60 * ReadBCD(rtc_f9.reg + 4));
	divmod(diff, 60, &tmp, &rem);
	uint32_t sec = rem;
	divmod(tmp, 60, &tmp, &rem);
	uint32_t min = rem;
	divmod(tmp, 24, &tmp, &rem);
	uint32_t hour = rem;
	uint32_t day = !!tmp;
	uint32_t year = ReadBCD(rtc_f9.reg + 10) + 1900;
	uint32_t month = ReadBCD(rtc_f9.reg + 8);
	rtc_f9.reg[12] += day;
	day += ReadBCD(rtc_f9.reg + 6);

	while (day > 0) /* Handle months */
	{
		uint8_t days_in_month = spc7110_days_in_month(month, year);

		if (day >= days_in_month)
		{
			day -= days_in_month;
			month++;

			if (month > 12)
			{
				year++;
				month = 1;
			}
		}
		else
			break;
	}

	WriteBCD(rtc_f9.reg,     (uint8_t) sec);
	WriteBCD(rtc_f9.reg + 2, (uint8_t) min);
	WriteBCD(rtc_f9.reg + 4, (uint8_t) hour);
	WriteBCD(rtc_f9.reg + 6, (uint8_t) day);
	WriteBCD(rtc_f9.reg + 8, (uint8_t) month);
	divmod(year, 100, &tmp, &rem);
	WriteBCD(rtc_f9.reg + 10, rem);
	divmod(rtc_f9.reg[12], 7, &tmp, rtc_f9.reg + 12);
}

static inline uint32_t spc7110_mod_data_rom(uint32_t value)
{
	uint32_t quotient = QDIVL(uint32_t, value, s7r.DataRomSize);
	return value - quotient * s7r.DataRomSize;
}

uint8_t GetSPC7110(uint16_t Address) /* reads SPC7110 and RTC registers. */
{
	uint32_t addr, i;
	uint8_t tmp;

	switch (Address)
	{
		case 0x4801: /* table register low */
		case 0x4802: /* table register middle */
		case 0x4803: /* table register high */
		case 0x4804: /* index of pointer in table (each entry is 4 bytes) */
		case 0x4805: /* offset register low */
		case 0x4806: /* offset register high */
		case 0x4807: /* DMA channel (not that I see this usually set, regardless of what channel DMA is on) */
		case 0x4808: /* C r/w option, unknown, defval:00 is what Dark Force says afaict, we don't use this at all. */
		case 0x4809: /* C-Length low counts down the number of bytes left to read from the decompression buffer. this is set by the ROM, and wraps on bounds. */
		case 0x480A: /* C Length high */
		case 0x480B: /* Offset enable. If this is zero, 4805-6 are useless. Emulated by setting AlignBy to 0 */
		case 0x4811: /* direct read address low */
		case 0x4812: /* direct read address middle */
		case 0x4813: /* direct read access high */
		case 0x4814: /* read adjust low */
		case 0x4815: /* read adjust high */
		case 0x4816: /* read increment low */
		case 0x4817: /* read increment high */
		case 0x4818: /* Data ROM command mode; essentially, this controls the insane code of $4810 and $481A */
		case 0x4820: /* multiplicand low or dividend lowest */
		case 0x4821: /* multiplicand high or divdend lower */
		case 0x4822: /* dividend higher */
		case 0x4823: /* dividend highest */
		case 0x4824: /* multiplier low */
		case 0x4825: /* multiplier high */
		case 0x4826: /* divisor low */
		case 0x4827: /* divisor high */
		case 0x4828: /* result lowest */
		case 0x4829: /* result lower */
		case 0x482A: /* result higher */
		case 0x482B: /* result highest */
		case 0x482C: /* remainder (division) low */
		case 0x482D: /* remainder (division) high */
		case 0x482E: /* signed/unsigned */
		case 0x4830: /* SRAM toggle */
		case 0x4831: /* DX bank mapping */
		case 0x4832: /* EX bank mapping */
		case 0x4833: /* FX bank mapping */
		case 0x4834: /* SRAM mapping? We have no clue! */
			return s7r.reg48[Address & 0xff];
		/* decompressed data read port. decrements 4809-A (with wrap)
		   4805-6 is the offset into the bank
		   AlignBy is set (afaik) at decompression time, and is the offset multiplier */
		case 0x4800:
		{
			uint16_t count = Read16u(s7r.reg48 + 0x09);

			if (count > 0)
				count--;
			else
				count = 0xFFFF;

			Write16u(s7r.reg48 + 0x09, count);
			s7r.reg48[0x00] = spc7110dec_read();
			return s7r.reg48[0x00];
		}
		case 0x480C: /* decompression finished: just emulated by switching each read. */
			s7r.reg48[0x0C] ^= 0x80;
			return s7r.reg48[0x0C] ^ 0x80;
		/* Data access port
		 * reads from the data ROM (anywhere over the first 8 mbits
		 * behavior is complex, will document later,
		 * possibly missing cases, because of the number of switches in play */
		case 0x4810:
			if (s7r.written == 0 || (s7r.written & 0x07) != 0x07)
				return 0;

			addr = Read24u(&s7r.reg48[0x11]);
			i = spc7110_mod_data_rom(addr);

			if (s7r.reg48[0x18] & 0x02)
			{
				uint16_t r4814 = Read16u(s7r.reg48 + 0x14);
				i += r4814;

				if (s7r.reg48[0x18] & 0x08)
					r4814 = ((int16_t) r4814) + 1;
				else
					r4814++;

				Write16u(s7r.reg48 + 0x14, r4814);
			}

			i += DATA_ROM_OFFSET;
			tmp = Memory->ROM[i];
			i = Read24u(s7r.reg48 + 0x11);

			if (s7r.reg48[0x18] & 0x02)
			{
				i = spc7110_mod_data_rom(i);
				Write24u(s7r.reg48 + 0x11, i);
				return tmp;
			}

			if (s7r.reg48[0x18] & 0x01)
			{
				uint16_t inc = Read16u(s7r.reg48 + 0x16);

				if (s7r.reg48[0x18] & 0x10)
				{
					uint16_t r4814 = Read16u(s7r.reg48 + 0x14);

					if (s7r.reg48[0x18] & 0x04)
					{
						if (s7r.reg48[0x18] & 0x08)
							r4814 = (uint16_t) (((int16_t) r4814) + ((int16_t) inc));
						else
							r4814 += (int16_t) inc;
					}
					else
					{
						if (s7r.reg48[0x18] & 0x08)
							r4814 = (uint16_t) (((int16_t) r4814) + inc);
						else
							r4814 += inc;
					}

					Write16u(s7r.reg48 + 0x14, r4814);
				}
				else
				{
					if (s7r.reg48[0x18] & 0x04)
						i += (int16_t) inc;
					else
						i += inc;
				}
			}
			else if (!(s7r.reg48[0x18] & 0x10))
				++i;
			else
			{
				uint16_t r4814 = Read16u(s7r.reg48 + 0x14);

				if (s7r.reg48[0x18] & 0x08)
					r4814 = (uint16_t) (((int16_t) r4814) + 1);
				else
					r4814 += 1;

				Write16u(s7r.reg48 + 0x14, r4814);
			}

			i = spc7110_mod_data_rom(i);
			Write24u(s7r.reg48 + 0x11, i);
			return tmp;
		/* read after adjust port
		   what this does, besides more nasty stuff like 4810,
		   I don't know. Just assume it is a different implementation of $4810,
		   if it helps your sanity */
		case 0x481A:
			if (s7r.written != 0x1F)
				return 0;

			i = ((s7r.reg48[0x13] << 16) | (s7r.reg48[0x12] << 8) | s7r.reg48[0x11]);

			if (s7r.reg48[0x18] & 0x08)
				i += ((int16_t) (s7r.reg48[0x15] << 8)) | s7r.reg48[0x14];
			else
				i += (s7r.reg48[0x15] << 8) | s7r.reg48[0x14];

			i = spc7110_mod_data_rom(i);
			i += DATA_ROM_OFFSET;
			tmp = Memory->ROM[i];

			if ((s7r.reg48[0x18] & 0x60) != 0x60)
				return tmp;

			i = ((s7r.reg48[0x13] << 16) | (s7r.reg48[0x12] << 8) | s7r.reg48[0x11]);

			if (!(s7r.reg48[0x18] & 0x10))
			{
				if (s7r.reg48[0x18] & 0x08)
				{
					int16_t adj = ((int16_t) (s7r.reg48[0x15] << 8)) | s7r.reg48[0x14];
					i += adj;
				}
				else
				{
					uint16_t adj;
					adj = (s7r.reg48[0x15] << 8) | s7r.reg48[0x14];
					i += adj;
				}

				i = spc7110_mod_data_rom(i);
				s7r.reg48[0x11] =   i & 0x0000FF;
				s7r.reg48[0x12] =  (i & 0x00FF00) >> 8;
				s7r.reg48[0x13] = ((i & 0xFF0000) >> 16);
			}
			else if (s7r.reg48[0x18] & 0x08)
			{
				int16_t adj = ((int16_t) (s7r.reg48[0x15] << 8)) | s7r.reg48[0x14];
				adj += adj;
				s7r.reg48[0x15] = (adj & 0xFF00) >> 8;
				s7r.reg48[0x14] =  adj & 0x00FF;
			}
			else
			{
				uint16_t adj;
				adj = (s7r.reg48[0x15] << 8) | s7r.reg48[0x14];
				adj += adj;
				s7r.reg48[0x15] = (adj & 0xFF00) >> 8;
				s7r.reg48[0x14] =  adj & 0x00FF;
			}

			return tmp;
		case 0x482F: /* finished flag, emulated as an on-read toggle. */
			if (!s7r.reg48[0x2F])
				return 0;

			s7r.reg48[0x2F] = 0;
			return 0x80;
		case 0x4840: /* RTC enable */
			if (Settings.Chip != SPC7110RTC)
				return Address >> 8;

			return s7r.reg48[0x40];
		case 0x4841: /* command/index/value of RTC (essentially, zero unless we're in read mode */
			if (Settings.Chip != SPC7110RTC)
				return Address >> 8;

			if (!rtc_f9.init)
				return 0;

			UpdateRTC();
			tmp = rtc_f9.reg[rtc_f9.index];
			rtc_f9.index++;
			rtc_f9.index &= 0xF;
			return tmp;
		case 0x4842: /* RTC done flag */
			if (Settings.Chip != SPC7110RTC)
				return Address >> 8;

			s7r.reg48[0x42] ^= 0x80;
			return s7r.reg48[0x42] ^ 0x80;
		default:
			return 0x00;
	}
}

static uint32_t datarom_addr(uint32_t addr)
{
	uint32_t size;

	if (Memory->CalculatedSize > 0x500000)
		size = Memory->CalculatedSize - 0x200000;
	else
		size = Memory->CalculatedSize - 0x100000;

	while (addr >= size)
		addr -= size;

	return addr + 0x100000;
}

void SetSPC7110(uint8_t data, uint16_t Address)
{
	switch (Address)
	{
		case 0x4801: /* table low, middle, and high. */
		case 0x4802:
		case 0x4803:
		case 0x4804: /* table index (4 byte entries, bigendian with a multiplier byte) */
		case 0x4805: /* offset low */
		case 0x4807: /* DMA channel register (Is it used??) */
		case 0x4808:
		case 0x4809: /* C-Length low */
		case 0x480A: /* C-Length high */
		case 0x4816: /* data port increment low */
		case 0x4817: /* data port increment high */
		case 0x4820: /* multiplicand low or dividend lowest */
		case 0x4821: /* multiplicand high or dividend lower */
		case 0x4822: /* dividend higher */
		case 0x4823: /* dividend highest */
		case 0x4824: /* multiplier low */
		case 0x4826: /* divisor low */
		case 0x4831: /* Bank DX mapping */
		case 0x4832: /* Bank EX mapping */
		case 0x4833: /* Bank FX mapping */
		case 0x4834: /* S-RAM mapping? who knows? */
			s7r.reg48[Address & 0xff] = data;
			break;
		case 0x4806: /* offset high, starts decompression */
		{
			uint32_t table = (s7r.reg48[0x01] + (s7r.reg48[0x02] << 8) + (s7r.reg48[0x03] << 16));
			uint32_t index = (s7r.reg48[0x04] << 2);
			uint32_t addr = datarom_addr(table + index);
			uint32_t mode = (Memory->ROM[addr + 0]);
			uint32_t offset = (Memory->ROM[addr + 1] << 16) + (Memory->ROM[addr + 2] << 8) + (Memory->ROM[addr + 3]);
			s7r.reg48[0x06] = data;
			spc7110dec_clear(mode, offset, (s7r.reg48[0x05] + (s7r.reg48[0x06] << 8)) << mode);
			s7r.reg48[0x0C] &= 0x7F;
			break;
		}
		case 0x480B: /* Offset enable */
		{
			int32_t table, j;
			s7r.reg48[0x0B] = data;
			table = (s7r.reg48[0x03] << 16) | (s7r.reg48[0x02] << 8) | s7r.reg48[0x01];
			j = 4 * s7r.reg48[0x04] + DATA_ROM_OFFSET + table;

			if (s7r.reg48[0x0B] == 0)
			{
				s7r.AlignBy = 0;
				break;
			}

			switch (Memory->ROM[j])
			{
				default:
					s7r.AlignBy = 1;
					break;
				case 0x01:
				case 0x02:
				case 0x03:
					s7r.AlignBy = BIT_AT(Memory->ROM[j]);
					break;
			}

			break;
		}
		case 0x4811: /* Data port address low */
			s7r.reg48[0x11] = data;
			s7r.written |= 0x01;
			break;
		case 0x4812: /* data port address middle */
			s7r.reg48[0x12] = data;
			s7r.written |= 0x02;
			break;
		case 0x4813: /* data port address high */
			s7r.reg48[0x13] = data;
			s7r.written |= 0x04;
			break;
		case 0x4814: /* data port adjust low (has a funky immediate increment mode) */
			s7r.reg48[0x14] = data;

			if (!(s7r.reg48[0x18] & 0x02))
			{
				s7r.written |= 0x08;
				break;
			}

			if ((s7r.reg48[0x18] & 0x20) != (s7r.reg48[0x18] & 0x40))
			{
				s7r.offset_add |= 0x01;

				if (s7r.offset_add == 3 && !(s7r.reg48[0x18] & 0x10))
				{
					uint32_t i = Read24u(s7r.reg48 + 0x11);

					if (s7r.reg48[0x18] & 0x08)
					{
						if (s7r.reg48[0x18] & 0x20)
							i += (int8_t) s7r.reg48[0x14];
						else
							i += Read16s(s7r.reg48 + 0x14);
					}
					else
					{
						if (s7r.reg48[0x18] & 0x20)
							i += s7r.reg48[0x14];
						else
							i += Read16u(s7r.reg48 + 0x14);
					}

					i = spc7110_mod_data_rom(i);
					Write24u(s7r.reg48 + 0x11, i);
				}
			}

			s7r.written |= 0x08;
			break;
		case 0x4815: /* data port adjust high (has a funky immediate increment mode) */
			s7r.reg48[0x15] = data;
			
			if (!(s7r.reg48[0x18] & 0x02))
			{
				s7r.written |= 0x10;
				break;
			}
			
			if ((s7r.reg48[0x18] & 0x20) != (s7r.reg48[0x18] & 0x40))
			{
				s7r.offset_add |= 0x02;
				
				if (s7r.offset_add == 3 && !(s7r.reg48[0x18] & 0x10))
				{
					uint32_t i = Read24u(s7r.reg48 + 0x11);
					
					if (s7r.reg48[0x18] & 0x08)
					{
						if (s7r.reg48[0x18] & 0x20)
							i += (int8_t)s7r.reg48[0x14];
						else
							i += Read16s(s7r.reg48 + 0x14);
					}
					else
					{
						if (s7r.reg48[0x18] & 0x20)
							i += s7r.reg48[0x14];
						else
							i += Read16u(s7r.reg48 + 0x14);
					}
					
					i = spc7110_mod_data_rom(i);
					Write24u(s7r.reg48 + 0x11, i);
				}
			}
			
			s7r.written |= 0x10;
			break;
		case 0x4818: /* data port mode switches; note that it starts inactive. */
			if ((s7r.written & 0x18) != 0x18)
				break;

			s7r.offset_add = 0;
			s7r.reg48[0x18] = data;
			break;
		case 0x4825: /* multiplier high (triggers operation) */
			s7r.reg48[0x25] = data;

			if (s7r.reg48[0x2E] & 0x01)
			{
				int16_t m1 = Read16s(s7r.reg48 + 0x24);
				int16_t m2 = Read16s(s7r.reg48 + 0x20);
				int32_t mul = (int32_t)m1 * m2;
				Write32s(s7r.reg48 + 0x28, mul);
			}
			else
			{
				uint16_t m1 = Read16u(s7r.reg48 + 0x24);
				uint16_t m2 = Read16u(s7r.reg48 + 0x20);
				uint32_t mul = (uint32_t) m1 * m2;
				Write32u(s7r.reg48 + 0x28, mul);
			}

			s7r.reg48[0x2F] = 0x80;
			break;
		case 0x4827: /* divisor high (triggers operation) */
			s7r.reg48[0x27] = data;
			
			if (s7r.reg48[0x2E] & 0x01)
			{
				int32_t dividend = Read32s(s7r.reg48 + 0x20);
				int16_t divisor = Read16s(s7r.reg48 + 0x26);
				
				if (divisor != 0)
				{
					int32_t quotient = QDIVL(int32_t, dividend, divisor);
					int16_t remainder = (int16_t) (dividend - quotient * divisor);
					Write32s(s7r.reg48 + 0x28, quotient);
					Write16s(s7r.reg48 + 0x2C, remainder);
				}
				else
				{
					Write32s(s7r.reg48 + 0x28, 0);
					Write16s(s7r.reg48 + 0x2C, (int16_t) (dividend & 0xFFFF));
				}
			}
			else
			{
				uint32_t dividend = Read32u(s7r.reg48 + 0x20);
				uint16_t divisor = Read16u(s7r.reg48 + 0x26);
				
				if (divisor != 0)
				{
					uint32_t quotient = QDIVL(uint32_t, dividend, divisor);
					uint16_t remainder = (uint16_t) (dividend - quotient * divisor);
					Write32u(s7r.reg48 + 0x28, quotient);
					Write16u(s7r.reg48 + 0x2C, remainder);
				}
				else
				{
					Write32u(s7r.reg48 + 0x28, 0);
					Write16u(s7r.reg48 + 0x2C, (uint16_t) (dividend & 0xFFFF));
				}
			}
			
			s7r.reg48[0x2F] = 0x80;
			break;
		/* result registers are possibly read-only */

		/* reset: writes here nuke the whole math unit
		   Zero indicates unsigned math, resets with non-zero values turn on signed math */
		case 0x482E:
			memset(s7r.reg48 + 0x20, 0, 0x0E);
			s7r.reg48[0x2E] = data;
			break;
		/* math status register possibly read only */
		case 0x4830: /* SRAM toggle */
			SetSPC7110SRAMMap(data);
			s7r.reg48[0x30] = data;
			break;
		case 0x4840: /* RTC Toggle */
			if (!data)
			{
				UpdateRTC();
				s7r.reg48[0x40] = data;
				break;
			}

			if (data & 0x01)
			{
				s7r.reg48[0x42] = 0x80;
				rtc_f9.init = false;
				rtc_f9.index = -1;
			}

			s7r.reg48[0x40] = data;
			break;
		case 0x4841: /* RTC init/command/index register */
			if (!rtc_f9.init)
			{
				if (data == 0x03 || data == 0x0C)
				{
					rtc_f9.init = true;
					rtc_f9.control = data;
					rtc_f9.index = -1;
				}

				break;
			}
			
			if (rtc_f9.index == -1)
			{
				rtc_f9.index = data & 0x0F;
				break;
			}
			
			if (rtc_f9.control == 0x0C)
			{
				rtc_f9.index = data & 0x0F;
				s7r.reg48[0x42] = 0x80;
				rtc_f9.last_used = time(NULL);
				break;
			}
			
			if (rtc_f9.index == 0x0D)
			{
				if (data & 0x08)
				{
					UpdateRTC();
					rtc_f9.reg[0] = 0;
					rtc_f9.reg[1] = 0;
					
					if (rtc_f9.reg[1] < 3)
					{
						rtc_f9.last_used = time(NULL);
					}
					else
					{
						rtc_f9.last_used = time(NULL) - 60;
						UpdateRTC();
						rtc_f9.last_used = time(NULL);
					}
					
					data &= 0x07;
				}
				
				if ((rtc_f9.reg[0x0D] & 0x01) && !(data & 0x01))
				{
					rtc_f9.reg[rtc_f9.index & 0x0F] = data;
					rtc_f9.last_used = time(NULL) - 1;
					UpdateRTC();
					rtc_f9.last_used = time(NULL);
				}
			}
			
			if (rtc_f9.index == 0x0F)
			{
				if ((data & 0x01) && !(rtc_f9.reg[0x0F] & 0x01))
				{
					UpdateRTC();
					rtc_f9.reg[0] = 0;
					rtc_f9.reg[1] = 0;
					rtc_f9.last_used = time(NULL);
				}
				
				if ((data & 0x02) && !(rtc_f9.reg[0x0F] & 0x02))
				{
					UpdateRTC();
					rtc_f9.last_used = time(NULL);
				}
			}
			
			rtc_f9.reg[rtc_f9.index & 0x0F] = data;
			s7r.reg48[0x42] = 0x80;
			rtc_f9.index = (rtc_f9.index + 1) & 0x0F;
			break;
	}
}

uint8_t GetSPC7110Byte(uint32_t Address) /* emulate the SPC7110's ability to remap banks Dx, Ex, and Fx. */
{
	uint32_t i = 0;

	switch ((Address & 0xF00000) >> 16)
	{
		case 0xD0:
			i = s7r.reg48[0x31];
			break;
		case 0xE0:
			i = s7r.reg48[0x32];
			break;
		case 0xF0:
			i = s7r.reg48[0x33];
			break;
	}

	i <<= 20;
	i += Address & 0x0FFFFF;
	i += DATA_ROM_OFFSET;
	return Memory->ROM[i];
}

uint8_t* GetBasePointerSPC7110(uint32_t Address) /* allows DMA from the ROM (is this even possible on the SPC7110?) */
{
	uint32_t i = 0;

	switch ((Address & 0xF00000) >> 16)
	{
		case 0xD0:
			i = s7r.reg48[0x31];
			break;
		case 0xE0:
			i = s7r.reg48[0x32];
			break;
		case 0xF0:
			i = s7r.reg48[0x33];
			break;
	}

	i <<= 20;
	i += Address & 0x0F0000;
	return Memory->ROM + i;
}

void DeinitSPC7110(void)
{
	spc7110dec_deinit();
}

void InitSPC7110(void) /* Emulate power on state */
{
	spc7110dec_init();
	memset(&s7r, 0, sizeof(SPC7110Regs));
	s7r.DataRomSize = Memory->CalculatedSize - DATA_ROM_OFFSET;
	s7r.reg48[0x32] = 1;
	s7r.reg48[0x33] = 2;
	s7r.AlignBy = 1;
	Settings.SRAMInitialValue = 0xff;
}

void ResetSPC7110(void) /* emulate a reset. */
{
	memset(&s7r, 0, sizeof(SPC7110Regs));
	s7r.DataRomSize = Memory->CalculatedSize - DATA_ROM_OFFSET;
	s7r.reg48[0x32] = 1;
	s7r.reg48[0x33] = 2;
	s7r.AlignBy = 1;
	spc7110dec_reset();
}

size_t SPC7110SaveSize(void)
{
	return sizeof(s7r) + (Settings.Chip != SPC7110RTC ? 0 : sizeof(rtc_f9));
}

void SPC7110Save(uint8_t** buffer)
{
	SaveToBuffer(buffer, &s7r, sizeof(s7r));

	if (Settings.Chip != SPC7110RTC)
		return;

	UpdateRTC();
	SaveToBuffer(buffer, &rtc_f9, sizeof(rtc_f9));
}

void SPC7110Load(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &s7r, sizeof(s7r));

	if (Settings.Chip != SPC7110RTC)
		return;

	LoadFromBuffer(buffer, &rtc_f9, sizeof(rtc_f9));
	UpdateRTC();
}
