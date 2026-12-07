enum
{
	E_SHIFT = 4,

	E_TYPE = 0x01,
	E_DIR  = 0x02,
	E_DEST = 0x04,
	E_ADSR = 0x08,
	E_IDLE = 0x80,

	E_DEC    = 0x00,
	E_EXP    = 0x01,
	E_INC    = 0x02,
	E_BENT   = 0x06,
	E_REL    = 0x08,
	E_SUST   = 0x09,
	E_ATT    = 0x0A,
	E_DECAY  = 0x0D,
	E_DIRECT = 0x87,

	A_GAIN  = (1 << E_SHIFT),
	A_LIN   = ((128 * A_GAIN) / 64),
	A_KOF   = ((128 * A_GAIN) / 256),
	A_BENT  = ((128 * A_GAIN) / 256),
	A_NOATT = (64 * A_GAIN),
	A_EXP   = 0,

	D_MAX    = ((128 * A_GAIN) - 1),
	D_ATTACK = ((128 * A_GAIN) - 1),
	D_BENT   = ((128 * A_GAIN * 3) / 4),
	D_EXP    = ((128 * A_GAIN) / 8),
	D_MIN    = 0,

	MFLG_KOFF = 0x02,
	MFLG_OFF  = 0x04,
	MFLG_END  = 0x08,
	MFLG_SSRC = 0x10
};

static const int32_t sdsp_accurate_brr_tab[256] =
{0,    0,    1,    1,    2,     2,     3,     3,     -4,     -4,     -3,     -3,    -2,    -2,    -1,    -1,
 0,    1,    2,    3,    4,     5,     6,     7,     -8,     -7,     -6,     -5,    -4,    -3,    -2,    -1,
 0,    2,    4,    6,    8,    10,    12,    14,    -16,    -14,    -12,    -10,    -8,    -6,    -4,    -2,
 0,    4,    8,   12,   16,    20,    24,    28,    -32,    -28,    -24,    -20,   -16,   -12,    -8,    -4,
 0,    8,   16,   24,   32,    40,    48,    56,    -64,    -56,    -48,    -40,   -32,   -24,   -16,    -8,
 0,   16,   32,   48,   64,    80,    96,   112,   -128,   -112,    -96,    -80,   -64,   -48,   -32,   -16,
 0,   32,   64,   96,  128,   160,   192,   224,   -256,   -224,   -192,   -160,  -128,   -96,   -64,   -32,
 0,   64,  128,  192,  256,   320,   384,   448,   -512,   -448,   -384,   -320,  -256,  -192,  -128,   -64,
 0,  128,  256,  384,  512,   640,   768,   896,  -1024,   -896,   -768,   -640,  -512,  -384,  -256,  -128,
 0,  256,  512,  768, 1024,  1280,  1536,  1792,  -2048,  -1792,  -1536,  -1280, -1024,  -768,  -512,  -256,
 0,  512, 1024, 1536, 2048,  2560,  3072,  3584,  -4096,  -3584,  -3072,  -2560, -2048, -1536, -1024,  -512,
 0, 1024, 2048, 3072, 4096,  5120,  6144,  7168,  -8192,  -7168,  -6144,  -5120, -4096, -3072, -2048, -1024,
 0, 2048, 4096, 6144, 8192, 10240, 12288, 14336, -16384, -14336, -12288, -10240, -8192, -6144, -4096, -2048,
 0,    0,    0,    0,    0,     0,     0,     0,  -2048,  -2048,  -2048,  -2048, -2048, -2048, -2048, -2048,
 0,    0,    0,    0,    0,     0,     0,     0,  -2048,  -2048,  -2048,  -2048, -2048, -2048, -2048, -2048,
 0,    0,    0,    0,    0,     0,     0,     0,  -2048,  -2048,  -2048,  -2048, -2048, -2048, -2048, -2048};

static const uint32_t sdsp_accurate_rate_tab[32] =
{0x00000, 0x00020, 0x0002a, 0x00033, 0x00040, 0x00055, 0x00066, 0x00080,
 0x000aa, 0x000cc, 0x00100, 0x00155, 0x00199, 0x00200, 0x002aa, 0x00333,
 0x00400, 0x00555, 0x00666, 0x00800, 0x00aaa, 0x00ccc, 0x01000, 0x01555,
 0x01999, 0x02000, 0x02aaa, 0x03333, 0x04000, 0x05555, 0x08000, 0x10000};

static const uint32_t sdsp_accurate_freq_tab[32] =
{0,   2048, 1536, 1280, 1024, 768, 640, 512,
 384, 320,  256,  192,  160,  128, 96,  80,
 64,  48,   40,   32,   24,   20,  16,  12,
 10,  8,    6,    5,    4,    3,   2,   1};

static const uint16_t sdsp_accurate_noise_rate_tab[32] =
{0x0000, 0x000F, 0x0014, 0x0018, 0x001E, 0x0028, 0x0030, 0x003C,
 0x0050, 0x0060, 0x0078, 0x00A0, 0x00C0, 0x00F0, 0x0140, 0x0180,
 0x01E0, 0x0280, 0x0300, 0x03C0, 0x0500, 0x0600, 0x0780, 0x0A00,
 0x0C00, 0x0F00, 0x1400, 0x1800, 0x1E00, 0x2800, 0x3C00, 0x7800};

static inline uint16_t sdsp_accurate_src_addr(int32_t i)
{
	uint16_t ptr = (uint16_t) ((sdsp_state.regs[SDSP_R_DIR] << 8) + (sdsp_state.regs[(i << 4) + SDSP_V_SRCN] << 2));
	return Read16u(sdsp_state.ram + ptr);
}

static inline uint16_t sdsp_accurate_src_loop(int32_t i)
{
	uint16_t ptr = (uint16_t) ((sdsp_state.regs[SDSP_R_DIR] << 8) + (sdsp_state.regs[(i << 4) + SDSP_V_SRCN] << 2) + 2);
	return Read16u(sdsp_state.ram + ptr);
}

static inline int32_t sdsp_accurate_filter(int32_t f, int32_t p1, int32_t p2)
{
	switch (f)
	{
		case 1:
			return ((p1 >> 1) + ((-p1) >> 5));
		case 2:
			return (p1 - (p2 >> 1) + (p2 >> 5) + ((p1 * -3) >> 6));
		case 3:
			return (p1 - (p2 >> 1) + ((p1 * -13) >> 7) + (((p2 >> 1) * 3) >> 4));
		default:
			return 0;
	}
}

static void sdsp_accurate_unpack_brr(uint8_t blk_hdr, uint16_t* addr, int16_t* out_buf, int32_t* smp1, int32_t* smp2)
{
	int32_t i;
	uint16_t src = (uint16_t) (*addr + 1);
	const int32_t* brr_row = sdsp_accurate_brr_tab + (blk_hdr & 0xf0);
	int32_t f = (blk_hdr & 0x0c) >> 2;
	*addr = (uint16_t) (*addr + 9);

	for (i = 0; i < 8; i++)
	{
		uint8_t byte = sdsp_state.ram[(uint16_t) (src + i)];
		*smp2 = brr_row[byte >> 4] + sdsp_accurate_filter(f, *smp1, *smp2);
		*smp2 = (int16_t) (Clamp16s(*smp2) << 1);
		out_buf[0] = (int16_t) *smp2;
		*smp1 = brr_row[byte & 0x0f] + sdsp_accurate_filter(f, *smp2, *smp1);
		*smp1 = (int16_t) (Clamp16s(*smp1) << 1);
		out_buf[1] = (int16_t) *smp1;
		out_buf += 2;
	}
}

static inline void sdsp_accurate_silence(int32_t ch)
{
	sdsp_voice_t* v = sdsp_state.voices + ch;
	v->accurate.e_mode = E_DIRECT;
	v->accurate.e_ridx = 0;
	v->accurate.e_rate = 0;
	v->accurate.e_adj = A_EXP;
	v->accurate.e_val = v->accurate.e_dest = D_MIN;
	v->accurate.m_flg = (v->accurate.m_flg | MFLG_OFF) & MFLG_OFF;
	v->accurate.end_samples = 0;
}

static inline void sdsp_accurate_start_src(int32_t ch)
{
	sdsp_voice_t* v = sdsp_state.voices + ch;
	memset(v->accurate.s_buf + 0x10, 0, sizeof(int16_t) * 16);
	v->accurate.b_cur = v->accurate.b_start;
	v->accurate.s_idx = -9;
	v->accurate.s_p1 = 0;
	v->accurate.s_p2 = 0;
	v->accurate.end_samples = 0;
	v->accurate.m_flg &= ~MFLG_END;
}

static inline void sdsp_accurate_update_src(int32_t ch, bool first_block)
{
	sdsp_voice_t* v = sdsp_state.voices + ch;
	int32_t vbit = 1 << ch;

	if (!first_block)
	{
		if (v->accurate.b_hdr & 1)
		{
			if (v->accurate.b_hdr & 2)
				sdsp_state.regs[SDSP_R_ENDX] |= vbit;

			v->accurate.b_cur = sdsp_accurate_src_loop(ch);
		}
	}
	else
		v->accurate.b_cur = sdsp_accurate_src_addr(ch);

	v->accurate.b_hdr = sdsp_state.ram[v->accurate.b_cur];

	if ((v->accurate.b_hdr & 1) && !(v->accurate.b_hdr & 2))
	{
		sdsp_state.regs[SDSP_R_ENDX] |= vbit;
		v->accurate.m_flg |= MFLG_END;
		sdsp_accurate_silence(ch);
	}

	if (v->accurate.m_flg & MFLG_OFF)
		v->accurate.b_cur = (uint16_t) (v->accurate.b_cur + 9);
	else
		sdsp_accurate_unpack_brr(v->accurate.b_hdr, &v->accurate.b_cur, v->accurate.s_buf + (v->accurate.s_idx & 0x10), &v->accurate.s_p1, &v->accurate.s_p2);
}

static inline void sdsp_accurate_chg_sus(int32_t i)
{
	sdsp_voice_t* v = sdsp_state.voices + i;
	uint8_t adsr2 = sdsp_state.regs[(i << 4) + SDSP_V_ADSR1];
	v->accurate.e_ridx = adsr2 & 0x1f;

	if (sdsp_accurate_rate_tab[v->accurate.e_ridx] == 0 || v->accurate.e_val <= D_MIN)
	{
		v->accurate.e_mode = E_IDLE | E_SUST;
		v->accurate.e_dec = 0;
	}
	else
		v->accurate.e_mode = E_SUST;

	v->accurate.e_rate = sdsp_accurate_rate_tab[v->accurate.e_ridx];
	v->accurate.e_adj = A_EXP;
	v->accurate.e_dest = D_MIN;
}

static inline void sdsp_accurate_chg_dec(int32_t i)
{
	sdsp_voice_t* v = sdsp_state.voices + i;
	uint8_t adsr1 = sdsp_state.regs[(i << 4) + SDSP_V_ADSR0];
	uint8_t adsr2 = sdsp_state.regs[(i << 4) + SDSP_V_ADSR1];
	uint8_t sl = adsr2 >> 5;
	int32_t dest = (int32_t) (sl + 1) * D_EXP;

	if (sl == 7 || v->accurate.e_val <= dest)
	{
		sdsp_accurate_chg_sus(i);
		return;
	}

	v->accurate.e_ridx = ((adsr1 & 0x70) >> 3) + 0x10;
	v->accurate.e_rate = sdsp_accurate_rate_tab[v->accurate.e_ridx];
	v->accurate.e_adj = A_EXP;
	v->accurate.e_dest = dest;
	v->accurate.e_mode = E_DECAY;
}

static inline void sdsp_accurate_chg_att(int32_t i)
{
	sdsp_voice_t* v = sdsp_state.voices + i;
	uint8_t ar = sdsp_state.regs[(i << 4) + SDSP_V_ADSR0] & 0x0f;

	if (v->accurate.e_val >= D_ATTACK)
	{
		sdsp_accurate_chg_dec(i);
		return;
	}

	v->accurate.e_ridx = (ar << 1) + 1;
	v->accurate.e_rate = sdsp_accurate_rate_tab[v->accurate.e_ridx];
	v->accurate.e_adj = (ar == 0x0f) ? A_NOATT : A_LIN;
	v->accurate.e_dest = D_ATTACK;
	v->accurate.e_mode = E_ATT;
}

static inline void sdsp_accurate_chg_adsr(int32_t i)
{
	switch (sdsp_state.voices[i].accurate.e_mode)
	{
		case E_ATT:
			sdsp_accurate_chg_att(i);
			break;
		case E_DECAY:
			sdsp_accurate_chg_dec(i);
			break;
		case E_SUST:
		case (E_IDLE | E_SUST):
			if (sdsp_state.voices[i].accurate.e_val > D_MIN)
				sdsp_accurate_chg_sus(i);

			break;
	}
}

static inline void sdsp_accurate_chg_gain(int32_t i)
{
	sdsp_voice_t* v = sdsp_state.voices + i;
	uint8_t gain = sdsp_state.regs[(i << 4) + SDSP_V_GAIN];

	if (!(gain & 0x80))
	{
		v->accurate.e_mode = E_DIRECT;
		v->accurate.e_ridx = 0;
		v->accurate.e_rate = 0;
		v->accurate.e_adj = A_EXP;
		v->accurate.e_val = v->accurate.e_dest = (int32_t) (gain & 0x7f) * A_GAIN;
		return;
	}

	v->accurate.e_ridx = gain & 0x1f;
	v->accurate.e_rate = sdsp_accurate_rate_tab[v->accurate.e_ridx];

	switch (gain & 0x60)
	{
		case 0x00:
			v->accurate.e_mode = (v->accurate.e_rate == 0 || v->accurate.e_val <= D_MIN) ? (E_IDLE | E_DEC) : E_DEC;

			if (v->accurate.e_mode & E_IDLE)
				v->accurate.e_dec = 0;

			v->accurate.e_adj = A_LIN;
			v->accurate.e_dest = D_MIN;
			break;
		case 0x20:
			v->accurate.e_mode = (v->accurate.e_rate == 0 || v->accurate.e_val <= D_MIN) ? (E_IDLE | E_EXP) : E_EXP;

			if (v->accurate.e_mode & E_IDLE)
				v->accurate.e_dec = 0;

			v->accurate.e_adj = A_EXP;
			v->accurate.e_dest = D_MIN;
			break;
		case 0x40:
			v->accurate.e_mode = (v->accurate.e_rate == 0 || v->accurate.e_val >= D_ATTACK) ? (E_IDLE | E_INC) : E_INC;

			if (v->accurate.e_mode & E_IDLE)
				v->accurate.e_dec = 0;

			v->accurate.e_adj = A_LIN;
			v->accurate.e_dest = D_ATTACK;
			break;
		case 0x60:
			v->accurate.e_mode = (v->accurate.e_rate == 0 || v->accurate.e_val >= D_ATTACK) ? (E_IDLE | E_BENT) : E_BENT;

			if (v->accurate.e_mode & E_IDLE)
				v->accurate.e_dec = 0;

			if (v->accurate.e_val < D_BENT)
			{
				v->accurate.e_adj = A_LIN;
				v->accurate.e_dest = D_BENT;
			}
			else
			{
				v->accurate.e_adj = A_BENT;
				v->accurate.e_dest = D_ATTACK;
			}

			break;
	}
}

static inline void sdsp_accurate_update_env(int32_t i)
{
	sdsp_voice_t* v = sdsp_state.voices + i;

	if (v->accurate.e_mode & E_TYPE)
	{
		if (v->accurate.e_val > v->accurate.e_dest)
		{
			v->accurate.e_val--;
			v->accurate.e_val -= v->accurate.e_val >> 8;

			if (v->accurate.e_val > v->accurate.e_dest)
				return;

			v->accurate.e_val = v->accurate.e_dest;
		}
	}
	else if (v->accurate.e_mode & E_DIR)
	{
		if (v->accurate.e_val < v->accurate.e_dest)
		{
			v->accurate.e_val += v->accurate.e_adj;

			if (v->accurate.e_val < v->accurate.e_dest)
				return;

			v->accurate.e_val = v->accurate.e_dest;
		}
	}
	else
	{
		if (v->accurate.e_val > v->accurate.e_dest)
		{
			v->accurate.e_val = (v->accurate.e_val >= v->accurate.e_adj) ? (v->accurate.e_val - v->accurate.e_adj) : v->accurate.e_dest;

			if (v->accurate.e_val > v->accurate.e_dest)
				return;
		}

		if (v->accurate.e_mode == E_REL)
		{
			v->accurate.m_flg |= MFLG_OFF;
			v->accurate.m_flg &= ~MFLG_KOFF;
		}
	}

	if (v->accurate.e_mode & E_ADSR)
	{
		if (v->accurate.e_mode == E_ATT && v->accurate.e_val >= v->accurate.e_dest)
		{
			sdsp_accurate_chg_dec(i);
			return;
		}

		if (v->accurate.e_mode == E_DECAY && v->accurate.e_val <= v->accurate.e_dest)
		{
			sdsp_accurate_chg_sus(i);
			return;
		}
	}
	else if ((v->accurate.e_mode & E_DEST) && v->accurate.e_dest == D_BENT)
	{
		v->accurate.e_adj = A_BENT;
		v->accurate.e_dest = D_ATTACK;
		return;
	}

	v->accurate.e_mode |= E_IDLE;
	v->accurate.e_val = v->accurate.e_dest;
	v->accurate.e_dec = 0;
}

static void sdsp_accurate_soft_reset(void)
{
	int32_t i;

	for (i = 0; i < SDSP_VOICE_COUNT; i++)
	{
		sdsp_voice_t* v = sdsp_state.voices + i;
		v->accurate.m_flg = MFLG_OFF;
		v->accurate.b_start = sdsp_accurate_src_addr(i);
		v->accurate.b_cur = v->accurate.b_start;
		v->accurate.b_hdr = sdsp_state.ram[v->accurate.b_cur];
		sdsp_accurate_silence(i);
		v->accurate.e_dec = 0;
		memset(v->accurate.s_buf, 0, sizeof(v->accurate.s_buf));
		v->accurate.s_idx = 0;
		v->accurate.s_p1 = v->accurate.s_p2 = 0;
		v->accurate.m_chn_l = (int8_t) sdsp_state.regs[(i << 4) + SDSP_V_VOLL];
		v->accurate.m_chn_r = (int8_t) sdsp_state.regs[(i << 4) + SDSP_V_VOLR];
		v->accurate.m_dec = 0;
		v->accurate.m_out = 0;
		v->accurate.m_org_p = Read16u(sdsp_state.regs + (i << 4) + SDSP_V_PITCHL) & 0x3fff;
		v->accurate.m_org_rate = v->accurate.m_rate = (uint32_t) v->accurate.m_org_p << 4;
	}

	sdsp_state.accurate.vol_main_l = (int8_t) sdsp_state.regs[SDSP_R_MVOLL];
	sdsp_state.accurate.vol_main_r = (int8_t) sdsp_state.regs[SDSP_R_MVOLR];
	sdsp_state.accurate.vol_echo_l = (int8_t) sdsp_state.regs[SDSP_R_EVOLL];
	sdsp_state.accurate.vol_echo_r = (int8_t) sdsp_state.regs[SDSP_R_EVOLR];
	sdsp_state.accurate.echo_fb    = (int8_t) sdsp_state.regs[SDSP_R_EFB];
	sdsp_state.accurate.dis_echo   = sdsp_state.regs[SDSP_R_FLG] & 0x20;
	sdsp_state.accurate.n_dec      = 0;
	sdsp_state.accurate.n_rate     = sdsp_accurate_noise_rate_tab[sdsp_state.regs[SDSP_R_FLG] & 0x1f];
	sdsp_state.accurate.fir_cur    = 0;
	sdsp_state.accurate.voice_kon  = 0;
	memset(sdsp_state.accurate.loop, 0, sizeof(sdsp_state.accurate.loop));
}

void sdsp_accurate_write(uint16_t addr, uint8_t data)
{
	int32_t i = (addr & 0x70) >> 4;
	uint8_t low = addr & 0x0f;
	sdsp_state.regs[addr] = data;

	if (low <= SDSP_V_GAIN)
	{
		sdsp_voice_t* v = sdsp_state.voices + i;

		switch (low)
		{
			case SDSP_V_VOLL:
				v->accurate.m_chn_l = (int8_t) data;
				break;
			case SDSP_V_VOLR:
				v->accurate.m_chn_r = (int8_t) data;
				break;
			case SDSP_V_PITCHL:
			case SDSP_V_PITCHH:
				v->accurate.m_org_p = Read16u(sdsp_state.regs + (i << 4) + SDSP_V_PITCHL) & 0x3fff;
				v->accurate.m_org_rate = (uint32_t) v->accurate.m_org_p << 4;
				break;
			case SDSP_V_ADSR0:
				if (!(v->accurate.m_flg & (MFLG_OFF | MFLG_KOFF)))
				{
					if (data & 0x80)
						sdsp_accurate_chg_adsr(i);
					else
						sdsp_accurate_chg_gain(i);
				}

				break;
			case SDSP_V_ADSR1:
				if (!(v->accurate.m_flg & (MFLG_OFF | MFLG_KOFF)) && (sdsp_state.regs[(i << 4) + SDSP_V_ADSR0] & 0x80))
					sdsp_accurate_chg_adsr(i);

				break;
			case SDSP_V_GAIN:
				if (!(v->accurate.m_flg & (MFLG_OFF | MFLG_KOFF)) && !(sdsp_state.regs[(i << 4) + SDSP_V_ADSR0] & 0x80))
					sdsp_accurate_chg_gain(i);

				break;
		}
		return;
	}

	if (low != 0x0c)
		return;

	switch (addr)
	{
		case SDSP_R_MVOLL:
			sdsp_state.accurate.vol_main_l = (int8_t) data;
			break;
		case SDSP_R_MVOLR:
			sdsp_state.accurate.vol_main_r = (int8_t) data;
			break;
		case SDSP_R_EVOLL:
			sdsp_state.accurate.vol_echo_l = (int8_t) data;
			break;
		case SDSP_R_EVOLR:
			sdsp_state.accurate.vol_echo_r = (int8_t) data;
			break;
		case SDSP_R_KON:
			sdsp_state.new_kon = data;
			sdsp_state.accurate.voice_kon = data;
			break;
		case SDSP_R_KOFF:
		{
			sdsp_state.accurate.voice_koff = data;
			break;
		}
		case SDSP_R_FLG:
			sdsp_state.accurate.dis_echo = data & 0x20;
			sdsp_state.accurate.n_rate = sdsp_accurate_noise_rate_tab[data & 0x1f];
			break;
		case SDSP_R_ENDX:
			sdsp_state.regs[SDSP_R_ENDX] = 0;
			break;
	}
}

void sdsp_accurate_run(int16_t clock_count)
{
	int32_t new_phase = sdsp_state.phase + clock_count;
	int32_t count = new_phase >> 5;
	sdsp_state.phase = new_phase & 31;

	if (!count)
		return;

	uint8_t* echo_ram = sdsp_state.echo_ram;
	int32_t mvoll = sdsp_state.accurate.vol_main_l;
	int32_t mvolr = sdsp_state.accurate.vol_main_r;
	int32_t evoll = sdsp_state.accurate.vol_echo_l;
	int32_t evolr = sdsp_state.accurate.vol_echo_r;
	int32_t echo_fb = (int8_t) sdsp_state.regs[SDSP_R_EFB];
	const uint8_t pmon = sdsp_state.regs[SDSP_R_PMON];
	const uint8_t non  = sdsp_state.regs[SDSP_R_NON];
	const uint8_t eon  = sdsp_state.regs[SDSP_R_EON];
	const uint8_t flg  = sdsp_state.regs[SDSP_R_FLG];
	bool every_other_sample = sdsp_state.every_other_sample;

	if (mvoll * mvolr < SDSP_SURROUND_THRESHOLD)
		mvoll = -mvoll;

	do
	{
		int32_t mix_l = 0, mix_r = 0;
		int32_t echo_l = 0, echo_r = 0;
		int32_t ch;
		every_other_sample = !every_other_sample;

		if (every_other_sample)
		{
			uint8_t kon  = sdsp_state.accurate.voice_kon;
			uint8_t koff = sdsp_state.accurate.voice_koff;

			for (ch = 0; ch < SDSP_VOICE_COUNT; ch++)
			{
				sdsp_voice_t* v = sdsp_state.voices + ch;
				int32_t vbit = 1 << ch;

				if (flg & 0x80)
					if (!(v->accurate.m_flg & MFLG_OFF))
						sdsp_accurate_silence(ch);

				if (koff & vbit)
				{
					if (!(v->accurate.m_flg & (MFLG_OFF | MFLG_KOFF)))
					{
						v->accurate.e_ridx = 0x1f;
						v->accurate.e_rate = sdsp_accurate_rate_tab[0x1f];
						v->accurate.e_adj  = A_KOF;
						v->accurate.e_dest = D_MIN;
						v->accurate.e_mode = E_REL;
						v->accurate.m_flg |= MFLG_KOFF;
					}
				}

				if (!(kon & vbit))
					continue;

				v->accurate.m_chn_l    = (int8_t) sdsp_state.regs[(ch << 4) + SDSP_V_VOLL];
				v->accurate.m_chn_r    = (int8_t) sdsp_state.regs[(ch << 4) + SDSP_V_VOLR];
				v->accurate.m_org_p    = Read16u(sdsp_state.regs + (ch << 4) + SDSP_V_PITCHL) & 0x3fff;
				v->accurate.m_org_rate = (uint32_t) v->accurate.m_org_p << 4;

				if ((v->accurate.m_flg & (MFLG_OFF | MFLG_END)) || (v->accurate.e_mode & E_IDLE))
					v->accurate.e_dec = 0;

				v->accurate.e_val = 0;

				if (sdsp_state.regs[(ch << 4) + SDSP_V_ADSR0] & 0x80)
					sdsp_accurate_chg_att(ch);
				else
					sdsp_accurate_chg_gain(ch);

				v->accurate.b_start = sdsp_accurate_src_addr(ch);
				v->accurate.m_flg  &= ~(MFLG_KOFF | MFLG_OFF);
				v->accurate.m_dec   = 0;
				sdsp_accurate_start_src(ch);
			}

			sdsp_state.regs[SDSP_R_ENDX] &= ~kon;
			sdsp_state.accurate.voice_kon = 0;
		}

		/* Noise */
		sdsp_state.accurate.n_dec += sdsp_state.accurate.n_rate;

		if (sdsp_state.accurate.n_dec >= 0x7800)
		{
			int32_t feedback = (sdsp_state.noise << 13) ^ (sdsp_state.noise << 14);
			sdsp_state.accurate.n_dec -= 0x7800;
			sdsp_state.noise = (feedback & 0x4000) ^ (sdsp_state.noise >> 1);
		}

		for (ch = 0; ch < SDSP_VOICE_COUNT; ch++)
		{
			sdsp_voice_t* v = sdsp_state.voices + ch;
			uint8_t* v_regs = sdsp_state.regs + (ch << 4);
			int32_t vbit = 1 << ch;
			int32_t e_val;
			int32_t cur_sample = 0;

			if ((v->accurate.m_flg & (MFLG_OFF | MFLG_END)) == (MFLG_OFF | MFLG_END))
			{
				v->accurate.m_out = 0;
				v_regs[SDSP_V_ENVX] = 0;
				v_regs[SDSP_V_OUTX] = 0;
				continue;
			}

			if (!(v->accurate.m_flg & MFLG_END))
			{
				if ((pmon & ~non & ~1) & vbit)
				{
					int32_t t = ((sdsp_state.voices[ch - 1].accurate.m_out + 32768) * v->accurate.m_org_p) >> 15;

					if (t > 0x3fff)
						t = 0x3fff;
					else if (t < 0)
						t = 0;

					v->accurate.m_rate = (uint32_t) t << 4;
				}
				else
					v->accurate.m_rate = v->accurate.m_org_rate;

				int8_t sc = (int8_t) ((v->accurate.m_dec += v->accurate.m_rate) >> 16);
				int8_t next_idx = v->accurate.s_idx + sc;
				v->accurate.m_dec &= 0xffff;

				if (next_idx < 0)
					v->accurate.s_idx = next_idx;
				else
				{
					bool first_block = (v->accurate.s_idx < 0);
					uint8_t prev_idx = (uint8_t) v->accurate.s_idx;
					next_idx &= 0x1f;

					if (first_block || ((prev_idx ^ (uint8_t) next_idx) & 0x10))
					{
						v->accurate.s_idx = next_idx;
						sdsp_accurate_update_src(ch, first_block);
					}
					else
						v->accurate.s_idx = next_idx;
				}

				if (!(v->accurate.m_flg & MFLG_END) && v->accurate.s_idx >= 0)
				{
					e_val = v->accurate.e_val;

					if (e_val > D_ATTACK)
						e_val = D_ATTACK;
					else if (e_val < D_MIN)
						e_val = D_MIN;

					if (non & vbit)
						cur_sample = (((int32_t) ((int16_t) (sdsp_state.noise << 1)) * e_val) >> (E_SHIFT + 7)) & ~1;
					else if (v->accurate.m_rate == 0x10000 && v->accurate.m_dec == 0)
						cur_sample = ((int32_t) v->accurate.s_buf[(v->accurate.s_idx - 2) & 0x1f] * e_val) >> (E_SHIFT + 6);
					else
					{
						uint32_t k = (v->accurate.m_dec >> 8) << 1;
						uint32_t rk = (255 << 1) - k;
						int32_t raw = (
							(((int32_t) v->accurate.s_buf[(v->accurate.s_idx - 3) & 0x1f] * sdsp_interleaved_gauss[k])      >> 12) +
							(((int32_t) v->accurate.s_buf[(v->accurate.s_idx - 2) & 0x1f] * sdsp_interleaved_gauss[k + 1])  >> 12) +
							(((int32_t) v->accurate.s_buf[(v->accurate.s_idx - 1) & 0x1f] * sdsp_interleaved_gauss[rk + 1]) >> 12) +
							(((int32_t) v->accurate.s_buf[v->accurate.s_idx]              * sdsp_interleaved_gauss[rk])     >> 12));
						cur_sample = ((raw * e_val) >> (E_SHIFT + 6)) & ~1;
					}
				}
			}

			v->accurate.m_out = cur_sample;

			if (!(v->accurate.m_flg & MFLG_OFF))
			{
				if (cur_sample != 0)
				{
					int32_t sl = (cur_sample * v->accurate.m_chn_l) >> 7;
					int32_t sr = (cur_sample * v->accurate.m_chn_r) >> 7;
					mix_l += sl;
					mix_r += sr;

					if (eon & vbit)
					{
						echo_l += sl;
						echo_r += sr;
					}
				}

				if (!(v->accurate.e_mode & E_IDLE))
				{
					uint32_t steps;
					v->accurate.e_dec += v->accurate.e_rate;
					steps = v->accurate.e_dec >> 16;
					v->accurate.e_dec &= 0xffff;

					for (; steps; steps--)
					{
						sdsp_accurate_update_env(ch);

						if (v->accurate.e_mode & E_IDLE)
							break;
					}
				}
			}
			else
				v->accurate.m_out = 0;

			e_val = v->accurate.e_val >> E_SHIFT;

			if (unlikely((uint32_t) e_val > 0x7f))
				e_val = (e_val < 0) ? 0 : 0x7f;

			v_regs[SDSP_V_ENVX] = (uint8_t) e_val;
			v_regs[SDSP_V_OUTX] = (uint8_t) (v->accurate.m_out >> 8);
		}

		int32_t echo_offset = sdsp_state.echo_offset;
		uint8_t* echo_ptr = &echo_ram[(sdsp_state.regs[SDSP_R_ESA] * 0x100 + echo_offset) & 0xffff];
		uint8_t fir_cur = sdsp_state.accurate.fir_cur;
		uint8_t fi = fir_cur;
		int32_t fl = 0, fr = 0, tap;
		int32_t out_l, out_r;

		if (!echo_offset)
			sdsp_state.echo_length = (sdsp_state.regs[SDSP_R_EDL] & 0x0f) * 0x800;

		echo_offset += 4;

		if (echo_offset >= sdsp_state.echo_length)
			echo_offset = 0;

		sdsp_state.echo_offset = echo_offset;
		sdsp_state.accurate.loop[fir_cur + 0] = Read16s(echo_ptr) >> 1;
		sdsp_state.accurate.loop[fir_cur + 1] = Read16s(echo_ptr + 2) >> 1;

		if (!(flg & 0x20) || evoll != 0 || evolr != 0)
		{
			for (tap = 0; tap < 8; tap++)
			{
				int8_t coeff = (int8_t) sdsp_state.regs[SDSP_R_FIR + (tap << 4)];
				fl += (sdsp_state.accurate.loop[fi + 0] * coeff) >> 6;
				fr += (sdsp_state.accurate.loop[fi + 1] * coeff) >> 6;
				fi = (fi - 2) & 14;
			}
 		}

		sdsp_state.accurate.fir_cur = (fir_cur + 2) & 14;

		if (!(flg & 0x20))
		{
			Write16u(echo_ptr,     Clamp16s(echo_l + ((fl * echo_fb) >> 7)));
			Write16u(echo_ptr + 2, Clamp16s(echo_r + ((fr * echo_fb) >> 7)));
		}

		if (flg & 0x40)
		{
			out_l = 0;
			out_r = 0;
		}
		else
		{
			out_l = Clamp16s(((mix_l * mvoll) >> 7) + ((fl * evoll) >> 7));
			out_r = Clamp16s(((mix_r * mvolr) >> 7) + ((fr * evolr) >> 7));
		}

		sdsp_write_samples((int16_t) out_l, (int16_t) out_r);
	} while (--count);

	sdsp_state.every_other_sample = every_other_sample;
}

