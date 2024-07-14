#include "utils/state.h"

#include "dma.h"

size_t DMASaveSize(void)
{
	return sizeof(DMA);
}

void DMASave(uint8_t** buffer)
{
	SaveToBuffer(buffer, DMA, sizeof(DMA));
}

void DMALoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, DMA, sizeof(DMA));
}
