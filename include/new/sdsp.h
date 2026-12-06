#pragma once

#include "utils/base.h"

enum
{
	EXTRA_BUFFER_SIZE = 16
};

typedef int16_t sample_t;

enum
{
	SDSP_VOICE_COUNT        =  8,
	SDSP_REGISTER_COUNT     =  128,
	SDSP_ECHO_HIST_SIZE     =  8,
	SDSP_BRR_BLOCK_SIZE     =  9,
	SDSP_BRR_BUF_SIZE       =  12,
	SDSP_COUNTER_RANGE      =  2048 * 5 * 3, /* 30720 */
	SDSP_SURROUND_THRESHOLD = -0x4000
};

enum /* Global registers */
{
	SDSP_R_MVOLL = 0x0C,
	SDSP_R_MVOLR = 0x1C,
	SDSP_R_EVOLL = 0x2C,
	SDSP_R_EVOLR = 0x3C,
	SDSP_R_KON   = 0x4C,
	SDSP_R_KOFF  = 0x5C,
	SDSP_R_FLG   = 0x6C,
	SDSP_R_ENDX  = 0x7C,
	SDSP_R_EFB   = 0x0D,
	SDSP_R_PMON  = 0x2D,
	SDSP_R_NON   = 0x3D,
	SDSP_R_EON   = 0x4D,
	SDSP_R_DIR   = 0x5D,
	SDSP_R_ESA   = 0x6D,
	SDSP_R_EDL   = 0x7D,
	SDSP_R_FIR   = 0x0F /* 8 coefficients at 0x0F, 0x1F ... 0x7F */
};

enum /* Voice registers */
{
	SDSP_V_VOLL   = 0x00,
	SDSP_V_VOLR   = 0x01,
	SDSP_V_PITCHL = 0x02,
	SDSP_V_PITCHH = 0x03,
	SDSP_V_SRCN   = 0x04,
	SDSP_V_ADSR0  = 0x05,
	SDSP_V_ADSR1  = 0x06,
	SDSP_V_GAIN   = 0x07,
	SDSP_V_ENVX   = 0x08,
	SDSP_V_OUTX   = 0x09
};

enum /* Envelope modes */
{
	SDSP_ENV_RELEASE,
	SDSP_ENV_ATTACK,
	SDSP_ENV_DECAY,
	SDSP_ENV_SUSTAIN
};

typedef struct
{
	BITS(2,  env_mode);                  /* one of the SDSP_ENV_* values */
	BITS(4,  brr_offset);                /* current decoding offset in BRR block, at most SDSP_BRR_BUF_SIZE - 1. */
	BITS(3,  kon_delay);                 /* KON delay/current setup phase, at most 7. */
	uint16_t brr_addr;                   /* address of current BRR block. */
	uint16_t interp_pos;                 /* relative fractional position in sample (0x1000 = 1.0). */
	int16_t  env;                        /* current envelope level. */
	int16_t  hidden_env;                 /* used by GAIN mode 7, very obscure quirk. */
	int16_t  buf[SDSP_BRR_BUF_SIZE * 2]; /* decoded samples (twice the size to simplify wrap handling). */

	union
	{
		struct
		{
			uint8_t  b_hdr;              /* Block Header for current block */
			uint8_t  m_flg;              /* Mixing flags */
			uint8_t  e_mode;             /* Current envelope mode */
			uint8_t  e_ridx;             /* Index in RateTab (0-31) */
			int8_t   s_idx;              /* Current sample index in s_buf */
			uint8_t  end_samples;        /* Remaining samples before silencing non-looped end block */
			uint16_t b_cur;              /* Current BRR block address */
			uint16_t b_start;            /* Start BRR block address */
			int32_t  e_adj;              /* Envelope adjustment step */
			int32_t  e_dest;             /* Envelope destination */
			int32_t  e_val;              /* Current envelope value */
			uint32_t e_dec;              /* Envelope fractional accumulator */
			uint32_t e_rate;             /* Rate of envelope adjustment */
			int32_t  s_p1;               /* Last sample decompressed (prev1) */
			int32_t  s_p2;               /* Second to last sample (prev2) */
			int32_t  m_chn_l;            /* Channel volume L */
			int32_t  m_chn_r;            /* Channel volume R */
			int32_t  m_out;              /* Last sample output before channel volume */
			uint32_t m_dec;              /* Pitch fractional accumulator */
			uint32_t m_org_p;            /* Original pitch from DSP registers */
			uint32_t m_org_rate;         /* Pitch rate before modulation */
			uint32_t m_rate;             /* Pitch rate after modulation */
			int16_t  s_buf[32];          /* 2 x 16 decompressed samples */
		} accurate;

		struct
		{
			int32_t enabled;
			int32_t volume[2];           /* copy of volume from DSP registers, with surround disabled. */
		} fast;
	};

	union
	{
		uint8_t* accurate_regs;          /* pointer to voice's DSP registers. */
		int16_t* fast_buf_pos;           /* place in buffer where next samples will be decoded. */
	};
} sdsp_voice_t;

typedef struct
{
	BIT(     is_accurate);           /* whether the accurate S-DSP is in use */
	BIT(     every_other_sample);    /* toggles every sample */
	BITS(5,  phase);                 /* next clock cycle to run (0-31) */
	uint8_t  kon;                    /* KON value when last checked */
	uint8_t  new_kon;
	uint8_t  t_koff;
	uint8_t  regs[SDSP_REGISTER_COUNT];
	uint8_t  echo_buffer[64 * 1024]; /* Separate echo buffer */
	uint16_t noise;
	uint16_t echo_offset;            /* offset from ESA in echo buffer */
	uint16_t echo_length;            /* number of bytes that echo_offset will stop at */
	int16_t  echo_hist[SDSP_ECHO_HIST_SIZE * 2][2]; /* Echo history keeps most recent 8 samples (twice the size to simplify wrap handling) */
	sample_t extra[EXTRA_BUFFER_SIZE];

	union
	{
		struct
		{
			uint8_t voice_kon;
			uint8_t voice_koff;
			uint8_t fir_cur;
			uint8_t dis_echo;
			int16_t n_dec;
			int16_t n_rate;
			int32_t vol_main_l;
			int32_t vol_main_r;
			int32_t vol_echo_l;
			int32_t vol_echo_r;
			int32_t echo_fb;
			int16_t loop[16];
		} accurate;

		struct
		{
			uint16_t  mute_mask;
			uint16_t  counters[4];
			uint16_t* counter_select[32];
		} fast;
	};

	sdsp_voice_t voices[SDSP_VOICE_COUNT];
	int16_t    (*echo_hist_pos)[2]; /* &echo_hist[0 to 7] */
	uint8_t*     ram;               /* 64K shared RAM between DSP and SMP */
	uint8_t*     echo_ram;          /* Same as ram or echo_buffer */
	sample_t*    out;
	sample_t*    out_end;
	sample_t*    out_begin;
} sdsp_state_t;

extern sdsp_state_t sdsp_state;

void sdsp_init             (uint8_t* ram64k);              /* Initializes DSP and has it use the 64K RAM provided */
void sdsp_set_mode         (bool accurate);                /* Sets the DSP mode (accurate or fast) */
void sdsp_load             (void);                         /* Resets DSP */
void sdsp_set_output       (sample_t* out, uint16_t size); /* Sets destination for output samples. If out is NULL or out_size is 0, doesn't generate any. */
void sdsp_soft_reset_common(void);
void sdsp_accurate_run     (int16_t clock_count);
void sdsp_fast_run         (int16_t clock_count);
void sdsp_accurate_write   (uint16_t addr, uint8_t data);
void sdsp_fast_write       (uint16_t addr, uint8_t data);

/* Setup */

static inline void sdsp_enable_echo_ram_separation(bool enable) /* Enables/disables separate echo RAM. Compatibility hack for ROM hacks that expect ZSNES behavior. */
{
	sdsp_state.echo_ram = enable ? sdsp_state.echo_buffer : sdsp_state.ram;
}

static inline uint16_t sdsp_sample_count(void) /* Number of samples written to output since it was last set, always a multiple of 2. Undefined if more samples were generated than output buffer could hold. */
{
	return sdsp_state.out - sdsp_state.out_begin;
}

/* Emulation */

static inline void sdsp_reset(bool full) /* Resets DSP to power-on state (full) or after reset is pressed (otherwise) */
{
	if (!full)
	{
		sdsp_state.regs[SDSP_R_FLG] = 0xE0;
		sdsp_soft_reset_common();
	}
	else
		sdsp_load();
}

static inline uint8_t sdsp_read(uint16_t addr) /* Reads DSP registers. For accuracy, you must first call sdsp_run() to catch the DSP up to present. */
{
	return sdsp_state.regs[addr];
}

static inline void sdsp_run(int16_t clock_count) /* Runs DSP for specified number of clocks (~1024000 per second). Every 32 clocks a pair of samples is generated. */
{
	if (sdsp_state.is_accurate)
		sdsp_accurate_run(clock_count);
	else
		sdsp_fast_run(clock_count);
}

static inline void sdsp_write(uint16_t addr, uint8_t data) /* Writes DSP registers. For accuracy, you must first call sdsp_run() to catch the DSP up to present. */
{
	if (sdsp_state.is_accurate)
		sdsp_accurate_write(addr, data);
	else
		sdsp_fast_write(addr, data);
}
