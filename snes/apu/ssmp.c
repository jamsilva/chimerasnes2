#include "new/ssmp.h"

enum
{
	REGS_OUT,
	REGS_IN
};

ssmp_state_t ssmp_state;

static const int8_t ssmp_reg_times[] =
{-1,  0, -11, -10, -15, -11, -2, -2,  4,  3, 14, 14, 26,  26, 14, 22,
  2,  3,   0,   1, -12,   0,  1,  1,  7,  6, 14, 14, 27,  14, 14, 23,
  5,  6,   3,   4,  -1,   3,  4,  4, 10,  9, 14, 14, 26,  -5, 14, 23,
  8,  9,   6,   7,   2,   6,  7,  7, 13, 12, 14, 14, 27,  -4, 14, 24,
 11, 12,   9,  10,   5,   9, 10, 10, 16, 15, 14, 14, -2,  -4, 14, 24,
 14, 15,  12,  13,   8,  12, 13, 13, 19, 18, 14, 14, -2, -36, 14, 24,
 17, 18,  15,  16,  11,  15, 16, 16, 22, 21, 14, 14, 28,  -3, 14, 25,
 20, 21,  18,  19,  14,  18, 19, 19, 25, 24, 14, 14, 14,  29, 14, 25,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29,
 29, 29,  29,  29,  29,  29, 29, 29, 29, 29, 29, 29, 29,  29, 29, 29};

static const uint8_t ssmp_apu_rom[] =
{0xCD, 0xEF, 0xBD, 0xE8, 0x00, 0xC6, 0x1D, 0xD0,
 0xFC, 0x8F, 0xAA, 0xF4, 0x8F, 0xBB, 0xF5, 0x78,
 0xCC, 0xF4, 0xD0, 0xFB, 0x2F, 0x19, 0xEB, 0xF4,
 0xD0, 0xFC, 0x7E, 0xF4, 0xD0, 0x0B, 0xE4, 0xF5,
 0xCB, 0xF4, 0xD7, 0x00, 0xFC, 0xD0, 0xF3, 0xAB,
 0x01, 0x10, 0xEF, 0x7E, 0xF4, 0x10, 0xEB, 0xBA,
 0xF6, 0xDA, 0x00, 0xBA, 0xF4, 0xC4, 0xF4, 0xDD,
 0x5D, 0xD0, 0xDB, 0x1F, 0x00, 0x00, 0xC0, 0xFF};

static const uint8_t ssmp_cycle_table[] =
{/*      0  1  2  3  4  5  6  7  8  9  A  B  C  D   E  F */
 /* 0 */ 2, 8, 4, 7, 3, 4, 3, 6, 2, 6, 5, 4, 5, 4,  6, 8,
 /* 1 */ 4, 8, 4, 7, 4, 5, 5, 6, 5, 5, 6, 5, 2, 2,  4, 6,
 /* 2 */ 2, 8, 4, 7, 3, 4, 3, 6, 2, 6, 5, 4, 5, 4,  7, 4,
 /* 3 */ 4, 8, 4, 7, 4, 5, 5, 6, 5, 5, 6, 5, 2, 2,  3, 8,
 /* 4 */ 2, 8, 4, 7, 3, 4, 3, 6, 2, 6, 4, 4, 5, 4,  6, 6,
 /* 5 */ 4, 8, 4, 7, 4, 5, 5, 6, 5, 5, 4, 5, 2, 2,  4, 3,
 /* 6 */ 2, 8, 4, 7, 3, 4, 3, 6, 2, 6, 4, 4, 5, 4,  7, 5,
 /* 7 */ 4, 8, 4, 7, 4, 5, 5, 6, 5, 5, 5, 5, 2, 2,  3, 6,
 /* 8 */ 2, 8, 4, 7, 3, 4, 3, 6, 2, 6, 5, 4, 5, 2,  4, 5,
 /* 9 */ 4, 8, 4, 7, 4, 5, 5, 6, 5, 5, 5, 5, 2, 2, 12, 5,
 /* A */ 3, 8, 4, 7, 3, 4, 3, 6, 2, 6, 4, 4, 5, 2,  4, 4,
 /* B */ 4, 8, 4, 7, 4, 5, 5, 6, 5, 5, 5, 5, 2, 2,  3, 4,
 /* C */ 3, 8, 4, 7, 4, 5, 4, 7, 2, 5, 6, 4, 5, 2,  4, 9,
 /* D */ 4, 8, 4, 7, 5, 6, 6, 7, 4, 5, 5, 5, 2, 2,  8, 3,
 /* E */ 2, 8, 4, 7, 3, 4, 3, 6, 2, 4, 5, 3, 4, 3,  4, 0,
 /* F */ 4, 8, 4, 7, 4, 5, 5, 6, 3, 4, 5, 4, 2, 2,  6, 0};

static inline uint16_t if_0_then_256(uint16_t n)
{
	return (uint8_t) ((n) - 1) + 1;
}

/* Timers */

ssmp_timer_t* ssmp_run_timer_helper(ssmp_timer_t* t, ssmp_rel_time_t time)
{
	uint8_t divider;
	uint16_t remain;
	int32_t over, elapsed = ((time - t->next_time) >> t->prescaler) + 1;
	t->next_time += elapsed << t->prescaler;

	if (!t->enabled)
		return t;

	remain = if_0_then_256(t->period - t->divider);
	divider = t->divider + elapsed;
	over = elapsed - remain;

	if (over >= 0)
	{
		int32_t n = QDIV(int32_t, over, t->period);
		t->counter = (t->counter + 1 + n) & 0x0F;
		divider = over - n * t->period;
	}

	t->divider = divider;
	return t;
}

/* ROM */

static inline void ssmp_enable_rom(bool enable)
{
	if (ssmp_state.rom_enabled == enable)
		return;

	ssmp_state.rom_enabled = enable;

	if (enable)
		memcpy(ssmp_state.hi_ram, ssmp_state.ram + SSMP_ROM_ADDR, sizeof(ssmp_state.hi_ram));

	memcpy(ssmp_state.ram + SSMP_ROM_ADDR, (enable ? ssmp_state.rom : ssmp_state.hi_ram), SSMP_ROM_SIZE);
	/* TODO: ROM can still get overwritten when DSP writes to echo buffer */
}

/* DSP */

static inline bool ssmp_run_dsp(ssmp_rel_time_t time, int8_t offset)
{
	int16_t clock_count;
	int16_t count = time - offset - ssmp_state.sdsp_time;

	if (count < 0)
		return false;

	clock_count = (count & ~(SSMP_CLOCKS_PER_SAMPLE - 1)) + SSMP_CLOCKS_PER_SAMPLE;
	ssmp_state.sdsp_time += clock_count;
	sdsp_run(clock_count);
	return true;
}

static inline int32_t ssmp_sdsp_read(ssmp_rel_time_t time)
{
	ssmp_run_dsp(time, ssmp_reg_times[ssmp_state.regs[REGS_OUT][SSMP_R_DSPADDR] & 0x7F]);
	return sdsp_read(ssmp_state.regs[REGS_OUT][SSMP_R_DSPADDR] & 0x7F);
}

static inline void ssmp_sdsp_write(int32_t data, ssmp_rel_time_t time)
{
	ssmp_run_dsp(time, ssmp_reg_times[ssmp_state.regs[REGS_OUT][SSMP_R_DSPADDR]]);

	if (ssmp_state.regs[REGS_OUT][SSMP_R_DSPADDR] <= 0x7F)
		sdsp_write(ssmp_state.regs[REGS_OUT][SSMP_R_DSPADDR], data);
}

/* Read/write handlers are divided into multiple functions to keep rarely-used functionality
 * separate so often-used functionality can be optimized better by the compiler */
static inline void ssmp_cpu_write_smp_reg_helper(int32_t data, ssmp_rel_time_t time, uint16_t addr)
{
	uint8_t i;

	switch (addr)
	{
		case SSMP_R_T0TARGET:
		case SSMP_R_T1TARGET:
		case SSMP_R_T2TARGET:
		{
			ssmp_timer_t* t = ssmp_state.timers + addr - SSMP_R_T0TARGET;
			uint16_t period = if_0_then_256(data);

			if (t->period == period)
				break;

			t = ssmp_run_timer(t, time);
			t->period = period;
			break;
		}
		case SSMP_R_T0OUT:
		case SSMP_R_T1OUT:
		case SSMP_R_T2OUT:
			if (data < (SSMP_NO_READ_BEFORE_WRITE >> 1))
				ssmp_run_timer(ssmp_state.timers + addr - SSMP_R_T0OUT, time - 1)->counter = 0;

			break;
		case SSMP_R_F8: /* Registers that act like RAM */
		case SSMP_R_F9:
			ssmp_state.regs[REGS_IN][addr] = (uint8_t) data;
			break;
		case SSMP_R_TEST:
			break;
		case SSMP_R_CONTROL:
			if (data & 0x10) /* first 2 IO port clears */
			{
				if (!ssmp_state.do_not_clear_cpuio0)
					ssmp_state.regs[REGS_IN][SSMP_R_CPUIO0] = 0;

				ssmp_state.regs[REGS_IN][SSMP_R_CPUIO1] = 0;
			}

			if (data & 0x20) /* last 2 IO port clears */
			{
				ssmp_state.regs[REGS_IN][SSMP_R_CPUIO2] = 0;
				ssmp_state.regs[REGS_IN][SSMP_R_CPUIO3] = 0;
			}

			for (i = 0; i < SSMP_TIMER_COUNT; i++) /* timers */
			{
				ssmp_timer_t* t = ssmp_state.timers + i;
				uint8_t enabled = (data >> i) & 1;

				if (t->enabled == enabled)
					continue;

				t = ssmp_run_timer(t, time);
				t->enabled = enabled;

				if (!enabled)
					continue;

				t->divider = 0;
				t->counter = 0;
			}

			ssmp_enable_rom(data & 0x80);
			break;
	}
}

static inline void ssmp_cpu_write_smp_reg(int32_t data, ssmp_rel_time_t time, uint16_t addr)
{
	if (likely(addr == SSMP_R_DSPDATA)) /* 99% */
		ssmp_sdsp_write(data, time);
	else
		ssmp_cpu_write_smp_reg_helper(data, time, addr);
}

static inline void ssmp_cpu_write_high(int32_t data, int32_t i)
{
	ssmp_state.hi_ram[i] = (uint8_t) data;

	if (ssmp_state.rom_enabled)
		ssmp_state.ram[i + SSMP_ROM_ADDR] = ssmp_state.rom[i]; /* restore overwritten ROM */
}

void ssmp_cpu_write(int32_t data, uint16_t addr, ssmp_rel_time_t time)
{
	int32_t reg = addr - 0xF0;
	ssmp_state.ram[addr] = (uint8_t) data;

	if (reg < 0) /* 36% */
		return;

	if (likely(reg < SSMP_REGISTER_COUNT)) /* $F0-$FF; 87% */
	{
		ssmp_state.regs[REGS_OUT][reg] = (uint8_t) data;

		if (reg != SSMP_R_DSPADDR && (reg < SSMP_R_CPUIO0 || reg > SSMP_R_CPUIO3)) /* Registers other than $F2 and $F4-$F7; 36% */
			ssmp_cpu_write_smp_reg(data, time, reg);
	}
	else /* High mem/address wrap-around */
	{
		reg = addr - SSMP_ROM_ADDR;

		if (unlikely(reg >= 0)) /* 1% in IPL ROM area or address wrapped around */
			ssmp_cpu_write_high(data, reg);
	}
}

static inline int32_t ssmp_cpu_read_smp_reg(int32_t reg, ssmp_rel_time_t time)
{
	if (likely((uint32_t) (reg - SSMP_R_DSPADDR) > 1)) /* 96% not SSMP_R_DSPADDR or SSMP_R_DSPDATA */
		return ssmp_state.regs[REGS_IN][reg];

	if ((uint32_t) reg == SSMP_R_DSPDATA)
		return ssmp_sdsp_read(time);

	return ssmp_state.regs[REGS_OUT][SSMP_R_DSPADDR];
}

int32_t ssmp_cpu_read(uint16_t addr, ssmp_rel_time_t time)
{
	int32_t reg;

	if (likely(addr < 0xF0 || (uint32_t) (addr - 0x100) < 0xFF00)) /* RAM; 87% */
		return ssmp_state.ram[addr];

	reg = addr - (SSMP_R_T0OUT + 0xF0);

	if (likely((uint32_t) reg < SSMP_TIMER_COUNT)) /* Timers; 90% */
	{
		int32_t result;
		ssmp_timer_t* t = ssmp_run_timer(ssmp_state.timers + reg, time);
		result = t->counter;
		t->counter = 0;
		return result;
	}

	if (reg < 0) /* Other registers; 10% */
		return ssmp_cpu_read_smp_reg(reg + SSMP_R_T0OUT, time);

	return ssmp_cpu_read(addr - 0x10000, time); /* 1% */
}

/* Run */

static inline uint32_t ssmp_cpu_read_timer(const uint8_t* ram, ssmp_rel_time_t time, int32_t addr) /* timers are by far the most common thing read from dp */
{
	int32_t i, ti = addr - (SSMP_R_T0OUT + 0xF0);

	if (likely((uint32_t) ti < SSMP_TIMER_COUNT))
	{
		ssmp_timer_t* t = ssmp_run_timer(ssmp_state.timers + ti, time);
		uint32_t out = t->counter;
		t->counter = 0;
		return out;
	}

	i = addr - 0xF0;

	if ((uint32_t) i < 0x10)
		return ssmp_cpu_read_smp_reg(i, time);
	else
		return ram[addr];
}

static inline uint16_t read_prog16(const uint8_t* ram, uint16_t addr)
{
	return Read16u(ram + addr);
}

static inline void ssmp_push8(uint8_t* ram, uint8_t* sp, uint8_t data)
{
	ram[*sp + 0x100] = data;
	--*sp;
}

static inline void ssmp_push16(uint8_t* ram, uint8_t* sp, uint16_t data)
{
	Write16u(ram + *sp + 0x100 - 1, data);
	*sp -= 2;
}

static inline uint8_t ssmp_pop8(const uint8_t* ram, uint8_t* sp)
{
	++*sp;
	return ram[*sp + 0x100];
}

static inline uint16_t ssmp_pop16(const uint8_t* ram, uint8_t* sp)
{
	*sp += 2;
	return Read16u(ram + *sp + 0x100 - 1);
}

static inline uint32_t ssmp_cpu_mem_bit(const uint8_t* ram, uint16_t pc, ssmp_rel_time_t rel_time)
{
	uint16_t addr = read_prog16(ram, pc);
	uint32_t t = ssmp_cpu_read(addr & 0x1FFF, rel_time) >> (addr >> 13);
	return (t << 8) & 0x100;
}

/* Hex value in name to clarify code and bit shifting.
 * Flag stored in indicated variable during emulation */
enum
{
	N80         = 0x80, /* nz  */
	V40         = 0x40, /* psw */
	P20         = 0x20, /* dp  */
	B10         = 0x10, /* psw */
	H08         = 0x08, /* psw */
	I04         = 0x04, /* psw */
	Z02         = 0x02, /* nz  */
	C01         = 0x01, /* c   */
	NZ_NEG_MASK = 0x880 /* either bit set indicates N flag set */
};

static inline int32_t ssmp_get_psw(int32_t psw, int32_t c, int32_t dp, int32_t nz)
{
	int32_t out = psw & ~(N80 | P20 | Z02 | C01);
	out |=  (c  >> 8) & C01;
	out |=  (dp >> 3) & P20;
	out |= ((nz >> 4) | nz) & N80;

	if (!(uint8_t) nz)
		out |= Z02;

	return out;
}

static inline void ssmp_set_psw(int32_t* psw, int32_t* c, int32_t* dp, int32_t* nz, int32_t in)
{
	*psw =   in;
	*c   =   in << 8;
	*dp  =  (in << 3) & 0x100;
	*nz  = ((in << 4) & 0x800) | (~in & Z02);
}

static inline void ssmp_branch(uint16_t* pc, int8_t data, ssmp_rel_time_t* rel_time, bool cond)
{
	++*pc;

	if (cond)
		*pc += (int8_t) data;
	else
		*rel_time -= 2;
}

static inline void ssmp_cbranch(uint16_t* pc, const uint8_t* ram, ssmp_rel_time_t* rel_time, bool cond)
{
	++*pc;

	if (cond)
		*pc += (int8_t) ram[*pc];
	else
		*rel_time -= 2;

	++*pc;
}

#define CASE_SELF(n) \
	case n:

#define CASE_SELF_AND_PLUS0x20(n) \
	case n:                       \
	case n + 0x20:

#define WITH_DP(op, CASE) \
	fallthrough();        \
	CASE(op - 0x04) /* dp */

#define WITHOUT_DP(op, CASE) \
	/* nothing */

/* Define common address modes based on opcode for immediate mode.
 * Execution ends with data set to the address of the operand. */
#define ADDR_MODES(op, CASE, DP)                              \
	CASE(op - 0x02)                              /* (X) */    \
		data = x + dp;                                        \
		pc--;                                                 \
		goto end_##op;                                        \
	CASE(op + 0x0F)                              /* (dp)+Y */ \
		data = read_prog16(ram, data + dp) + y;               \
		goto end_##op;                                        \
	CASE(op - 0x01)                              /* (dp+X) */ \
		data = read_prog16(ram, ((uint8_t) (data + x)) + dp); \
		goto end_##op;                                        \
	CASE(op + 0x0E)                              /* abs+Y */  \
		data += y;                                            \
		goto abs_##op;                                        \
	CASE(op + 0x0D)                              /* abs+X */  \
		data += x;                                            \
		fallthrough();                                        \
	CASE(op - 0x03)                              /* abs */    \
	abs_##op:                                                 \
		data += 0x100 * ram[++pc];                            \
		goto end_##op;                                        \
	CASE(op + 0x0C)                              /* dp+X */   \
		data = (uint8_t) (data + x);                          \
	DP(op, CASE)                                              \
		data += dp;                                           \
	end_##op:

#define LOGICAL_OP(op, func)                               \
	ADDR_MODES(op, CASE_SELF, WITH_DP)         /* addr */  \
		data = ssmp_cpu_read(data, rel_time);              \
		fallthrough();                                     \
	case op:                                   /* imm */   \
		nz = a func## = data;                              \
		pc++;                                              \
		continue;                                          \
	case op + 0x11:                            /* X,Y */   \
		data = ssmp_cpu_read(dp + y, rel_time - 2);        \
		uaddr = x + dp;                                    \
		goto addr_##op;                                    \
	case op + 0x01:                            /* dp,dp */ \
		data = ssmp_cpu_read(dp + data, rel_time - 3);     \
		fallthrough();                                     \
	case op + 0x10:                            /*dp,imm*/  \
	{                                                      \
		uint16_t uaddr2 = pc + 1;                          \
		pc += 2;                                           \
		uaddr = ram[uaddr2] + dp;                          \
	}                                                      \
	addr_##op:                                             \
		nz = data func ssmp_cpu_read(uaddr, rel_time - 1); \
		ssmp_cpu_write(nz, uaddr, rel_time);               \
		continue;

static inline void ssmp_check_idle(uint16_t opcode_pc, uint16_t target_pc, ssmp_rel_time_t* rel_time, uint16_t* idle_pc, uint8_t* idle_hits, bool* idle_polled)
{
	if (!*idle_polled || target_pc > opcode_pc)
	{
		*idle_polled = false;
		*idle_hits = 0;
		return;
	}

	if (opcode_pc == *idle_pc)
	{
		if (++(*idle_hits) >= 2)
		{
			ssmp_rel_time_t wake = 0;

			for (int32_t ti = 0; ti < SSMP_TIMER_COUNT; ti++)
			{
				if (ssmp_state.timers[ti].enabled && ssmp_state.timers[ti].next_time < wake)
					wake = ssmp_state.timers[ti].next_time;
			}

			if (wake > *rel_time)
				*rel_time = wake;

			*idle_hits = 0;
		}
	}
	else
	{
		*idle_pc = opcode_pc;
		*idle_hits = 1;
	}

	*idle_polled = false;
}

uint8_t* ssmp_run_until(ssmp_time_t end_time)
{
	uint8_t* ram = ssmp_state.ram;
	uint16_t pc  = ssmp_state.cpu_regs.pc;
	uint8_t  sp  = ssmp_state.cpu_regs.sp;
	uint8_t  a   = ssmp_state.cpu_regs.a;
	uint8_t  x   = ssmp_state.cpu_regs.x;
	uint8_t  y   = ssmp_state.cpu_regs.y;
	uint8_t  opcode;
	int32_t  psw, c, nz, dp, i, temp, addr;
	uint32_t data, utemp, uaddr;
	uint16_t idle_pc = 0xffff;
	uint8_t  idle_hits = 0;
	bool     idle_polled = false;
	ssmp_rel_time_t rel_time = ssmp_state.ssmp_time - end_time;
	ssmp_state.ssmp_time  = end_time;
	ssmp_state.sdsp_time += rel_time;
	ssmp_state.timers[0].next_time += rel_time;
	ssmp_state.timers[1].next_time += rel_time;
	ssmp_state.timers[2].next_time += rel_time;
	ssmp_set_psw(&psw, &c, &dp, &nz, ssmp_state.cpu_regs.psw);

	do /* Main loop */
	{
		uint16_t opcode_pc = pc;
		opcode = ram[pc];

		if (ssmp_state.allow_time_overflow && rel_time >= 0)
			break;

		rel_time += ssmp_cycle_table[opcode];

		if (unlikely(rel_time > 0 && !ssmp_state.allow_time_overflow))
		{
			rel_time -= ssmp_cycle_table[opcode]; /* undo partial execution of opcode */
			break;
		}

		data = ram[++pc]; /* TODO: if PC is at end of memory, this will get wrong operand (very obscure) */

		switch (opcode)
		{
			/* Common instructions */
			case 0xF0: /* BEQ; 89% taken */
				ssmp_branch(&pc, data, &rel_time, likely(!(uint8_t) nz));
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0xD0: /* BNE */
				ssmp_branch(&pc, data, &rel_time,  (uint8_t) nz);
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x3F: /* CALL */
				addr = pc + 2;
				pc = read_prog16(ram, pc);
				ssmp_push16(ram, &sp, addr);
				continue;
			case 0x6F: /* RET */
				pc = ssmp_pop16(ram, &sp);
				continue;
			case 0xE4: /* MOV a,dp; 80% from timer */
				++pc;
				a = nz = ssmp_cpu_read_timer(ram, rel_time, dp + data);
				idle_polled = true;
				continue;
			case 0xFA: /* MOV dp,dp */
				temp = (int32_t) ssmp_cpu_read_timer(ram, rel_time - 2, dp + data);
				data = temp + SSMP_NO_READ_BEFORE_WRITE;
				fallthrough();
			case 0x8F: /* MOV dp,#imm */
				temp = ram[pc + 1];
				i = dp + temp;
				pc += 2;
				idle_polled = false;
				idle_hits = 0;
				ram[i] = (uint8_t) data;
				i -= 0xF0;

				if (likely((uint32_t) i < 0x10)) /* 76% */
				{
					ssmp_state.regs[REGS_OUT][i] = (uint8_t) data;

					if (unlikely(i != SSMP_R_DSPADDR && (i < SSMP_R_CPUIO0 || i > SSMP_R_CPUIO3))) /* 12%; Registers other than $F2 and $F4-$F7 */
						ssmp_cpu_write_smp_reg(data, rel_time, i);
				}

				continue;
			case 0xC4: /* MOV dp,a */
				i = dp + data;
				++pc;
				idle_polled = false;
				idle_hits = 0;
				ram[i] = (uint8_t) a;
				i -= 0xF0;

				if (unlikely((uint32_t) i < 0x10)) /* 39% */
				{
					ssmp_state.regs[REGS_OUT][i] = (uint8_t) a;
					ssmp_cpu_write_smp_reg(a, rel_time, i);
				}

				continue;
			/* 1. 8-bit Data Transmission Commands. Group 1 */
			ADDR_MODES(0xE8, CASE_SELF, WITHOUT_DP) /* MOV A,addr */
				a = nz = ssmp_cpu_read(data, rel_time);
				pc++;
				continue;
			case 0xBF: /* MOV A,(X)+ */
				temp = x + dp;
				x = (uint8_t) (x + 1);
				a = nz = ssmp_cpu_read(temp, rel_time - 1);
				continue;
			case 0xE8: /* MOV A,imm */
				a = data;
				nz = data;
				pc++;
				continue;
			case 0xF9: /* MOV X,dp+Y */
				data = (uint8_t) (data + y);
				fallthrough();
			case 0xF8: /* MOV X,dp */
				x = nz = ssmp_cpu_read_timer(ram, rel_time, dp + data);
				pc++;
				idle_polled = true;
				continue;
			case 0xE9: /* MOV X,abs */
				data = read_prog16(ram, pc++);
				data = ssmp_cpu_read(data, rel_time);
				fallthrough();
			case 0xCD: /* MOV X,imm */
				x = data;
				nz = data;
				pc++;
				continue;
			case 0xFB: /* MOV Y,dp+X */
				data = (uint8_t) (data + x);
				fallthrough();
			case 0xEB: /* MOV Y,dp; 70% from timer */
				pc++;
				y = nz = ssmp_cpu_read_timer(ram, rel_time, dp + data);
				idle_polled = true;
				continue;
			case 0xEC: /* MOV Y,abs */
				temp = read_prog16(ram, pc);
				pc += 2;
				y = nz = ssmp_cpu_read_timer(ram, rel_time, temp);
				idle_polled = true;
				continue;
			case 0x8D: /* MOV Y,imm */
				y = data;
				nz = data;
				pc++;
				continue;
			/* 2. 8-bit Data Transmission Commands. Group 2 */
			ADDR_MODES(0xC8, CASE_SELF, WITHOUT_DP) /* MOV addr,A */
				ssmp_cpu_write(a, data, rel_time);
				idle_polled = false;
				idle_hits = 0;
				pc++;
				continue;
			case 0xCC: /* MOV abs,Y */
				temp = y;
				goto mov_abs_temp;
			case 0xC9: /* MOV abs,X */
				temp = x;
			mov_abs_temp:
				ssmp_cpu_write(temp, read_prog16(ram, pc), rel_time);
				idle_polled = false;
				idle_hits = 0;
				pc += 2;
				continue;
			case 0xD9: /* MOV dp+Y,X */
				data = (uint8_t) (data + y);
				fallthrough();
			case 0xD8: /* MOV dp,X */
				ssmp_cpu_write(x, data + dp, rel_time);
				idle_polled = false;
				idle_hits = 0;
				pc++;
				continue;
			case 0xDB: /* MOV dp+X,Y */
				data = (uint8_t) (data + x);
				fallthrough();
			case 0xCB: /* MOV dp,Y */
				ssmp_cpu_write(y, data + dp, rel_time);
				idle_polled = false;
				idle_hits = 0;
				pc++;
				continue;
			/* 3. 8-bit Data Transmission Commands. Group 3 */
			case 0x7D: /* MOV A,X */
				a = x;
				nz = x;
				continue;
			case 0xDD: /* MOV A,Y */
				a = y;
				nz = y;
				continue;
			case 0x5D: /* MOV X,A */
				x = a;
				nz = a;
				continue;
			case 0xFD: /* MOV Y,A */
				y = a;
				nz = a;
				continue;
			case 0x9D: /* MOV X,SP */
				x = nz = sp;
				continue;
			case 0xBD: /* MOV SP,X */
				sp = x;
				continue;
			case 0xAF: /* MOV (X)+,A */
				ssmp_cpu_write(a + SSMP_NO_READ_BEFORE_WRITE, dp + x, rel_time);
				idle_polled = false;
				idle_hits = 0;
				x = (uint8_t) (x + 1);
				continue;
			/* 5. 8-bit Logic Operation Commands */
			LOGICAL_OP(0x28, &) /* AND */
			LOGICAL_OP(0x08, |) /* OR */
			LOGICAL_OP(0x48, ^) /* EOR */
			/* 4. 8-bit Arithmetic Operation Commands */
			ADDR_MODES(0x68, CASE_SELF, WITH_DP) /* CMP addr */
				data = ssmp_cpu_read(data, rel_time);
				fallthrough();
			case 0x68: /* CMP imm */
				nz = a - data;
				c = ~nz;
				nz &= 0xFF;
				pc++;
				continue;
			case 0x79: /* CMP (X),(Y) */
				data = ssmp_cpu_read(dp + y, rel_time - 2);
				nz = ssmp_cpu_read(dp + x, rel_time - 1) - data;
				c = ~nz;
				nz &= 0xFF;
				continue;
			case 0x69: /* CMP dp,dp */
				data = ssmp_cpu_read(dp + data, rel_time - 3);
				fallthrough();
			case 0x78: /* CMP dp,imm */
				nz = ssmp_cpu_read(dp + ram[++pc], rel_time - 1) - data;
				c = ~nz;
				nz &= 0xFF;
				pc++;
				continue;
			case 0x3E: /* CMP X,dp */
				data += dp;
				goto cmp_x_addr;
			case 0x1E: /* CMP X,abs */
				data = read_prog16(ram, pc);
				pc++;
			cmp_x_addr:
				data = ssmp_cpu_read(data, rel_time);
				fallthrough();
			case 0xC8: /* CMP X,imm */
				nz = x - data;
				c = ~nz;
				nz &= 0xFF;
				pc++;
				continue;
			case 0x7E: /* CMP Y,dp */
				data += dp;
				goto cmp_y_addr;
			case 0x5E: /* CMP Y,abs */
				data = read_prog16(ram, pc);
				pc++;
			cmp_y_addr:
				data = ssmp_cpu_read(data, rel_time);
				fallthrough();
			case 0xAD: /* CMP Y,imm */
				nz = y - data;
				c = ~nz;
				nz &= 0xFF;
				pc++;
				continue;
			case 0xB9: /* SBC (x),(y) */
			case 0x99: /* ADC (x),(y) */
				pc--; /* compensate for inc later */
				data = ssmp_cpu_read(dp + y, rel_time - 2);
				addr = x + dp;
				goto adc_addr;
			case 0xA9: /* SBC dp,dp */
			case 0x89: /* ADC dp,dp */
				data = ssmp_cpu_read(dp + data, rel_time - 3);
				fallthrough();
			case 0xB8: /* SBC dp,imm */
			case 0x98: /* ADC dp,imm */
				addr = ram[++pc] + dp;
			adc_addr:
				nz = ssmp_cpu_read(addr, rel_time - 1);
				goto adc_data;
			/* catch ADC and SBC together, then decode later based on operand */
			ADDR_MODES(0x88, CASE_SELF_AND_PLUS0x20, WITH_DP) /* ADC/SBC addr */
				data = ssmp_cpu_read(data, rel_time);
				fallthrough();
			case 0xA8: /* SBC imm */
			case 0x88: /* ADC imm */
				addr = -1; /* A */
				nz = a;
			adc_data:
			{
				int32_t flags;

				if (opcode >= 0xA0) /* SBC */
					data ^= 0xFF;

				flags = data ^ nz;
				nz += data + (c >> 8 & 1);
				flags ^= nz;
				psw = (psw & ~(V40 | H08)) | (flags >> 1 & H08) | ((flags + 0x80) >> 2 & V40);
				c = nz;

				if (addr < 0)
					a = (uint8_t) nz;
				else
					ssmp_cpu_write(nz, addr, rel_time);

				pc++;
				continue;
			}
			/* 6. Addition & Subtraction Commands */
			case 0xBC: /* INC A */
				nz = a + 1;
				a = (uint8_t) nz;
				continue;
			case 0x3D: /* INC X */
				nz = x + 1;
				x = (uint8_t) nz;
				continue;
			case 0xFC: /* INC Y */
				nz = y + 1;
				y = (uint8_t) nz;
				continue;
			case 0x9C: /* DEC A */
				nz = a - 1;
				a = (uint8_t) nz;
				continue;
			case 0x1D: /* DEC X */
				nz = x - 1;
				x = (uint8_t) nz;
				continue;
			case 0xDC: /* DEC Y */
				nz = y - 1;
				y = (uint8_t) nz;
				continue;
			case 0x9B: /* DEC dp+X */
			case 0xBB: /* INC dp+X */
				data = (uint8_t) (data + x);
				fallthrough();
			case 0x8B: /* DEC dp */
			case 0xAB: /* INC dp */
				data += dp;
				goto inc_abs;
			case 0x8C: /* DEC abs */
			case 0xAC: /* INC abs */
				data = read_prog16(ram, pc);
				pc++;
			inc_abs:
				nz = (opcode >> 4 & 2) - 1;
				nz += ssmp_cpu_read(data, rel_time - 1);
				ssmp_cpu_write(nz, data, rel_time);
				pc++;
				continue;
			/* 7. Shift, Rotation Commands */
			case 0x5C: /* LSR A */
				c = 0;
				fallthrough();
			case 0x7C: /* ROR A */
				nz = (c >> 1 & 0x80) | (a >> 1);
				c = a << 8;
				a = nz;
				continue;
			case 0x1C: /* ASL A */
				c = 0;
				fallthrough();
			case 0x3C: /* ROL A */
				temp = c >> 8 & 1;
				c = a << 1;
				nz = c | temp;
				a = (uint8_t) nz;
				continue;
			case 0x0B: /* ASL dp */
				c = 0;
				data += dp;
				goto rol_mem;
			case 0x1B: /* ASL dp+X */
				c = 0;
				fallthrough();
			case 0x3B: /* ROL dp+X */
				data = (uint8_t) (data + x);
				fallthrough();
			case 0x2B: /* ROL dp */
				data += dp;
				goto rol_mem;
			case 0x0C: /* ASL abs */
				c = 0;
				fallthrough();
			case 0x2C: /* ROL abs */
				data = read_prog16(ram, pc);
				pc++;
			rol_mem:
				nz = c >> 8 & 1;
				c = ssmp_cpu_read(data, rel_time - 1) << 1;
				nz |= c;
				ssmp_cpu_write(nz, data, rel_time);
				pc++;
				continue;
			case 0x4B: /* LSR dp */
				c = 0;
				data += dp;
				goto ror_mem;
			case 0x5B: /* LSR dp+X */
				c = 0;
				fallthrough();
			case 0x7B: /* ROR dp+X */
				data = (uint8_t) (data + x);
				fallthrough();
			case 0x6B: /* ROR dp */
				data += dp;
				goto ror_mem;
			case 0x4C: /* LSR abs */
				c = 0;
				fallthrough();
			case 0x6C: /* ROR abs */
				data = read_prog16(ram, pc);
				pc++;
			ror_mem:
				temp = ssmp_cpu_read(data, rel_time - 1);
				nz = (c >> 1 & 0x80) | (temp >> 1);
				c = temp << 8;
				ssmp_cpu_write(nz, data, rel_time);
				pc++;
				continue;
			case 0x9F: /* XCN */
				nz = a = (a >> 4) | (uint8_t) (a << 4);
				continue;
			/* 8. 16-bit Transmission Commands */
			case 0xBA: /* MOVW YA,dp */
				a = ssmp_cpu_read(dp + data, rel_time - 2);
				nz = (a & 0x7F) | (a >> 1);
				y = ssmp_cpu_read(dp + (uint8_t) (data + 1), rel_time);
				nz |= y;
				pc++;
				continue;
			case 0xDA: /* MOVW dp,YA */
				ssmp_cpu_write(a, dp + data, rel_time - 1);
				ssmp_cpu_write(y + SSMP_NO_READ_BEFORE_WRITE, dp + (uint8_t) (data + 1), rel_time);
				idle_polled = false;
				idle_hits = 0;
				pc++;
				continue;
			/* 9. 16-bit Operation Commands */
			case 0x3A: /* INCW dp */
			case 0x1A: /* DECW dp */
				/* low byte */
				data += dp;
				temp = ssmp_cpu_read(data, rel_time - 3);
				temp += (opcode >> 4 & 2) - 1; /* +1 for INCW, -1 for DECW */
				nz = ((temp >> 1) | temp) & 0x7F;
				ssmp_cpu_write(temp, data, rel_time - 2);
				/* high byte */
				data = (uint8_t) (data + 1) + dp;
				temp = (uint8_t) ((temp >> 8) + ssmp_cpu_read(data, rel_time - 1));
				nz |= temp;
				ssmp_cpu_write(temp, data, rel_time);
				pc++;
				continue;
			case 0x7A: /* ADDW YA,dp */
			case 0x9A: /* SUBW YA,dp */
			{
				int32_t lo = ssmp_cpu_read(dp + data, rel_time - 2);
				int32_t hi = ssmp_cpu_read(dp + (uint8_t) (data + 1), rel_time);
				int32_t result, flags;

				if (opcode == 0x9A) /* SUBW */
				{
					lo = (lo ^ 0xFF) + 1;
					hi ^= 0xFF;
				}

				lo += a;
				result = y + hi + (lo >> 8);
				flags = hi ^ y ^ result;
				psw = (psw & ~(V40 | H08)) | (flags >> 1 & H08) | ((flags + 0x80) >> 2 & V40);
				c = result;
				a = (uint8_t) lo;
				result = (uint8_t) result;
				y = result;
				nz = (((lo >> 1) | lo) & 0x7F) | result;
				pc++;
				continue;
			}
			case 0x5A: /* CMPW YA,dp */
				temp = a - ssmp_cpu_read(dp + data, rel_time - 1);
				nz = ((temp >> 1) | temp) & 0x7F;
				temp = y + (temp >> 8);
				temp -= ssmp_cpu_read(dp + (uint8_t) (data + 1), rel_time);
				nz |= temp;
				c = ~temp;
				nz &= 0xFF;
				pc++;
				continue;
			/* 10. Multiplication & Division Commands */
			case 0xCF: /* MUL YA */
				utemp = y * a;
				a = (uint8_t) utemp;
				nz = ((utemp >> 1) | utemp) & 0x7F;
				y = (uint8_t) (utemp >> 8);
				nz |= y;
				continue;
			case 0x9E: /* DIV YA,X */
			{
				uint32_t ya = (y << 8) | a;
				psw &= ~(H08 | V40);

				if (y >= x)
					psw |= V40;

				if ((y & 15) >= (x & 15))
					psw |= H08;

				if (y < x * 2)
				{
					a = QDIV(uint8_t, ya, x);
					y = ya - a * x;
				}
				else
				{
					uint32_t divisor = 256 - x;
					uint32_t numerator = ya - x * 0x200;
					uint32_t quotient = QDIV(uint8_t, numerator, divisor);
					uint8_t remainder = (uint8_t) (numerator - quotient * divisor);
					a = 255 - quotient;
					y = x + remainder;
				}

				nz = (uint8_t) a;
				continue;
			}
			/* 11. Decimal Compensation Commands */
			case 0xDF: /* DAA */
				if (a > 0x99 || c & 0x100)
				{
					a += 0x60;
					c  = 0x100;
				}

				if ((a & 0x0F) > 9 || psw & H08)
					a += 0x06;

				nz = a;
				continue;
			case 0xBE: /* DAS */
				if (a > 0x99 || !(c & 0x100))
				{
					a -= 0x60;
					c  = 0;
				}

				if ((a & 0x0F) > 9 || !(psw & H08))
					a -= 0x06;

				nz = a;
				continue;
			/* 12. Branching Commands */
			case 0x2F: /* BRA rel */
				pc += 1 + (int8_t) data;
				continue;
			case 0x30: /* BMI */
				ssmp_branch(&pc, data, &rel_time,   nz & NZ_NEG_MASK);
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x10: /* BPL */
				ssmp_branch(&pc, data, &rel_time, !(nz & NZ_NEG_MASK));
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0xB0: /* BCS */
				ssmp_branch(&pc, data, &rel_time,   c & 0x100);
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x90: /* BCC */
				ssmp_branch(&pc, data, &rel_time, !(c & 0x100));
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x70: /* BVS */
				ssmp_branch(&pc, data, &rel_time,   psw & V40);
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x50: /* BVC */
				ssmp_branch(&pc, data, &rel_time, !(psw & V40));
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x03: /* BBS dp.bit,rel */
			case 0x23:
			case 0x43:
			case 0x63:
			case 0x83:
			case 0xA3:
			case 0xC3:
			case 0xE3:
				ssmp_cbranch(&pc, ram, &rel_time, ssmp_cpu_read(dp + data, rel_time - 4) >> (opcode >> 5) & 1);
				idle_polled = true;
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x13: /* BBC dp.bit,rel */
			case 0x33:
			case 0x53:
			case 0x73:
			case 0x93:
			case 0xB3:
			case 0xD3:
			case 0xF3:
				ssmp_cbranch(&pc, ram, &rel_time, !(ssmp_cpu_read(dp + data, rel_time - 4) >> (opcode >> 5) & 1));
				idle_polled = true;
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0xDE: /* CBNE dp+X,rel */
				data = (uint8_t) (data + x);
				fallthrough();
			case 0x2E: /* CBNE dp,rel; 61% from timer */
				temp = (int32_t) ssmp_cpu_read_timer(ram, rel_time - 4, dp + data);
				ssmp_cbranch(&pc, ram, &rel_time, temp != a);
				idle_polled = true;
				ssmp_check_idle(opcode_pc, pc, &rel_time, &idle_pc, &idle_hits, &idle_polled);
				continue;
			case 0x6E: /* DBNZ dp,rel */
				utemp = ssmp_cpu_read(dp + data, rel_time - 4) - 1;
				ssmp_cpu_write(utemp + SSMP_NO_READ_BEFORE_WRITE, dp + (uint8_t) data, rel_time - 3);
				ssmp_cbranch(&pc, ram, &rel_time, utemp);
				continue;
			case 0xFE: /* DBNZ Y,rel */
				y = (uint8_t) (y - 1);
				ssmp_branch(&pc, data, &rel_time, y);
				continue;
			case 0x1F: /* JMP [abs+X] */
				pc = read_prog16(ram, pc) + x;
				fallthrough();
			case 0x5F: /* JMP abs */
				pc = read_prog16(ram, pc);
				continue;
			/* 13. Sub-routine Call/Return Commands */
			case 0x0F: /* BRK */
				addr = pc;
				pc = read_prog16(ram, 0xFFDE); /* vector address verified */
				ssmp_push16(ram, &sp, addr);
				temp = ssmp_get_psw(psw, c, dp, nz);
				psw = (psw | B10) & ~I04;
				ssmp_push8(ram, &sp, temp);
				continue;
			case 0x4F: /* PCALL offset */
				addr = pc + 1;
				pc = 0xFF00 | data;
				ssmp_push16(ram, &sp, addr);
				continue;
			case 0x01: /* TCALL n */
			case 0x11:
			case 0x21:
			case 0x31:
			case 0x41:
			case 0x51:
			case 0x61:
			case 0x71:
			case 0x81:
			case 0x91:
			case 0xA1:
			case 0xB1:
			case 0xC1:
			case 0xD1:
			case 0xE1:
			case 0xF1:
				addr = pc;
				pc = read_prog16(ram, 0xFFDE - (opcode >> 3));
				ssmp_push16(ram, &sp, addr);
				continue;
			/* 14. Stack Operation Commands */
			case 0x7F: /* RET1 */
				temp = ssmp_pop8(ram, &sp);
				pc = ssmp_pop16(ram, &sp);
				goto set_psw;
			case 0x8E: /* POP PSW */
				temp = ssmp_pop8(ram, &sp);
			set_psw:
				ssmp_set_psw(&psw, &c, &dp, &nz, temp);
				continue;
			case 0x0D: /* PUSH PSW */
				temp = ssmp_get_psw(psw, c, dp, nz);
				ssmp_push8(ram, &sp, temp);
				continue;
			case 0x2D: /* PUSH A */
				ssmp_push8(ram, &sp, a);
				continue;
			case 0x4D: /* PUSH X */
				ssmp_push8(ram, &sp, x);
				continue;
			case 0x6D: /* PUSH Y */
				ssmp_push8(ram, &sp, y);
				continue;
			case 0xAE: /* POP A */
				a = ssmp_pop8(ram, &sp);
				continue;
			case 0xCE: /* POP X */
				x = ssmp_pop8(ram, &sp);
				continue;
			case 0xEE: /* POP Y */
				y = ssmp_pop8(ram, &sp);
				continue;
			/* 15. Bit Operation Commands */
			case 0x02: /* SET1 */
			case 0x22:
			case 0x42:
			case 0x62:
			case 0x82:
			case 0xA2:
			case 0xC2:
			case 0xE2:
			case 0x12: /* CLR1 */
			case 0x32:
			case 0x52:
			case 0x72:
			case 0x92:
			case 0xB2:
			case 0xD2:
			case 0xF2:
			{
				int32_t bit = 1 << (opcode >> 5);
				int32_t mask = ~bit;

				if (opcode & 0x10)
					bit = 0;

				data += dp;
				ssmp_cpu_write((ssmp_cpu_read(data, rel_time - 1) & mask) | bit, data, rel_time);
				pc++;
				continue;
			}
			case 0x0E: /* TSET1 abs */
			case 0x4E: /* TCLR1 abs */
				data = read_prog16(ram, pc);
				pc += 2;
				utemp = ssmp_cpu_read(data, rel_time - 2);
				nz = (uint8_t) (a - utemp);
				utemp &= ~a;

				if (opcode == 0x0E)
					utemp |= a;

				ssmp_cpu_write(utemp, data, rel_time);
				continue;
			case 0x4A: /* AND1 C,messmp_state.bit */
				c &= ssmp_cpu_mem_bit(ram, pc, rel_time);
				pc += 2;
				continue;
			case 0x6A: /* AND1 C,/messmp_state.bit */
				c &= ~ssmp_cpu_mem_bit(ram, pc, rel_time);
				pc += 2;
				continue;
			case 0x0A: /* OR1 C,messmp_state.bit */
				c |= ssmp_cpu_mem_bit(ram, pc, rel_time - 1);
				pc += 2;
				continue;
			case 0x2A: /* OR1 C,/messmp_state.bit */
				c |= ~ssmp_cpu_mem_bit(ram, pc, rel_time - 1);
				pc += 2;
				continue;
			case 0x8A: /* EOR1 C,messmp_state.bit */
				c ^= ssmp_cpu_mem_bit(ram, pc, rel_time - 1);
				pc += 2;
				continue;
			case 0xEA: /* NOT1 messmp_state.bit */
				data = read_prog16(ram, pc);
				pc += 2;
				utemp = ssmp_cpu_read(data & 0x1FFF, rel_time - 1);
				utemp ^= 1 << (data >> 13);
				ssmp_cpu_write(utemp, data & 0x1FFF, rel_time);
				continue;
			case 0xCA: /* MOV1 messmp_state.bit,C */
			{
				uint32_t bit;
				data = read_prog16(ram, pc);
				pc += 2;
				utemp = ssmp_cpu_read(data & 0x1FFF, rel_time - 2);
				bit = data >> 13;
				utemp = (utemp & ~(1 << bit)) | ((c >> 8 & 1) << bit);
				ssmp_cpu_write(utemp + SSMP_NO_READ_BEFORE_WRITE, data & 0x1FFF, rel_time);
				continue;
			}
			case 0xAA: /* MOV1 C,messmp_state.bit */
				c = ssmp_cpu_mem_bit(ram, pc, rel_time);
				pc += 2;
				continue;
			/* 16. Program PSW Flag Operation Commands */
			case 0x60: /* CLRC */
				c = 0;
				continue;
			case 0x80: /* SETC */
				c = ~0;
				continue;
			case 0xED: /* NOTC */
				c ^= 0x100;
				continue;
			case 0xE0: /* CLRV */
				psw &= ~(V40 | H08);
				continue;
			case 0x20: /* CLRP */
				dp = 0;
				continue;
			case 0x40: /* SETP */
				dp = 0x100;
				continue;
			case 0xA0: /* EI */
				psw |= I04;
				continue;
			case 0xC0: /* DI */
				psw &= ~I04;
				continue;
			/* 17. Other Commands */
			case 0x00: /* NOP */
				continue;
			case 0xFF: /* STOP */
			case 0xEF: /* SLEEP */
				--pc;
				rel_time = 0;
				break;
			default:
				unreachable();
		}

		break;
	} while (true);

	ssmp_state.cpu_regs.pc = pc;
	ssmp_state.cpu_regs.sp = sp;
	ssmp_state.cpu_regs.a  = a;
	ssmp_state.cpu_regs.x  = x;
	ssmp_state.cpu_regs.y  = y;
	ssmp_state.cpu_regs.psw = (uint8_t) ssmp_get_psw(psw, c, dp, nz);
	ssmp_state.ssmp_time += rel_time;
	ssmp_state.sdsp_time -= rel_time;
	ssmp_state.timers[0].next_time -= rel_time;
	ssmp_state.timers[1].next_time -= rel_time;
	ssmp_state.timers[2].next_time -= rel_time;
	return ssmp_state.regs[REGS_OUT] + SSMP_R_CPUIO0;
}

/* Sample output */

static void ssmp_reset_buf(void)
{
	sample_t* out = ssmp_state.extra_buf;

	while (out < ssmp_state.extra_buf + (EXTRA_BUFFER_SIZE >> 1)) /* Start with half extra buffer of silence */
		*out++ = 0;

	ssmp_state.extra_pos = out;
	ssmp_state.buf_begin = NULL;
	sdsp_set_output(NULL, 0);
}

void ssmp_set_output(sample_t* out, uint16_t size)
{
	const sample_t* in;
	sample_t* out_end;
	ssmp_state.extra_clocks &= SSMP_CLOCKS_PER_SAMPLE - 1;

	if (!out)
	{
		ssmp_reset_buf();
		return;
	}

	out_end = out + size;
	ssmp_state.buf_begin = out;
	ssmp_state.buf_end = out_end;
	in = ssmp_state.extra_buf;

	while (in < ssmp_state.extra_pos && out < out_end) /* Copy extra to output */
		*out++ = *in++;

	if (out >= out_end) /* Handle output being full already */
	{
		out = sdsp_state.extra; /* Have DSP write to remaining extra space */
		out_end = sdsp_state.extra + EXTRA_BUFFER_SIZE;

		while (in < ssmp_state.extra_pos) /* Copy any remaining extra samples as if DSP wrote them */
			*out++ = *in++;
	}

	sdsp_set_output(out, out_end - out);
}

static inline void ssmp_save_extra(void)
{
	const sample_t* main_end = ssmp_state.buf_end; /* end of data written to buf */
	const sample_t* sdsp_end = sdsp_state.out;     /* end of data written to DSP's extra */
	const sample_t* in;
	sample_t* out;

	if (ssmp_state.buf_begin <= sdsp_end && sdsp_end <= main_end) /* Get end pointers */
	{
		main_end = sdsp_end;
		sdsp_end = sdsp_state.extra; /* nothing in DSP's extra */
	}

	/* Copy any extra samples at these ends into extra_buf */
	out = ssmp_state.extra_buf;

	for (in = ssmp_state.buf_begin + ssmp_sample_count(); in < main_end; in++)
		*out++ = *in;

	for (in = sdsp_state.extra; in < sdsp_end ; in++)
		*out++ = *in;

	ssmp_state.extra_pos = out;
}

void ssmp_end_frame(ssmp_time_t end_time)
{
	/* Catch CPU up to as close to end as possible. If final instruction would
	 * exceed end, does NOT execute it and leaves ssmp_state.ssmp_time < end. */
	if (end_time > ssmp_state.ssmp_time)
		ssmp_run_until(end_time);

	ssmp_state.ssmp_time -= end_time;
	ssmp_state.extra_clocks += end_time;

	for (int32_t i = 0; i < SSMP_TIMER_COUNT; i++) /* Catch timers up to CPU */
		ssmp_run_timer(ssmp_state.timers + i, 0);

	if (ssmp_state.sdsp_time < 0) /* Catch DSP up to CPU */
		ssmp_run_dsp(0, SSMP_MAX_REG_TIME);

	if (ssmp_state.buf_begin) /* Save any extra samples beyond what should be generated */
		ssmp_save_extra();
}

/* (De)initialization */

void ssmp_init(void)
{
	memset(&ssmp_state, 0, sizeof(ssmp_state));
	sdsp_init(ssmp_state.ram);
	ssmp_state.tempo = SSMP_TEMPO_UNIT;
	memcpy(&ssmp_state.rom, ssmp_apu_rom, sizeof(ssmp_state.rom));
	ssmp_state.allow_time_overflow = false;
	ssmp_state.do_not_clear_cpuio0 = false;
	ssmp_reset(true);
}

void ssmp_set_tempo(uint16_t t)
{
	const uint16_t timer2_shift = 4; /* 64 kHz */
	const uint16_t other_shift  = 3; /*  8 kHz */
	ssmp_state.tempo = t;
	ssmp_state.timers[2].prescaler = timer2_shift;
	ssmp_state.timers[1].prescaler = timer2_shift + other_shift;
	ssmp_state.timers[0].prescaler = timer2_shift + other_shift;
}

static inline void ssmp_timers_loaded(void) /* Timer registers have been loaded. Applies these to the timers. Does not reset timer prescalers or dividers. */
{
	int32_t i;

	for (i = 0; i < SSMP_TIMER_COUNT; i++)
	{
		ssmp_timer_t* t = ssmp_state.timers + i;
		t->period = if_0_then_256(ssmp_state.regs[REGS_OUT][SSMP_R_T0TARGET + i]);
		t->enabled = ssmp_state.regs[REGS_OUT][SSMP_R_CONTROL] >> i & 1;
		t->counter = ssmp_state.regs[REGS_IN][SSMP_R_T0OUT + i] & 0x0F;
	}

	ssmp_set_tempo(ssmp_state.tempo);
}

static inline void ssmp_load_regs(const uint8_t* in) /* Loads registers from unified 16-byte format */
{
	ssmp_state.cpu_regs.pc  = 0xFFC0;
	ssmp_state.cpu_regs.a   = 0x00;
	ssmp_state.cpu_regs.x   = 0x00;
	ssmp_state.cpu_regs.y   = 0x00;
	ssmp_state.cpu_regs.psw = 0x02;
	ssmp_state.cpu_regs.sp  = 0xEF;
	memcpy(ssmp_state.regs[REGS_OUT], in,                        SSMP_REGISTER_COUNT);
	memcpy(ssmp_state.regs[REGS_IN],  ssmp_state.regs[REGS_OUT], SSMP_REGISTER_COUNT);

	/* These always read back as 0 */
	ssmp_state.regs[REGS_IN][SSMP_R_TEST]     = 0;
	ssmp_state.regs[REGS_IN][SSMP_R_CONTROL]  = 0;
	ssmp_state.regs[REGS_IN][SSMP_R_T0TARGET] = 0;
	ssmp_state.regs[REGS_IN][SSMP_R_T1TARGET] = 0;
	ssmp_state.regs[REGS_IN][SSMP_R_T2TARGET] = 0;
}

static inline void ssmp_ram_loaded(void) /* RAM was just loaded from SPC, with $F0-$FF containing SMP registers and timer counts. Copies these to proper registers. */
{
	memset(ssmp_state.padding1, SSMP_CPU_PAD_FILL, sizeof(ssmp_state.padding1)); /* Read a STOP instruction on PC underflow */
	memset(ssmp_state.ram,      0x00,              sizeof(ssmp_state.ram));      /* Fill memory with NOP instructions */
	memset(ssmp_state.padding2, SSMP_CPU_PAD_FILL, sizeof(ssmp_state.padding2)); /* Read a STOP instruction on PC overflow */
	ssmp_state.rom_enabled = 0;
	ssmp_load_regs(ssmp_state.ram + 0xF0);
}

static inline void ssmp_regs_loaded(void) /* Registers were just loaded. Applies these new values. */
{
	ssmp_enable_rom(ssmp_state.regs[REGS_OUT][SSMP_R_CONTROL] & 0x80);
	ssmp_timers_loaded();
}

static inline void ssmp_reset_time_regs(void)
{
	int32_t i;
	ssmp_state.ssmp_time = 0;
	ssmp_state.sdsp_time = SSMP_CLOCKS_PER_SAMPLE + 1;

	for (i = 0; i < SSMP_TIMER_COUNT; i++)
	{
		ssmp_timer_t* t = ssmp_state.timers + i;
		t->next_time = 1;
		t->divider   = 0;
	}

	ssmp_regs_loaded();
	ssmp_state.extra_clocks = 0;
	ssmp_reset_buf();
}

void ssmp_reset_common(uint8_t timer_counter_init)
{
	uint8_t i;

	if (timer_counter_init != 0)
		ssmp_ram_loaded();

	for (i = 0; i < SSMP_TIMER_COUNT; i++)
		ssmp_state.regs[REGS_IN][SSMP_R_T0OUT + i] = timer_counter_init;

	memset(&ssmp_state.cpu_regs, 0, sizeof(ssmp_state.cpu_regs));
	ssmp_state.cpu_regs.pc = SSMP_ROM_ADDR; /* Run IPL ROM */
	ssmp_state.regs[REGS_OUT][SSMP_R_TEST] = 0x0A;
	ssmp_state.regs[REGS_OUT][SSMP_R_CONTROL] = 0xB0; /* ROM enabled, clear ports */

	for (i = 0; i < SSMP_PORT_COUNT; i++)
		ssmp_state.regs[REGS_IN][SSMP_R_CPUIO0 + i] = 0;

	ssmp_reset_time_regs();
}
