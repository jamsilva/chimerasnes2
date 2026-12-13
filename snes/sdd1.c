#include "chisnes.h"
#include "memmap.h"
#include "sdd1.h"

#include "utils/base.h"

static struct
{
	uint8_t       bit_ctr[8];
	uint8_t       context_states[32];
	uint16_t      in_stream;
	int32_t       valid_bits;
	int32_t       bitplane_type;
	int32_t       high_context_bits;
	int32_t       low_context_bits;
	int32_t       prev_bits[8];
	BIT_ARRAY(32, context_MPS);
	uint8_t*      in_buf;
} SDD1;

void SetSDD1MemoryMap(uint32_t bank, uint32_t value)
{
	uint32_t c, i;
	bank = 0xc00 + bank * 0x100;
	value = map_mirror(Memory->CalculatedSize, value * 1024 * 1024);

	for (c = 0; c < 0x100; c += 16)
	{
		uint8_t* block = Memory->ROM + (value + (c << 12));

		for (i = c; i < c + 16; i++)
			Memory->Map[i + bank] = block;
	}
}

void ResetSDD1(void)
{
	uint8_t i;
	memset(Memory->FillRAM + 0x4800, 0, 4);

	for (i = 0; i < 4; i++)
	{
		Memory->FillRAM[0x4804 + i] = i;
		SetSDD1MemoryMap(i, i);
	}
}

static inline uint8_t GetCodeword(int32_t bits)
{
	static uint8_t run_table[128] =
	{128, 64, 96, 32, 112, 48, 80, 16, 120, 56, 88, 24, 104, 40, 72, 8,
	 124, 60, 92, 28, 108, 44, 76, 12, 116, 52, 84, 20, 100, 36, 68, 4,
	 126, 62, 94, 30, 110, 46, 78, 14, 118, 54, 86, 22, 102, 38, 70, 6,
	 122, 58, 90, 26, 106, 42, 74, 10, 114, 50, 82, 18,  98, 34, 66, 2,
	 127, 63, 95, 31, 111, 47, 79, 15, 119, 55, 87, 23, 103, 39, 71, 7,
	 123, 59, 91, 27, 107, 43, 75, 11, 115, 51, 83, 19,  99, 35, 67, 3,
	 125, 61, 93, 29, 109, 45, 77, 13, 117, 53, 85, 21, 101, 37, 69, 5,
	 121, 57, 89, 25, 105, 41, 73,  9, 113, 49, 81, 17,  97, 33, 65, 1};

	uint8_t tmp;

	if (!SDD1.valid_bits)
	{
		SDD1.in_stream |= *(SDD1.in_buf++);
		SDD1.valid_bits = 8;
	}

	SDD1.in_stream <<= 1;
	SDD1.valid_bits--;
	SDD1.in_stream ^= 0x8000;

	if (SDD1.in_stream & 0x8000)
		return 0x80 + BIT_AT(bits);

	tmp = (SDD1.in_stream >> 8) | (0x7f >> bits);
	SDD1.in_stream <<= bits;
	SDD1.valid_bits -= bits;

	if (SDD1.valid_bits < 0)
	{
		SDD1.in_stream |= (*(SDD1.in_buf++)) << (-SDD1.valid_bits);
		SDD1.valid_bits += 8;
	}

	return run_table[tmp];
}

static inline uint8_t GolombGetBit(uint8_t code_size)
{
	if (!SDD1.bit_ctr[code_size])
		SDD1.bit_ctr[code_size] = GetCodeword(code_size);

	SDD1.bit_ctr[code_size]--;

	if (SDD1.bit_ctr[code_size] == 0x80)
	{
		SDD1.bit_ctr[code_size] = 0;
		return 2; /* secret code for 'last zero'. ones are always last. */
	}

	return !SDD1.bit_ctr[code_size];
}

static inline bool ProbGetBit(uint8_t context)
{
	static const struct
	{
		BITS(3, code_size);
		BITS(5, LPS_next);
		BITS(6, MPS_next);
	} evolution_table[] =
	{{0, 25, 25},  /*  0 */
	 {0,  1,  2},  /*  1 */
	 {0,  1,  3},  /*  2 */
	 {0,  2,  4},  /*  3 */
	 {0,  3,  5},  /*  4 */
	 {1,  4,  6},  /*  5 */
	 {1,  5,  7},  /*  6 */
	 {1,  6,  8},  /*  7 */
	 {1,  7,  9},  /*  8 */
	 {2,  8, 10},  /*  9 */
	 {2,  9, 11},  /* 10 */
	 {2, 10, 12},  /* 11 */
	 {2, 11, 13},  /* 12 */
	 {3, 12, 14},  /* 13 */
	 {3, 13, 15},  /* 14 */
	 {3, 14, 16},  /* 15 */
	 {3, 15, 17},  /* 16 */
	 {4, 16, 18},  /* 17 */
	 {4, 17, 19},  /* 18 */
	 {5, 18, 20},  /* 19 */
	 {5, 19, 21},  /* 20 */
	 {6, 20, 22},  /* 21 */
	 {6, 21, 23},  /* 22 */
	 {7, 22, 24},  /* 23 */
	 {7, 23, 24},  /* 24 */
	 {0,  1, 26},  /* 25 */
	 {1,  2, 27},  /* 26 */
	 {2,  4, 28},  /* 27 */
	 {3,  8, 29},  /* 28 */
	 {4, 12, 30},  /* 29 */
	 {5, 16, 31},  /* 30 */
	 {6, 18, 32},  /* 31 */
	 {7, 22, 24}}; /* 32 */

	uint8_t state = SDD1.context_states[context];
	uint8_t bit = GolombGetBit(evolution_table[state].code_size);

	if (bit & 1)
	{
		SDD1.context_states[context] = evolution_table[state].LPS_next;

		if (state < 2)
		{
			SDD1.context_MPS ^= BIT_AT(context);
			return !!(SDD1.context_MPS & BIT_AT(context));
		}
		else
			return !(SDD1.context_MPS & BIT_AT(context));
	}

	if (bit)
		SDD1.context_states[context] = evolution_table[state].MPS_next;

	return !!(SDD1.context_MPS & BIT_AT(context));
}

static inline uint8_t GetBit(uint8_t cur_bitplane)
{
	bool bit = ProbGetBit(((cur_bitplane & 1) << 4) | ((SDD1.prev_bits[cur_bitplane] & SDD1.high_context_bits) >> 5) | (SDD1.prev_bits[cur_bitplane] & SDD1.low_context_bits));
	SDD1.prev_bits[cur_bitplane] = ShiftLeft32s(SDD1.prev_bits[cur_bitplane], 1) | bit;
	return bit;
}

void SDD1_decompress(uint8_t* out, uint8_t* in, int32_t len)
{
	uint8_t bit, i, plane, byte1, byte2;

	if (len == 0)
		len = 0x10000;

	SDD1.bitplane_type = in[0] >> 6;

	switch (in[0] & 0x30)
	{
		case 0x00:
			SDD1.high_context_bits = 0x01c0;
			SDD1.low_context_bits = 0x0001;
			break;
		case 0x10:
			SDD1.high_context_bits = 0x0180;
			SDD1.low_context_bits = 0x0001;
			break;
		case 0x20:
			SDD1.high_context_bits = 0x00c0;
			SDD1.low_context_bits = 0x0001;
			break;
		case 0x30:
			SDD1.high_context_bits = 0x0180;
			SDD1.low_context_bits = 0x0003;
			break;
	}

	SDD1.in_stream = (in[0] << 11) | (in[1] << 3);
	SDD1.valid_bits = 5;
	SDD1.in_buf = in + 2;
	SDD1.context_MPS = 0;
	i = plane = 0;
	memset(SDD1.bit_ctr,        0, sizeof(SDD1.bit_ctr));
	memset(SDD1.context_states, 0, sizeof(SDD1.context_states));
	memset(SDD1.prev_bits,      0, sizeof(SDD1.prev_bits));

	if (SDD1.bitplane_type == 3)
	{
		do
		{
			for (plane = 0, byte1 = 0, bit = 1; bit; bit <<= 1, plane++)
				if (GetBit(plane))
					byte1 |= bit;

			*(out++) = byte1;
		} while (--len);

		return;
	}

	while (true)
	{
		for (byte1 = byte2 = 0, bit = 0x80; bit; bit >>= 1)
		{
			if (GetBit(plane))
				byte1 |= bit;

			if (GetBit(plane + 1))
				byte2 |= bit;
		}

		*(out++) = byte1;

		if (!--len)
			return;

		*(out++) = byte2;

		if (!--len)
			return;

		if (SDD1.bitplane_type == 0)
			continue;

		i += 32;

		if (i)
			continue;

		if (SDD1.bitplane_type == 1)
			plane = (plane + 2) & 7;
		else
			plane ^= 2;
	}
}
