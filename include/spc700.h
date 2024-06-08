#ifndef CHISNES_SPC700_H_
#define CHISNES_SPC700_H_

#include "utils/base.h"

enum
{
	APU_CARRY       = BIT_AT(0),
	APU_ZERO        = BIT_AT(1),
	APU_HALF_CARRY  = BIT_AT(3),
	APU_DIRECT_PAGE = BIT_AT(5),
	APU_OVERFLOW    = BIT_AT(6),
	APU_NEGATIVE    = BIT_AT(7)
};

typedef union
{
	struct
	{
		uint8_t ENDIAN_DECL2(A, Y);
	} B;

	uint16_t W;
} YAndA;

typedef struct
{
	uint8_t  P;
	uint8_t  X;
	uint8_t  S;
	uint16_t PC;
	YAndA    YA;
} SAPURegisters;

typedef struct
{
	BIT(          Carry);
	BIT(          Overflow);
	uint8_t       Zero;
	SAPURegisters Registers;
	uint8_t*      RAM;
} SIAPU;

extern SIAPU IAPU;

static inline bool APUCheckCarry     (void) { return    IAPU.Carry       ==  1; }
static inline void APUSetCarry       (void) {           IAPU.Carry       =   1; }
static inline void APUClearCarry     (void) {           IAPU.Carry       =   0; }
static inline bool APUCheckZero      (void) { return    IAPU.Zero        ==  0; }
static inline bool APUCheckNegative  (void) { return !!(IAPU.Zero        &   0x80); }
static inline bool APUCheckOverflow  (void) { return    IAPU.Overflow    ==  1; }
static inline void APUSetOverflow    (void) {           IAPU.Overflow    =   1; }
static inline void APUClearOverflow  (void) {           IAPU.Overflow    =   0; }
static inline bool APUCheckHalfCarry (void) { return    IAPU.Registers.P &   APU_HALF_CARRY; }
static inline void APUSetHalfCarry   (void) {           IAPU.Registers.P |=  APU_HALF_CARRY; }
static inline void APUClearHalfCarry (void) {           IAPU.Registers.P &= ~APU_HALF_CARRY; }
static inline bool APUCheckDirectPage(void) { return    IAPU.Registers.P &   APU_DIRECT_PAGE; }
static inline void APUSetDirectPage  (void) {           IAPU.Registers.P |=  APU_DIRECT_PAGE; }
static inline void APUClearDirectPage(void) {           IAPU.Registers.P &= ~APU_DIRECT_PAGE; }
#endif
