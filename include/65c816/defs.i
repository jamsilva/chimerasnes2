#include "shared.i"

extern SCPU                    NAME;
extern CONCAT(S, NAMED(Extra)) NAMED(Extra);

/* {cpu,sa1}/exec.c */
void NAMED(FixCycles)  (void);
void NAMED(SetMainLoop)(void);

/* {cpu,sa1}/getset.c */
uint8_t  NAMED(Get)          (uint16_t address);
void     NAMED(Set)          (uint8_t byte, uint16_t address);
uint8_t  NAMED(GetByte)      (uint32_t address);
uint16_t NAMED(GetWordNone)  (uint32_t address);
uint16_t NAMED(GetWordBank)  (uint32_t address);
uint16_t NAMED(GetWordPage)  (uint32_t address);
void     NAMED(SetByte)      (uint8_t byte, uint32_t address);
void     NAMED(SetWordNone)  (uint16_t word, uint32_t address);
void     NAMED(SetWordBank)  (uint16_t word, uint32_t address);
void     NAMED(SetWordPage)  (uint16_t word, uint32_t address);

static always_inline uint16_t NAMED(GetWord)(uint32_t address, wrap_t w)
{
	switch (w)
	{
		case WRAP_NONE:
			return NAMED(GetWordNone)(address);
		case WRAP_BANK:
			return NAMED(GetWordBank)(address);
		case WRAP_PAGE:
			return NAMED(GetWordPage)(address);
		default:
			unreachable();
	}
}

static always_inline void NAMED(SetWord)(uint16_t word, uint32_t address, wrap_t w)
{
	switch (w)
	{
		case WRAP_NONE:
			NAMED(SetWordNone)(word, address); return;
		case WRAP_BANK:
			NAMED(SetWordBank)(word, address); return;
		case WRAP_PAGE:
			NAMED(SetWordPage)(word, address); return;
		default:
			unreachable();
	}
}

/* {cpu,sa1}/state.c */
size_t NAMED(SaveSize)(void);
void   NAMED(Save)    (uint8_t** buffer);
void   NAMED(Load)    (const uint8_t** buffer);

static always_inline bool NAMED(CheckCarry)    (void)       { return    NAME.Carry         ==  1; }
static always_inline void NAMED(SetCarry)      (void)       {           NAME.Carry         =   1; }
static always_inline void NAMED(ClearCarry)    (void)       {           NAME.Carry         =   0; }
static always_inline bool NAMED(CheckZero)     (void)       { return    NAME.Zero          ==  0; }
static always_inline void NAMED(SetZero)       (void)       {           NAME.Zero          =   0; }
static always_inline void NAMED(ClearZero)     (void)       {           NAME.Zero          =   1; }
static always_inline bool NAMED(CheckOverflow) (void)       { return    NAME.Overflow      ==  1; }
static always_inline void NAMED(SetOverflow)   (void)       {           NAME.Overflow      =   1; }
static always_inline void NAMED(ClearOverflow) (void)       {           NAME.Overflow      =   0; }
static always_inline bool NAMED(CheckNegative) (void)       { return !!(NAME.Negative      &   0x80); }
static always_inline void NAMED(SetNegative)   (void)       {           NAME.Negative      =   0x80; }
static always_inline void NAMED(ClearNegative) (void)       {           NAME.Negative      =   0; }
static always_inline bool NAMED(CheckIRQ)      (void)       { return !!(NAME.Registers.PL  &   IRQ); }
static always_inline void NAMED(SetIRQ)        (void)       {           NAME.Registers.PL  |=  IRQ; }
static always_inline void NAMED(ClearIRQ)      (void)       {           NAME.Registers.PL  &= ~IRQ; }
static always_inline bool NAMED(CheckDecimal)  (void)       { return !!(NAME.Registers.PL  &   DECIMAL); }
static always_inline void NAMED(SetDecimal)    (void)       {           NAME.Registers.PL  |=  DECIMAL; }
static always_inline void NAMED(ClearDecimal)  (void)       {           NAME.Registers.PL  &= ~DECIMAL; }
static always_inline bool NAMED(CheckIndex)    (void)       { return !!(NAME.Registers.PL  &   INDEX); }
static always_inline void NAMED(SetIndex)      (void)       {           NAME.Registers.PL  |=  INDEX; }
static always_inline void NAMED(ClearIndex)    (void)       {           NAME.Registers.PL  &= ~INDEX; }
static always_inline bool NAMED(CheckMemory)   (void)       { return !!(NAME.Registers.PL  &   MEMORY); }
static always_inline void NAMED(SetMemory)     (void)       {           NAME.Registers.PL  |=  MEMORY; }
static always_inline void NAMED(ClearMemory)   (void)       {           NAME.Registers.PL  &= ~MEMORY; }
static always_inline bool NAMED(CheckFlags)    (uint16_t f) { return !!(NAME.Registers.P.W &   f); }
static always_inline void NAMED(SetFlags)      (uint16_t f) {           NAME.Registers.P.W |=  f; }
static always_inline void NAMED(ClearFlags)    (uint16_t f) {           NAME.Registers.P.W &= ~f; }
static always_inline bool NAMED(CheckEmulation)(void)       { return NAMED(CheckFlags)(EMULATION); }

static always_inline bool NAMED(CheckIRQSource)(uint8_t source)
{
	return !!(NAME.IRQActive & source);
}

static always_inline void NAMED(SetIRQSource)(uint8_t source)
{
	NAME.IRQActive |= source;
	NAME.Flags |= IRQ_FLAG;
	NAMED(SetIRQSourceExtra)();
}

static always_inline void NAMED(ClearIRQSource)(uint8_t source)
{
	NAME.IRQActive &= ~source;

	if (!NAME.IRQActive)
		NAME.Flags &= ~IRQ_FLAG;
}

static always_inline void NAMED(UnpackStatus)(void)
{
	NAME.Zero     = !(NAME.Registers.PL & ZERO);
	NAME.Negative =  (NAME.Registers.PL & NEGATIVE);
	NAME.Carry    =  (NAME.Registers.PL & CARRY);
	NAME.Overflow =  (NAME.Registers.PL & OVERFLOW) >> 6;
}

static always_inline void NAMED(PackStatus)(void)
{
	NAME.Registers.PL &= ~(ZERO | NEGATIVE | CARRY | OVERFLOW);
	NAME.Registers.PL |= NAME.Carry | ((!NAME.Zero) << 1) | (NAME.Negative & 0x80) | (NAME.Overflow << 6);
}
