#pragma once

#include "utils/base.h"

typedef struct
{
	BIT(    controlEnable);
	uint8_t execute;
	uint8_t opReg;
	uint8_t inputParams[16];
	uint8_t outputParams[16];
} SST010;

typedef struct
{
	int        DMACount;
	int        DMAIndex;
	int        King1;
	int        King2;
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
void ST010Reset(void);
void ST011Reset(void);

/* st010.c */
uint8_t ST010Get(uint32_t address);
void    ST010Set(uint8_t byte, uint32_t address);

/* st011.c */
void    ST011Command(void);
uint8_t ST011Get    (uint32_t address);
void    ST011Set    (uint8_t byte, uint32_t address);
