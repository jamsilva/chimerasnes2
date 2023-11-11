#ifndef CHISNES_SPC700_H_
#define CHISNES_SPC700_H_

#define APU_CARRY          1
#define APU_ZERO           2
#define APU_INTERRUPT      4
#define APU_HALF_CARRY      8
#define APU_BREAK      16
#define APU_DIRECT_PAGE 32
#define APU_OVERFLOW       64
#define APU_NEGATIVE       128

#define APUClearCarry()      (IAPU.Carry = 0)
#define APUSetCarry()        (IAPU.Carry = 1)
#define APUSetInterrupt()    (APURegisters.P |= APU_INTERRUPT)
#define APUClearInterrupt()  (APURegisters.P &= ~APU_INTERRUPT)
#define APUSetHalfCarry()    (APURegisters.P |= APU_HALF_CARRY)
#define APUClearHalfCarry()  (APURegisters.P &= ~APU_HALF_CARRY)
#define APUSetBreak()        (APURegisters.P |= APU_BREAK)
#define APUClearBreak()      (APURegisters.P &= ~APU_BREAK)
#define APUSetDirectPage()   (APURegisters.P |= APU_DIRECT_PAGE)
#define APUClearDirectPage() (APURegisters.P &= ~APU_DIRECT_PAGE)
#define APUSetOverflow()     (IAPU.Overflow = 1)
#define APUClearOverflow()   (IAPU.Overflow = 0)

#define APUCheckZero()       (IAPU.Zero == 0)
#define APUCheckCarry()      (IAPU.Carry)
#define APUCheckInterrupt()  (APURegisters.P & APU_INTERRUPT)
#define APUCheckHalfCarry()  (APURegisters.P & APU_HALF_CARRY)
#define APUCheckBreak()      (APURegisters.P & APU_BREAK)
#define APUCheckDirectPage() (APURegisters.P & APU_DIRECT_PAGE)
#define APUCheckOverflow()   (IAPU.Overflow)
#define APUCheckNegative()   (IAPU.Zero & 0x80)

#define APUClearFlags(f) (APURegisters.P &= ~(f))
#define APUSetFlags(f)   (APURegisters.P |= (f))
#define APUCheckFlag(f)  (APURegisters.P & (f))

typedef union
{
#ifdef LSB_FIRST
	struct
	{
		uint8_t A, Y;
	} B;
#else
	struct
	{
		uint8_t Y, A;
	} B;
#endif
	uint16_t W;
} YAndA;

typedef struct
{
	uint8_t  P;
	YAndA  YA;
	uint8_t  X;
	uint8_t  S;
	uint16_t PC;
} SAPURegisters;

extern SAPURegisters APURegisters;

#define ONE_APU_CYCLE 21

#define SPC700HZ 2048000

#endif
