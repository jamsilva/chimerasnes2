#include "new/seta.h"

#include "memmap.h"

SST010    ST010;
SST011    ST011;
uint8_t (*SETAGet)(uint32_t);
void    (*SETASet)(uint8_t, uint32_t);

void ST010Reset(void)
{
	memset(&ST010, 0, sizeof(ST010));
	SETASet = &ST010Set;
	SETAGet = &ST010Get;
}

void ST011Reset(void)
{
	ST011.Board = Memory->SRAM + 0x130;
	ST011.RunST011 = &ST011Command;
	ST011.SR = 0xc4;
	SETASet = &ST011Set;
	SETAGet = &ST011Get;
}
