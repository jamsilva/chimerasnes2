#include "chisnes.h"
#include "dsp.h"
#include "memmap.h"
#include "utils/base.h"
#include "utils/math.h"

static const uint16_t DSP1ROM[1024] =
{0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020,
 0x0040, 0x0080, 0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000,
 0x4000, 0x7fff, 0x4000, 0x2000, 0x1000, 0x0800, 0x0400, 0x0200,
 0x0100, 0x0080, 0x0040, 0x0020, 0x0001, 0x0008, 0x0004, 0x0002,
 0x0001, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x8000, 0xffe5, 0x0100, 0x7fff, 0x7f02, 0x7e08,
 0x7d12, 0x7c1f, 0x7b30, 0x7a45, 0x795d, 0x7878, 0x7797, 0x76ba,
 0x75df, 0x7507, 0x7433, 0x7361, 0x7293, 0x71c7, 0x70fe, 0x7038,
 0x6f75, 0x6eb4, 0x6df6, 0x6d3a, 0x6c81, 0x6bca, 0x6b16, 0x6a64,
 0x69b4, 0x6907, 0x685b, 0x67b2, 0x670b, 0x6666, 0x65c4, 0x6523,
 0x6484, 0x63e7, 0x634c, 0x62b3, 0x621c, 0x6186, 0x60f2, 0x6060,
 0x5fd0, 0x5f41, 0x5eb5, 0x5e29, 0x5d9f, 0x5d17, 0x5c91, 0x5c0c,
 0x5b88, 0x5b06, 0x5a85, 0x5a06, 0x5988, 0x590b, 0x5890, 0x5816,
 0x579d, 0x5726, 0x56b0, 0x563b, 0x55c8, 0x5555, 0x54e4, 0x5474,
 0x5405, 0x5398, 0x532b, 0x52bf, 0x5255, 0x51ec, 0x5183, 0x511c,
 0x50b6, 0x5050, 0x4fec, 0x4f89, 0x4f26, 0x4ec5, 0x4e64, 0x4e05,
 0x4da6, 0x4d48, 0x4cec, 0x4c90, 0x4c34, 0x4bda, 0x4b81, 0x4b28,
 0x4ad0, 0x4a79, 0x4a23, 0x49cd, 0x4979, 0x4925, 0x48d1, 0x487f,
 0x482d, 0x47dc, 0x478c, 0x473c, 0x46ed, 0x469f, 0x4651, 0x4604,
 0x45b8, 0x456c, 0x4521, 0x44d7, 0x448d, 0x4444, 0x43fc, 0x43b4,
 0x436d, 0x4326, 0x42e0, 0x429a, 0x4255, 0x4211, 0x41cd, 0x4189,
 0x4146, 0x4104, 0x40c2, 0x4081, 0x4040, 0x3fff, 0x41f7, 0x43e1,
 0x45bd, 0x478d, 0x4951, 0x4b0b, 0x4cbb, 0x4e61, 0x4fff, 0x5194,
 0x5322, 0x54a9, 0x5628, 0x57a2, 0x5914, 0x5a81, 0x5be9, 0x5d4a,
 0x5ea7, 0x5fff, 0x6152, 0x62a0, 0x63ea, 0x6530, 0x6672, 0x67b0,
 0x68ea, 0x6a20, 0x6b53, 0x6c83, 0x6daf, 0x6ed9, 0x6fff, 0x7122,
 0x7242, 0x735f, 0x747a, 0x7592, 0x76a7, 0x77ba, 0x78cb, 0x79d9,
 0x7ae5, 0x7bee, 0x7cf5, 0x7dfa, 0x7efe, 0x7fff, 0x0000, 0x0324,
 0x0647, 0x096a, 0x0c8b, 0x0fab, 0x12c8, 0x15e2, 0x18f8, 0x1c0b,
 0x1f19, 0x2223, 0x2528, 0x2826, 0x2b1f, 0x2e11, 0x30fb, 0x33de,
 0x36ba, 0x398c, 0x3c56, 0x3f17, 0x41ce, 0x447a, 0x471c, 0x49b4,
 0x4c3f, 0x4ebf, 0x5133, 0x539b, 0x55f5, 0x5842, 0x5a82, 0x5cb4,
 0x5ed7, 0x60ec, 0x62f2, 0x64e8, 0x66cf, 0x68a6, 0x6a6d, 0x6c24,
 0x6dca, 0x6f5f, 0x70e2, 0x7255, 0x73b5, 0x7504, 0x7641, 0x776c,
 0x7884, 0x798a, 0x7a7d, 0x7b5d, 0x7c29, 0x7ce3, 0x7d8a, 0x7e1d,
 0x7e9d, 0x7f09, 0x7f62, 0x7fa7, 0x7fd8, 0x7ff6, 0x7fff, 0x7ff6,
 0x7fd8, 0x7fa7, 0x7f62, 0x7f09, 0x7e9d, 0x7e1d, 0x7d8a, 0x7ce3,
 0x7c29, 0x7b5d, 0x7a7d, 0x798a, 0x7884, 0x776c, 0x7641, 0x7504,
 0x73b5, 0x7255, 0x70e2, 0x6f5f, 0x6dca, 0x6c24, 0x6a6d, 0x68a6,
 0x66cf, 0x64e8, 0x62f2, 0x60ec, 0x5ed7, 0x5cb4, 0x5a82, 0x5842,
 0x55f5, 0x539b, 0x5133, 0x4ebf, 0x4c3f, 0x49b4, 0x471c, 0x447a,
 0x41ce, 0x3f17, 0x3c56, 0x398c, 0x36ba, 0x33de, 0x30fb, 0x2e11,
 0x2b1f, 0x2826, 0x2528, 0x2223, 0x1f19, 0x1c0b, 0x18f8, 0x15e2,
 0x12c8, 0x0fab, 0x0c8b, 0x096a, 0x0647, 0x0324, 0x7fff, 0x7ff6,
 0x7fd8, 0x7fa7, 0x7f62, 0x7f09, 0x7e9d, 0x7e1d, 0x7d8a, 0x7ce3,
 0x7c29, 0x7b5d, 0x7a7d, 0x798a, 0x7884, 0x776c, 0x7641, 0x7504,
 0x73b5, 0x7255, 0x70e2, 0x6f5f, 0x6dca, 0x6c24, 0x6a6d, 0x68a6,
 0x66cf, 0x64e8, 0x62f2, 0x60ec, 0x5ed7, 0x5cb4, 0x5a82, 0x5842,
 0x55f5, 0x539b, 0x5133, 0x4ebf, 0x4c3f, 0x49b4, 0x471c, 0x447a,
 0x41ce, 0x3f17, 0x3c56, 0x398c, 0x36ba, 0x33de, 0x30fb, 0x2e11,
 0x2b1f, 0x2826, 0x2528, 0x2223, 0x1f19, 0x1c0b, 0x18f8, 0x15e2,
 0x12c8, 0x0fab, 0x0c8b, 0x096a, 0x0647, 0x0324, 0x0000, 0xfcdc,
 0xf9b9, 0xf696, 0xf375, 0xf055, 0xed38, 0xea1e, 0xe708, 0xe3f5,
 0xe0e7, 0xdddd, 0xdad8, 0xd7da, 0xd4e1, 0xd1ef, 0xcf05, 0xcc22,
 0xc946, 0xc674, 0xc3aa, 0xc0e9, 0xbe32, 0xbb86, 0xb8e4, 0xb64c,
 0xb3c1, 0xb141, 0xaecd, 0xac65, 0xaa0b, 0xa7be, 0xa57e, 0xa34c,
 0xa129, 0x9f14, 0x9d0e, 0x9b18, 0x9931, 0x975a, 0x9593, 0x93dc,
 0x9236, 0x90a1, 0x8f1e, 0x8dab, 0x8c4b, 0x8afc, 0x89bf, 0x8894,
 0x877c, 0x8676, 0x8583, 0x84a3, 0x83d7, 0x831d, 0x8276, 0x81e3,
 0x8163, 0x80f7, 0x809e, 0x8059, 0x8028, 0x800a, 0x6488, 0x0080,
 0x03ff, 0x0116, 0x0002, 0x0080, 0x4000, 0x3fd7, 0x3faf, 0x3f86,
 0x3f5d, 0x3f34, 0x3f0c, 0x3ee3, 0x3eba, 0x3e91, 0x3e68, 0x3e40,
 0x3e17, 0x3dee, 0x3dc5, 0x3d9c, 0x3d74, 0x3d4b, 0x3d22, 0x3cf9,
 0x3cd0, 0x3ca7, 0x3c7f, 0x3c56, 0x3c2d, 0x3c04, 0x3bdb, 0x3bb2,
 0x3b89, 0x3b60, 0x3b37, 0x3b0e, 0x3ae5, 0x3abc, 0x3a93, 0x3a69,
 0x3a40, 0x3a17, 0x39ee, 0x39c5, 0x399c, 0x3972, 0x3949, 0x3920,
 0x38f6, 0x38cd, 0x38a4, 0x387a, 0x3851, 0x3827, 0x37fe, 0x37d4,
 0x37aa, 0x3781, 0x3757, 0x372d, 0x3704, 0x36da, 0x36b0, 0x3686,
 0x365c, 0x3632, 0x3609, 0x35df, 0x35b4, 0x358a, 0x3560, 0x3536,
 0x350c, 0x34e1, 0x34b7, 0x348d, 0x3462, 0x3438, 0x340d, 0x33e3,
 0x33b8, 0x338d, 0x3363, 0x3338, 0x330d, 0x32e2, 0x32b7, 0x328c,
 0x3261, 0x3236, 0x320b, 0x31df, 0x31b4, 0x3188, 0x315d, 0x3131,
 0x3106, 0x30da, 0x30ae, 0x3083, 0x3057, 0x302b, 0x2fff, 0x2fd2,
 0x2fa6, 0x2f7a, 0x2f4d, 0x2f21, 0x2ef4, 0x2ec8, 0x2e9b, 0x2e6e,
 0x2e41, 0x2e14, 0x2de7, 0x2dba, 0x2d8d, 0x2d60, 0x2d32, 0x2d05,
 0x2cd7, 0x2ca9, 0x2c7b, 0x2c4d, 0x2c1f, 0x2bf1, 0x2bc3, 0x2b94,
 0x2b66, 0x2b37, 0x2b09, 0x2ada, 0x2aab, 0x2a7c, 0x2a4c, 0x2a1d,
 0x29ed, 0x29be, 0x298e, 0x295e, 0x292e, 0x28fe, 0x28ce, 0x289d,
 0x286d, 0x283c, 0x280b, 0x27da, 0x27a9, 0x2777, 0x2746, 0x2714,
 0x26e2, 0x26b0, 0x267e, 0x264c, 0x2619, 0x25e7, 0x25b4, 0x2581,
 0x254d, 0x251a, 0x24e6, 0x24b2, 0x247e, 0x244a, 0x2415, 0x23e1,
 0x23ac, 0x2376, 0x2341, 0x230b, 0x22d6, 0x229f, 0x2269, 0x2232,
 0x21fc, 0x21c4, 0x218d, 0x2155, 0x211d, 0x20e5, 0x20ad, 0x2074,
 0x203b, 0x2001, 0x1fc7, 0x1f8d, 0x1f53, 0x1f18, 0x1edd, 0x1ea1,
 0x1e66, 0x1e29, 0x1ded, 0x1db0, 0x1d72, 0x1d35, 0x1cf6, 0x1cb8,
 0x1c79, 0x1c39, 0x1bf9, 0x1bb8, 0x1b77, 0x1b36, 0x1af4, 0x1ab1,
 0x1a6e, 0x1a2a, 0x19e6, 0x19a1, 0x195c, 0x1915, 0x18ce, 0x1887,
 0x183f, 0x17f5, 0x17ac, 0x1761, 0x1715, 0x16c9, 0x167c, 0x162e,
 0x15df, 0x158e, 0x153d, 0x14eb, 0x1497, 0x1442, 0x13ec, 0x1395,
 0x133c, 0x12e2, 0x1286, 0x1228, 0x11c9, 0x1167, 0x1104, 0x109e,
 0x1036, 0x0fcc, 0x0f5f, 0x0eef, 0x0e7b, 0x0e04, 0x0d89, 0x0d0a,
 0x0c86, 0x0bfd, 0x0b6d, 0x0ad6, 0x0a36, 0x098d, 0x08d7, 0x0811,
 0x0736, 0x063e, 0x0519, 0x039a, 0x0000, 0x7fff, 0x0100, 0x0080,
 0x021d, 0x00c8, 0x00ce, 0x0048, 0x0a26, 0x277a, 0x00ce, 0x6488,
 0x14ac, 0x0001, 0x00f9, 0x00fc, 0x00ff, 0x00fc, 0x00f9, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff};

static void DSP1_Inverse(int16_t Coefficient, int16_t Exponent, int16_t* iCoefficient, int16_t* iExponent)
{
	int16_t shift, Sign = 1;

	if (Coefficient == 0) /* Step 1: Division by Zero */
	{
		*iCoefficient = 0x7fff;
		*iExponent = 0x2f;
		return;
	}

	if (Coefficient < 0) /* Step 2: Remove Sign */
	{
		if (Coefficient < -32767)
			Coefficient = -32767;

		Coefficient = -Coefficient;
		Sign        = -1;
	}

	/* Step 3: Normalize */
	shift = 14 - BinaryLog16u(Coefficient);
	Coefficient = (int16_t) ShiftLeft32s(Coefficient, shift);
	Exponent -= shift;

	if (Coefficient == 0x4000) /* Step 4: Special Case */
	{
		if (Sign != 1)
		{
			*iCoefficient = -0x4000;
			Exponent--;
		}
		else
			*iCoefficient =  0x7fff;
	}
	else /* Steps 5 + 6: Initial Guess + 2 iterations of Newton's method */
	{
		int16_t i = (int16_t) DSP1ROM[((Coefficient - 0x4000) >> 7) + 0x65];
		i = (int16_t) ShiftLeft32s(i + ShiftRight32s(-i * ShiftRight32s(Coefficient * i, 15), 15), 1);
		i = (int16_t) ShiftLeft32s(i + ShiftRight32s(-i * ShiftRight32s(Coefficient * i, 15), 15), 1);
		*iCoefficient = i * Sign;
	}

	*iExponent = 1 - Exponent;
}

static void DSP1_Normalize(int16_t m, int16_t* Coefficient, int16_t* Exponent)
{
	int16_t e;
	int16_t n = m < 0 ? ~m : m;

	if (n == 0)
		e = 15;
	else
		e = 14 - BinaryLog16u(n);

	if (e > 0)
		*Coefficient = (int16_t) ShiftLeft32s(m * DSP1ROM[0x21 + e], 1);
	else
		*Coefficient = m;

	*Exponent -= e;
}

static void DSP1_NormalizeDouble(int32_t Product, int16_t* Coefficient, int16_t* Exponent)
{
	int16_t n = (int16_t) (Product & 0x7fff);
	int16_t m = (int16_t) ShiftRight32s(Product, 15);
	int16_t e;
	int16_t t = m < 0 ? ~m : m;

	if (t == 0)
		e = 15;
	else
		e = 14 - BinaryLog16u(t);

	if (e == 0)
	{
		*Coefficient = m;
		*Exponent = 0;
		return;
	}

	*Coefficient = (int16_t) ShiftLeft32s(m * DSP1ROM[0x21 + e], 1);

	if (e < 15)
	{
		*Coefficient += n * DSP1ROM[0x40 - e] >> 15;
		*Exponent = e;
		return;
	}

	t = m < 0 ? ~(n | 0x8000) : n;

	if (t == 0)
		e += 15;
	else
		e += 14 - BinaryLog16u(t);

	if (e > 15)
		*Coefficient = (int16_t) ShiftLeft32s(n * DSP1ROM[0x12 + e], 1);
	else
		*Coefficient += n;

	*Exponent = e;
}

static int16_t DSP1_Truncate(int16_t C, int16_t E)
{
	if (C == 0 || E == 0)
		return C;

	if (E > 0)
		return 32767 * Sign16s(C);

	return (int16_t) ShiftRight32s(C * DSP1ROM[0x31 + E], 15);
}

static void DSP1_Parameter(int16_t Fx, int16_t Fy, int16_t Fz, int16_t Lfe, int16_t Les, int16_t Aas, int16_t Azs, int16_t* Vof, int16_t* Vva, int16_t* Cx, int16_t* Cy)
{
	static const int16_t MaxAZS_Exp[16] =
	{0x38b4, 0x38b7, 0x38ba, 0x38be, 0x38c0, 0x38c4, 0x38c7, 0x38ca,
	 0x38ce, 0x38d0, 0x38d4, 0x38d7, 0x38da, 0x38dd, 0x38e0, 0x38e4};

	int16_t CSec, C, E, MaxAZS;
	int16_t LfeNx, LfeNy, LfeNz;
	int16_t LesNx, LesNy, LesNz;
	int16_t CenterZ;
	int16_t AZS = Azs; /* Copy Zenith angle for clipping */

	/* Store Sine and Cosine of Azimuth and Zenith angle */
	DSP.v._1.SinAas = Sin16s(Aas);
	DSP.v._1.CosAas = Cos16s(Aas);
	DSP.v._1.SinAzs = Sin16s(Azs);
	DSP.v._1.CosAzs = Cos16s(Azs);
	DSP.v._1.Nx = DSP.v._1.SinAzs * -DSP.v._1.SinAas >> 15;
	DSP.v._1.Ny = DSP.v._1.SinAzs * DSP.v._1.CosAas >> 15;
	DSP.v._1.Nz = DSP.v._1.CosAzs * 0x7fff >> 15;
	LfeNx = Lfe * DSP.v._1.Nx >> 15;
	LfeNy = Lfe * DSP.v._1.Ny >> 15;
	LfeNz = Lfe * DSP.v._1.Nz >> 15;

	/* Center of Projection */
	DSP.v._1.CenterX = Fx + LfeNx;
	DSP.v._1.CenterY = Fy + LfeNy;
	CenterZ = Fz + LfeNz;
	LesNx = Les * DSP.v._1.Nx >> 15;
	LesNy = Les * DSP.v._1.Ny >> 15;
	LesNz = Les * DSP.v._1.Nz >> 15;
	DSP.v._1.Gx = DSP.v._1.CenterX - LesNx;
	DSP.v._1.Gy = DSP.v._1.CenterY - LesNy;
	DSP.v._1.Gz = CenterZ - LesNz;
	DSP.v._1.E_Les = 0;
	DSP1_Normalize(Les, &DSP.v._1.C_Les, &DSP.v._1.E_Les);
	DSP.v._1.G_Les = Les;
	E = 0;
	DSP1_Normalize(CenterZ, &C, &E);
	DSP.v._1.VPlane_C = C;
	DSP.v._1.VPlane_E = E;

	/* Determine clip boundary and clip Zenith angle if necessary */
	MaxAZS = MaxAZS_Exp[-E];

	if (AZS < 0)
	{
		MaxAZS = -MaxAZS;

		if (AZS < MaxAZS + 1)
			AZS = MaxAZS + 1;
	}
	else if (AZS > MaxAZS)
		AZS = MaxAZS;

	/* Store Sine and Cosine of clipped Zenith angle */
	DSP.v._1.SinAZS = Sin16s(AZS);
	DSP.v._1.CosAZS = Cos16s(AZS);
	DSP1_Inverse(DSP.v._1.CosAZS, 0, &DSP.v._1.SecAZS_C1, &DSP.v._1.SecAZS_E1);
	DSP1_Normalize(C * DSP.v._1.SecAZS_C1 >> 15, &C, &E);
	E += DSP.v._1.SecAZS_E1;
	C = DSP1_Truncate(C, E) * DSP.v._1.SinAZS >> 15;
	DSP.v._1.CenterX += C * DSP.v._1.SinAas >> 15;
	DSP.v._1.CenterY -= C * DSP.v._1.CosAas >> 15;
	*Cx = DSP.v._1.CenterX;
	*Cy = DSP.v._1.CenterY;

	/* Raster number of imaginary center and horizontal line */
	*Vof = 0;

	if ((Azs != AZS) || (Azs == MaxAZS))
	{
		int16_t Aux;

		if (Azs == -32768)
			Azs = -32767;

		C = Azs - MaxAZS;

		if (C >= 0)
			C--;

		Aux = ~ShiftLeft16s(C, 2);
		C = Aux * DSP1ROM[0x0328] >> 15;
		C = (C * Aux >> 15) + DSP1ROM[0x0327];
		*Vof -= (C * Aux >> 15) * Les >> 15;
		C = Aux * Aux >> 15;
		Aux = (C * DSP1ROM[0x0324] >> 15) + DSP1ROM[0x0325];
		DSP.v._1.CosAZS += (C * Aux >> 15) * DSP.v._1.CosAZS >> 15;
	}

	DSP.v._1.VOffset = Les * DSP.v._1.CosAZS >> 15;
	DSP1_Inverse(DSP.v._1.SinAZS, 0, &CSec, &E);
	DSP1_Normalize(DSP.v._1.VOffset, &C, &E);
	DSP1_Normalize(C * CSec >> 15, &C, &E);

	if (C == -32768)
	{
		C = -16384;
		E++;
	}

	*Vva = DSP1_Truncate(-C, E);

	/* Store Secant of clipped Zenith angle */
	DSP1_Inverse(DSP.v._1.CosAZS, 0, &DSP.v._1.SecAZS_C2, &DSP.v._1.SecAZS_E2);
}

static void DSP1_Raster(int16_t Vs, int16_t* An, int16_t* Bn, int16_t* Cn, int16_t* Dn)
{
	int16_t C, E, C1, E1;
	DSP1_Inverse((Vs * DSP.v._1.SinAzs >> 15) + DSP.v._1.VOffset, 7, &C, &E);
	E += DSP.v._1.VPlane_E;
	C1 = C * DSP.v._1.VPlane_C >> 15;
	E1 = E + DSP.v._1.SecAZS_E2;
	DSP1_Normalize(C1, &C, &E);
	C = DSP1_Truncate(C, E);
	*An = C * DSP.v._1.CosAas >> 15;
	*Cn = C * DSP.v._1.SinAas >> 15;
	DSP1_Normalize(C1 * DSP.v._1.SecAZS_C2 >> 15, &C, &E1);
	C = DSP1_Truncate(C, E1);
	*Bn = C * -DSP.v._1.SinAas >> 15;
	*Dn = C * DSP.v._1.CosAas >> 15;
}

static int16_t DSP1_ShiftR(int16_t C, int16_t E)
{
	return (int16_t) ShiftRight32s(C * DSP1ROM[0x31 + E], 15);
}

static void DSP1_Project(int16_t X, int16_t Y, int16_t Z, int16_t* H, int16_t* V, int16_t* M)
{
	int32_t aux, aux4;
	int16_t E = 0, E2 = 0, E3 = 0, E4 = 0, E5 = 0, E6 = 0, refE;
	int16_t C2, C4, C6, C8, C9, C10, C11, C12, C16, C17, C18, C19, C20, C21, C22, C23, C24, C25, C26;
	int16_t Px, Py, Pz;
	DSP1_NormalizeDouble((int32_t) X - DSP.v._1.Gx, &Px, &E4);
	DSP1_NormalizeDouble((int32_t) Y - DSP.v._1.Gy, &Py, &E);
	DSP1_NormalizeDouble((int32_t) Z - DSP.v._1.Gz, &Pz, &E3);
	Px = ShiftRight16s(Px, 1); /* to avoid overflows when calculating the scalar products */
	E4--;
	Py = ShiftRight16s(Py, 1);
	E--;
	Pz = ShiftRight16s(Pz, 1);
	E3--;
	refE = Min16s(Min16s(E, E3), E4);
	Px   = DSP1_ShiftR(Px, E4 - refE); /* normalize them to the same exponent */
	Py   = DSP1_ShiftR(Py, E  - refE);
	Pz   = DSP1_ShiftR(Pz, E3 - refE);
	C11  = (int16_t) -ShiftRight32s(Px * DSP.v._1.Nx, 15);
	C8   = (int16_t) -ShiftRight32s(Py * DSP.v._1.Ny, 15);
	C9   = (int16_t) -ShiftRight32s(Pz * DSP.v._1.Nz, 15);
	C12  = C11 + C8 + C9; /* this cannot overflow! */
	aux4 = C12;           /* de-normalization with 32-bits arithmetic */
	refE = 16 - refE;     /* refE can be up to 3 */

	if (refE >= 0)
		aux4 = ShiftLeft32s(aux4, refE);
	else
		aux4 = ShiftRight32s(aux4, -refE);

	if (aux4 == -1)
		aux4 = 0; /* why? */

	aux4 = ShiftRight32s(aux4, 1);
	aux = ((uint16_t) DSP.v._1.G_Les) + aux4; /* Les - the scalar product of P with the normal vector of the screen */
	DSP1_NormalizeDouble(aux, &C10, &E2);
	E2 = 15 - E2;
	DSP1_Inverse(C10, 0, &C4, &E4);
	C2 = (int16_t) ShiftRight32s(C4 * DSP.v._1.C_Les, 15); /* scale factor */

	/* H */
	C16 = (int16_t) ShiftRight32s(Px * ShiftRight32s(DSP.v._1.CosAas * 0x7fff, 15), 15);
	C20 = (int16_t) ShiftRight32s(Py * ShiftRight32s(DSP.v._1.SinAas * 0x7fff, 15), 15);
	C17 = C16 + C20;                             /* scalar product of P with the normalized horizontal vector of the screen... */
	C18 = (int16_t) ShiftRight32s(C17 * C2, 15); /* ... multiplied by the scale factor */
	DSP1_Normalize(C18, &C19, &E6);
	*H = DSP1_Truncate(C19, DSP.v._1.E_Les - E2 + refE + E6);

	/* V */
	C21 = (int16_t) ShiftRight32s(Px * ShiftRight32s(DSP.v._1.CosAzs  * -DSP.v._1.SinAas, 15), 15);
	C22 = (int16_t) ShiftRight32s(Py * ShiftRight32s(DSP.v._1.CosAzs  * DSP.v._1.CosAas,  15), 15);
	C23 = (int16_t) ShiftRight32s(Pz * ShiftRight32s(-DSP.v._1.SinAzs * 0x7fff,       15), 15);
	C24 = C21 + C22 + C23;                       /* scalar product of P with the normalized vertical vector of the screen... */
	C26 = (int16_t) ShiftRight32s(C24 * C2, 15); /* ... multiplied by the scale factor */
	DSP1_Normalize(C26, &C25, &E5);
	*V = DSP1_Truncate(C25, DSP.v._1.E_Les - E2 + refE + E5);

	/* M */
	DSP1_Normalize(C2, &C6, &E4);
	*M = DSP1_Truncate(C6, E4 + DSP.v._1.E_Les - E2 - 7); /* M is the scale factor divided by 2^7 */
}

static void DSP1_Op01(void)
{
	int16_t SinAz = Sin16s(DSP.v._1.Op01Zr);
	int16_t CosAz = Cos16s(DSP.v._1.Op01Zr);
	int16_t SinAy = Sin16s(DSP.v._1.Op01Yr);
	int16_t CosAy = Cos16s(DSP.v._1.Op01Yr);
	int16_t SinAx = Sin16s(DSP.v._1.Op01Xr);
	int16_t CosAx = Cos16s(DSP.v._1.Op01Xr);
	DSP.v._1.Op01m >>= 1;
	DSP.v._1.matrixA[0][0] = (DSP.v._1.Op01m * CosAz >> 15) * CosAy >> 15;
	DSP.v._1.matrixA[0][1] = -((DSP.v._1.Op01m * SinAz >> 15) * CosAy >> 15);
	DSP.v._1.matrixA[0][2] = DSP.v._1.Op01m * SinAy >> 15;
	DSP.v._1.matrixA[1][0] = ((DSP.v._1.Op01m * SinAz >> 15) * CosAx >> 15) + (((DSP.v._1.Op01m * CosAz >> 15) * SinAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixA[1][1] = ((DSP.v._1.Op01m * CosAz >> 15) * CosAx >> 15) - (((DSP.v._1.Op01m * SinAz >> 15) * SinAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixA[1][2] = -((DSP.v._1.Op01m * SinAx >> 15) * CosAy >> 15);
	DSP.v._1.matrixA[2][0] = ((DSP.v._1.Op01m * SinAz >> 15) * SinAx >> 15) - (((DSP.v._1.Op01m * CosAz >> 15) * CosAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixA[2][1] = ((DSP.v._1.Op01m * CosAz >> 15) * SinAx >> 15) + (((DSP.v._1.Op01m * SinAz >> 15) * CosAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixA[2][2] = (DSP.v._1.Op01m * CosAx >> 15) * CosAy >> 15;
}

static void DSP1_Op11(void)
{
	int16_t SinAz = Sin16s(DSP.v._1.Op11Zr);
	int16_t CosAz = Cos16s(DSP.v._1.Op11Zr);
	int16_t SinAy = Sin16s(DSP.v._1.Op11Yr);
	int16_t CosAy = Cos16s(DSP.v._1.Op11Yr);
	int16_t SinAx = Sin16s(DSP.v._1.Op11Xr);
	int16_t CosAx = Cos16s(DSP.v._1.Op11Xr);
	DSP.v._1.Op11m >>= 1;
	DSP.v._1.matrixB[0][0] = (DSP.v._1.Op11m * CosAz >> 15) * CosAy >> 15;
	DSP.v._1.matrixB[0][1] = -((DSP.v._1.Op11m * SinAz >> 15) * CosAy >> 15);
	DSP.v._1.matrixB[0][2] = DSP.v._1.Op11m * SinAy >> 15;
	DSP.v._1.matrixB[1][0] = ((DSP.v._1.Op11m * SinAz >> 15) * CosAx >> 15) + (((DSP.v._1.Op11m * CosAz >> 15) * SinAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixB[1][1] = ((DSP.v._1.Op11m * CosAz >> 15) * CosAx >> 15) - (((DSP.v._1.Op11m * SinAz >> 15) * SinAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixB[1][2] = -((DSP.v._1.Op11m * SinAx >> 15) * CosAy >> 15);
	DSP.v._1.matrixB[2][0] = ((DSP.v._1.Op11m * SinAz >> 15) * SinAx >> 15) - (((DSP.v._1.Op11m * CosAz >> 15) * CosAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixB[2][1] = ((DSP.v._1.Op11m * CosAz >> 15) * SinAx >> 15) + (((DSP.v._1.Op11m * SinAz >> 15) * CosAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixB[2][2] = (DSP.v._1.Op11m * CosAx >> 15) * CosAy >> 15;
}

static void DSP1_Op21(void)
{
	int16_t SinAz = Sin16s(DSP.v._1.Op21Zr);
	int16_t CosAz = Cos16s(DSP.v._1.Op21Zr);
	int16_t SinAy = Sin16s(DSP.v._1.Op21Yr);
	int16_t CosAy = Cos16s(DSP.v._1.Op21Yr);
	int16_t SinAx = Sin16s(DSP.v._1.Op21Xr);
	int16_t CosAx = Cos16s(DSP.v._1.Op21Xr);
	DSP.v._1.Op21m >>= 1;
	DSP.v._1.matrixC[0][0] = (DSP.v._1.Op21m * CosAz >> 15) * CosAy >> 15;
	DSP.v._1.matrixC[0][1] = -((DSP.v._1.Op21m * SinAz >> 15) * CosAy >> 15);
	DSP.v._1.matrixC[0][2] = DSP.v._1.Op21m * SinAy >> 15;
	DSP.v._1.matrixC[1][0] = ((DSP.v._1.Op21m * SinAz >> 15) * CosAx >> 15) + (((DSP.v._1.Op21m * CosAz >> 15) * SinAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixC[1][1] = ((DSP.v._1.Op21m * CosAz >> 15) * CosAx >> 15) - (((DSP.v._1.Op21m * SinAz >> 15) * SinAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixC[1][2] = -((DSP.v._1.Op21m * SinAx >> 15) * CosAy >> 15);
	DSP.v._1.matrixC[2][0] = ((DSP.v._1.Op21m * SinAz >> 15) * SinAx >> 15) - (((DSP.v._1.Op21m * CosAz >> 15) * CosAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixC[2][1] = ((DSP.v._1.Op21m * CosAz >> 15) * SinAx >> 15) + (((DSP.v._1.Op21m * SinAz >> 15) * CosAx >> 15) * SinAy >> 15);
	DSP.v._1.matrixC[2][2] = (DSP.v._1.Op21m * CosAx >> 15) * CosAy >> 15;
}

static void DSP1_Op14(void)
{
	int16_t CSec, ESec, CTan, CSin, C, E;
	DSP1_Inverse(Cos16s(DSP.v._1.Op14Xr), 0, &CSec, &ESec);

	/* Rotation Around Z */
	DSP1_NormalizeDouble(DSP.v._1.Op14U * Cos16s(DSP.v._1.Op14Yr) - DSP.v._1.Op14F * Sin16s(DSP.v._1.Op14Yr), &C, &E);
	E = ESec - E;
	DSP1_Normalize(C * CSec >> 15, &C, &E);
	DSP.v._1.Op14Zrr = DSP.v._1.Op14Zr + DSP1_Truncate(C, E);

	/* Rotation Around X */
	DSP.v._1.Op14Xrr = DSP.v._1.Op14Xr + (DSP.v._1.Op14U * Sin16s(DSP.v._1.Op14Yr) >> 15) + (DSP.v._1.Op14F * Cos16s(DSP.v._1.Op14Yr) >> 15);

	/* Rotation Around Y */
	DSP1_NormalizeDouble(DSP.v._1.Op14U * Cos16s(DSP.v._1.Op14Yr) + DSP.v._1.Op14F * Sin16s(DSP.v._1.Op14Yr), &C, &E);
	E = ESec - E;
	DSP1_Normalize(Sin16s(DSP.v._1.Op14Xr), &CSin, &E);
	CTan = CSec * CSin >> 15;
	DSP1_Normalize(-(C * CTan >> 15), &C, &E);
	DSP.v._1.Op14Yrr = DSP.v._1.Op14Yr + DSP1_Truncate(C, E) + DSP.v._1.Op14L;
}

static void DSP1_Target(int16_t H, int16_t V, int16_t* X, int16_t* Y)
{
	int16_t C, E, C1, E1;
	DSP1_Inverse((int16_t) ShiftRight32s(V * DSP.v._1.SinAzs, 15) + DSP.v._1.VOffset, 8, &C, &E);
	E += DSP.v._1.VPlane_E;
	C1 = (int16_t) ShiftRight32s(C * DSP.v._1.VPlane_C, 15);
	E1 = E + DSP.v._1.SecAZS_E1;
	H = ShiftLeft16s(H, 8);
	DSP1_Normalize(C1, &C, &E);
	C  = (int16_t) ShiftRight32s(DSP1_Truncate(C, E) * H, 15);
	*X = DSP.v._1.CenterX + (int16_t) ShiftRight32s(C * DSP.v._1.CosAas, 15);
	*Y = DSP.v._1.CenterY - (int16_t) ShiftRight32s(C * DSP.v._1.SinAas, 15);
	V = ShiftLeft16s(V, 8);
	DSP1_Normalize((int16_t) ShiftRight32s(C1 * DSP.v._1.SecAZS_C1, 15), &C, &E1);
	C   = (int16_t) ShiftRight32s(DSP1_Truncate(C, E1) * V, 15);
	*X += (int16_t) ShiftRight32s(C * -DSP.v._1.SinAas, 15);
	*Y += (int16_t) ShiftRight32s(C *  DSP.v._1.CosAas, 15);
}

static void DSP1_Op28(void)
{
	int32_t Radius = DSP.v._1.Op28X * DSP.v._1.Op28X + DSP.v._1.Op28Y * DSP.v._1.Op28Y + DSP.v._1.Op28Z * DSP.v._1.Op28Z;
	int16_t C, E, Pos, Node1, Node2;

	if (Radius == 0)
	{
		DSP.v._1.Op28R = 0;
		return;
	}

	DSP1_NormalizeDouble(Radius, &C, &E);

	if (E & 1)
		C = (int16_t) ShiftRight32s(C * 0x4000, 15);

	Pos = (int16_t) ShiftRight32s(C * 0x40, 15);
	Node1 = DSP1ROM[0xd5 + Pos];
	Node2 = DSP1ROM[0xd6 + Pos];
	DSP.v._1.Op28R = (int16_t) ShiftRight32s((Node2 - Node1) * (C & 0x1ff), 9) + Node1;
	DSP.v._1.Op28R >>= ShiftRight16s(E, 1);
}

static void DSP1_Op1C(void)
{
	/* Rotate Around Op1CZ1 */
	DSP.v._1.Op1CX1 = (int16_t) (ShiftRight32s(DSP.v._1.Op1CYBR * Sin16s(DSP.v._1.Op1CZ), 15) + ShiftRight32s(DSP.v._1.Op1CXBR * Cos16s(DSP.v._1.Op1CZ), 15));
	DSP.v._1.Op1CY1 = (int16_t) (ShiftRight32s(DSP.v._1.Op1CYBR * Cos16s(DSP.v._1.Op1CZ), 15) - ShiftRight32s(DSP.v._1.Op1CXBR * Sin16s(DSP.v._1.Op1CZ), 15));
	DSP.v._1.Op1CXBR = DSP.v._1.Op1CX1;
	DSP.v._1.Op1CYBR = DSP.v._1.Op1CY1;

	/* Rotate Around Op1CY1 */
	DSP.v._1.Op1CZ1 = (int16_t) (ShiftRight32s(DSP.v._1.Op1CXBR * Sin16s(DSP.v._1.Op1CY), 15) + ShiftRight32s(DSP.v._1.Op1CZBR * Cos16s(DSP.v._1.Op1CY), 15));
	DSP.v._1.Op1CX1 = (int16_t) (ShiftRight32s(DSP.v._1.Op1CXBR * Cos16s(DSP.v._1.Op1CY), 15) - ShiftRight32s(DSP.v._1.Op1CZBR * Sin16s(DSP.v._1.Op1CY), 15));
	DSP.v._1.Op1CXAR = DSP.v._1.Op1CX1;
	DSP.v._1.Op1CZBR = DSP.v._1.Op1CZ1;

	/* Rotate Around Op1CX1 */
	DSP.v._1.Op1CY1 = (int16_t) (ShiftRight32s(DSP.v._1.Op1CZBR * Sin16s(DSP.v._1.Op1CX), 15) + ShiftRight32s(DSP.v._1.Op1CYBR * Cos16s(DSP.v._1.Op1CX), 15));
	DSP.v._1.Op1CZ1 = (int16_t) (ShiftRight32s(DSP.v._1.Op1CZBR * Cos16s(DSP.v._1.Op1CX), 15) - ShiftRight32s(DSP.v._1.Op1CYBR * Sin16s(DSP.v._1.Op1CX), 15));
	DSP.v._1.Op1CYAR = DSP.v._1.Op1CY1;
	DSP.v._1.Op1CZAR = DSP.v._1.Op1CZ1;
}

void DSP1SetByte(uint8_t byte, uint16_t address)
{
	int32_t op08Size;

	if (address >= DSP.boundary)
		return;

	if ((DSP.v._1.command == 0x0A || DSP.v._1.command == 0x1A) && DSP.v._1.out_count != 0)
	{
		DSP.v._1.out_count--;
		DSP.v._1.out_index++;
		return;
	}
	else if (DSP.v._1.waiting4command)
	{
		DSP.v._1.command = byte;
		DSP.v._1.in_index = 0;
		DSP.v._1.waiting4command = false;
		DSP.v._1.first_parameter = true;

		switch (byte)
		{
			case 0x2a:
			case 0x3a:
				DSP.v._1.command = 0x1a;
				fallthrough();
			case 0x07:
			case 0x0a:
			case 0x0f:
			case 0x1a:
			case 0x1f:
			case 0x27:
			case 0x2f:
				DSP.v._1.in_count = 2;
				break;
			case 0x00:
			case 0x04:
			case 0x0e:
			case 0x10:
			case 0x1e:
			case 0x20:
			case 0x24:
			case 0x2e:
			case 0x30:
			case 0x3e:
				DSP.v._1.in_count = 4;
				break;
			case 0x03:
			case 0x06:
			case 0x08:
			case 0x09:
			case 0x0b:
			case 0x0c:
			case 0x0d:
			case 0x13:
			case 0x16:
			case 0x19:
			case 0x1b:
			case 0x1d:
			case 0x23:
			case 0x26:
			case 0x28:
			case 0x29:
			case 0x2b:
			case 0x2c:
			case 0x2d:
			case 0x33:
			case 0x36:
			case 0x39:
			case 0x3b:
			case 0x3d:
				DSP.v._1.in_count = 6;
				break;
			case 0x01:
			case 0x05:
			case 0x11:
			case 0x15:
			case 0x18:
			case 0x21:
			case 0x25:
			case 0x31:
			case 0x35:
			case 0x38:
				DSP.v._1.in_count = 8;
				break;
			case 0x14:
			case 0x1c:
			case 0x34:
			case 0x3c:
				DSP.v._1.in_count = 12;
				break;
			case 0x02:
			case 0x12:
			case 0x22:
			case 0x32:
				DSP.v._1.in_count = 14;
				break;
			case 0x17:
			case 0x37:
			case 0x3F:
				DSP.v._1.command = 0x1f;
				fallthrough();
			default:
				DSP.v._1.in_count = 0;
				DSP.v._1.waiting4command = true;
				DSP.v._1.first_parameter = true;
				break;
		}
	}
	else
	{
		DSP.v._1.parameters[DSP.v._1.in_index] = byte;
		DSP.v._1.first_parameter = false;
		DSP.v._1.in_index++;
	}

	if (DSP.v._1.waiting4command || (DSP.v._1.first_parameter && byte == 0x80))
	{
		DSP.v._1.waiting4command = true;
		DSP.v._1.first_parameter = false;
	}
	else if (DSP.v._1.first_parameter && (DSP.v._1.in_count || !DSP.v._1.in_index))
		return;

	if (!DSP.v._1.in_count || --DSP.v._1.in_count)
		return;

	DSP.v._1.waiting4command = true;
	DSP.v._1.out_index = 0;

	switch (DSP.v._1.command)
	{
		case 0x1f:
			DSP.v._1.out_count = 2048;
			break;
		case 0x00: /* Multiple */
			DSP.v._1.Op00Multiplicand = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op00Multiplier   = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op00Result = DSP.v._1.Op00Multiplicand * DSP.v._1.Op00Multiplier >> 15;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op00Result);
			break;
		case 0x20: /* Multiple */
			DSP.v._1.Op20Multiplicand = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op20Multiplier   = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op20Result = DSP.v._1.Op20Multiplicand * DSP.v._1.Op20Multiplier >> 15;
			DSP.v._1.Op20Result++;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op20Result);
			break;
		case 0x10:
		case 0x30: /* Inverse */
			DSP.v._1.Op10Coefficient = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op10Exponent    = Read16s(DSP.v._1.parameters + 2);
			DSP1_Inverse(DSP.v._1.Op10Coefficient, DSP.v._1.Op10Exponent, &DSP.v._1.Op10CoefficientR, &DSP.v._1.Op10ExponentR);
			DSP.v._1.out_count = 4;
			Write16s(DSP.v._1.output,     DSP.v._1.Op10CoefficientR);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op10ExponentR);
			break;
		case 0x04:
		case 0x24: /* Sin and Cos of angle */
			DSP.v._1.Op04Angle  = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op04Radius = Read16u(DSP.v._1.parameters + 2);
			DSP.v._1.Op04Sin = Sin16s(DSP.v._1.Op04Angle) * DSP.v._1.Op04Radius >> 15;
			DSP.v._1.Op04Cos = Cos16s(DSP.v._1.Op04Angle) * DSP.v._1.Op04Radius >> 15;
			DSP.v._1.out_count = 4;
			Write16s(DSP.v._1.output,     DSP.v._1.Op04Sin);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op04Cos);
			break;
		case 0x08: /* Radius */
			DSP.v._1.Op08X = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op08Y = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op08Z = Read16s(DSP.v._1.parameters + 4);
			op08Size = ShiftLeft32s(DSP.v._1.Op08X * DSP.v._1.Op08X + DSP.v._1.Op08Y * DSP.v._1.Op08Y + DSP.v._1.Op08Z * DSP.v._1.Op08Z, 1);
			DSP.v._1.Op08Ll =  op08Size        & 0xffff;
			DSP.v._1.Op08Lh = (op08Size >> 16) & 0xffff;
			DSP.v._1.out_count = 4;
			Write16s(DSP.v._1.output,     DSP.v._1.Op08Ll);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op08Lh);
			break;
		case 0x18: /* Range */
			DSP.v._1.Op18X = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op18Y = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op18Z = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op18R = Read16s(DSP.v._1.parameters + 6);
			DSP.v._1.Op18D = (DSP.v._1.Op18X * DSP.v._1.Op18X + DSP.v._1.Op18Y * DSP.v._1.Op18Y + DSP.v._1.Op18Z * DSP.v._1.Op18Z - DSP.v._1.Op18R * DSP.v._1.Op18R) >> 15;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op18D);
			break;
		case 0x38: /* Range */
			DSP.v._1.Op38X = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op38Y = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op38Z = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op38R = Read16s(DSP.v._1.parameters + 6);
			DSP.v._1.Op38D = (DSP.v._1.Op38X * DSP.v._1.Op38X + DSP.v._1.Op38Y * DSP.v._1.Op38Y + DSP.v._1.Op38Z * DSP.v._1.Op38Z - DSP.v._1.Op38R * DSP.v._1.Op38R) >> 15;
			DSP.v._1.Op38D++;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op38D);
			break;
		case 0x28: /* Distance (vector length) */
			DSP.v._1.Op28X = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op28Y = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op28Z = Read16s(DSP.v._1.parameters + 4);
			DSP1_Op28();
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op28R);
			break;
		case 0x0c:
		case 0x2c: /* Rotate (2D rotate) */
			DSP.v._1.Op0CA  = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op0CX1 = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op0CY1 = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op0CX2 = (DSP.v._1.Op0CY1 * Sin16s(DSP.v._1.Op0CA) >> 15) + (DSP.v._1.Op0CX1 * Cos16s(DSP.v._1.Op0CA) >> 15);
			DSP.v._1.Op0CY2 = (DSP.v._1.Op0CY1 * Cos16s(DSP.v._1.Op0CA) >> 15) - (DSP.v._1.Op0CX1 * Sin16s(DSP.v._1.Op0CA) >> 15);
			DSP.v._1.out_count = 4;
			Write16s(DSP.v._1.output,     DSP.v._1.Op0CX2);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op0CY2);
			break;
		case 0x1c:
		case 0x3c: /* Polar (3D rotate) */
			DSP.v._1.Op1CZ   = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op1CY   = Read16s(DSP.v._1.parameters +  2);
			DSP.v._1.Op1CX   = Read16s(DSP.v._1.parameters +  4);
			DSP.v._1.Op1CXBR = Read16s(DSP.v._1.parameters +  6);
			DSP.v._1.Op1CYBR = Read16s(DSP.v._1.parameters +  8);
			DSP.v._1.Op1CZBR = Read16s(DSP.v._1.parameters + 10);
			DSP1_Op1C();
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op1CXAR);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op1CYAR);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op1CZAR);
			break;
		case 0x02:
		case 0x12:
		case 0x22:
		case 0x32: /* Parameter (Projection) */
			DSP.v._1.Op02FX  = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op02FY  = Read16s(DSP.v._1.parameters +  2);
			DSP.v._1.Op02FZ  = Read16s(DSP.v._1.parameters +  4);
			DSP.v._1.Op02LFE = Read16s(DSP.v._1.parameters +  6);
			DSP.v._1.Op02LES = Read16s(DSP.v._1.parameters +  8);
			DSP.v._1.Op02AAS = Read16u(DSP.v._1.parameters + 10);
			DSP.v._1.Op02AZS = Read16u(DSP.v._1.parameters + 12);
			DSP1_Parameter(DSP.v._1.Op02FX, DSP.v._1.Op02FY, DSP.v._1.Op02FZ, DSP.v._1.Op02LFE, DSP.v._1.Op02LES, DSP.v._1.Op02AAS, DSP.v._1.Op02AZS, &DSP.v._1.Op02VOF, &DSP.v._1.Op02VVA, &DSP.v._1.Op02CX, &DSP.v._1.Op02CY);
			DSP.v._1.out_count = 8;
			Write16s(DSP.v._1.output,     DSP.v._1.Op02VOF);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op02VVA);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op02CX);
			Write16s(DSP.v._1.output + 6, DSP.v._1.Op02CY);
			break;
		case 0x0a:
		case 0x1a:
		case 0x2a:
		case 0x3a: /* Raster mode 7 matrix data */
			DSP.v._1.Op0AVS = Read16s(DSP.v._1.parameters);
			DSP1_Raster(DSP.v._1.Op0AVS, &DSP.v._1.Op0AA, &DSP.v._1.Op0AB, &DSP.v._1.Op0AC, &DSP.v._1.Op0AD);
			DSP.v._1.Op0AVS++;
			DSP.v._1.out_count = 8;
			Write16s(DSP.v._1.output,     DSP.v._1.Op0AA);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op0AB);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op0AC);
			Write16s(DSP.v._1.output + 6, DSP.v._1.Op0AD);
			DSP.v._1.in_index = 0;
			break;
		case 0x06:
		case 0x16:
		case 0x26:
		case 0x36: /* Project object */
			DSP.v._1.Op06X = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op06Y = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op06Z = Read16s(DSP.v._1.parameters + 4);
			DSP1_Project(DSP.v._1.Op06X, DSP.v._1.Op06Y, DSP.v._1.Op06Z, &DSP.v._1.Op06H, &DSP.v._1.Op06V, &DSP.v._1.Op06M);
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op06H);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op06V);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op06M);
			break;
		case 0x0e:
		case 0x1e:
		case 0x2e:
		case 0x3e: /* Target */
			DSP.v._1.Op0EH = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op0EV = Read16s(DSP.v._1.parameters + 2);
			DSP1_Target(DSP.v._1.Op0EH, DSP.v._1.Op0EV, &DSP.v._1.Op0EX, &DSP.v._1.Op0EY);
			DSP.v._1.out_count = 4;
			Write16s(DSP.v._1.output,     DSP.v._1.Op0EX);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op0EY);
			break;
		case 0x01:
		case 0x05:
		case 0x31:
		case 0x35: /* Set attitude matrix A */
			DSP.v._1.Op01m  = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op01Zr = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op01Yr = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op01Xr = Read16s(DSP.v._1.parameters + 6);
			DSP1_Op01();
			break;
		case 0x11:
		case 0x15: /* Set attitude matrix B */
			DSP.v._1.Op11m  = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op11Zr = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op11Yr = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op11Xr = Read16s(DSP.v._1.parameters + 6);
			DSP1_Op11();
			break;
		case 0x21:
		case 0x25: /* Set attitude matrix C */
			DSP.v._1.Op21m  = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op21Zr = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op21Yr = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op21Xr = Read16s(DSP.v._1.parameters + 6);
			DSP1_Op21();
			break;
		case 0x09:
		case 0x0d:
		case 0x39:
		case 0x3d: /* Objective matrix A */
			DSP.v._1.Op0DX = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op0DY = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op0DZ = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op0DF = (DSP.v._1.Op0DX * DSP.v._1.matrixA[0][0] >> 15) + (DSP.v._1.Op0DY * DSP.v._1.matrixA[0][1] >> 15) + (DSP.v._1.Op0DZ * DSP.v._1.matrixA[0][2] >> 15);
			DSP.v._1.Op0DL = (DSP.v._1.Op0DX * DSP.v._1.matrixA[1][0] >> 15) + (DSP.v._1.Op0DY * DSP.v._1.matrixA[1][1] >> 15) + (DSP.v._1.Op0DZ * DSP.v._1.matrixA[1][2] >> 15);
			DSP.v._1.Op0DU = (DSP.v._1.Op0DX * DSP.v._1.matrixA[2][0] >> 15) + (DSP.v._1.Op0DY * DSP.v._1.matrixA[2][1] >> 15) + (DSP.v._1.Op0DZ * DSP.v._1.matrixA[2][2] >> 15);
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op0DF);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op0DL);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op0DU);
			break;
		case 0x19:
		case 0x1d: /* Objective matrix B */
			DSP.v._1.Op1DX = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op1DY = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op1DZ = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op1DF = (DSP.v._1.Op1DX * DSP.v._1.matrixB[0][0] >> 15) + (DSP.v._1.Op1DY * DSP.v._1.matrixB[0][1] >> 15) + (DSP.v._1.Op1DZ * DSP.v._1.matrixB[0][2] >> 15);
			DSP.v._1.Op1DL = (DSP.v._1.Op1DX * DSP.v._1.matrixB[1][0] >> 15) + (DSP.v._1.Op1DY * DSP.v._1.matrixB[1][1] >> 15) + (DSP.v._1.Op1DZ * DSP.v._1.matrixB[1][2] >> 15);
			DSP.v._1.Op1DU = (DSP.v._1.Op1DX * DSP.v._1.matrixB[2][0] >> 15) + (DSP.v._1.Op1DY * DSP.v._1.matrixB[2][1] >> 15) + (DSP.v._1.Op1DZ * DSP.v._1.matrixB[2][2] >> 15);
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op1DF);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op1DL);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op1DU);
			break;
		case 0x29:
		case 0x2d: /* Objective matrix C */
			DSP.v._1.Op2DX = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op2DY = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op2DZ = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op2DF = (DSP.v._1.Op2DX * DSP.v._1.matrixC[0][0] >> 15) + (DSP.v._1.Op2DY * DSP.v._1.matrixC[0][1] >> 15) + (DSP.v._1.Op2DZ * DSP.v._1.matrixC[0][2] >> 15);
			DSP.v._1.Op2DL = (DSP.v._1.Op2DX * DSP.v._1.matrixC[1][0] >> 15) + (DSP.v._1.Op2DY * DSP.v._1.matrixC[1][1] >> 15) + (DSP.v._1.Op2DZ * DSP.v._1.matrixC[1][2] >> 15);
			DSP.v._1.Op2DU = (DSP.v._1.Op2DX * DSP.v._1.matrixC[2][0] >> 15) + (DSP.v._1.Op2DY * DSP.v._1.matrixC[2][1] >> 15) + (DSP.v._1.Op2DZ * DSP.v._1.matrixC[2][2] >> 15);
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op2DF);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op2DL);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op2DU);
			break;
		case 0x03:
		case 0x33: /* Subjective matrix A */
			DSP.v._1.Op03F = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op03L = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op03U = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op03X = (DSP.v._1.Op03F * DSP.v._1.matrixA[0][0] >> 15) + (DSP.v._1.Op03L * DSP.v._1.matrixA[1][0] >> 15) + (DSP.v._1.Op03U * DSP.v._1.matrixA[2][0] >> 15);
			DSP.v._1.Op03Y = (DSP.v._1.Op03F * DSP.v._1.matrixA[0][1] >> 15) + (DSP.v._1.Op03L * DSP.v._1.matrixA[1][1] >> 15) + (DSP.v._1.Op03U * DSP.v._1.matrixA[2][1] >> 15);
			DSP.v._1.Op03Z = (DSP.v._1.Op03F * DSP.v._1.matrixA[0][2] >> 15) + (DSP.v._1.Op03L * DSP.v._1.matrixA[1][2] >> 15) + (DSP.v._1.Op03U * DSP.v._1.matrixA[2][2] >> 15);
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op03X);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op03Y);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op03Z);
			break;
		case 0x13: /* Subjective matrix B */
			DSP.v._1.Op13F = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op13L = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op13U = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op13X = (DSP.v._1.Op13F * DSP.v._1.matrixB[0][0] >> 15) + (DSP.v._1.Op13L * DSP.v._1.matrixB[1][0] >> 15) + (DSP.v._1.Op13U * DSP.v._1.matrixB[2][0] >> 15);
			DSP.v._1.Op13Y = (DSP.v._1.Op13F * DSP.v._1.matrixB[0][1] >> 15) + (DSP.v._1.Op13L * DSP.v._1.matrixB[1][1] >> 15) + (DSP.v._1.Op13U * DSP.v._1.matrixB[2][1] >> 15);
			DSP.v._1.Op13Z = (DSP.v._1.Op13F * DSP.v._1.matrixB[0][2] >> 15) + (DSP.v._1.Op13L * DSP.v._1.matrixB[1][2] >> 15) + (DSP.v._1.Op13U * DSP.v._1.matrixB[2][2] >> 15);
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op13X);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op13Y);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op13Z);
			break;
		case 0x23: /* Subjective matrix C */
			DSP.v._1.Op23F = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op23L = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op23U = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op23X = (DSP.v._1.Op23F * DSP.v._1.matrixC[0][0] >> 15) + (DSP.v._1.Op23L * DSP.v._1.matrixC[1][0] >> 15) + (DSP.v._1.Op23U * DSP.v._1.matrixC[2][0] >> 15);
			DSP.v._1.Op23Y = (DSP.v._1.Op23F * DSP.v._1.matrixC[0][1] >> 15) + (DSP.v._1.Op23L * DSP.v._1.matrixC[1][1] >> 15) + (DSP.v._1.Op23U * DSP.v._1.matrixC[2][1] >> 15);
			DSP.v._1.Op23Z = (DSP.v._1.Op23F * DSP.v._1.matrixC[0][2] >> 15) + (DSP.v._1.Op23L * DSP.v._1.matrixC[1][2] >> 15) + (DSP.v._1.Op23U * DSP.v._1.matrixC[2][2] >> 15);
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op23X);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op23Y);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op23Z);
			break;
		case 0x0b:
		case 0x3b:
			DSP.v._1.Op0BX = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op0BY = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op0BZ = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op0BS = (DSP.v._1.Op0BX * DSP.v._1.matrixA[0][0] + DSP.v._1.Op0BY * DSP.v._1.matrixA[0][1] + DSP.v._1.Op0BZ * DSP.v._1.matrixA[0][2]) >> 15;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op0BS);
			break;
		case 0x1b:
			DSP.v._1.Op1BX = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op1BY = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op1BZ = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op1BS = (DSP.v._1.Op1BX * DSP.v._1.matrixB[0][0] + DSP.v._1.Op1BY * DSP.v._1.matrixB[0][1] + DSP.v._1.Op1BZ * DSP.v._1.matrixB[0][2]) >> 15;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op1BS);
			break;
		case 0x2b:
			DSP.v._1.Op2BX = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op2BY = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op2BZ = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op2BS = (DSP.v._1.Op2BX * DSP.v._1.matrixC[0][0] + DSP.v._1.Op2BY * DSP.v._1.matrixC[0][1] + DSP.v._1.Op2BZ * DSP.v._1.matrixC[0][2]) >> 15;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op2BS);
			break;
		case 0x14:
		case 0x34:
			DSP.v._1.Op14Zr = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op14Xr = Read16s(DSP.v._1.parameters + 2);
			DSP.v._1.Op14Yr = Read16s(DSP.v._1.parameters + 4);
			DSP.v._1.Op14U  = Read16s(DSP.v._1.parameters + 6);
			DSP.v._1.Op14F  = Read16s(DSP.v._1.parameters + 8);
			DSP.v._1.Op14L  = Read16s(DSP.v._1.parameters + 10);
			DSP1_Op14();
			DSP.v._1.out_count = 6;
			Write16s(DSP.v._1.output,     DSP.v._1.Op14Zrr);
			Write16s(DSP.v._1.output + 2, DSP.v._1.Op14Xrr);
			Write16s(DSP.v._1.output + 4, DSP.v._1.Op14Yrr);
			break;
		case 0x27:
		case 0x2F:
			DSP.v._1.Op2FUnknown = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op2FSize = 0x100;
			DSP.v._1.out_count = 2;
			Write16s(DSP.v._1.output, DSP.v._1.Op2FSize);
			break;
		case 0x07:
		case 0x0F:
			DSP.v._1.Op0FRamsize = Read16s(DSP.v._1.parameters);
			DSP.v._1.Op0FPass = 0x00;
			DSP.v._1.out_count = 2;
			Write16u(DSP.v._1.output, DSP.v._1.Op0FPass);
			break;
		default:
			break;
	}
}

uint8_t DSP1GetByte(uint16_t address)
{
	uint8_t t;

	if (address >= DSP.boundary || !DSP.v._1.out_count)
		return 0x80;

	t = (uint8_t) DSP.v._1.output[DSP.v._1.out_index];
	DSP.v._1.out_index++;

	if (--DSP.v._1.out_count)
	{
		DSP.v._1.waiting4command = true;
		return t;
	}

	if (DSP.v._1.command == 0x1a || DSP.v._1.command == 0x0a)
	{
		DSP1_Raster(DSP.v._1.Op0AVS, &DSP.v._1.Op0AA, &DSP.v._1.Op0AB, &DSP.v._1.Op0AC, &DSP.v._1.Op0AD);
		DSP.v._1.Op0AVS++;
		DSP.v._1.out_count = 8;
		DSP.v._1.out_index = 0;
		Write16s(DSP.v._1.output,     DSP.v._1.Op0AA);
		Write16s(DSP.v._1.output + 2, DSP.v._1.Op0AB);
		Write16s(DSP.v._1.output + 4, DSP.v._1.Op0AC);
		Write16s(DSP.v._1.output + 6, DSP.v._1.Op0AD);
	}

	DSP.v._1.waiting4command = true;

	if (DSP.v._1.command != 0x1f)
		return t;

	if (DSP.v._1.out_index & 1)
		return (uint8_t)  DSP1ROM[DSP.v._1.out_index >> 1];
	else
		return (uint8_t) (DSP1ROM[DSP.v._1.out_index >> 1] >> 8);
}
