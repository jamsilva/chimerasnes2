#include <stdbool.h>

#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "apu.h"
#include "snesapu.h"
#include "new/config.h"

extern int8_t FilterTaps[8];

void SetFilterCoefficient(int32_t tap, int8_t value)
{
	FilterTaps[tap & 7] = value;
}

void MixSamples(uint8_t* buffer, int32_t sample_count)
{
	if (Settings.Paused || Settings.Mute)
		memset(buffer, 0, sample_count << 1);
	else
		EmuAPUDSP((int16_t*) buffer, sample_count >> 1);
}

void ResetSound()
{
	for (int32_t i = 0; i < 8; i++)
	{
		SoundData.channels[i].mode_release = false;
		SoundData.channels[i].loop = false;
		SoundData.channels[i].envx = 0;
	}

	memset(FilterTaps, 0, 8);
}

bool InitSound(int32_t mode, bool stereo, int32_t buffer_size)
{
	ResetSound();

	if (!(mode & 7))
		return 1;

	return !!OpenSoundDevice(stereo, buffer_size);
}
