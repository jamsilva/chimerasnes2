#include "chisnes.h"
#include "fxinst.h"
#include "fxemu.h"

static inline int32_t FXIsZero(uint16_t s)
{
	return !!s;
}

static inline bool FXSignOf(uint16_t s)
{
	return !!(s & 0x8000);
}

static inline bool FXOverflowed(int32_t s)
{
	return !!s;
}

static void FXPlot2Bit(uint16_t* r)
{
	uint8_t x = (uint8_t) r[1];
	uint8_t y = (uint8_t) r[2];
	uint8_t colorReg = FX.ColorReg;
	uint8_t plotOption = FX.PlotOptionReg;
	uint8_t* a;
	uint8_t v, c;
	r[1]++;

	if (!((plotOption & 0x01) | (colorReg & 0x0f)))
		return;

	if (plotOption & 0x02)
		c = (x ^ y) & 1 ? (colorReg >> 4) : colorReg;
	else
		c = colorReg;

	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	ASSIGN_BIT(a[0x00], c & 0x01, v);
	ASSIGN_BIT(a[0x01], c & 0x02, v);
}

static void FXPlot8Bit(uint16_t* r)
{
	uint8_t x = (uint8_t) r[1];
	uint8_t y = (uint8_t) r[2];
	uint8_t colorReg = FX.ColorReg;
	uint8_t plotOption = FX.PlotOptionReg;
	uint8_t* a;
	uint8_t v;
	r[1]++;

	if (!(plotOption & 0x10))
	{
		if (!(plotOption & 0x01) && (!colorReg || ((plotOption & 0x08) && !(colorReg & 0xf))))
			return;
	}
	else if (!(plotOption & 0x01) && !colorReg)
		return;

	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	ASSIGN_BIT(a[0x00], colorReg & 0x01, v);
	ASSIGN_BIT(a[0x01], colorReg & 0x02, v);
	ASSIGN_BIT(a[0x10], colorReg & 0x04, v);
	ASSIGN_BIT(a[0x11], colorReg & 0x08, v);
	ASSIGN_BIT(a[0x20], colorReg & 0x10, v);
	ASSIGN_BIT(a[0x21], colorReg & 0x20, v);
	ASSIGN_BIT(a[0x30], colorReg & 0x40, v);
	ASSIGN_BIT(a[0x31], colorReg & 0x80, v);
}

static void FXRpix2Bit(uint16_t* r, uint8_t d_reg, uint8_t* rom_buffer)
{
	const uint8_t* a;
	uint8_t x = (uint8_t) r[1];
	uint8_t y = (uint8_t) r[2];
	uint8_t v;
	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	r[d_reg]  = (!!(a[0] & v)) << 0;
	r[d_reg] |= (!!(a[1] & v)) << 1;

	if (d_reg == 14)
		*rom_buffer = FX.ROMBank[r[14]];
}

static void FXRpix4Bit(uint16_t* r, uint8_t d_reg, uint8_t* rom_buffer)
{
	const uint8_t* a;
	uint8_t x = (uint8_t) r[1];
	uint8_t y = (uint8_t) r[2];
	uint8_t v;
	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	r[d_reg]  = (!!(a[0x00] & v)) << 0;
	r[d_reg] |= (!!(a[0x01] & v)) << 1;
	r[d_reg] |= (!!(a[0x10] & v)) << 2;
	r[d_reg] |= (!!(a[0x11] & v)) << 3;

	if (d_reg == 14)
		*rom_buffer = FX.ROMBank[r[14]];
}

static void FXRpix8Bit(uint16_t* r, uint8_t d_reg, uint8_t* rom_buffer, int32_t* zero)
{
	const uint8_t* a;
	uint8_t x = (uint8_t) r[1];
	uint8_t y = (uint8_t) r[2];
	uint8_t v;
	a = FX.ScreenColumns[y >> 3] + FX.X[x >> 3] + ((y & 7) << 1);
	v = 128 >> (x & 7);
	r[d_reg]  = (!!(a[0x00] & v)) << 0;
	r[d_reg] |= (!!(a[0x01] & v)) << 1;
	r[d_reg] |= (!!(a[0x10] & v)) << 2;
	r[d_reg] |= (!!(a[0x11] & v)) << 3;
	r[d_reg] |= (!!(a[0x20] & v)) << 4;
	r[d_reg] |= (!!(a[0x21] & v)) << 5;
	r[d_reg] |= (!!(a[0x30] & v)) << 6;
	r[d_reg] |= (!!(a[0x31] & v)) << 7;
	*zero = FXIsZero(r[d_reg]);

	if (d_reg == 14)
		*rom_buffer = FX.ROMBank[r[14]];
}

#define CLEAR_FLAGS() \
	do                \
	{                 \
		alt = 0;      \
		b_flag = 0;   \
		d_reg = 0;    \
		s_reg = 0;    \
	} while (0)

#define WRITE_DEST(val)                     \
	do                                      \
	{                                       \
		r[d_reg] = (uint16_t) (val);        \
		                                    \
		if (d_reg == 14)                    \
			rom_buffer = FX.ROMBank[r[14]]; \
		                                    \
		CLEAR_FLAGS();                      \
	} while (0)

#define BRANCH_COND(cond)             \
	do                                \
	{                                 \
		uint8_t v = pipe;             \
		r[15]++;                      \
		pipe = prog_bank[r[15]];      \
		                              \
		if (cond)                     \
			r[15] += SignExtend8s(v); \
		else                          \
			r[15]++;                  \
	} while (0)

void FXRun(uint32_t nInstructions) /* GSU execution */
{
	static const uint16_t bitplaneMaskLo[16] =
	{0x0000, 0x0001, 0x0100, 0x0101,
	 0x0000, 0x0001, 0x0100, 0x0101,
	 0x0000, 0x0001, 0x0100, 0x0101,
	 0x0000, 0x0001, 0x0100, 0x0101};

	static const uint16_t bitplaneMaskHi[16] =
	{0x0000, 0x0000, 0x0000, 0x0000,
	 0x0001, 0x0001, 0x0001, 0x0001,
	 0x0100, 0x0100, 0x0100, 0x0100,
	 0x0101, 0x0101, 0x0101, 0x0101};

	if (!(FX.StatusReg & FLG_G) || nInstructions == 0)
		return;

	uint16_t r[16];
	memcpy(r, FX.R, sizeof(r));
	uint8_t pipe = FX.Pipe;
	uint8_t rom_buffer = FX.ROMBuffer;
	uint8_t d_reg = FX.DReg;
	uint8_t s_reg = FX.SReg;
	uint32_t alt = ((FX.StatusReg >> 8) & 0x03);
	uint32_t b_flag = (FX.StatusReg & FLG_B);
	bool carry = FX.Carry;
	bool overflow = FX.Overflow;
	bool sign = FX.Sign;
	int32_t zero = FX.Zero;
	const uint8_t* prog_bank = FX.ProgramBank;
	uint8_t* ram_bank = FX.RAMBank;
	int32_t last_y = -1;
	uint8_t* last_y_base = NULL;
	uint16_t s, v;
	uint8_t colorReg = FX.ColorReg;
	uint8_t plotOption = FX.PlotOptionReg;

	while (nInstructions-- > 0)
	{
		uint32_t opcode = (uint32_t) pipe;
		pipe = prog_bank[r[15]];

		switch (opcode)
		{
			case 0x00: /* 00 - stop */
				FX.StatusReg &= ~(FLG_G | FLG_ALT1 | FLG_ALT2 | FLG_B);

				if (!(FX.RegMemory[GSU_CFGR] & 0x80))
					FX.StatusReg |= FLG_IRQ;

				plotOption = 0;
				FX.ColorReg = colorReg;
				FX.PlotOptionReg = 0;
				FX.Pipe = 1;
				FX.DReg = 0;
				FX.SReg = 0;
				r[15]++;
				goto exit_loop;
			case 0x01: /* 01 - nop */
				CLEAR_FLAGS();
				r[15]++;
				break;
			case 0x02: /* 02 - cache */
				FX.CacheBaseReg = r[15] & 0xfff0;
				FX.CacheActive = true;
				CLEAR_FLAGS();
				r[15]++;
				break;
			case 0x03: /* 03 - lsr */
				s = r[s_reg];
				v = s >> 1;
				carry = !!(s & 1);
				sign  = FXSignOf(v);
				zero  = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x04: /* 04 - rol */
				s = r[s_reg];
				v = (s << 1) | (uint16_t) carry;
				carry = !!(s & 0x8000);
				sign  = FXSignOf(v);
				zero  = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x05: /* 05 - bra */
				v = pipe;
				r[15]++;
				pipe = prog_bank[r[15]];
				r[15] += SignExtend8s(v);
				break;
			case 0x06: /* 06 - bge */
				BRANCH_COND(sign == overflow);
				break;
			case 0x07: /* 07 - blt */
				BRANCH_COND(sign != overflow);
				break;
			case 0x08: /* 08 - bne */
				BRANCH_COND(zero);
				break;
			case 0x09: /* 09 - beq */
				BRANCH_COND(!zero);
				break;
			case 0x0a: /* 0a - bpl */
				BRANCH_COND(!sign);
				break;
			case 0x0b: /* 0b - bmi */
				BRANCH_COND(sign);
				break;
			case 0x0c: /* 0c - bcc */
				BRANCH_COND(!carry);
				break;
			case 0x0d: /* 0d - bcs */
				BRANCH_COND(carry);
				break;
			case 0x0e: /* 0e - bvc */
				BRANCH_COND(!overflow);
				break;
			case 0x0f: /* 0f - bvs */
				BRANCH_COND(overflow);
				break;
			case 0x10: case 0x11: case 0x12: case 0x13:
			case 0x14: case 0x15: case 0x16: case 0x17:
			case 0x18: case 0x19: case 0x1a: case 0x1b:
			case 0x1c: case 0x1d: case 0x1e: case 0x1f: /* 10-1f - to rn / move rn */
			{
				uint8_t reg = opcode & 0x0f;

				if (b_flag)
				{
					r[reg] = r[s_reg];
					CLEAR_FLAGS();

					if (reg == 14)
						rom_buffer = FX.ROMBank[r[14]];

					if (reg != 15)
						r[15]++;
				}
				else
				{
					d_reg = reg;
					r[15]++;
				}

				break;
			}
			case 0x20: case 0x21: case 0x22: case 0x23:
			case 0x24: case 0x25: case 0x26: case 0x27:
			case 0x28: case 0x29: case 0x2a: case 0x2b:
			case 0x2c: case 0x2d: case 0x2e: case 0x2f: /* 20-2f - with rn */
			{
				uint8_t reg = opcode & 0x0f;
				b_flag = FLG_B;
				s_reg = d_reg = reg;
				r[15]++;
				break;
			}
			case 0x30: case 0x31: case 0x32: case 0x33:
			case 0x34: case 0x35: case 0x36: case 0x37:
			case 0x38: case 0x39: case 0x3a: case 0x3b: /* 30-3b - stw (rn) / stb (rn) */
			{
				uint16_t addr = r[opcode & 0x0f];
				v  = r[s_reg];
				FX.LastRAMAddress = addr;
				ram_bank[addr] = (uint8_t) v;

				if (!(alt & 1))
					ram_bank[addr ^ 1] = (uint8_t) (v >> 8);

				CLEAR_FLAGS();
				r[15]++;
				break;
			}
			case 0x3c: /* 3c - loop */
			{
				v = --r[12];
				sign = FXSignOf(v);
				zero = FXIsZero(v);

				if (zero)
					r[15] = r[13];
				else
					r[15]++;

				CLEAR_FLAGS();
				break;
			}
			case 0x3d: /* 3d - alt1 */
				alt = 1;
				b_flag = 0;
				r[15]++;
				break;
			case 0x3e: /* 3e - alt2 */
				alt = 2;
				b_flag = 0;
				r[15]++;
				break;
			case 0x3f: /* 3f - alt3 */
				alt = 3;
				b_flag = 0;
				r[15]++;
				break;
			case 0x40: case 0x41: case 0x42: case 0x43:
			case 0x44: case 0x45: case 0x46: case 0x47:
			case 0x48: case 0x49: case 0x4a: case 0x4b: /* 40-4b - ldw (rn) / ldb (rn) */
			{
				uint16_t addr = r[opcode & 0x0f];
				v = (uint16_t) ram_bank[addr];
				FX.LastRAMAddress = addr;

				if (!(alt & 1))
					v |= ((uint16_t) ram_bank[addr ^ 1]) << 8;

				r[15]++;
				WRITE_DEST(v);
				break;
			}
			case 0x4c: /* 4c - plot / rpix */
				if (!(alt & 1)) /* plot */
				{
					if (FX.Mode == 1 || FX.Mode == 2) /* 4-bit (fast path inline) */
					{
						uint8_t x = (uint8_t) r[1];
						uint8_t y = (uint8_t) r[2];
						r[15]++;
						CLEAR_FLAGS();
						r[1]++;

						if (!((plotOption & 0x01) | (colorReg & 0x0f)))
							break;

						uint8_t c = (plotOption & 0x02)
							? (((x ^ y) & 1) ? (colorReg >> 4) : colorReg)
							: colorReg;
						c &= 0x0f;

						if (y != last_y)
						{
							last_y = y;
							last_y_base = FX.ScreenColumns[y >> 3] + ((y & 7) << 1);
						}

						uint8_t* a = last_y_base + FX.X[x >> 3];
						uint8_t bitMask = 128 >> (x & 7);
						uint16_t clearMask = ~(((uint16_t) bitMask << 8) | bitMask);
						Write16u(a + 0x00, (Read16u(a + 0x00) & clearMask) | (bitplaneMaskLo[c] << (7 - (x & 7))));
						Write16u(a + 0x10, (Read16u(a + 0x10) & clearMask) | (bitplaneMaskHi[c] << (7 - (x & 7))));
					}
					else
					{
						r[15]++;
						CLEAR_FLAGS();
						FX.ColorReg = colorReg;
						FX.PlotOptionReg = plotOption;

						if (FX.Mode == 0)
							FXPlot2Bit(r);
						else if (FX.Mode == 3)
							FXPlot8Bit(r);
					}
				}
				else /* rpix */
				{
					uint8_t dest = d_reg;
					r[15]++;
					CLEAR_FLAGS();

					if (FX.Mode == 1 || FX.Mode == 2)
						FXRpix4Bit(r, dest, &rom_buffer);
					else if (FX.Mode == 0)
						FXRpix2Bit(r, dest, &rom_buffer);
					else if (FX.Mode == 3)
						FXRpix8Bit(r, dest, &rom_buffer, &zero);
				}

				break;
			case 0x4d: /* 4d - swap */
				s = r[s_reg];
				v = (s >> 8) | (s << 8);
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x4e: /* 4e - color / cmode */
				if (!(alt & 1)) /* color */
				{
					uint8_t c = (uint8_t) r[s_reg];

					if (plotOption & 0x04)
						c = (c & 0xf0) | (c >> 4);

					if (plotOption & 0x08)
						colorReg = (colorReg & 0xf0) | (c & 0x0f);
					else
						colorReg = c;
				}
				else /* cmode */
				{
					plotOption = (uint8_t) r[s_reg];
					FX.PlotOptionReg = plotOption;

					if (plotOption & 0x10)
						FX.ScreenHeight = 256;
					else
						FX.ScreenHeight = FX.ScreenRealHeight;

					FXComputeScreenPointers();
					last_y = -1;
				}

				CLEAR_FLAGS();
				r[15]++;
				break;
			case 0x4f: /* 4f - not */
				v = ~r[s_reg];
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x50: case 0x51: case 0x52: case 0x53:
			case 0x54: case 0x55: case 0x56: case 0x57:
			case 0x58: case 0x59: case 0x5a: case 0x5b:
			case 0x5c: case 0x5d: case 0x5e: case 0x5f: /* 50-5f - add / adc */
			{
				uint16_t sv = r[s_reg];
				uint8_t op = opcode & 0x0f;

				if (alt == 0) /* fast path: add rn */
				{
					uint16_t rv = r[op];
					int32_t s = SignExtend16u(sv) + SignExtend16u(rv);
					carry = (s >= 0x10000);
					overflow = FXOverflowed(~(sv ^ rv) & (rv ^ s) & 0x8000);
					sign = FXSignOf((uint16_t) s);
					zero = FXIsZero((uint16_t) s);
					r[15]++;
					WRITE_DEST(s);
				}
				else
				{
					uint16_t rv = (alt & 2) ? (uint16_t) op : r[op];
					int32_t s  = SignExtend16u(sv) + SignExtend16u(rv) + ((alt & 1) ? (int32_t) carry : 0);
					carry = (s >= 0x10000);
					overflow = FXOverflowed(~(sv ^ rv) & (rv ^ s) & 0x8000);
					sign = FXSignOf((uint16_t) s);
					zero = FXIsZero((uint16_t) s);
					r[15]++;
					WRITE_DEST(s);
				}

				break;
			}
			case 0x60: case 0x61: case 0x62: case 0x63:
			case 0x64: case 0x65: case 0x66: case 0x67:
			case 0x68: case 0x69: case 0x6a: case 0x6b:
			case 0x6c: case 0x6d: case 0x6e: case 0x6f: /* 60-6f - sub / sbc / cmp */
			{
				uint16_t sv = r[s_reg];
				uint8_t  op = opcode & 0x0f;

				if (alt == 0) /* fast path: sub rn */
				{
					uint16_t rv = r[op];
					int32_t s = SignExtend16u(sv) - SignExtend16u(rv);
					carry = (s >= 0);
					overflow = FXOverflowed((sv ^ rv) & (sv ^ s) & 0x8000);
					sign = FXSignOf((uint16_t) s);
					zero = FXIsZero((uint16_t) s);
					r[15]++;
					WRITE_DEST(s);
				}
				else
				{
					uint16_t rv = (alt == 2) ? (uint16_t) op : r[op];
					int32_t s  = SignExtend16u(sv) - SignExtend16u(rv) - ((alt == 1) ? (int32_t) (!carry) : 0);
					carry = (s >= 0);
					overflow = FXOverflowed((sv ^ rv) & (sv ^ s) & 0x8000);
					sign = FXSignOf((uint16_t) s);
					zero = FXIsZero((uint16_t) s);
					r[15]++;

					if (alt == 3) /* cmp rn */
						CLEAR_FLAGS();
					else
						WRITE_DEST(s);
				}

				break;
			}
			case 0x70: /* 70 - merge */
				v = (r[7] & 0xff00) | ((r[8] & 0xff00) >> 8);
				carry = !!(v & 0xe0e0);
				overflow = FXOverflowed(v & 0xc0c0);
				sign = FXSignOf(v | (v << 8));
				zero = FXIsZero(!(v & 0xf0f0));
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x71: case 0x72: case 0x73: case 0x74:
			case 0x75: case 0x76: case 0x77: case 0x78:
			case 0x79: case 0x7a: case 0x7b: case 0x7c:
			case 0x7d: case 0x7e: case 0x7f: /* 71-7f - and / bic */
			{
				uint8_t op  = opcode & 0x0f;
				uint16_t rhs = (alt & 2) ? (uint16_t) op : r[op];

				if (alt & 1)
					rhs = ~rhs;

				v = r[s_reg] & rhs;
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			}
			case 0x80: case 0x81: case 0x82: case 0x83:
			case 0x84: case 0x85: case 0x86: case 0x87:
			case 0x88: case 0x89: case 0x8a: case 0x8b:
			case 0x8c: case 0x8d: case 0x8e: case 0x8f: /* 80-8f - mult / umult */
			{
				uint8_t op  = opcode & 0x0f;
				uint16_t rhs = (alt & 2) ? (uint16_t) op : r[op];
				v = (alt & 1)
					? ((r[s_reg] & 0xff) * (rhs & 0xff))
					: (uint16_t) (SignExtend8s(r[s_reg]) * SignExtend8s(rhs));
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			}
			case 0x90: /* 90 - sbk */
				v = r[s_reg];
				ram_bank[FX.LastRAMAddress] = (uint8_t) v;
				ram_bank[FX.LastRAMAddress ^ 1] = (uint8_t) (v >> 8);
				CLEAR_FLAGS();
				r[15]++;
				break;
			case 0x91: case 0x92: case 0x93: case 0x94: /* 91-94 - link #n */
				r[11] = r[15] + (opcode & 0x0f);
				CLEAR_FLAGS();
				r[15]++;
				break;
			case 0x95: /* 95 - sex */
				v = (uint16_t) SignExtend8s(r[s_reg]);
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x96: /* 96 - asr / div2 */
			{
				int32_t  s = SignExtend16s(r[s_reg]);
				v = ((alt & 1) && s == -1) ? 0 : (uint16_t) (s >> 1);
				carry = !!(s & 1);
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			}
			case 0x97: /* 97 - ror */
				s = r[s_reg];
				v = (s >> 1) | ((uint16_t) carry << 15);
				carry = !!(s & 1);
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x98: case 0x99: case 0x9a:
			case 0x9b: case 0x9c: case 0x9d: /* 98-9d - jmp rn / ljmp rn */
			{
				uint8_t reg = opcode & 0x0f;

				if (alt & 1)
				{
					FX.ProgramBankReg = r[reg] & 0x7f;
					prog_bank = FX.ProgramBank = FX.ROMBanks[FX.ProgramBankReg];
					r[15] = r[s_reg];
					FX.CacheBaseReg = r[15] & 0xfff0;
					FX.CacheActive = true;
				}
				else
					r[15] = r[reg];

				CLEAR_FLAGS();
				break;
			}
			case 0x9e: /* 9e - lob */
				v = r[s_reg] & 0x00ff;
				sign = FXSignOf(v << 8);
				zero = FXIsZero(v << 8);
				r[15]++;
				WRITE_DEST(v);
				break;
			case 0x9f: /* 9f - fmult / lmult */
			{
				uint32_t c = (uint32_t) (SignExtend16s(r[s_reg]) * SignExtend16s(r[6]));
				v = (uint16_t) (c >> 16);
				carry = !!(c & 0x8000);
				sign = FXSignOf(v);
				zero = FXIsZero(v);

				if (alt & 1)
					r[4] = (uint16_t) c;

				r[15]++;
				WRITE_DEST(v);
				break;
			}
			case 0xa0: case 0xa1: case 0xa2: case 0xa3:
			case 0xa4: case 0xa5: case 0xa6: case 0xa7:
			case 0xa8: case 0xa9: case 0xaa: case 0xab:
			case 0xac: case 0xad: case 0xae: case 0xaf: /* a0-af - ibt / lms / sms */
			{
				uint8_t reg = opcode & 0x0f;

				if (alt == 0) /* ibt rn,#pp */
				{
					uint8_t v = pipe;
					r[15]++;
					pipe = prog_bank[r[15]];
					r[15]++;
					r[reg] = (uint16_t) SignExtend8s(v);

					if (reg == 14)
						rom_buffer = FX.ROMBank[r[14]];
				}
				else if (alt & 1) /* lms rn,(yy) */
				{
					FX.LastRAMAddress = ((uint16_t) pipe) << 1;
					r[15]++;
					pipe = prog_bank[r[15]];
					r[15]++;
					r[reg] = Read16u(ram_bank + FX.LastRAMAddress);

					if (reg == 14)
						rom_buffer = FX.ROMBank[r[14]];
				}
				else /* ALT2 - sms (yy),rn */
				{
					v = r[reg];
					FX.LastRAMAddress = ((uint16_t) pipe) << 1;
					r[15]++;
					pipe = prog_bank[r[15]];
					Write16u(ram_bank + FX.LastRAMAddress, v);
					r[15]++;
				}

				CLEAR_FLAGS();
				break;
			}
			case 0xb0: case 0xb1: case 0xb2: case 0xb3:
			case 0xb4: case 0xb5: case 0xb6: case 0xb7:
			case 0xb8: case 0xb9: case 0xba: case 0xbb:
			case 0xbc: case 0xbd: case 0xbe: case 0xbf: /* b0-bf - from rn / moves rn */
			{
				uint8_t reg = opcode & 0x0f;

				if (b_flag)
				{
					uint16_t v = r[reg];
					overflow = FXOverflowed(v & 0x80);
					sign = FXSignOf(v);
					zero = FXIsZero(v);
					r[15]++;
					WRITE_DEST(v);
				}
				else
				{
					s_reg = reg;
					r[15]++;
				}

				break;
			}
			case 0xc0: /* c0 - hib */
				v = r[s_reg] & 0xff00;
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v >> 8);
				break;
			case 0xc1: case 0xc2: case 0xc3: case 0xc4:
			case 0xc5: case 0xc6: case 0xc7: case 0xc8:
			case 0xc9: case 0xca: case 0xcb: case 0xcc:
			case 0xcd: case 0xce: case 0xcf: /* c1-cf - or / xor */
			{
				uint8_t op  = opcode & 0x0f;
				uint16_t rhs = (alt & 2) ? (uint16_t) op : r[op];
				v = (alt & 1) ? (r[s_reg] ^ rhs) : (r[s_reg] | rhs);
				sign = FXSignOf(v);
				zero = FXIsZero(v);
				r[15]++;
				WRITE_DEST(v);
				break;
			}
			case 0xd0: case 0xd1: case 0xd2: case 0xd3:
			case 0xd4: case 0xd5: case 0xd6: case 0xd7:
			case 0xd8: case 0xd9: case 0xda: case 0xdb:
			case 0xdc: case 0xdd: case 0xde: /* d0-de - inc rn */
			{
				uint8_t reg = opcode & 0x0f;
				v = ++r[reg];
				sign = FXSignOf(v);
				zero = FXIsZero(v);

				if (reg == 14)
					rom_buffer = FX.ROMBank[r[14]];

				CLEAR_FLAGS();
				r[15]++;
				break;
			}
			case 0xdf: /* df - getc / ramb / romb */
				if (!(alt & 2)) /* ALT0/1 - getc */
				{
					uint8_t c = rom_buffer;

					if (plotOption & 0x04)
						c = (c & 0xf0) | (c >> 4);

					if (plotOption & 0x08)
						colorReg = (colorReg & 0xf0) | (c & 0x0f);
					else
						colorReg = c;
				}
				else if (alt == 2) /* ALT2 - ramb */
				{
					FX.RAMBankReg = r[s_reg] & (FX_RAM_BANKS - 1);
					ram_bank = FX.RAMBank = FX.RAMBanks[FX.RAMBankReg & 0x3];
				}
				else /* ALT3 - romb */
				{
					FX.ROMBankReg = r[s_reg] & 0x7f;
					FX.ROMBank = FX.ROMBanks[FX.ROMBankReg];
				}

				CLEAR_FLAGS();
				r[15]++;
				break;
			case 0xe0: case 0xe1: case 0xe2: case 0xe3:
			case 0xe4: case 0xe5: case 0xe6: case 0xe7:
			case 0xe8: case 0xe9: case 0xea: case 0xeb:
			case 0xec: case 0xed: case 0xee: /* e0-ee - dec rn */
			{
				uint8_t  reg = opcode & 0x0f;
				v = --r[reg];
				sign = FXSignOf(v);
				zero = FXIsZero(v);

				if (reg == 14)
					rom_buffer = FX.ROMBank[r[14]];

				CLEAR_FLAGS();
				r[15]++;
				break;
			}
			case 0xef: /* ef - getb / getbh / getbl / getbs */
				if (alt == 0)
					v = (uint16_t) rom_buffer;
				else if (alt == 1)
					v = ((uint8_t) r[s_reg]) | ((uint16_t) rom_buffer << 8);
				else if (alt == 2)
					v = (r[s_reg] & 0xff00) | (uint16_t) rom_buffer;
				else
					v = (uint16_t) SignExtend8s(rom_buffer);

				r[15]++;
				WRITE_DEST(v);
				break;
			case 0xf0: case 0xf1: case 0xf2: case 0xf3:
			case 0xf4: case 0xf5: case 0xf6: case 0xf7:
			case 0xf8: case 0xf9: case 0xfa: case 0xfb:
			case 0xfc: case 0xfd: case 0xfe: case 0xff: /* f0-ff - iwt / lm / sm */
			{
				uint8_t reg = opcode & 0x0f;

				if (alt == 0) /* iwt rn,#xx */
				{
					v = pipe;
					r[15]++;
					pipe = prog_bank[r[15]];
					r[15]++;
					v |= (uint16_t) pipe << 8;
					pipe = prog_bank[r[15]];
					r[15]++;
					r[reg] = v;

					if (reg == 14)
						rom_buffer = FX.ROMBank[r[14]];
				}
				else if (alt & 1) /* lm rn,(xx) */
				{
					FX.LastRAMAddress = pipe;
					r[15]++;
					pipe = prog_bank[r[15]];
					r[15]++;
					FX.LastRAMAddress |= (uint16_t) pipe << 8;
					pipe = prog_bank[r[15]];
					r[15]++;
					r[reg]  = ram_bank[FX.LastRAMAddress];
					r[reg] |= (uint16_t) ram_bank[FX.LastRAMAddress ^ 1] << 8;

					if (reg == 14)
						rom_buffer = FX.ROMBank[r[14]];
				}
				else /* ALT2 - sm (xx),rn */
				{
					v = r[reg];
					FX.LastRAMAddress = pipe;
					r[15]++;
					pipe = prog_bank[r[15]];
					r[15]++;
					FX.LastRAMAddress |= (uint16_t) pipe << 8;
					pipe = prog_bank[r[15]];
					ram_bank[FX.LastRAMAddress]     = (uint8_t) v;
					ram_bank[FX.LastRAMAddress ^ 1] = (uint8_t) (v >> 8);
					r[15]++;
				}

				CLEAR_FLAGS();
				break;
			}
			default:
				break;
		}
	}

	FX.Pipe = pipe;
	FX.DReg = d_reg;
	FX.SReg = s_reg;
	FX.StatusReg = (FX.StatusReg & ~(FLG_ALT1 | FLG_ALT2 | FLG_B)) | (alt << 8) | b_flag;

exit_loop:
	memcpy(FX.R, r, sizeof(r));
	FX.ROMBuffer = rom_buffer;
	FX.Carry = carry;
	FX.Overflow = overflow;
	FX.Sign = sign;
	FX.Zero = zero;
	FX.ColorReg = colorReg;
	FX.PlotOptionReg = plotOption;
}
