#include "utils/state.h"
#include "cpu/state.h"
#include "sa1/state.h"

static uint32_t saveVersion = 0;

size_t StateSize(void)
{
	return sizeof(saveVersion) +
		CPUSaveSize() +
		SA1SaveSize();
}

void StateSave(uint8_t* buffer)
{
	SaveToBuffer(&buffer, &saveVersion, sizeof(saveVersion));
	CPUSave(&buffer);
	SA1Save(&buffer);
}

bool StateLoad(uint8_t* buffer, size_t size)
{
	uint32_t version;

	if (size != stateSize())
		return false;

	buffer += sizeof(version);
	LoadFromBuffer(&buffer, &version, sizeof(version));

	if (version != saveVersion)
		return false;

	buffer += size - sizeof(saveVersion);
	SA1Load(&buffer);
	CPULoad(&buffer);
	return true;
}
