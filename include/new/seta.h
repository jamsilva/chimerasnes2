#pragma once

#include "utils/base.h"

typedef struct
{
	BIT(    controlEnable);
	BITS(7, opReg);
	uint8_t execute;
	uint8_t inputParams[16];
	uint8_t outputParams[16];
} SST010;

typedef struct
{
	int8_t     DMAIndex;
	uint8_t    DMACount;
	uint8_t    King1;
	uint8_t    King2;
	uint8_t    DR;
	uint8_t    SR;
	uint8_t    InputLength;
	uint8_t*   Board;
	void     (*RunST011)(void);
} SST011;

extern SST010    ST010;
extern SST011    ST011;
extern void    (*SETASet)(uint8_t, uint32_t);
extern uint8_t (*SETAGet)(uint32_t);

/* state.c */
void   ST010Reset   (void);
size_t ST010SaveSize(void);
void   ST010Save    (uint8_t** buffer);
void   ST010Load    (const uint8_t** buffer);
void   ST011Reset   (void);
size_t ST011SaveSize(void);
void   ST011Save    (uint8_t** buffer);
void   ST011Load    (const uint8_t** buffer);

/* st010.c */
uint8_t ST010Get(uint32_t address);
void    ST010Set(uint8_t byte, uint32_t address);

/* st011.c */
uint8_t ST011Get    (uint32_t address);
void    ST011Set    (uint8_t byte, uint32_t address);
void    ST011ResetRun(bool load);
