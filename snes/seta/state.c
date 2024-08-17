#include "new/seta.h"

#include "utils/state.h"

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

size_t ST010SaveSize(void)
{
	return sizeof(ST010);
}

void ST010Save(uint8_t** buffer)
{
	SaveToBuffer(buffer, &ST010, sizeof(ST010));
}

void ST010Load(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &ST010, sizeof(ST010));
}

void ST011Reset(void)
{
	ST011.Board = Memory->SRAM + 0x130;
	ST011.SR = 0xc4;
	ST011ResetRun(false);
	SETASet = &ST011Set;
	SETAGet = &ST011Get;
}

size_t ST011SaveSize(void)
{
	return offsetof(SST011, Board);
}

void ST011Save(uint8_t** buffer)
{
	SaveToBuffer(buffer, &ST011, offsetof(SST011, Board));
}

void ST011Load(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &ST011, offsetof(SST011, Board));
	ST011ResetRun(true);
}
