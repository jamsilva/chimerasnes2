#include "new/obc1.h"

#include "utils/state.h"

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

size_t OBC1SaveSize(void)
{
	return offsetof(SOBC1, RAM);
}

void OBC1Save(uint8_t** buffer)
{
	SaveToBuffer(buffer, &OBC1, offsetof(SOBC1, RAM));
}

void OBC1Load(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &OBC1, offsetof(SOBC1, RAM));
}
