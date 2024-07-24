#include "utils/state.h"

#include "new/apu.h"
#include "new/config.h"
#include "new/cpu.h"
#include "new/ppu.h"
#include "new/sa1.h"

#include "cpuexec.h"
#include "dma.h"
#include "ppu.h"
#include "gfx.h"
#include "memmap.h"
#include "spc7110.h"

static uint32_t saveVersion = 0;

void StateInit(void)
{
	InitMemory();
	GraphicsInit();
	InitAPU();
}

void StateDeinit(void)
{
	DeinitMemory();
	GraphicsDeinit();
	DeinitAPU();
	DeinitSPC7110();
}

static inline size_t ChipSaveSize(void)
{
	switch (Settings.Chip)
	{
		case DSP_1:
			return 0;
		case DSP_2:
			return 0;
		case DSP_3:
			return 0;
		case DSP_4:
			return 0;
		case GSU:
			return 0;
		case ST_010:
			return 0;
		case ST_011:
			return 0;
		case ST_018:
			return 0;
		case SFT:
			return 0;
		case XBAND:
			return 0;
		case BS:
			return 0;
		case BSFW:
			return 0;
		case S_RTC:
			return 0;
		case SPC7110:
			return 0;
		case SPC7110RTC:
			return 0;
		case SA_1:
			return SA1SaveSize();
		case CX_4:
			return 0;
		case S_DD1:
			return 0;
		case OBC_1:
			return 0;
		default:
			return 0;
	}
}

static inline void ChipSave(uint8_t** buffer)
{
	switch (Settings.Chip)
	{
		case DSP_1:
			return;
		case DSP_2:
			return;
		case DSP_3:
			return;
		case DSP_4:
			return;
		case GSU:
			return;
		case ST_010:
			return;
		case ST_011:
			return;
		case ST_018:
			return;
		case SFT:
			return;
		case XBAND:
			return;
		case BS:
			return;
		case BSFW:
			return;
		case S_RTC:
			return;
		case SPC7110:
			return;
		case SPC7110RTC:
			return;
		case SA_1:
			SA1Save(buffer);
			return;
		case CX_4:
			return;
		case S_DD1:
			return;
		case OBC_1:
			return;
		default:
			return;
	}
}

static inline void ChipLoad(const uint8_t** buffer)
{
	switch (Settings.Chip)
	{
		case DSP_1:
			return;
		case DSP_2:
			return;
		case DSP_3:
			return;
		case DSP_4:
			return;
		case GSU:
			return;
		case ST_010:
			return;
		case ST_011:
			return;
		case ST_018:
			return;
		case SFT:
			return;
		case XBAND:
			return;
		case BS:
			return;
		case BSFW:
			return;
		case S_RTC:
			return;
		case SPC7110:
			return;
		case SPC7110RTC:
			return;
		case SA_1:
			SA1Load(buffer);
			return;
		case CX_4:
			return;
		case S_DD1:
			return;
		case OBC_1:
			return;
		default:
			return;
	}
}

size_t StateSize(void)
{
	return sizeof(saveVersion) +
		MemorySaveSize() +
		ChipSaveSize() +
		DMASaveSize() +
		CPUSaveSize() +
		PPUSaveSize() +
		APUSaveSize();
}

void StateSave(uint8_t* buffer)
{
	SaveToBuffer(&buffer, &saveVersion, sizeof(saveVersion));
	MemorySave(&buffer);
	ChipSave(&buffer);
	CPUSave(&buffer);
	PPUSave(&buffer);
	DMASave(&buffer);
	APUSave(&buffer);
}

bool StateLoad(const uint8_t* buffer, size_t size)
{
	uint32_t version;

	if (size != StateSize())
		return false;

	LoadFromBuffer(&buffer, &version, sizeof(version));

	if (version != saveVersion)
		return false;

	Reset(false);
	MemoryLoad(&buffer);
	ChipLoad(&buffer);
	CPULoad(&buffer);
	PPULoad(&buffer);
	DMALoad(&buffer);
	APULoad(&buffer);
	return true;
}
