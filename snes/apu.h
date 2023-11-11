#ifndef CHISNES_APU_H_
#define CHISNES_APU_H_

#include "spc700.h"

enum
{
	APU_VOL_LEFT  = 0x00,
	APU_VOL_RIGHT = 0x01,
	APU_P_LOW     = 0x02,
	APU_P_HIGH    = 0x03,
	APU_SRCN      = 0x04,
	APU_ADSR1     = 0x05,
	APU_ADSR2     = 0x06,
	APU_GAIN      = 0x07,
	APU_ENVX      = 0x08,
	APU_OUTX      = 0x09
};

enum
{
	APU_MVOL_LEFT  = 0x0c,
	APU_MVOL_RIGHT = 0x1c,
	APU_EVOL_LEFT  = 0x2c,
	APU_EVOL_RIGHT = 0x3c,
	APU_KON        = 0x4c,
	APU_KOFF       = 0x5c,
	APU_FLG        = 0x6c,
	APU_ENDX       = 0x7c
};

enum
{
	APU_EFB  = 0x0d,
	APU_PMON = 0x2d,
	APU_NON  = 0x3d,
	APU_EON  = 0x4d,
	APU_DIR  = 0x5d,
	APU_ESA  = 0x6d,
	APU_EDL  = 0x7d,
};

enum
{
	APU_C0 = 0x0f,
	APU_C1 = 0x1f,
	APU_C2 = 0x2f,
	APU_C3 = 0x3f,
	APU_C4 = 0x4f,
	APU_C5 = 0x5f,
	APU_C6 = 0x6f,
	APU_C7 = 0x7f
};

enum
{
	APU_SOFT_RESET    = 0x80,
	APU_MUTE          = 0x40,
	APU_ECHO_DISABLED = 0x20
};

typedef struct
{
	uint8_t*      RAM;
	bool8         Executing;
	uint8_t       Carry;
	uint8_t       Zero;
	uint8_t       Overflow;
	uint32_t      Scanline;
	int32_t       OneCycle;
	SAPURegisters Registers;
} SIAPU;

typedef struct
{
	int32_t  Cycles;
	uint32_t Cycles_err;
	uint32_t t_ticks_err;
	int32_t  t_ticks[3];
	bool8  t_stage1_ticks[3];
	bool8  t_current_line[3];
	int32_t  t64kCycles;
	uint32_t t64kCycles_err;
	bool8  ShowROM;
	uint8_t  Flags;
	uint8_t  KeyedChannels;
	uint8_t  OutPorts[4];
	uint8_t  DSP[0x80];
	uint8_t  ExtraRAM[64];
	uint16_t Timer[3];
	uint16_t TimerTarget[3];
	bool8  TimerEnabled[3];
	bool8  TimerValueWritten[3];
	bool8  scpu_sync;
} SAPU;

extern SAPU  APU;
extern SIAPU IAPU;
extern uint8_t APUROM[64];

static inline void APUUnpackStatus()
{
	IAPU.Zero     = (!(IAPU.Registers.P & APU_ZERO)) | (IAPU.Registers.P & APU_NEGATIVE);
	IAPU.Carry    = (IAPU.Registers.P & APU_CARRY);
	IAPU.Overflow = (IAPU.Registers.P & APU_OVERFLOW) >> 6;
}

static inline void APUPackStatus()
{
	IAPU.Registers.P &= ~(APU_ZERO | APU_NEGATIVE | APU_CARRY | APU_OVERFLOW);
	IAPU.Registers.P |= IAPU.Carry | ((!IAPU.Zero) << 1) | (IAPU.Zero & 0x80) | (IAPU.Overflow << 6);
}

void  ResetAPU();
bool8 InitAPU();
void  SetAPUCycle(int32_t onecycle);
void  DeinitAPU();
void  DecacheSamples();
int   APUOPrint(char* buffer, uint16_t Address);
void  SetAPUControl(uint8_t byte);
uint8_t GetAPUDSP(uint8_t reg);
void  APUMainLoop();
void  SetAPUTimerCounter();
bool8 InitSound(int quality, bool8 stereo, int buffer_size);
void  OpenCloseSoundTracingFile(bool8);
void  PrintAPUState();

void smp_add_clocks(int32_t clocks);
void t_sync_stage1(int t);

extern int32_t APUCycleLengths[256];
extern void (*ApuOpcodes[256])();

#define FREQUENCY_MASK 0x3fff
#endif
