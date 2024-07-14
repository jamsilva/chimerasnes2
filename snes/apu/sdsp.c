#include "new/sdsp.h"

sdsp_state_t sdsp_state;

static const uint8_t sdsp_initial_regs[] =
{0x45, 0x8B, 0x5A, 0x9A, 0xE4, 0x82, 0x1B, 0x78, 0x00, 0x00, 0xAA, 0x96, 0x89, 0x0E, 0xE0, 0x80,
 0x2A, 0x49, 0x3D, 0xBA, 0x14, 0xA0, 0xAC, 0xC5, 0x00, 0x00, 0x51, 0xBB, 0x9C, 0x4E, 0x7B, 0xFF,
 0xF4, 0xFD, 0x57, 0x32, 0x37, 0xD9, 0x42, 0x22, 0x00, 0x00, 0x5B, 0x3C, 0x9F, 0x1B, 0x87, 0x9A,
 0x6F, 0x27, 0xAF, 0x7B, 0xE5, 0x68, 0x0A, 0xD9, 0x00, 0x00, 0x9A, 0xC5, 0x9C, 0x4E, 0x7B, 0xFF,
 0xEA, 0x21, 0x78, 0x4F, 0xDD, 0xED, 0x24, 0x14, 0x00, 0x00, 0x77, 0xB1, 0xD1, 0x36, 0xC1, 0x67,
 0x52, 0x57, 0x46, 0x3D, 0x59, 0xF4, 0x87, 0xA4, 0x00, 0x00, 0x7E, 0x44, 0x9C, 0x4E, 0x7B, 0xFF,
 0x75, 0xF5, 0x06, 0x97, 0x10, 0xC3, 0x24, 0xBB, 0x00, 0x00, 0x7B, 0x7A, 0xE0, 0x60, 0x12, 0x0F,
 0xF7, 0x74, 0x1C, 0xE5, 0x39, 0x3D, 0x73, 0xC1, 0x00, 0x00, 0x7A, 0xB3, 0xFF, 0x4E, 0x7B, 0xFF};

/* Interleved gauss table (to improve cache coherency)
 * sdsp_interleaved_gauss[i] = sdsp_gauss[(i & 1) * 256 + 255 - (i >> 1 & 0xFF)] */
static const int16_t sdsp_interleaved_gauss[] =
{370, 1305, 366, 1305, 362, 1304, 358, 1304, 354, 1304, 351, 1304, 347, 1304, 343, 1303,
 339, 1303, 336, 1303, 332, 1302, 328, 1302, 325, 1301, 321, 1300, 318, 1300, 314, 1299,
 311, 1298, 307, 1297, 304, 1297, 300, 1296, 297, 1295, 293, 1294, 290, 1293, 286, 1292,
 283, 1291, 280, 1290, 276, 1288, 273, 1287, 270, 1286, 267, 1284, 263, 1283, 260, 1282,
 257, 1280, 254, 1279, 251, 1277, 248, 1275, 245, 1274, 242, 1272, 239, 1270, 236, 1269,
 233, 1267, 230, 1265, 227, 1263, 224, 1261, 221, 1259, 218, 1257, 215, 1255, 212, 1253,
 210, 1251, 207, 1248, 204, 1246, 201, 1244, 199, 1241, 196, 1239, 193, 1237, 191, 1234,
 188, 1232, 186, 1229, 183, 1227, 180, 1224, 178, 1221, 175, 1219, 173, 1216, 171, 1213,
 168, 1210, 166, 1207, 163, 1205, 161, 1202, 159, 1199, 156, 1196, 154, 1193, 152, 1190,
 150, 1186, 147, 1183, 145, 1180, 143, 1177, 141, 1174, 139, 1170, 137, 1167, 134, 1164,
 132, 1160, 130, 1157, 128, 1153, 126, 1150, 124, 1146, 122, 1143, 120, 1139, 118, 1136,
 117, 1132, 115, 1128, 113, 1125, 111, 1121, 109, 1117, 107, 1113, 106, 1109, 104, 1106,
 102, 1102, 100, 1098,  99, 1094,  97,  1090, 95, 1086,  94, 1082,  92, 1078,  90, 1074,
  89,  1070, 87, 1066,  86, 1061,  84,  1057, 83, 1053,  81, 1049,  80, 1045,  78, 1040,
  77,  1036, 76, 1032,  74, 1027,  73,  1023, 71, 1019,  70, 1014,  69, 1010,  67, 1005,
  66,  1001, 65,  997,  64,  992,  62,   988, 61,  983,  60,  978,  59,  974,  58,  969,
  56,   965, 55,  960,  54,  955,  53,   951, 52,  946,  51,  941,  50,  937,  49,  932,
  48,   927, 47,  923,  46,  918,  45,   913, 44,  908,  43,  904,  42,  899,  41,  894,
  40,   889, 39,  884,  38,  880,  37,   875, 36,  870,  36,  865,  35,  860,  34,  855,
  33,   851, 32,  846,  32,  841,  31,   836, 30,  831,  29,  826,  29,  821,  28,  816,
  27,   811, 27,  806,  26,  802,  25,   797, 24,  792,  24,  787,  23,  782,  23,  777,
  22,   772, 21,  767,  21,  762,  20,   757, 20,  752,  19,  747,  19,  742,  18,  737,
  17,   732, 17,  728,  16,  723,  16,   718, 15,  713,  15,  708,  15,  703,  14,  698,
  14,   693, 13,  688,  13,  683,  12,   678, 12,  674,  11,  669,  11,  664,  11,  659,
  10,   654, 10,  649,  10,  644,   9,   640,  9,  635,   9,  630,   8,  625,   8,  620,
   8,   615,  7,  611,   7,  606,   7,   601,  6,  596,   6,  592,   6,  587,   6,  582,
   5,   577,  5,  573,   5,  568,   5,   563,  4,  559,   4,  554,   4,  550,   4,  545,
   4,   540,  3,  536,   3,  531,   3,   527,  3,  522,   3,  517,   2,  513,   2,  508,
   2,   504,  2,  499,   2,  495,   2,   491,  2,  486,   1,  482,   1,  477,   1,  473,
   1,   469,  1,  464,   1,  460,   1,   456,  1,  451,   1,  447,   1,  443,   1,  439,
   0,   434,  0,  430,   0,  426,   0,   422,  0,  418,   0,  414,   0,  410,   0,  405,
   0,   401,  0,  397,   0,  393,   0,   389,  0,  385,   0,  381,   0,  378,   0,  374};

static const uint16_t sdsp_counter_rates[] =
{SDSP_COUNTER_RANGE + 1, 2048, 1536, 1280, 1024, 768, 640, 512,
                    384,  320,  256,  192,  160, 128,  96,  80,
                     64,   48,   40,   32,   24,  20,  16,  12,
                     10,    8,    6,    5,    4,   3,   2,   1};

static const uint16_t sdsp_counter_offsets[] =
{1,   0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 0,   0};

static inline void sdsp_write_samples(int16_t l, int16_t r)
{
	sample_t* out = sdsp_state.out;
	out[0] = l;
	out[1] = r;
	out += 2;

	if (out >= sdsp_state.out_end)
	{
		out = sdsp_state.extra;
		sdsp_state.out_end = sdsp_state.extra + EXTRA_BUFFER_SIZE;
	}

	sdsp_state.out = out;
}

void sdsp_set_output(sample_t* out, uint16_t size)
{
	if (!out)
	{
		out  = sdsp_state.extra;
		size = EXTRA_BUFFER_SIZE;
	}

	sdsp_state.out_begin = out;
	sdsp_state.out       = out;
	sdsp_state.out_end   = out + size;
}

/* Volume registers and efb are signed! Easy to forget int8_t cast.
 * Prefixes are to avoid accidental use of locals with same names. */

static inline int16_t sdsp_interpolate(const sdsp_voice_t* v)
{
	uint16_t offset;
	uint8_t  slow_gaussian;
	int32_t  out;
	const int16_t* fwd;
	const int16_t* rev;
	const int16_t* in;

	if (!v->env)
		return 0;

	/* Make pointers into gaussian based on fractional position between samples */
	in = &v->buf[(v->interp_pos >> 12) + v->buf_pos];
	slow_gaussian = (sdsp_state.regs[SDSP_R_PMON] >> 1) | sdsp_state.regs[SDSP_R_NON];
	offset = (uint16_t) (v->interp_pos >> 3) & 0x1FE;
	fwd = sdsp_interleaved_gauss + offset;
	rev = sdsp_interleaved_gauss + 510 - offset; /* mirror left half of gaussian */

	if (!(slow_gaussian & v->vbit)) /* 99%; Faster approximation when exact sample value isn't necessary for pitch mod */
	{
		return (fwd[0] * in[0] +
		        fwd[1] * in[1] +
		        rev[1] * in[2] +
		        rev[0] * in[3]) >> 11;
	}

	out  = (fwd[0] * in[0]) >> 11;
	out += (fwd[1] * in[1]) >> 11;
	out += (rev[1] * in[2]) >> 11;
	out  = (int16_t) out;
	out += (rev[0] * in[3]) >> 11;
	return Clamp16s(out);
}

/* Counters */

static inline void sdsp_run_counters(void)
{
	if (--sdsp_state.counter < 0)
		sdsp_state.counter = SDSP_COUNTER_RANGE - 1;
}

static inline uint16_t sdsp_read_counter(uint8_t rate)
{
	return (sdsp_state.counter + sdsp_counter_offsets[rate]) % sdsp_counter_rates[rate];
}

/* Envelope */

static inline void sdsp_run_envelope(sdsp_voice_t* v)
{
	uint8_t rate;
	uint8_t env_data;
	int16_t env = v->env;

	if (v->env_mode == SDSP_ENV_RELEASE) /* 60% */
	{
		env -= 0x8;

		if (env < 0)
			env = 0;

		v->env = env;
		return;
	}

	env_data = v->regs[SDSP_V_ADSR1];

	if (sdsp_state.t_adsr0 & 0x80) /* 99% ADSR */
	{
		if (v->env_mode >= SDSP_ENV_DECAY) /* 99% */
		{
			env--;
			env -= env >> 8;
			rate = env_data & 0x1F;

			if (v->env_mode == SDSP_ENV_DECAY) /* 1% */
				rate = ((sdsp_state.t_adsr0 >> 3) & 0x0E) + 0x10;
		}
		else /* SDSP_ENV_ATTACK */
		{
			rate = (sdsp_state.t_adsr0 & 0x0F) * 2 + 1;
			env += (rate < 31) ? 0x20 : 0x400;
		}
	}
	else /* GAIN */
	{
		uint8_t mode;
		env_data = v->regs[SDSP_V_GAIN];
		mode = env_data >> 5;

		if (mode < 4) /* direct */
		{
			env = env_data * 0x10;
			rate = 31;
		}
		else
		{
			rate = env_data & 0x1F;

			if (mode == 4) /* 4: linear decrease */
			{
				env -= 0x20;
			}
			else if (mode < 6) /* 5: exponential decrease */
			{
				env--;
				env -= env >> 8;
			}
			else /* 6,7: linear increase */
			{
				env += 0x20;

				if (mode > 6 && (uint16_t) v->hidden_env >= 0x600) /* 7: two-slope linear increase */
					env += 0x8 - 0x20;
			}
		}
	}

	if ((env >> 8) == (env_data >> 5) && v->env_mode == SDSP_ENV_DECAY) /* Sustain level */
		v->env_mode = SDSP_ENV_SUSTAIN;

	v->hidden_env = env;

	if ((uint16_t) env > 0x7FF) /* unsigned cast because linear decrease going negative also triggers this */
	{
		env = (env < 0 ? 0 : 0x7FF);

		if (v->env_mode == SDSP_ENV_ATTACK)
			v->env_mode = SDSP_ENV_DECAY;
	}

	if (!sdsp_read_counter(rate))
		v->env = env; /* nothing else is controlled by the counter */
}

/* BRR Decoding */

static inline void sdsp_decode_brr(sdsp_voice_t* v)
{
	const int32_t header = sdsp_state.t_brr_header;
	int32_t nybbles = (sdsp_state.t_brr_byte << 8) + sdsp_state.ram[(v->brr_addr + v->brr_offset + 1) & 0xFFFF]; /* Arrange the four input nybbles in 0xABCD order for easy decoding */
	int16_t* pos = &v->buf[v->buf_pos];
	int16_t* end;
	v->buf_pos += 4;

	if (v->buf_pos >= SDSP_BRR_BUF_SIZE) /* Write to next four samples in circular buffer */
		v->buf_pos = 0;

	for (end = pos + 4; pos < end; pos++, nybbles = ShiftLeft32s(nybbles, 4)) /* Decode four samples */
	{
		const int32_t shift = header >> 4;
		const int32_t filter = header & 0x0C;
		const int16_t p1 = pos[SDSP_BRR_BUF_SIZE - 1];
		const int16_t p2 = pos[SDSP_BRR_BUF_SIZE - 2] >> 1;
		int32_t s = ShiftRight32s(SignExtend16s(nybbles), 12); /* Extract nybble and sign-extend */
		s = ShiftRight32s(ShiftLeft32s(s, shift), 1); /* Shift sample based on header */

		if (shift >= 0xD) /* handle invalid range */
			s = ShiftLeft32s(ShiftRight32s(s, 25), 11); /* same as: s = (s < 0 ? -0x800 : 0) */

		if (filter >= 8) /* Apply IIR filter (8 is the most commonly used) */
		{
			s += p1;
			s -= p2;

			if (filter == 8) /* s += p1 * 0.953125 - p2 * 0.46875 */
			{
				s +=  p2 >> 4;
				s += (p1 * -3) >> 6;
			}
			else /* s += p1 * 0.8984375 - p2 * 0.40625 */
			{
				s += (p1 * -13) >> 7;
				s += (p2 *  3)  >> 4;
			}
		}
		else if (filter) /* s += p1 * 0.46875 */
		{
			s +=   p1  >> 1;
			s += (-p1) >> 5;
		}

		pos[SDSP_BRR_BUF_SIZE] = pos[0] = ShiftLeft16s(Clamp16s(s), 1); /* Adjust and write sample; second copy simplifies wrap-around */
	}
}

/* Misc */

static inline void sdsp_misc_27(void)
{
	sdsp_state.t_pmon = sdsp_state.regs[SDSP_R_PMON] & 0xFE; /* voice 0 doesn't support PMON */
}

static inline void sdsp_misc_28(void)
{
	sdsp_state.t_non = sdsp_state.regs[SDSP_R_NON];
	sdsp_state.t_eon = sdsp_state.regs[SDSP_R_EON];
	sdsp_state.t_dir = sdsp_state.regs[SDSP_R_DIR];
}

static inline void sdsp_misc_29(void)
{
	sdsp_state.every_other_sample = !sdsp_state.every_other_sample;

	if (sdsp_state.every_other_sample)
		sdsp_state.new_kon &= ~sdsp_state.kon; /* clears KON 63 clocks after it was last read */
}

static inline void sdsp_misc_30(void)
{
	if (sdsp_state.every_other_sample)
	{
		sdsp_state.kon = sdsp_state.new_kon;
		sdsp_state.t_koff = sdsp_state.regs[SDSP_R_KOFF];
	}

	sdsp_run_counters();

	if (!sdsp_read_counter(sdsp_state.regs[SDSP_R_FLG] & 0x1F)) /* Noise */
	{
		int32_t feedback = (sdsp_state.noise << 13) ^ (sdsp_state.noise << 14);
		sdsp_state.noise = (feedback & 0x4000) ^ (sdsp_state.noise >> 1);
	}
}

/* Voices */

static inline void sdsp_voice_v1(const sdsp_voice_t* v)
{
	sdsp_state.t_dir_addr = (sdsp_state.t_dir << 8) + (sdsp_state.t_srcn << 2);
	sdsp_state.t_srcn = v->regs[SDSP_V_SRCN];
}

static inline void sdsp_voice_v2(const sdsp_voice_t* v)
{
	const uint8_t* entry = sdsp_state.ram + sdsp_state.t_dir_addr; /* Read sample pointer (ignored if not needed) */

	if (!v->kon_delay)
		entry += 2;

	sdsp_state.t_brr_next_addr = Read16u(entry);
	sdsp_state.t_adsr0 = v->regs[SDSP_V_ADSR0];
	sdsp_state.t_pitch = v->regs[SDSP_V_PITCHL]; /* Read pitch, spread over two clocks */
}

static inline void sdsp_voice_v3a(const sdsp_voice_t* v)
{
	sdsp_state.t_pitch += (v->regs[SDSP_V_PITCHH] & 0x3F) << 8;
}

static inline void sdsp_voice_v3b(const sdsp_voice_t* v) /* Read BRR header and byte */
{
	sdsp_state.t_brr_byte = sdsp_state.ram[(v->brr_addr + v->brr_offset) & 0xFFFF];
	sdsp_state.t_brr_header = sdsp_state.ram[v->brr_addr]; /* brr_addr doesn't need masking */
}

static void sdsp_voice_v3c(sdsp_voice_t* v)
{
	int16_t output;

	if (sdsp_state.t_pmon & v->vbit) /* Pitch modulation using previous voice's output */
		sdsp_state.t_pitch += ((sdsp_state.t_output >> 5) * sdsp_state.t_pitch) >> 10;

	if (v->kon_delay)
	{
		if (v->kon_delay == 5) /* Get ready to start BRR decoding on next sample */
		{
			v->brr_addr = sdsp_state.t_brr_next_addr;
			v->brr_offset = 1;
			v->buf_pos = 0;
			sdsp_state.t_brr_header = 0; /* header is ignored on this sample */
		}

		v->env = 0; /* Envelope is never run during KON */
		v->hidden_env = 0;
		v->interp_pos = 0;

		if (--v->kon_delay & 3) /* Disable BRR decoding until last three samples */
			v->interp_pos = 0x4000;

		sdsp_state.t_pitch = 0; /* Pitch is never added during KON */
	}

	if (sdsp_state.t_non & v->vbit) /* Noise */
		output = (int16_t) (sdsp_state.noise << 1);
	else
		output = sdsp_interpolate(v); /* Gaussian interpolation */

	sdsp_state.t_output = (output * v->env) >> 11; /* Apply envelope */
	v->t_envx_out = (uint8_t) (v->env >> 4);

	if (sdsp_state.regs[SDSP_R_FLG] & 0x80 || (sdsp_state.t_brr_header & 3) == 1) /* Immediate silence due to end of sample or soft sdsp_reset */
	{
		v->env_mode = SDSP_ENV_RELEASE;
		v->env = 0;
	}

	if (sdsp_state.every_other_sample)
	{
		if (sdsp_state.t_koff & v->vbit) /* KOFF */
			v->env_mode = SDSP_ENV_RELEASE;

		if (sdsp_state.kon & v->vbit) /* KON */
		{
			v->kon_delay = 5;
			v->env_mode = SDSP_ENV_ATTACK;
		}
	}

	if (!v->kon_delay) /* Run envelope for next sample */
		sdsp_run_envelope(v);
}

static inline void sdsp_voice_output(const sdsp_voice_t* const v, uint8_t ch)
{
	int32_t amp = (sdsp_state.t_output * (int8_t) v->regs[SDSP_V_VOLL + ch]) >> 7; /* Apply left/right volume */
	sdsp_state.t_main_out[ch] = Clamp16s(sdsp_state.t_main_out[ch] + amp); /* Add to output total */

	if (sdsp_state.t_eon & v->vbit) /* Optionally add to echo total */
		sdsp_state.t_echo_out[ch] = Clamp16s(sdsp_state.t_echo_out[ch] + amp);
}

static void sdsp_voice_v4(sdsp_voice_t* v)
{
	sdsp_state.t_looped = 0;

	if (v->interp_pos >= 0x4000) /* Decode BRR */
	{
		sdsp_decode_brr(v);
		v->brr_offset += 2;

		if (v->brr_offset >= SDSP_BRR_BLOCK_SIZE) /* Start decoding next BRR block */
		{
			v->brr_addr = (v->brr_addr + SDSP_BRR_BLOCK_SIZE) & 0xFFFF;

			if (sdsp_state.t_brr_header & 1)
			{
				v->brr_addr = sdsp_state.t_brr_next_addr;
				sdsp_state.t_looped = v->vbit;
			}

			v->brr_offset = 1;
		}
	}

	v->interp_pos = (v->interp_pos & 0x3FFF) + sdsp_state.t_pitch; /* Apply pitch */

	if (v->interp_pos > 0x7FFF) /* Keep from getting too far ahead (when using pitch modulation) */
		v->interp_pos = 0x7FFF;

	sdsp_voice_output(v, 0); /* Output left */
}

static inline void sdsp_voice_v5(const sdsp_voice_t* v)
{
	uint8_t endx_buf;
	sdsp_voice_output(v, 1); /* Output right */
	endx_buf = sdsp_state.regs[SDSP_R_ENDX] | sdsp_state.t_looped; /* ENDX, OUTX, and ENVX won't update if you wrote to them 1-2 clocks earlier */

	if (v->kon_delay == 5) /* Clear bit in ENDX if KON just began */
		endx_buf &= ~v->vbit;

	sdsp_state.endx_buf = endx_buf;
}

static inline void sdsp_voice_v6(void)
{
	sdsp_state.outx_buf = (uint8_t) (sdsp_state.t_output >> 8);
}

static inline void sdsp_voice_v7(const sdsp_voice_t* v)
{
	sdsp_state.regs[SDSP_R_ENDX] = sdsp_state.endx_buf; /* Update ENDX */
	sdsp_state.envx_buf = v->t_envx_out;
}

static inline void sdsp_voice_v8(const sdsp_voice_t* v)
{
	v->regs[SDSP_V_OUTX] = sdsp_state.outx_buf; /* Update OUTX */
}

static inline void sdsp_voice_v9(const sdsp_voice_t* v)
{
	v->regs[SDSP_V_ENVX] = sdsp_state.envx_buf; /* Update ENVX */
}

static inline void sdsp_voice_v3(sdsp_voice_t* v) /* Most voices do all these in one clock, so make a handy composite */
{
	sdsp_voice_v3a(v);
	sdsp_voice_v3b(v);
	sdsp_voice_v3c(v);
}

/* Common combinations of voice steps on different voices. This greatly reduces
 * code size and allows everything to be inlined in these functions. */
static void sdsp_voice_v7_v4_v1(sdsp_voice_t* v)
{
	sdsp_voice_v7(v);
	sdsp_voice_v1(v + 3);
	sdsp_voice_v4(v + 1);
}

static void sdsp_voice_v8_v5_v2(const sdsp_voice_t* v)
{
	sdsp_voice_v8(v);
	sdsp_voice_v5(v + 1);
	sdsp_voice_v2(v + 2);
}

static void sdsp_voice_v9_v6_v3(sdsp_voice_t* v)
{
	sdsp_voice_v9(v);
	sdsp_voice_v6();
	sdsp_voice_v3(v + 2);
}

/* Echo */

static inline uint8_t* sdsp_echo_ptr(uint8_t ch) /* Current echo buffer pointer for left/right channel */
{
	return sdsp_state.echo_ram + sdsp_state.t_echo_ptr + (ch << 1);
}

static inline int16_t sdsp_calc_fir(uint8_t i, uint8_t ch) /* Calculate FIR point for left/right channel */
{
	return (sdsp_state.echo_hist_pos[i + 1][ch] * (int8_t) sdsp_state.regs[SDSP_R_FIR + i * 0x10]) >> 6;
}

static inline void sdsp_echo_read(uint8_t ch)
{
	int16_t s = Read16s(sdsp_echo_ptr(ch));
	sdsp_state.echo_hist_pos[0][ch] = sdsp_state.echo_hist_pos[8][ch] = s >> 1; /* second copy simplifies wrap-around handling */
}

static inline void sdsp_echo_22(void)
{
	int16_t l, r;

	if (++sdsp_state.echo_hist_pos >= sdsp_state.echo_hist + SDSP_ECHO_HIST_SIZE) /* History */
		sdsp_state.echo_hist_pos = sdsp_state.echo_hist;

	sdsp_state.t_echo_ptr = ((sdsp_state.t_esa << 8) + sdsp_state.echo_offset) & 0xFFFF;
	sdsp_echo_read(0);

	/* FIR (using l and r temporaries below helps compiler optimize) */
	l = sdsp_calc_fir(0, 0);
	r = sdsp_calc_fir(0, 1);
	sdsp_state.t_echo_in[0] = l;
	sdsp_state.t_echo_in[1] = r;
}

static inline void sdsp_echo_23(void)
{
	int32_t l = sdsp_calc_fir(1, 0) + sdsp_calc_fir(2, 0);
	int32_t r = sdsp_calc_fir(1, 1) + sdsp_calc_fir(2, 1);
	sdsp_state.t_echo_in[0] += l;
	sdsp_state.t_echo_in[1] += r;
	sdsp_echo_read(1);
}

static inline void sdsp_echo_24(void)
{
	int32_t l = sdsp_calc_fir(3, 0) + sdsp_calc_fir(4, 0) + sdsp_calc_fir(5, 0);
	int32_t r = sdsp_calc_fir(3, 1) + sdsp_calc_fir(4, 1) + sdsp_calc_fir(5, 1);
	sdsp_state.t_echo_in[0] += l;
	sdsp_state.t_echo_in[1] += r;
}

static inline void sdsp_echo_25(void)
{
	int32_t l = (int16_t) (sdsp_state.t_echo_in[0] + sdsp_calc_fir(6, 0));
	int32_t r = (int16_t) (sdsp_state.t_echo_in[1] + sdsp_calc_fir(6, 1));
	l += (int16_t) sdsp_calc_fir(7, 0);
	r += (int16_t) sdsp_calc_fir(7, 1);
	sdsp_state.t_echo_in[0] = Clamp16s(l);
	sdsp_state.t_echo_in[1] = Clamp16s(r);
}

static inline int16_t sdsp_echo_output(uint8_t ch)
{
	return Clamp16s(((sdsp_state.t_main_out[ch] * (int8_t) sdsp_state.regs[SDSP_R_MVOLL + ch * 0x10]) >> 7) +
	      (int16_t) ((sdsp_state.t_echo_in[ch]  * (int8_t) sdsp_state.regs[SDSP_R_EVOLL + ch * 0x10]) >> 7));
}

static inline void sdsp_echo_26(void)
{
	int32_t l, r;
	sdsp_state.t_main_out[0] = sdsp_echo_output(0); /* Left output volumes (save sample for next clock so we can output both together) */

	/* Echo feedback */
	l = sdsp_state.t_echo_out[0] + (int16_t) ((sdsp_state.t_echo_in[0] * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 7);
	r = sdsp_state.t_echo_out[1] + (int16_t) ((sdsp_state.t_echo_in[1] * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 7);
	sdsp_state.t_echo_out[0] = Clamp16s(l);
	sdsp_state.t_echo_out[1] = Clamp16s(r);
}

static inline void sdsp_echo_27(void)
{
	int16_t l, r; /* Output */

	/* TODO: global muting isn't this simple (turns DAC on and off
	 * or something, causing small ~37-sample pulse when first muted) */
	if (sdsp_state.regs[SDSP_R_FLG] & 0x40)
	{
		l = 0;
		r = 0;
	}
	else
	{
		l = sdsp_state.t_main_out[0];
		r = sdsp_echo_output(1);
	}

	sdsp_state.t_main_out[0] = 0;
	sdsp_state.t_main_out[1] = 0;
	sdsp_write_samples(l, r); /* Output sample to DAC */
}

static inline void sdsp_echo_28(void)
{
	sdsp_state.t_echo_enabled = sdsp_state.regs[SDSP_R_FLG];
}

static inline void sdsp_echo_write(uint8_t ch)
{
	if (!(sdsp_state.t_echo_enabled & 0x20))
		Write16u(sdsp_echo_ptr(ch), sdsp_state.t_echo_out[ch]);

	sdsp_state.t_echo_out[ch] = 0;
}

static inline void sdsp_echo_29(void)
{
	sdsp_state.t_esa = sdsp_state.regs[SDSP_R_ESA];

	if (!sdsp_state.echo_offset)
		sdsp_state.echo_length = (sdsp_state.regs[SDSP_R_EDL] & 0x0F) * 0x800;

	sdsp_state.echo_offset += 4;

	if (sdsp_state.echo_offset >= sdsp_state.echo_length)
		sdsp_state.echo_offset = 0;

	sdsp_echo_write(0); /* Write left echo */
	sdsp_state.t_echo_enabled = sdsp_state.regs[SDSP_R_FLG];
}

static inline void sdsp_echo_30(void)
{
	sdsp_echo_write(1); /* Write right echo */
}

/* Timing */

void sdsp_run(int16_t clock_count)
{
	uint8_t phase = sdsp_state.phase;
	sdsp_state.phase = (phase + clock_count) & 31;

	while (clock_count > 0)
	{
		switch (phase)
		{
			case 0:
				sdsp_voice_v5(sdsp_state.voices);
				sdsp_voice_v2(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 1:
				sdsp_voice_v6();
				sdsp_voice_v3(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 2:
				sdsp_voice_v7_v4_v1(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 3:
				sdsp_voice_v8_v5_v2(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 4:
				sdsp_voice_v9_v6_v3(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 5:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 6:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 7:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 8:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough;
			case 9:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough;
			case 10:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough;
			case 11:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough;
			case 12:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough;
			case 13:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough;
			case 14:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough;
			case 15:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough;
			case 16:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough;
			case 17:
				sdsp_voice_v1(sdsp_state.voices);
				sdsp_voice_v7(sdsp_state.voices + 5);
				sdsp_voice_v4(sdsp_state.voices + 6);

				if (!--clock_count)
					break;

				fallthrough;
			case 18:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 5);

				if (!--clock_count)
					break;

				fallthrough;
			case 19:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 5);

				if (!--clock_count)
					break;

				fallthrough;
			case 20:
				sdsp_voice_v1(sdsp_state.voices + 1);
				sdsp_voice_v7(sdsp_state.voices + 6);
				sdsp_voice_v4(sdsp_state.voices + 7);

				if (!--clock_count)
					break;

				fallthrough;
			case 21:
				sdsp_voice_v8(sdsp_state.voices + 6);
				sdsp_voice_v5(sdsp_state.voices + 7);
				sdsp_voice_v2(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 22:
				sdsp_voice_v3a(sdsp_state.voices);
				sdsp_voice_v9(sdsp_state.voices + 6);
				sdsp_voice_v6();
				sdsp_echo_22();

				if (!--clock_count)
					break;

				fallthrough;
			case 23:
				sdsp_voice_v7(sdsp_state.voices + 7);
				sdsp_echo_23();

				if (!--clock_count)
					break;

				fallthrough;
			case 24:
				sdsp_voice_v8(sdsp_state.voices + 7);
				sdsp_echo_24();

				if (!--clock_count)
					break;

				fallthrough;
			case 25:
				sdsp_voice_v3b(sdsp_state.voices);
				sdsp_voice_v9(sdsp_state.voices + 7);
				sdsp_echo_25();

				if (!--clock_count)
					break;

				fallthrough;
			case 26:
				sdsp_echo_26();

				if (!--clock_count)
					break;

				fallthrough;
			case 27:
				sdsp_misc_27();
				sdsp_echo_27();

				if (!--clock_count)
					break;

				fallthrough;
			case 28:
				sdsp_misc_28();
				sdsp_echo_28();

				if (!--clock_count)
					break;

				fallthrough;
			case 29:
				sdsp_misc_29();
				sdsp_echo_29();

				if (!--clock_count)
					break;

				fallthrough;
			case 30:
				sdsp_misc_30();
				sdsp_voice_v3c(sdsp_state.voices);
				sdsp_echo_30();

				if (!--clock_count)
					break;

				fallthrough;
			case 31:
				sdsp_voice_v4(sdsp_state.voices);
				sdsp_voice_v1(sdsp_state.voices + 2);
				--clock_count; /* Checked by the while condition */
		}
	}
}

/* Setup */

void sdsp_init(uint8_t* ram64k)
{
	sdsp_state.ram = ram64k;
	sdsp_set_output(NULL, 0);
	sdsp_reset();
	sdsp_enable_echo_ram_separation(false);
}

void sdsp_soft_reset_common(void)
{
	sdsp_state.noise = 0x4000;
	sdsp_state.echo_hist_pos = sdsp_state.echo_hist;
	sdsp_state.every_other_sample = 1;
	sdsp_state.echo_offset = 0;
	sdsp_state.phase = 0;
	sdsp_state.counter = 0;
}

void sdsp_load(void)
{
	int32_t i;
	memcpy(sdsp_state.regs, sdsp_initial_regs, SDSP_REGISTER_COUNT);

	for (i = SDSP_VOICE_COUNT; --i >= 0;) /* Internal state */
	{
		sdsp_voice_t* v = sdsp_state.voices + i;
		v->brr_offset = 1;
		v->vbit = BIT_AT(i);
		v->regs = sdsp_state.regs + i * 0x10;
	}

	sdsp_state.new_kon = sdsp_state.regs[SDSP_R_KON];
	sdsp_state.t_dir = sdsp_state.regs[SDSP_R_DIR];
	sdsp_state.t_esa = sdsp_state.regs[SDSP_R_ESA];
	sdsp_soft_reset_common();
}
