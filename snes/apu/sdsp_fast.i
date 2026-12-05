static const uint16_t sdsp_fast_counter_mask[] =
{   7, 4095, 4095, 2047, 2047, 2047, 1023, 1023,
 1023,  511,  511,  511,  255,  255,  255,  127,
  127,  127,   63,   63,   63,   31,   31,   31,
   15,   15,   15,    7,    7,    7,    1,    0};

static inline void sdsp_fast_init_counters(void)
{
	int32_t i, n = 2;

	/* counters start out with this synchronization */
	sdsp_state.fast.counters[0] =  0x01;
	sdsp_state.fast.counters[1] =  0x00;
	sdsp_state.fast.counters[2] = -0x20;
	sdsp_state.fast.counters[3] =  0x0B;

	for (i = 1; i < 32; i++)
	{
		sdsp_state.fast.counter_select[i] = sdsp_state.fast.counters + n;

		if (!--n)
			n = 3;
	}

	sdsp_state.fast.counter_select[0]  = sdsp_state.fast.counters;
	sdsp_state.fast.counter_select[30] = sdsp_state.fast.counters + 2;
}

static inline void sdsp_fast_run_counter(int16_t i)
{
	int16_t n = sdsp_state.fast.counters[i];

	if (!(n-- & 7))
		n -= 6 - i;

	sdsp_state.fast.counters[i] = n;
}

static inline uint16_t sdsp_fast_read_counter(uint8_t rate)
{
	return (*sdsp_state.fast.counter_select[rate] & sdsp_fast_counter_mask[rate]);
}

static inline uint16_t sdsp_fast_sample_pointer(const uint8_t* dir, const uint8_t* v_regs, uint8_t i)
{
	return Read16u(&dir[v_regs[SDSP_V_SRCN] * 4 + i * 2]);
}

void sdsp_fast_run(int16_t clock_count)
{
	int32_t new_phase = sdsp_state.phase + clock_count;
	int32_t count = new_phase >> 5;
	sdsp_state.phase = new_phase & 31;

	if (!count)
		return;

	const uint8_t* ram = sdsp_state.ram;
	const uint8_t* dir = ram + sdsp_state.regs[SDSP_R_DIR] * 0x100;
	const int32_t  slow_gaussian = (sdsp_state.regs[SDSP_R_PMON] >> 1) | sdsp_state.regs[SDSP_R_NON];
	const int32_t  noise_rate = sdsp_state.regs[SDSP_R_FLG] & 0x1f;
	uint8_t* echo_ram = sdsp_state.echo_ram;

	/* Global volume */
	int32_t mvoll = (int8_t) sdsp_state.regs[SDSP_R_MVOLL];
	int32_t mvolr = (int8_t) sdsp_state.regs[SDSP_R_MVOLR];
	int32_t evoll = (int8_t) sdsp_state.regs[SDSP_R_EVOLL];
	int32_t evolr = (int8_t) sdsp_state.regs[SDSP_R_EVOLR];
	uint16_t old_pos, interp_pos;
	bool every_other_sample = sdsp_state.every_other_sample;

	if (mvoll * mvolr < SDSP_SURROUND_THRESHOLD)
		mvoll = -mvoll; /* eliminate surround */

	do
	{
		every_other_sample = !every_other_sample;

		if (every_other_sample) /* KON/KOFF reading */
		{
			sdsp_state.new_kon &= ~sdsp_state.kon;
			sdsp_state.kon = sdsp_state.new_kon;
			sdsp_state.t_koff = sdsp_state.regs[SDSP_R_KOFF];
		}

		sdsp_fast_run_counter(1);
		sdsp_fast_run_counter(2);
		sdsp_fast_run_counter(3);

		if (!sdsp_fast_read_counter(noise_rate)) /* Noise */
		{
			int32_t feedback = (sdsp_state.noise << 13) ^ (sdsp_state.noise << 14);
			sdsp_state.noise = (feedback & 0x4000) ^ (sdsp_state.noise >> 1);
		}

		/* Voices */
		int32_t pmon_input = 0;
		int32_t main_out_l = 0;
		int32_t main_out_r = 0;
		int32_t echo_out_l = 0;
		int32_t echo_out_r = 0;
		sdsp_voice_t* v = sdsp_state.voices;
		uint8_t* v_regs = sdsp_state.regs;
		int32_t vbit = 1;

		do
		{
			int32_t env = v->env;
			int32_t kon_delay = v->kon_delay;

			if (!env && !kon_delay && v->env_mode == SDSP_ENV_RELEASE && !(sdsp_state.kon & vbit))
			{
				pmon_input = 0;
				v_regs[SDSP_V_ENVX] = 0;
				v_regs[SDSP_V_OUTX] = 0;
				goto skip_brr;
			}

			int32_t brr_header = ram[v->brr_addr];
			int32_t pitch = Read16u(v_regs + SDSP_V_PITCHL) & 0x3fff;

			if (sdsp_state.regs[SDSP_R_PMON] & vbit) /* Pitch */
				pitch += ((pmon_input >> 5) * pitch) >> 10;

			if (--kon_delay >= 0) /* KON phases */
			{
				v->kon_delay = kon_delay;

				if (kon_delay == 4) /* Get ready to start BRR decoding on next sample */
				{
					v->brr_addr = sdsp_fast_sample_pointer(dir, v_regs, 0);
					v->brr_offset = 1;
					v->fast_buf_pos = v->buf;
					brr_header = 0; /* header is ignored on this sample */
				}

				env = v->env = 0; /* Envelope is never run during KON */
				v->hidden_env = 0;
				v->interp_pos = (kon_delay & 3 ? 0x4000 : 0); /* Disable BRR decoding until last three samples */
				pitch = 0; /* Pitch is never added during KON */
			}

			/* Gaussian interpolation */
			int32_t output = 0;
			v_regs[SDSP_V_ENVX] = (uint8_t) (env >> 4);

			if (env)
			{
				// Make pointers into gaussian based on fractional position between samples
				uint32_t offset = (uint32_t) (v->interp_pos >> 3) & 0x1fe;
				const int16_t* fwd = sdsp_interleaved_gauss       + offset;
				const int16_t* rev = sdsp_interleaved_gauss + 510 - offset; /* mirror left half of gaussian */
				const int16_t* in = v->fast_buf_pos + (((uint32_t) v->interp_pos) >> 12);

				if (likely(!(slow_gaussian & vbit))) /* 99% - Faster approximation when exact sample value isn't necessary for pitch mod */
				{
					output = (fwd[0] * in[0] +
					          fwd[1] * in[1] +
					          rev[1] * in[2] +
					          rev[0] * in[3]) >> 11;
					output = (output * env) >> 11;
				}
				else
				{
					output = (int16_t) (sdsp_state.noise * 2);

					if (!(sdsp_state.regs[SDSP_R_NON] & vbit))
					{
						output  = (fwd[0] * in[0]) >> 11;
						output += (fwd[1] * in[1]) >> 11;
						output += (rev[1] * in[2]) >> 11;
						output  = (int16_t) output;
						output += (rev[0] * in[3]) >> 11;
						output  = Clamp16s(output) & ~1;
					}

					output = (output * env) >> 11;
				}

				/* Output */
				int32_t l = output * v->fast.volume[0];
				int32_t r = output * v->fast.volume[1];
				main_out_l += l;
				main_out_r += r;

				if (sdsp_state.regs[SDSP_R_EON] & vbit)
				{
					echo_out_l += l;
					echo_out_r += r;
				}
			}

			pmon_input = output;
			v_regs[SDSP_V_OUTX] = (uint8_t) (output >> 8);

			if (sdsp_state.regs[SDSP_R_FLG] & 0x80 || (brr_header & 3) == 1) /* Soft reset or end of sample */
			{
				v->env_mode = SDSP_ENV_RELEASE;
				env = 0;
			}

			if (every_other_sample)
			{
				if (sdsp_state.t_koff & vbit) /* KOFF */
					v->env_mode = SDSP_ENV_RELEASE;

				if (sdsp_state.kon & vbit) /* KON */
				{
					v->kon_delay = 5;
					v->env_mode = SDSP_ENV_ATTACK;
					sdsp_state.regs[SDSP_R_ENDX] &= ~vbit;
				}
			}

			if (!v->kon_delay) /* Envelope */
			{
				if (likely(v->env_mode == SDSP_ENV_RELEASE)) /* 97% */
				{
					env -= 0x8;
					v->env = env;

					if (env <= 0)
					{
						v->env = 0;
						goto skip_brr; /* no BRR decoding for you! */
					}
				}
				else /* 3% */
				{
					int32_t rate;
					const int32_t adsr0 = v_regs[SDSP_V_ADSR0];
					int32_t env_data = v_regs[SDSP_V_ADSR1];

					if (likely(adsr0 >= 0x80)) /* 97% ADSR */
					{
						if (likely(v->env_mode > SDSP_ENV_DECAY)) /* 89% */
						{
							env--;
							env -= env >> 8;
							rate = env_data & 0x1f;

							/* optimized handling */
							v->hidden_env = env;

							if (sdsp_fast_read_counter(rate))
								goto exit_env;

							v->env = env;
							goto exit_env;
						}
						else if (v->env_mode == SDSP_ENV_DECAY)
						{
							env--;
							env -= env >> 8;
							rate = (adsr0 >> 3 & 0x0e) + 0x10;
						}
						else /* env_attack */
						{
							rate = (adsr0 & 0x0f) * 2 + 1;
							env += rate < 31 ? 0x20 : 0x400;
						}
					}
					else /* GAIN */
					{
						int32_t mode;
						env_data = v_regs[SDSP_V_GAIN];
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

								if (mode > 6 && (uint32_t) v->hidden_env >= 0x600) /* 7: two-slope linear increase */
									env += 0x8 - 0x20;
							}
						}
					}

					if ((env >> 8) == (env_data >> 5) && v->env_mode == SDSP_ENV_DECAY) /* Sustain level */
						v->env_mode = SDSP_ENV_SUSTAIN;

					v->hidden_env = env;

					if ((uint32_t) env > 0x7ff) /* unsigned cast because linear decrease going negative also triggers this */
					{
						env = (env < 0 ? 0 : 0x7ff);

						if (v->env_mode == SDSP_ENV_ATTACK)
							v->env_mode = SDSP_ENV_DECAY;
					}

					if (!sdsp_fast_read_counter(rate))  /* nothing else is controlled by the counter */
						v->env = env;
				}
			}

		exit_env:
			/* Apply pitch */
			old_pos = v->interp_pos;
			interp_pos = (old_pos & 0x3fff) + pitch;

			if (interp_pos > 0x7fff)
				interp_pos = 0x7fff;

			v->interp_pos = interp_pos;

			if (old_pos >= 0x4000) /* BRR decode if necessary */
			{
				/* Arrange the four input nybbles in 0xABCD order for easy decoding */
				int32_t nybbles = ram[(v->brr_addr + v->brr_offset)     & 0xffff] * 0x100 +
				                  ram[(v->brr_addr + v->brr_offset + 1) & 0xffff];

				/* Advance read position */
				const int32_t brr_block_size = 9;
				int32_t brr_offset = v->brr_offset + 2;

				if (brr_offset >= brr_block_size) /* Next BRR block */
				{
					int32_t brr_addr = (v->brr_addr + brr_block_size) & 0xffff;

					if (brr_header & 1)
					{
						brr_addr = sdsp_fast_sample_pointer(dir, v_regs, 1);

						if (!v->kon_delay)
							sdsp_state.regs[SDSP_R_ENDX] |= vbit;
					}

					v->brr_addr = brr_addr;
					brr_offset  = 1;
				}

				v->brr_offset = brr_offset;

				/* Decode */

				/* 0: >>1  1: <<0  2: <<1 ... 12: <<11  13-15: >>4 <<11 */
				static const uint8_t shifts[16 * 2] =
				{13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 16, 16, 16,
				  0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 11, 11, 11};

				const int32_t scale = brr_header >> 4;
				const int32_t right_shift = shifts[scale];
				const int32_t left_shift = shifts[scale + 16];

				/* Write to next four samples in circular buffer */
				int16_t* pos = v->fast_buf_pos;
				const int16_t* end;

				for (end = pos + 4; pos < end; pos++, nybbles <<= 4) /* Decode four samples */
				{
					/* Extract upper nybble and scale appropriately. */
					int32_t s = ShiftLeft16s(ShiftRight16s(nybbles, right_shift), left_shift);

					/* Apply IIR filter (8 is the most commonly used) */
					const int32_t filter = brr_header & 0x0c;
					const int32_t p1 = pos[SDSP_BRR_BUF_SIZE - 1];
					const int32_t p2 = pos[SDSP_BRR_BUF_SIZE - 2] >> 1;

					if (filter >= 8)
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
							s += (p2 *   3) >> 4;
						}
					}
					else if (filter) /* s += p1 * 0.46875 */
					{
						s +=   p1  >> 1;
						s += (-p1) >> 5;
					}

					/* Adjust and write sample */
					s = Clamp16s(s);
					s = (int16_t) (s * 2);
					pos[SDSP_BRR_BUF_SIZE] = pos[0] = s; /* second copy simplifies wrap-around */
				}

				if (pos >= &v->buf[SDSP_BRR_BUF_SIZE])
					pos = v->buf;

				v->fast_buf_pos = pos;
			}

		skip_brr:
			/* Next voice */
			vbit <<= 1;
			v_regs += 0x10;
			v++;
		} while (vbit < 0x100);

		/* Echo position */
		int32_t echo_offset = sdsp_state.echo_offset;
		uint8_t* echo_ptr = &echo_ram[(sdsp_state.regs[SDSP_R_ESA] * 0x100 + echo_offset) & 0xffff];

		if (!echo_offset)
			sdsp_state.echo_length = (sdsp_state.regs[SDSP_R_EDL] & 0x0f) * 0x800;

		echo_offset += 4;

		if (echo_offset >= sdsp_state.echo_length)
			echo_offset = 0;

		sdsp_state.echo_offset = echo_offset;

		/* FIR */
		int32_t echo_in_l = Read16s(echo_ptr);
		int32_t echo_in_r = Read16s(echo_ptr + 2);
		int16_t (*echo_hist_pos)[2] = sdsp_state.echo_hist_pos;

		if (++echo_hist_pos >= &sdsp_state.echo_hist[SDSP_ECHO_HIST_SIZE])
			echo_hist_pos = sdsp_state.echo_hist;

		sdsp_state.echo_hist_pos = echo_hist_pos;
		echo_hist_pos[0][0] = echo_hist_pos[8][0] = echo_in_l;
		echo_hist_pos[0][1] = echo_hist_pos[8][1] = echo_in_r;

		#define CALC_FIR_(i, in)  ((in) * (int8_t) sdsp_state.regs[SDSP_R_FIR + i * 0x10])
		echo_in_l = CALC_FIR_(7, echo_in_l);
		echo_in_r = CALC_FIR_(7, echo_in_r);

		#define CALC_FIR(i, ch) \
			CALC_FIR_(i, echo_hist_pos[i + 1][ch])

		#define DO_FIR(i) \
			echo_in_l += CALC_FIR(i, 0); \
			echo_in_r += CALC_FIR(i, 1);

		DO_FIR(0);
		DO_FIR(1);
		DO_FIR(2);
		DO_FIR(3);
		DO_FIR(4);
		DO_FIR(5);
		DO_FIR(6);

		int32_t l, r;

		if (!(sdsp_state.regs[SDSP_R_FLG] & 0x20)) /* Echo out */
		{
			l = Clamp16s((echo_out_l >> 7) + ((echo_in_l * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 14));
			r = Clamp16s((echo_out_r >> 7) + ((echo_in_r * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 14));
			Write16u(echo_ptr,     l);
			Write16u(echo_ptr + 2, r);
		}

		/* Sound out */

		if (sdsp_state.regs[SDSP_R_FLG] & 0x40)
		{
			l = 0;
			r = 0;
		}
		else
		{
			l = Clamp16s((main_out_l * mvoll + echo_in_l * evoll) >> 14);
			r = Clamp16s((main_out_r * mvolr + echo_in_r * evolr) >> 14);
		}

		sdsp_write_samples(l, r);
	} while (--count);

	sdsp_state.every_other_sample = every_other_sample;
}

static void sdsp_fast_update_voice_vol(uint16_t addr)
{
	int32_t l = (int8_t) sdsp_state.regs[addr + SDSP_V_VOLL];
	int32_t r = (int8_t) sdsp_state.regs[addr + SDSP_V_VOLR];
	sdsp_voice_t* v;

	if (l * r < SDSP_SURROUND_THRESHOLD) /* signs differ, so negate those that are negative */
	{
		l ^= l >> 7;
		r ^= r >> 7;
	}

	v = sdsp_state.voices + (addr >> 4);
	v->fast.volume[0] = l & v->fast.enabled;
	v->fast.volume[1] = r & v->fast.enabled;
}

static void sdsp_fast_mute_voices(uint32_t mask)
{
	uint16_t i;
	sdsp_state.fast.mute_mask = mask;

	for (i = 0; i < SDSP_VOICE_COUNT; i++)
	{
		sdsp_state.voices[i].fast.enabled = ((mask >> i) & 1) - 1;
		sdsp_fast_update_voice_vol(i * 0x10);
	}
}

void sdsp_fast_write(uint16_t addr, uint8_t data) /* Writes DSP registers. For accuracy, you must first call sdsp_fast_run() to catch the DSP up to present. */
{
	sdsp_state.regs[addr] = data;
	uint8_t low = addr & 0x0f;

	if (low < 0x2) /* voice volumes */
	{
		sdsp_fast_update_voice_vol(low ^ addr);
		return;
	}

	if (low != 0xc)
		return;

	if (addr == SDSP_R_KON)
		sdsp_state.new_kon = data;

	if (addr == SDSP_R_ENDX) /* always cleared, regardless of data written */
		sdsp_state.regs[SDSP_R_ENDX] = 0;
}
