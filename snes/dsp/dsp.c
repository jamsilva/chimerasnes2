#include "dsp.h"

#include "new/config.h"

#include "chisnes.h"
#include "memmap.h"

void DSPReset(void)
{
	memset(&DSP.v, 0, sizeof(DSP.v));

	switch (Settings.Chip)
	{
		case DSP_1:
			DSP.v._1.waiting4command = DSP.v._1.first_parameter = true;
			break;
		case DSP_2:
			DSP.v._2.waiting4command = true;
			break;
		case DSP_3:
			DSP3Reset();
			break;
		case DSP_4:
			DSP.v._4.waiting4command = true;
			break;
	}
}
