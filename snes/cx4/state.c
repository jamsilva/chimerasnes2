#include "new/cx4.h"

#include "memmap.h"

SCx4 Cx4;

void Cx4Reset(void)
{
	memset(&Cx4, 0, sizeof(Cx4));
	Cx4.RAM = Memory->FillRAM + 0x6000;
}
