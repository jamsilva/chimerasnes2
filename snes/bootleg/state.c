#include "utils/state.h"

#include "new/bootleg.h"

size_t BootlegSaveSize(void)
{
	SBootlegProtection* bp = BootlegProtection();

	switch (bp->type)
	{
		case BOOTLEG_BITSWAP: return sizeof(bp->bitswapLatch);
		case BOOTLEG_ALU:     return sizeof(bp->aluState);
		default:              return 0;
	}
}

void BootlegSave(uint8_t** buffer)
{
	SBootlegProtection* bp = BootlegProtection();

	switch (bp->type)
	{
		case BOOTLEG_BITSWAP:
			SaveToBuffer(buffer, &bp->bitswapLatch, sizeof(bp->bitswapLatch));
			return;
		case BOOTLEG_ALU:
			SaveToBuffer(buffer, &bp->aluState, sizeof(bp->aluState));
			return;
		default:
			return;
	}
}

void BootlegLoad(const uint8_t** buffer)
{
	SBootlegProtection* bp = BootlegProtection();

	switch (bp->type)
	{
		case BOOTLEG_BITSWAP:
			LoadFromBuffer(buffer, &bp->bitswapLatch, sizeof(bp->bitswapLatch));
			break;
		case BOOTLEG_ALU:
			LoadFromBuffer(buffer, &bp->aluState, sizeof(bp->aluState));
			break;
		default:
			break;
	}
}
