#include "new/msu1.h"

extern bool MSU1OpenTrack(uint16_t track, uint32_t startSample);

size_t MSU1SaveSize(void)
{
	return sizeof(SMSU1);
}

void MSU1Save(uint8_t** buffer)
{
	SaveToBuffer(buffer, &MSU1, sizeof(SMSU1));
}

void MSU1Load(const uint8_t** buffer)
{
	SMSU1 saved;
	LoadFromBuffer(buffer, &saved, sizeof(SMSU1));

	uint8_t  savedStatus = saved.status;
	uint32_t savedPos    = saved.audioPos;
	uint32_t savedLoop   = saved.loopPos;
	uint32_t savedPhase  = saved.audioPhase;

	MSU1Reset();
	MSU1 = saved;
	MSU1SeekData(MSU1.dataPos);

	if (MSU1.currentTrack != 0xffff)
	{
		uint32_t startSample = (savedPos >= 8) ? ((savedPos - 8) >> 2) : 0;

		if (MSU1OpenTrack(MSU1.currentTrack, startSample))
		{
			MSU1.status     = savedStatus;
			MSU1.loopPos    = savedLoop;
			MSU1.audioPhase = savedPhase;
		}
		else
			MSU1.status = (savedStatus & ~(MSU1_FLAG_PLAYING | MSU1_FLAG_REPEATING)) | MSU1_FLAG_AUDIO_ERR;
	}
}
