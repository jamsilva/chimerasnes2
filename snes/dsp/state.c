#include "utils/state.h"

#include "new/config.h"

#include "chisnes.h"
#include "dsp.h"

size_t DSPSaveSize(void)
{
	switch (Settings.Chip)
	{
		case DSP_1:
			return sizeof(DSP.v._1);
		case DSP_2:
			return sizeof(DSP.v._2);
		case DSP_3:
			return sizeof(DSP.v._3) + sizeof(uint8_t);
		case DSP_4:
			return sizeof(DSP.v._4);
		default:
			return 0;
	}
}

void DSPSave(uint8_t** buffer)
{
	uint8_t runState;

	switch (Settings.Chip)
	{
		case DSP_1:
			SaveToBuffer(buffer, &DSP.v._1, sizeof(DSP.v._1));
			return;
		case DSP_2:
			SaveToBuffer(buffer, &DSP.v._2, sizeof(DSP.v._2));
			return;
		case DSP_3:
			runState = DSP3GetRunState();
			SaveToBuffer(buffer, &DSP.v._3, sizeof(DSP.v._3));
			SaveToBuffer(buffer, &runState, sizeof(runState));
			return;
		case DSP_4:
			SaveToBuffer(buffer, &DSP.v._4, sizeof(DSP.v._4));
			return;
		default:
			return;
	}
}

void DSPLoad(const uint8_t** buffer)
{
	uint8_t runState;

	switch (Settings.Chip)
	{
		case DSP_1:
			LoadFromBuffer(buffer, &DSP.v._1, sizeof(DSP.v._1));
			return;
		case DSP_2:
			LoadFromBuffer(buffer, &DSP.v._2, sizeof(DSP.v._2));
			return;
		case DSP_3:
			LoadFromBuffer(buffer, &DSP.v._3, sizeof(DSP.v._3));
			LoadFromBuffer(buffer, &runState, sizeof(runState));
			DSP3SetRunState(runState);
			return;
		case DSP_4:
			LoadFromBuffer(buffer, &DSP.v._4, sizeof(DSP.v._4));
			return;
		default:
			return;
	}
}
