#ifndef CHISNES_APU_H_
#define CHISNES_APU_H_

#include "spc700.h"

struct SIAPU
{
	uint8* RAM;
	bool8  APUExecuting;
	uint8  _Carry;
	uint8  _Zero;
	uint8  _Overflow;
	uint32 TimerErrorCounter;
	uint32 Scanline;
	int32  MasterClock;
	int32  OneCycle;
	int32  TwoCycles;
};

struct SAPU
{
	int32  Cycles;
	uint32 Cycles_err;
	uint32 t_ticks_err;
	int32  t_ticks[3];
	bool8  t_stage1_ticks[3];
	bool8  t_current_line[3];
	int32  t64kCycles;
	uint32 t64kCycles_err;
	bool8  ShowROM;
	uint8  Flags;
	uint8  KeyedChannels;
	uint8  OutPorts[4];
	uint8  DSP[0x80];
	uint8  ExtraRAM[64];
	uint16 Timer[3];
	uint16 TimerTarget[3];
	bool8  TimerEnabled[3];
	bool8  TimerValueWritten[3];
	bool8  scpu_sync;
};

extern struct SAPU  APU;
extern struct SIAPU IAPU;
extern uint8        APUROM[64];
extern int          spc_is_dumping;
extern uint8        spc_is_dumping_temp;
extern uint8        spc_dump_dsp[0x100];

static inline void S9xAPUUnpackStatus()
{
	IAPU._Zero     = ((APURegisters.P & Zero) == 0) | (APURegisters.P & Negative);
	IAPU._Carry    = (APURegisters.P & Carry);
	IAPU._Overflow = (APURegisters.P & Overflow) >> 6;
}

static inline void S9xAPUPackStatus()
{
	APURegisters.P &= ~(Zero | Negative | Carry | Overflow);
	APURegisters.P |= IAPU._Carry | ((IAPU._Zero == 0) << 1) | (IAPU._Zero & 0x80) | (IAPU._Overflow << 6);
}

void  S9xResetAPU();
bool8 S9xInitAPU();
void  S9xSetAPUCycle(int32 onecycle);
void  S9xDeinitAPU();
void  S9xDecacheSamples();
int   S9xTraceAPU();
int   S9xAPUOPrint(char* buffer, uint16 Address);
void  S9xSetAPUControl(uint8 byte);
void  S9xSetAPUDSP(uint8 byte, uint8 reg);
uint8 S9xGetAPUDSP(uint8 reg);
void  S9xAPUMainLoop();
void  S9xSetAPUTimerCounter();
bool8 S9xInitSound(int quality, bool8 stereo, int buffer_size);
void  S9xOpenCloseSoundTracingFile(bool8);
void  S9xPrintAPUState();

uint8 sapuport_r(int n);
void  sapuport_w(int n, uint8 val);
uint8 sport_r(int n);
void  sport_w(int n, uint8 val);

void smp_add_clocks(int32 clocks);
void t_sync_stage1(int t);

extern int32 S9xAPUCycleLengths[256];
extern void (*S9xApuOpcodes[256])();

#define APU_VOL_LEFT  0x00
#define APU_VOL_RIGHT 0x01
#define APU_P_LOW     0x02
#define APU_P_HIGH    0x03
#define APU_SRCN      0x04
#define APU_ADSR1     0x05
#define APU_ADSR2     0x06
#define APU_GAIN      0x07
#define APU_ENVX      0x08
#define APU_OUTX      0x09

#define APU_MVOL_LEFT  0x0c
#define APU_MVOL_RIGHT 0x1c
#define APU_EVOL_LEFT  0x2c
#define APU_EVOL_RIGHT 0x3c
#define APU_KON        0x4c
#define APU_KOFF       0x5c
#define APU_FLG        0x6c
#define APU_ENDX       0x7c

#define APU_EFB  0x0d
#define APU_PMON 0x2d
#define APU_NON  0x3d
#define APU_EON  0x4d
#define APU_DIR  0x5d
#define APU_ESA  0x6d
#define APU_EDL  0x7d

#define APU_C0 0x0f
#define APU_C1 0x1f
#define APU_C2 0x2f
#define APU_C3 0x3f
#define APU_C4 0x4f
#define APU_C5 0x5f
#define APU_C6 0x6f
#define APU_C7 0x7f

#define APU_SOFT_RESET    0x80
#define APU_MUTE          0x40
#define APU_ECHO_DISABLED 0x20

#define FREQUENCY_MASK 0x3fff

#endif
