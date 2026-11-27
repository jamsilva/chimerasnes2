#include "utils/state.h"

#include "new/apu.h"
#include "new/bootleg.h"
#include "new/config.h"
#include "new/cpu.h"
#include "new/ppu.h"
#include "new/obc1.h"
#include "new/sa1.h"
#include "new/seta.h"

#include "bsx.h"
#include "cpuexec.h"
#include "dma.h"
#include "dsp.h"
#include "ppu.h"
#include "gfx.h"
#include "memmap.h"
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
	DeinitMemory();
	GraphicsDeinit();
	APUDeinit();
	DeinitSPC7110();
}

static inline size_t ChipSaveSize(void)
{
	switch (Settings.Chip)
	{
		case BS:
		case BSFW:
			return BSXSaveSize();
		case DSP_1:
			return offsetof(SDSP, v._1) + sizeof(DSP.v._1);
		case DSP_2:
			return offsetof(SDSP, v._2) + sizeof(DSP.v._2);
		case DSP_3:
			return offsetof(SDSP, v._3) + sizeof(DSP.v._3);
		case DSP_4:
			return offsetof(SDSP, v._4) + sizeof(DSP.v._4);
		case OBC_1:
			return OBC1SaveSize();
		case S_RTC:
			return SRTCSaveSize();
		case SA_1:
			return SA1SaveSize();
		case SPC7110:
		case SPC7110RTC:
			return SPC7110SaveSize();
		case ST_010:
			return ST010SaveSize();
		case ST_011:
			return ST011SaveSize();
		default:
			return 0;
	}
}

static inline void ChipSave(uint8_t** buffer)
{
	switch (Settings.Chip)
	{
		case BS:
		case BSFW:
			BSXSave(buffer);
			return;
		case DSP_1:
			SaveToBuffer(buffer, &DSP.v._1, sizeof(DSP.v._1));
			return;
		case DSP_2:
			SaveToBuffer(buffer, &DSP.v._2, sizeof(DSP.v._2));
			return;
		case DSP_3:
			SaveToBuffer(buffer, &DSP.v._3, sizeof(DSP.v._3));
			return;
		case DSP_4:
			SaveToBuffer(buffer, &DSP.v._4, sizeof(DSP.v._4));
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
	switch (Settings.Chip)
	{
		case BS:
		case BSFW:
			BSXLoad(buffer);
			return;
		case DSP_1:
			LoadFromBuffer(buffer, &DSP.v._1, sizeof(DSP.v._1));
			return;
		case DSP_2:
			LoadFromBuffer(buffer, &DSP.v._2, sizeof(DSP.v._2));
			return;
		case DSP_3:
			LoadFromBuffer(buffer, &DSP.v._3, sizeof(DSP.v._3));
			return;
		case DSP_4:
			LoadFromBuffer(buffer, &DSP.v._4, sizeof(DSP.v._4));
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
