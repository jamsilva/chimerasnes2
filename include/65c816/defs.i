#include "shared.i"

extern SCPU                    NAME;
extern CONCAT(S, NAMED(Extra)) NAMED(Extra);
extern SOpcode                 NAMED(OpcodesE1)[256];
extern SOpcode                 NAMED(OpcodesM1X1)[256];
extern SOpcode                 NAMED(OpcodesM1X0)[256];
extern SOpcode                 NAMED(OpcodesM0X1)[256];
extern SOpcode                 NAMED(OpcodesM0X0)[256];
extern SOpcode                 NAMED(OpcodesSlow)[256];

/* opcodes.i */
void     NAMED(OpcodeIRQ)(void);
void     NAMED(OpcodeNMI)(void);

/* {cpu,sa1}/getset.c */
uint8_t  NAMED(Get)      (uint16_t address);
void     NAMED(Set)      (uint8_t byte, uint16_t address);
uint8_t  NAMED(GetByte)  (uint32_t address);
uint16_t NAMED(GetWord)  (uint32_t address, wrap_t w);
void     NAMED(SetByte)  (uint8_t byte, uint32_t address);
void     NAMED(SetWord)  (uint16_t word, uint32_t address, wrap_t w, writeorder_t o);
void     NAMED(SetPCBase)(uint32_t address);

/* {cpu,sa1}/state.c */
void   NAMED(Reset)   (void);
size_t NAMED(SaveSize)(void);
void   NAMED(Save)    (uint8_t** buffer);
void   NAMED(Load)    (const uint8_t** buffer);

static inline bool NAMED(CheckCarry)    (void)       { return         NAME.Carry         ==  1; }
static inline void NAMED(SetCarry)      (void)       {                NAME.Carry         =   1; }
static inline void NAMED(ClearCarry)    (void)       {                NAME.Carry         =   0; }
static inline bool NAMED(CheckZero)     (void)       { return         NAME.Zero          ==  0; }
static inline void NAMED(SetZero)       (void)       {                NAME.Zero          =   0; }
static inline void NAMED(ClearZero)     (void)       {                NAME.Zero          =   1; }
static inline bool NAMED(CheckOverflow) (void)       { return         NAME.Overflow      ==  1; }
static inline void NAMED(SetOverflow)   (void)       {                NAME.Overflow      =   1; }
static inline void NAMED(ClearOverflow) (void)       {                NAME.Overflow      =   0; }
static inline bool NAMED(CheckNegative) (void)       { return (bool) (NAME.Negative      &   0x80); }
static inline void NAMED(SetNegative)   (void)       {                NAME.Negative      =   0x80; }
static inline void NAMED(ClearNegative) (void)       {                NAME.Negative      =   0; }
static inline bool NAMED(CheckIRQ)      (void)       { return (bool) (NAME.Registers.PL  &   IRQ); }
static inline void NAMED(SetIRQ)        (void)       {                NAME.Registers.PL  |=  IRQ; }
static inline void NAMED(ClearIRQ)      (void)       {                NAME.Registers.PL  &= ~IRQ; }
static inline bool NAMED(CheckDecimal)  (void)       { return (bool) (NAME.Registers.PL  &   DECIMAL); }
static inline void NAMED(SetDecimal)    (void)       {                NAME.Registers.PL  |=  DECIMAL; }
static inline void NAMED(ClearDecimal)  (void)       {                NAME.Registers.PL  &= ~DECIMAL; }
static inline bool NAMED(CheckIndex)    (void)       { return (bool) (NAME.Registers.PL  &   INDEX); }
static inline void NAMED(SetIndex)      (void)       {                NAME.Registers.PL  |=  INDEX; }
static inline void NAMED(ClearIndex)    (void)       {                NAME.Registers.PL  &= ~INDEX; }
static inline bool NAMED(CheckMemory)   (void)       { return (bool) (NAME.Registers.PL  &   MEMORY); }
static inline void NAMED(SetMemory)     (void)       {                NAME.Registers.PL  |=  MEMORY; }
static inline void NAMED(ClearMemory)   (void)       {                NAME.Registers.PL  &= ~MEMORY; }
static inline bool NAMED(CheckFlags)    (uint16_t f) { return (bool) (NAME.Registers.P.W &   f); }
static inline void NAMED(SetFlags)      (uint16_t f) {                NAME.Registers.P.W |=  f; }
static inline void NAMED(ClearFlags)    (uint16_t f) {                NAME.Registers.P.W &= ~f; }
static inline bool NAMED(CheckEmulation)(void)       { return NAMED(CheckFlags)(EMULATION); }

static inline void NAMED(UnpackStatus)(void)
{
	NAME.Zero     = !(NAME.Registers.PL & ZERO);
	NAME.Negative =  (NAME.Registers.PL & NEGATIVE);
	NAME.Carry    =  (NAME.Registers.PL & CARRY);
	NAME.Overflow =  (NAME.Registers.PL & OVERFLOW) >> 6;
}

static inline void NAMED(PackStatus)(void)
{
	NAME.Registers.PL &= ~(ZERO | NEGATIVE | CARRY | OVERFLOW);
	NAME.Registers.PL |= NAME.Carry | ((!NAME.Zero) << 1) | (NAME.Negative & 0x80) | (NAME.Overflow << 6);
}

static inline void NAMED(FixCycles)(void)
{
	if (NAMED(CheckEmulation)())
	{
		NAME.Opcodes   = NAMED(OpcodesE1);
		NAME.OpLengths = OpLengthsM1X1;
	}
	else if (NAMED(CheckMemory)())
	{
		if (NAMED(CheckIndex)())
		{
			NAME.Opcodes   = NAMED(OpcodesM1X1);
			NAME.OpLengths = OpLengthsM1X1;
		}
		else
		{
			NAME.Opcodes   = NAMED(OpcodesM1X0);
			NAME.OpLengths = OpLengthsM1X0;
		}
	}
	else
	{
		if (NAMED(CheckIndex)())
		{
			NAME.Opcodes   = NAMED(OpcodesM0X1);
			NAME.OpLengths = OpLengthsM0X1;
		}
		else
		{
			NAME.Opcodes   = NAMED(OpcodesM0X0);
			NAME.OpLengths = OpLengthsM0X0;
		}
	}
}
