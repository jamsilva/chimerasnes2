#include "utils/state.h"

#include "new/apu.h"
#include "new/bootleg.h"
#include "new/config.h"
#include "new/cpu.h"
#include "new/msu1.h"
#include "new/ppu.h"
#include "new/obc1.h"
#include "new/sa1.h"
#include "new/seta.h"

#include "bsx.h"
#include "cpuexec.h"
#include "dma.h"
#include "dsp.h"
#include "fxemu.h"
#include "gfx.h"
#include "memmap.h"
#include "ppu.h"
#include "sdd1.h"
#include "spc7110.h"
#include "srtc.h"

static uint32_t saveVersion = 0;

void StateInit(void)
{
	InitMemory();
	GraphicsInit();
	InitAPU();
}

void StateDeinit(void)
{
	APUDeinit();
	GraphicsDeinit();
	DeinitMemory();
	DeinitSPC7110();
	MSU1Deinit();
}

static inline size_t ChipSaveSize(void)
{
	size_t size = (Settings.MSU ? MSU1SaveSize() : 0);

	switch (Settings.Chip)
	{
		case BS:
		case BSFW:
			return size + BSXSaveSize();
		case DSP_1:
		case DSP_2:
		case DSP_3:
		case DSP_4:
			return size + DSPSaveSize();
		case OBC_1:
			return size + OBC1SaveSize();
		case S_RTC:
			return size + SRTCSaveSize();
		case SA_1:
			return size + SA1SaveSize();
		case GSU:
			return size + FXSaveSize();
		case SPC7110:
		case SPC7110RTC:
			return size + SPC7110SaveSize();
		case ST_010:
			return size + ST010SaveSize();
		case ST_011:
			return size + ST011SaveSize();
		default:
			return size;
	}
}

static inline void ChipSave(uint8_t** buffer)
{
	if (Settings.MSU)
		MSU1Save(buffer);

	switch (Settings.Chip)
	{
		case BS:
		case BSFW:
			BSXSave(buffer);
			return;
		case DSP_1:
		case DSP_2:
		case DSP_3:
		case DSP_4:
			DSPSave(buffer);
			return;
		case OBC_1:
			OBC1Save(buffer);
			return;
		case S_RTC:
			SRTCSave(buffer);
			return;
		case SA_1:
			SA1Save(buffer);
			return;
		case GSU:
			FXSave(buffer);
			return;
		case SPC7110:
		case SPC7110RTC:
			SPC7110Save(buffer);
			return;
		case ST_010:
			ST010Save(buffer);
			return;
		case ST_011:
			ST011Save(buffer);
			return;
		default:
			return;
	}
}

static inline void ChipLoad(const uint8_t** buffer)
{
	if (Settings.MSU)
		MSU1Load(buffer);

	switch (Settings.Chip)
	{
		case BS:
		case BSFW:
			BSXLoad(buffer);
			return;
		case DSP_1:
		case DSP_2:
		case DSP_3:
		case DSP_4:
			DSPLoad(buffer);
			return;
		case OBC_1:
			OBC1Load(buffer);
			return;
		case S_RTC:
			SRTCLoad(buffer);
			return;
		case SA_1:
			SA1Load(buffer);
			return;
		case GSU:
			FXLoad(buffer);
			return;
		case SPC7110:
		case SPC7110RTC:
			SPC7110Load(buffer);
			return;
		case ST_010:
			ST010Load(buffer);
			return;
		case ST_011:
			ST011Load(buffer);
			return;
		case S_DD1:
			for (uint8_t i = 0; i < 4; i++)
				SetSDD1MemoryMap(i, Memory->FillRAM[0x4804 + i]);

			return;
		default:
			return;
	}
}

size_t StateSize(void)
{
	return sizeof(saveVersion) +
	       MemorySaveSize() +
	       DMASaveSize() +
	       CPUSaveSize() +
	       PPUSaveSize() +
	       APUSaveSize() +
	       ChipSaveSize() +
	       BootlegSaveSize();
}

void StateSave(uint8_t* buffer)
{
	SaveToBuffer(&buffer, &saveVersion, sizeof(saveVersion));
	MemorySave(&buffer);
	CPUSave(&buffer);
	PPUSave(&buffer);
	DMASave(&buffer);
	APUSave(&buffer);
	ChipSave(&buffer);
	BootlegSave(&buffer);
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
	CPULoad(&buffer);
	PPULoad(&buffer);
	DMALoad(&buffer);
	APULoad(&buffer);
	ChipLoad(&buffer);
	BootlegLoad(&buffer);
	return true;
}
