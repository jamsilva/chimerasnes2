#include "new/obc1.h"

#include "memmap.h"

SOBC1 OBC1;

void OBC1Reset(void)
{
	OBC1.address = 0;
	OBC1.basePtr = 0x1c00;
	OBC1.shift   = 0;
	OBC1.RAM = Memory->ROM + 0x400000;
	memset(OBC1.RAM, 0x00, 0x2000);
}
