static inline int32_t sdsp_accurate_interpolate(const sdsp_voice_t* v)
{
	int32_t offset, slow_gaussian, out;
	const int16_t* fwd;
	const int16_t* rev;
	const int16_t* in;

	/* Make pointers into gaussian based on fractional position between samples */
	in = &v->buf[(v->interp_pos >> 12) + v->accurate.buf_pos];
	slow_gaussian = (sdsp_state.regs[SDSP_R_PMON] >> 1) | sdsp_state.regs[SDSP_R_NON];
	offset = (uint32_t) (v->interp_pos >> 3) & 0x1fe;
	fwd = sdsp_interleaved_gauss + offset;
	rev = sdsp_interleaved_gauss + 510 - offset; /* mirror left half of gaussian */

	if (likely(!(slow_gaussian & v->accurate.vbit))) /* 99%; Faster approximation when exact sample value isn't necessary for pitch mod */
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

static inline void sdsp_accurate_run_counters(void)
{
	if (--sdsp_state.accurate.counter < 0)
		sdsp_state.accurate.counter = SDSP_COUNTER_RANGE - 1;
}

static inline uint16_t sdsp_accurate_read_counter(uint8_t rate)
{
	static const uint16_t sdsp_accurate_counter_rates[] =
	{SDSP_COUNTER_RANGE + 1, 2048, 1536, 1280, 1024, 768, 640, 512,
	                    384,  320,  256,  192,  160, 128,  96,  80,
	                     64,   48,   40,   32,   24,  20,  16,  12,
	                     10,    8,    6,    5,    4,   3,   2,   1};


	static const uint16_t sdsp_accurate_counter_offsets[] =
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

	static const uint32_t sdsp_accurate_counter_muls[] =
	{0x0002221eu, 0x00200001u, 0x002aaaabu, 0x00333334u, 0x00400001u, 0x00555556u, 0x00666667u, 0x00800001u,
	 0x00AAAAAbu, 0x00cccccdu, 0x01000001u, 0x01555556u, 0x0199999au, 0x02000001u, 0x02aaaaabu, 0x03333334u,
	 0x04000001u, 0x05555556u, 0x06666667u, 0x08000001u, 0x0aaaaaabu, 0x0ccccccdu, 0x10000001u, 0x15555556u,
	 0x1999999au, 0x20000001u, 0x2aaaaaabu, 0x33333334u, 0x40000001u, 0x55555556u, 0x80000001u, 0x00000000u};

	if (rate == 31)
		return 0;

	uint32_t value = sdsp_state.accurate.counter + sdsp_accurate_counter_offsets[rate];
	uint32_t divisor = sdsp_accurate_counter_rates[rate];
	uint32_t quotient = (uint32_t) (((uint64_t) value * sdsp_accurate_counter_muls[rate]) >> 32);
	return (uint16_t) (value - quotient * divisor);
}

/* Envelope */

static inline void sdsp_accurate_run_envelope(sdsp_voice_t* v)
{
	uint8_t rate;
	uint8_t env_data;
	int16_t env = v->env;

	if (v->env_mode == SDSP_ENV_RELEASE) /* 60% */
	{
		if (env > 0)
		{
			env -= 0x8;
			v->env = (env < 0) ? 0 : env;
		}

		return;
	}

	env_data = v->accurate_regs[SDSP_V_ADSR1];

	if (likely(sdsp_state.accurate.t_adsr0 & 0x80)) /* 99% ADSR */
	{
		if (likely(v->env_mode >= SDSP_ENV_DECAY)) /* 99% */
		{
			env--;
			env -= env >> 8;
			rate = env_data & 0x1f;

			if (unlikely(v->env_mode == SDSP_ENV_DECAY)) /* 1% */
				rate = ((sdsp_state.accurate.t_adsr0 >> 3) & 0x0e) + 0x10;
		}
		else /* SDSP_ENV_ATTACK */
		{
			rate = (sdsp_state.accurate.t_adsr0 & 0x0f) * 2 + 1;
			env += (rate < 31) ? 0x20 : 0x400;
		}
	}
	else /* GAIN */
	{
		uint8_t mode;
		env_data = v->accurate_regs[SDSP_V_GAIN];
		mode = env_data >> 5;

		if (mode < 4) /* direct */
		{
			env = env_data * 0x10;
			rate = 31;
		}
		else
		{
			rate = env_data & 0x1f;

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

	if ((uint16_t) env > 0x7ff) /* unsigned cast because linear decrease going negative also triggers this */
	{
		env = (env < 0 ? 0 : 0x7ff);

		if (v->env_mode == SDSP_ENV_ATTACK)
			v->env_mode = SDSP_ENV_DECAY;
	}

	if (!sdsp_accurate_read_counter(rate))
		v->env = env; /* nothing else is controlled by the counter */
}

/* BRR Decoding */

static inline void sdsp_accurate_decode_brr(sdsp_voice_t* v)
{
	const int32_t header = sdsp_state.accurate.t_brr_header;
	const int32_t shift = header >> 4;
	const int32_t filter = header & 0x0c;
	const bool invalid_shift = (shift >= 0xd);
	const int16_t* end;
	int32_t nybbles = (sdsp_state.accurate.t_brr_byte << 8) + sdsp_state.ram[(v->brr_addr + v->brr_offset + 1) & 0xffff]; /* Arrange the four input nybbles in 0xABCD order for easy decoding */
	int16_t* pos = &v->buf[v->accurate.buf_pos];
	v->accurate.buf_pos += 4;

	if (v->accurate.buf_pos >= SDSP_BRR_BUF_SIZE) /* Write to next four samples in circular buffer */
		v->accurate.buf_pos = 0;

	for (end = pos + 4; pos < end; pos++, nybbles = ShiftLeft32s(nybbles, 4)) /* Decode four samples */
	{
		const int16_t p1 = pos[SDSP_BRR_BUF_SIZE - 1];
		const int16_t p2 = pos[SDSP_BRR_BUF_SIZE - 2] >> 1;
		int32_t s = ShiftRight32s(SignExtend16s(nybbles), 12); /* Extract nybble and sign-extend */
		s = ShiftRight32s(ShiftLeft32s(s, shift), 1); /* Shift sample based on header */

		if (unlikely(invalid_shift)) /* handle invalid range */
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

static inline void sdsp_accurate_misc_27(void)
{
	sdsp_state.accurate.t_pmon = sdsp_state.regs[SDSP_R_PMON] & 0xfe; /* voice 0 doesn't support PMON */
}

static inline void sdsp_accurate_misc_28(void)
{
	sdsp_state.accurate.t_non = sdsp_state.regs[SDSP_R_NON];
	sdsp_state.accurate.t_eon = sdsp_state.regs[SDSP_R_EON];
	sdsp_state.accurate.t_dir = sdsp_state.regs[SDSP_R_DIR];
}

static inline void sdsp_accurate_misc_29(bool* every_other_sample)
{
	bool next = !(*every_other_sample);

	if (next)
		sdsp_state.new_kon &= ~sdsp_state.kon; /* clears KON 63 clocks after it was last read */

	*every_other_sample = next;
}

static inline void sdsp_accurate_misc_30(bool every_other_sample)
{
	if (every_other_sample)
	{
		sdsp_state.kon = sdsp_state.new_kon;
		sdsp_state.t_koff = sdsp_state.regs[SDSP_R_KOFF];
	}

	sdsp_accurate_run_counters();

	if (!sdsp_accurate_read_counter(sdsp_state.regs[SDSP_R_FLG] & 0x1f)) /* Noise */
	{
		int32_t feedback = (sdsp_state.noise << 13) ^ (sdsp_state.noise << 14);
		sdsp_state.noise = (feedback & 0x4000) ^ (sdsp_state.noise >> 1);
	}
}

/* Voices */

static inline void sdsp_accurate_voice_v1(const sdsp_voice_t* v)
{
	sdsp_state.accurate.t_dir_addr = (sdsp_state.accurate.t_dir << 8) + (sdsp_state.accurate.t_srcn << 2);
	sdsp_state.accurate.t_srcn = v->accurate_regs[SDSP_V_SRCN];
}

static inline void sdsp_accurate_voice_v2(const sdsp_voice_t* v)
{
	const uint8_t* entry = sdsp_state.ram + sdsp_state.accurate.t_dir_addr; /* Read sample pointer (ignored if not needed) */

	if (!v->kon_delay)
		entry += 2;

	sdsp_state.accurate.t_brr_next_addr = Read16u(entry);
	sdsp_state.accurate.t_adsr0 = v->accurate_regs[SDSP_V_ADSR0];
	sdsp_state.accurate.t_pitch = v->accurate_regs[SDSP_V_PITCHL]; /* Read pitch, spread over two clocks */
}

static inline void sdsp_accurate_voice_v3a(const sdsp_voice_t* v)
{
	sdsp_state.accurate.t_pitch += (v->accurate_regs[SDSP_V_PITCHH] & 0x3f) << 8;
}

static inline void sdsp_accurate_voice_v3b(const sdsp_voice_t* v) /* Read BRR header and byte */
{
	sdsp_state.accurate.t_brr_byte = sdsp_state.ram[(v->brr_addr + v->brr_offset) & 0xffff];
	sdsp_state.accurate.t_brr_header = sdsp_state.ram[v->brr_addr]; /* brr_addr doesn't need masking */
}

static noinline void sdsp_accurate_voice_v3c(sdsp_voice_t* v, bool every_other_sample)
{
	if (sdsp_state.accurate.t_pmon & v->accurate.vbit) /* Pitch modulation using previous voice's output */
		sdsp_state.accurate.t_pitch += ((sdsp_state.accurate.t_output >> 5) * sdsp_state.accurate.t_pitch) >> 10;

	if (v->kon_delay)
	{
		if (v->kon_delay == 5) /* Get ready to start BRR decoding on next sample */
		{
			v->brr_addr = sdsp_state.accurate.t_brr_next_addr;
			v->brr_offset = 1;
			v->accurate.buf_pos = 0;
			sdsp_state.accurate.t_brr_header = 0; /* header is ignored on this sample */
		}

		v->env = 0; /* Envelope is never run during KON */
		v->hidden_env = 0;
		v->interp_pos = 0;

		if (--v->kon_delay & 3) /* Disable BRR decoding until last three samples */
			v->interp_pos = 0x4000;

		sdsp_state.accurate.t_pitch = 0; /* Pitch is never added during KON */
	}

	int32_t sample = (sdsp_state.accurate.t_non & v->accurate.vbit)
		? (int16_t) (sdsp_state.noise << 1)
		: sdsp_accurate_interpolate(v);
	sdsp_state.accurate.t_output = (sample * v->env) >> 11;

	v->accurate.t_envx_out = (uint8_t) (v->env >> 4);

	if (sdsp_state.regs[SDSP_R_FLG] & 0x80 || (sdsp_state.accurate.t_brr_header & 3) == 1) /* Immediate silence due to end of sample or soft sdsp_reset */
	{
		v->env_mode = SDSP_ENV_RELEASE;
		v->env = 0;
	}

	uint8_t kon_mask = (uint8_t) (-(int8_t) every_other_sample);

	if (unlikely((sdsp_state.t_koff & kon_mask) & v->accurate.vbit)) /* KOFF */
		v->env_mode = SDSP_ENV_RELEASE;

	if (unlikely((sdsp_state.kon & kon_mask) & v->accurate.vbit)) /* KON */
	{
		v->kon_delay = 5;
		v->env_mode = SDSP_ENV_ATTACK;
	}

	if (!v->kon_delay) /* Run envelope for next sample */
		sdsp_accurate_run_envelope(v);
}

static inline void sdsp_accurate_voice_output(const sdsp_voice_t* const v, uint8_t ch)
{
	int32_t amp = (sdsp_state.accurate.t_output * (int8_t) v->accurate_regs[SDSP_V_VOLL + ch]) >> 7; /* Apply left/right volume */
	sdsp_state.accurate.t_main_out[ch] = Clamp16s(sdsp_state.accurate.t_main_out[ch] + amp); /* Add to output total */

	if (sdsp_state.accurate.t_eon & v->accurate.vbit) /* Optionally add to echo total */
		sdsp_state.accurate.t_echo_out[ch] = Clamp16s(sdsp_state.accurate.t_echo_out[ch] + amp);
}

static noinline void sdsp_accurate_voice_v4(sdsp_voice_t* v)
{
	sdsp_state.accurate.t_looped = 0;

	if (v->interp_pos >= 0x4000) /* Decode BRR */
	{
		sdsp_accurate_decode_brr(v);
		v->brr_offset += 2;

		if (v->brr_offset >= SDSP_BRR_BLOCK_SIZE) /* Start decoding next BRR block */
		{
			v->brr_addr = (v->brr_addr + SDSP_BRR_BLOCK_SIZE) & 0xffff;

			if (sdsp_state.accurate.t_brr_header & 1)
			{
				v->brr_addr = sdsp_state.accurate.t_brr_next_addr;
				sdsp_state.accurate.t_looped = v->accurate.vbit;
			}

			v->brr_offset = 1;
		}
	}

	v->interp_pos = (v->interp_pos & 0x3fff) + sdsp_state.accurate.t_pitch; /* Apply pitch */

	if (v->interp_pos > 0x7fff) /* Keep from getting too far ahead (when using pitch modulation) */
		v->interp_pos = 0x7fff;

	sdsp_accurate_voice_output(v, 0); /* Output left */
}

static inline void sdsp_accurate_voice_v5(const sdsp_voice_t* v)
{
	uint8_t endx_buf;
	sdsp_accurate_voice_output(v, 1); /* Output right */
	endx_buf = sdsp_state.regs[SDSP_R_ENDX] | sdsp_state.accurate.t_looped; /* ENDX, OUTX, and ENVX won't update if you wrote to them 1-2 clocks earlier */

	if (v->kon_delay == 5) /* Clear bit in ENDX if KON just began */
		endx_buf &= ~v->accurate.vbit;

	sdsp_state.accurate.endx_buf = endx_buf;
}

static inline void sdsp_accurate_voice_v6(void)
{
	sdsp_state.accurate.outx_buf = (uint8_t) (sdsp_state.accurate.t_output >> 8);
}

static inline void sdsp_accurate_voice_v7(const sdsp_voice_t* v)
{
	sdsp_state.regs[SDSP_R_ENDX] = sdsp_state.accurate.endx_buf; /* Update ENDX */
	sdsp_state.accurate.envx_buf = v->accurate.t_envx_out;
}

static inline void sdsp_accurate_voice_v8(const sdsp_voice_t* v)
{
	v->accurate_regs[SDSP_V_OUTX] = sdsp_state.accurate.outx_buf; /* Update OUTX */
}

static inline void sdsp_accurate_voice_v9(const sdsp_voice_t* v)
{
	v->accurate_regs[SDSP_V_ENVX] = sdsp_state.accurate.envx_buf; /* Update ENVX */
}

static inline void sdsp_accurate_voice_v3(sdsp_voice_t* v, bool every_other_sample) /* Most voices do all these in one clock, so make a handy composite */
{
	sdsp_accurate_voice_v3a(v);
	sdsp_accurate_voice_v3b(v);
	sdsp_accurate_voice_v3c(v, every_other_sample);
}

/* Common combinations of voice steps on different voices. This greatly reduces
 * code size and allows everything to be inlined in these functions. */
static noinline void sdsp_accurate_voice_v7_v4_v1(sdsp_voice_t* v)
{
	sdsp_accurate_voice_v7(v);
	sdsp_accurate_voice_v1(v + 3);
	sdsp_accurate_voice_v4(v + 1);
}

static noinline void sdsp_accurate_voice_v8_v5_v2(const sdsp_voice_t* v)
{
	sdsp_accurate_voice_v8(v);
	sdsp_accurate_voice_v5(v + 1);
	sdsp_accurate_voice_v2(v + 2);
}

static noinline void sdsp_accurate_voice_v9_v6_v3(sdsp_voice_t* v, bool every_other_sample)
{
	sdsp_accurate_voice_v9(v);
	sdsp_accurate_voice_v6();
	sdsp_accurate_voice_v3(v + 2, every_other_sample);
}

/* Echo */

static inline uint8_t* sdsp_accurate_echo_ptr(uint8_t ch) /* Current echo buffer pointer for left/right channel */
{
	return sdsp_state.echo_ram + sdsp_state.accurate.t_echo_ptr + (ch << 1);
}

static inline int16_t sdsp_accurate_calc_fir(uint8_t i, uint8_t ch) /* Calculate FIR point for left/right channel */
{
	return (sdsp_state.echo_hist_pos[i + 1][ch] * (int8_t) sdsp_state.regs[SDSP_R_FIR + i * 0x10]) >> 6;
}

static inline void sdsp_accurate_echo_read(uint8_t ch)
{
	int16_t s = Read16s(sdsp_accurate_echo_ptr(ch));
	sdsp_state.echo_hist_pos[0][ch] = sdsp_state.echo_hist_pos[8][ch] = s >> 1; /* second copy simplifies wrap-around handling */
}

static inline void sdsp_accurate_echo_22(void)
{
	int16_t l, r;

	if (++sdsp_state.echo_hist_pos >= sdsp_state.echo_hist + SDSP_ECHO_HIST_SIZE) /* History */
		sdsp_state.echo_hist_pos = sdsp_state.echo_hist;

	sdsp_state.accurate.t_echo_ptr = ((sdsp_state.accurate.t_esa << 8) + sdsp_state.echo_offset) & 0xffff;
	sdsp_accurate_echo_read(0);

	/* FIR (using l and r temporaries below helps compiler optimize) */
	l = sdsp_accurate_calc_fir(0, 0);
	r = sdsp_accurate_calc_fir(0, 1);
	sdsp_state.accurate.t_echo_in[0] = l;
	sdsp_state.accurate.t_echo_in[1] = r;
}

static inline void sdsp_accurate_echo_23(void)
{
	int32_t l = sdsp_accurate_calc_fir(1, 0) + sdsp_accurate_calc_fir(2, 0);
	int32_t r = sdsp_accurate_calc_fir(1, 1) + sdsp_accurate_calc_fir(2, 1);
	sdsp_state.accurate.t_echo_in[0] += l;
	sdsp_state.accurate.t_echo_in[1] += r;
	sdsp_accurate_echo_read(1);
}

static inline void sdsp_accurate_echo_24(void)
{
	int32_t l = sdsp_accurate_calc_fir(3, 0) + sdsp_accurate_calc_fir(4, 0) + sdsp_accurate_calc_fir(5, 0);
	int32_t r = sdsp_accurate_calc_fir(3, 1) + sdsp_accurate_calc_fir(4, 1) + sdsp_accurate_calc_fir(5, 1);
	sdsp_state.accurate.t_echo_in[0] += l;
	sdsp_state.accurate.t_echo_in[1] += r;
}

static inline void sdsp_accurate_echo_25(void)
{
	int32_t l = (int16_t) (sdsp_state.accurate.t_echo_in[0] + sdsp_accurate_calc_fir(6, 0));
	int32_t r = (int16_t) (sdsp_state.accurate.t_echo_in[1] + sdsp_accurate_calc_fir(6, 1));
	l += (int16_t) sdsp_accurate_calc_fir(7, 0);
	r += (int16_t) sdsp_accurate_calc_fir(7, 1);
	sdsp_state.accurate.t_echo_in[0] = Clamp16s(l);
	sdsp_state.accurate.t_echo_in[1] = Clamp16s(r);
}

static inline int16_t sdsp_accurate_echo_output(uint8_t ch)
{
	return Clamp16s(((sdsp_state.accurate.t_main_out[ch] * (int8_t) sdsp_state.regs[SDSP_R_MVOLL + ch * 0x10]) >> 7) +
	      (int16_t) ((sdsp_state.accurate.t_echo_in[ch]  * (int8_t) sdsp_state.regs[SDSP_R_EVOLL + ch * 0x10]) >> 7));
}

static inline void sdsp_accurate_echo_26(void)
{
	int32_t l, r;
	sdsp_state.accurate.t_main_out[0] = sdsp_accurate_echo_output(0); /* Left output volumes (save sample for next clock so we can output both together) */

	/* Echo feedback */
	l = sdsp_state.accurate.t_echo_out[0] + (int16_t) ((sdsp_state.accurate.t_echo_in[0] * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 7);
	r = sdsp_state.accurate.t_echo_out[1] + (int16_t) ((sdsp_state.accurate.t_echo_in[1] * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 7);
	sdsp_state.accurate.t_echo_out[0] = Clamp16s(l);
	sdsp_state.accurate.t_echo_out[1] = Clamp16s(r);
}

static inline void sdsp_accurate_echo_27(void)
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
		l = sdsp_state.accurate.t_main_out[0];
		r = sdsp_accurate_echo_output(1);
	}

	sdsp_state.accurate.t_main_out[0] = 0;
	sdsp_state.accurate.t_main_out[1] = 0;
	sdsp_write_samples(l, r); /* Output sample to DAC */
}

static inline void sdsp_accurate_echo_28(void)
{
	sdsp_state.accurate.t_echo_enabled = sdsp_state.regs[SDSP_R_FLG];
}

static inline void sdsp_accurate_echo_write(uint8_t ch)
{
	if (!(sdsp_state.accurate.t_echo_enabled & 0x20))
		Write16u(sdsp_accurate_echo_ptr(ch), sdsp_state.accurate.t_echo_out[ch]);

	sdsp_state.accurate.t_echo_out[ch] = 0;
}

static inline void sdsp_accurate_echo_29(void)
{
	sdsp_state.accurate.t_esa = sdsp_state.regs[SDSP_R_ESA];

	if (!sdsp_state.echo_offset)
		sdsp_state.echo_length = (sdsp_state.regs[SDSP_R_EDL] & 0x0f) * 0x800;

	sdsp_state.echo_offset += 4;

	if (sdsp_state.echo_offset >= sdsp_state.echo_length)
		sdsp_state.echo_offset = 0;

	sdsp_accurate_echo_write(0); /* Write left echo */
	sdsp_state.accurate.t_echo_enabled = sdsp_state.regs[SDSP_R_FLG];
}

static inline void sdsp_accurate_echo_30(void)
{
	sdsp_accurate_echo_write(1); /* Write right echo */
}

/* Timing */

void sdsp_accurate_run(int16_t clock_count)
{
	uint8_t phase = sdsp_state.phase;
	bool every_other_sample = sdsp_state.every_other_sample;
	sdsp_state.phase = (phase + clock_count) & 31;

	while (clock_count > 0)
	{
		switch (phase)
		{
			case 0:
				sdsp_accurate_voice_v5(sdsp_state.voices);
				sdsp_accurate_voice_v2(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough();
			case 1:
				sdsp_accurate_voice_v6();
				sdsp_accurate_voice_v3(sdsp_state.voices + 1, every_other_sample);

				if (!--clock_count)
					break;

				fallthrough();
			case 2:
				sdsp_accurate_voice_v7_v4_v1(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough();
			case 3:
				sdsp_accurate_voice_v8_v5_v2(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough();
			case 4:
				sdsp_accurate_voice_v9_v6_v3(sdsp_state.voices, every_other_sample);

				if (!--clock_count)
					break;

				fallthrough();
			case 5:
				sdsp_accurate_voice_v7_v4_v1(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough();
			case 6:
				sdsp_accurate_voice_v8_v5_v2(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough();
			case 7:
				sdsp_accurate_voice_v9_v6_v3(sdsp_state.voices + 1, every_other_sample);

				if (!--clock_count)
					break;

				fallthrough();
			case 8:
				sdsp_accurate_voice_v7_v4_v1(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough();
			case 9:
				sdsp_accurate_voice_v8_v5_v2(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough();
			case 10:
				sdsp_accurate_voice_v9_v6_v3(sdsp_state.voices + 2, every_other_sample);

				if (!--clock_count)
					break;

				fallthrough();
			case 11:
				sdsp_accurate_voice_v7_v4_v1(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough();
			case 12:
				sdsp_accurate_voice_v8_v5_v2(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough();
			case 13:
				sdsp_accurate_voice_v9_v6_v3(sdsp_state.voices + 3, every_other_sample);

				if (!--clock_count)
					break;

				fallthrough();
			case 14:
				sdsp_accurate_voice_v7_v4_v1(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough();
			case 15:
				sdsp_accurate_voice_v8_v5_v2(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough();
			case 16:
				sdsp_accurate_voice_v9_v6_v3(sdsp_state.voices + 4, every_other_sample);

				if (!--clock_count)
					break;

				fallthrough();
			case 17:
				sdsp_accurate_voice_v1(sdsp_state.voices);
				sdsp_accurate_voice_v7(sdsp_state.voices + 5);
				sdsp_accurate_voice_v4(sdsp_state.voices + 6);

				if (!--clock_count)
					break;

				fallthrough();
			case 18:
				sdsp_accurate_voice_v8_v5_v2(sdsp_state.voices + 5);

				if (!--clock_count)
					break;

				fallthrough();
			case 19:
				sdsp_accurate_voice_v9_v6_v3(sdsp_state.voices + 5, every_other_sample);

				if (!--clock_count)
					break;

				fallthrough();
			case 20:
				sdsp_accurate_voice_v1(sdsp_state.voices + 1);
				sdsp_accurate_voice_v7(sdsp_state.voices + 6);
				sdsp_accurate_voice_v4(sdsp_state.voices + 7);

				if (!--clock_count)
					break;

				fallthrough();
			case 21:
				sdsp_accurate_voice_v8(sdsp_state.voices + 6);
				sdsp_accurate_voice_v5(sdsp_state.voices + 7);
				sdsp_accurate_voice_v2(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough();
			case 22:
				sdsp_accurate_voice_v3a(sdsp_state.voices);
				sdsp_accurate_voice_v9(sdsp_state.voices + 6);
				sdsp_accurate_voice_v6();
				sdsp_accurate_echo_22();

				if (!--clock_count)
					break;

				fallthrough();
			case 23:
				sdsp_accurate_voice_v7(sdsp_state.voices + 7);
				sdsp_accurate_echo_23();

				if (!--clock_count)
					break;

				fallthrough();
			case 24:
				sdsp_accurate_voice_v8(sdsp_state.voices + 7);
				sdsp_accurate_echo_24();

				if (!--clock_count)
					break;

				fallthrough();
			case 25:
				sdsp_accurate_voice_v3b(sdsp_state.voices);
				sdsp_accurate_voice_v9(sdsp_state.voices + 7);
				sdsp_accurate_echo_25();

				if (!--clock_count)
					break;

				fallthrough();
			case 26:
				sdsp_accurate_echo_26();

				if (!--clock_count)
					break;

				fallthrough();
			case 27:
				sdsp_accurate_misc_27();
				sdsp_accurate_echo_27();

				if (!--clock_count)
					break;

				fallthrough();
			case 28:
				sdsp_accurate_misc_28();
				sdsp_accurate_echo_28();

				if (!--clock_count)
					break;

				fallthrough();
			case 29:
				sdsp_accurate_misc_29(&every_other_sample);
				sdsp_accurate_echo_29();

				if (!--clock_count)
					break;

				fallthrough();
			case 30:
				sdsp_accurate_misc_30(every_other_sample);
				sdsp_accurate_voice_v3c(sdsp_state.voices, every_other_sample);
				sdsp_accurate_echo_30();

				if (!--clock_count)
					break;

				fallthrough();
			case 31:
				sdsp_accurate_voice_v4(sdsp_state.voices);
				sdsp_accurate_voice_v1(sdsp_state.voices + 2);
				--clock_count; /* Checked by the while condition */
		}
	}

	sdsp_state.every_other_sample = every_other_sample;
}

void sdsp_accurate_write(uint16_t addr, uint8_t data) /* Writes DSP registers. For accuracy, you must first call sdsp_accurate_run() to catch the DSP up to present. */
{
	sdsp_state.regs[addr] = data;

	switch (addr & 0x0f)
	{
		case SDSP_V_ENVX:
			sdsp_state.accurate.envx_buf = data;
			break;
		case SDSP_V_OUTX:
			sdsp_state.accurate.outx_buf = data;
			break;
		case 0x0C:
			if (addr == SDSP_R_KON)
				sdsp_state.new_kon = data;

			if (addr == SDSP_R_ENDX) /* always cleared, regardless of data written */
				sdsp_state.accurate.endx_buf = sdsp_state.regs[SDSP_R_ENDX] = 0;

			break;
	}
}
