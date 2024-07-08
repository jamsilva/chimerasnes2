#pragma once

#include "sdsp.h"

enum
{
	SSMP_CLOCKS_PER_SAMPLE    = 32,
	SSMP_ROM_SIZE             = 0x40,
	SSMP_PORT_COUNT           = 4,
	SSMP_TIMER_COUNT          = 3,
	SSMP_REGISTER_COUNT       = 0x10,
	SSMP_CPU_PAD_FILL         = 0xFF,
	SSMP_ROM_ADDR             = 0xFFC0,
	SSMP_TEMPO_UNIT           = 0x100,
	SSMP_MAX_REG_TIME         = 29,
	SSMP_NO_READ_BEFORE_WRITE = 0x2000 /* If write isn't preceded by read, data has this added to it */
};

enum
{
	SSMP_R_TEST     = 0x0,
	SSMP_R_CONTROL  = 0x1,
	SSMP_R_DSPADDR  = 0x2,
	SSMP_R_DSPDATA  = 0x3,
	SSMP_R_CPUIO0   = 0x4,
	SSMP_R_CPUIO1   = 0x5,
	SSMP_R_CPUIO2   = 0x6,
	SSMP_R_CPUIO3   = 0x7,
	SSMP_R_F8       = 0x8,
	SSMP_R_F9       = 0x9,
	SSMP_R_T0TARGET = 0xA,
	SSMP_R_T1TARGET = 0xB,
	SSMP_R_T2TARGET = 0xC,
	SSMP_R_T0OUT    = 0xD,
	SSMP_R_T1OUT    = 0xE,
	SSMP_R_T2OUT    = 0xF
};

typedef int32_t     ssmp_time_t;     /* 1024000 SPC clocks per second, sample pair every 32 clocks */
typedef ssmp_time_t ssmp_rel_time_t; /* Time relative to m_ssmp_time. Speeds up code a bit by eliminating need to constantly add m_ssmp_time to time from CPU. CPU uses time that ends at 0 to eliminate reloading end time every instruction. It pays off. */

typedef struct
{
	uint8_t         divider;
	uint8_t         enabled;
	uint16_t        counter;
	uint16_t        period;
	uint16_t        prescaler;
	ssmp_rel_time_t next_time; /* time of next event */
} ssmp_timer_t;

typedef struct
{
	BIT(             rom_enabled);
	BIT(             allow_time_overflow);
	BIT(             do_not_clear_cpuio0);
	uint8_t          hi_ram[SSMP_ROM_SIZE];
	uint8_t          rom[SSMP_ROM_SIZE];
	uint8_t          regs[2][SSMP_REGISTER_COUNT];
	uint16_t         extra_clocks;
	uint16_t         tempo;
	ssmp_rel_time_t  sdsp_time;
	ssmp_time_t      ssmp_time;
	sample_t         extra_buf[EXTRA_BUFFER_SIZE];
	ssmp_timer_t     timers[SSMP_TIMER_COUNT];

	struct
	{
		uint8_t  a;
		uint8_t  x;
		uint8_t  y;
		uint8_t  psw;
		uint8_t  sp;
		uint16_t pc;
	} cpu_regs;

	struct /* includes padding to neutralize address overflow */
	{
		uint16_t padding1[0x80];
		uint8_t  ram[0x10000];
		uint16_t padding2[0x80];
	};

	sample_t* buf_begin;
	sample_t* buf_end;
	sample_t* extra_pos;
} ssmp_state_t;

extern ssmp_state_t ssmp_state;

void          ssmp_init            (void);                         /* Must be called once before using */
void          ssmp_set_output      (sample_t* out, uint16_t size); /* Sets destination for output samples */
void          ssmp_reset_common    (uint8_t timer_counter_init);
void          ssmp_cpu_write       (int32_t data, uint16_t addr, ssmp_rel_time_t time);
int32_t       ssmp_cpu_read        (uint16_t addr, ssmp_rel_time_t time);
uint8_t*      ssmp_run_until       (ssmp_time_t end_time);
void          ssmp_end_frame       (ssmp_time_t end_time);         /* Runs SPC to end_time and starts a new time frame at 0 */
void          ssmp_set_tempo       (uint16_t t);                   /* Sets tempo, where tempo_unit = normal, tempo_unit / 2 = half speed, etc. */
ssmp_timer_t* ssmp_run_timer_helper(ssmp_timer_t* t, ssmp_rel_time_t time);

static inline uint16_t ssmp_sample_count(void) /* Number of samples written to output since last set */
{
	return (ssmp_state.extra_clocks >> 4) & ~1;
}

static inline void ssmp_reset(void) /* Resets SPC to power-on state. This resets your output buffer, so you must call set_output() after this. */
{
	memset(ssmp_state.ram, 0xFF, 0x10000);
	ssmp_reset_common(0x0F);
	sdsp_reset();
}

static inline void ssmp_soft_reset(void) /* Emulates pressing reset switch on SNES. This resets your output buffer, so you must call set_output() after this. */
{
	ssmp_reset_common(0);
	sdsp_soft_reset();
}

static inline void ssmp_allow_time_overflow(bool allow)
{
	ssmp_state.allow_time_overflow = allow;
}

static inline void ssmp_do_not_clear_cpuio0(bool do_not_clear)
{
	ssmp_state.do_not_clear_cpuio0 = do_not_clear;
}

/* Emulated port read/write at specified time */

static inline int8_t ssmp_read_port(ssmp_time_t t, uint8_t port)
{
	return ssmp_run_until(t)[port];
}

static inline void ssmp_write_port(ssmp_time_t t, uint8_t port, int8_t byte)
{
	ssmp_run_until(t)[0x10 + port] = byte;
}

/* Sound control */

static inline ssmp_timer_t* ssmp_run_timer(ssmp_timer_t* t, ssmp_rel_time_t time)
{
	if (time >= t->next_time)
		t = ssmp_run_timer_helper(t, time);

	return t;
}
