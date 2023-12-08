#include <stdbool.h>

#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "apu.h"
#include "snesapu.h"
#include "new/config.h"

extern int8_t FilterTaps[8];

void SetFilterCoefficient(int tap, int8_t value)
{
	FilterTaps[tap & 7] = value;
}

bool8 SetSoundMute(bool8 mute)
{
	bool8 old     = so.mute_sound;
	so.mute_sound = mute;
	return (old);
}

// For backwards compatibility with older port specific code
void MixSamples(uint8_t* buffer, int sample_count)
{
	MixSamplesO(buffer, sample_count, 0);
}

void MixSamplesO(uint8_t* buffer, int sample_count, int byte_offset)
{
	if (so.mute_sound || Settings.Paused || Settings.Mute)
		memset(buffer + byte_offset, 0, sample_count << 1);
	else
		EmuAPUDSP(buffer + byte_offset, sample_count >> 1);
}

void ResetSound()
{
	for (int i = 0; i < 8; i++)
	{
		SoundData.channels[i].mode_release = false;
		SoundData.channels[i].volume_left  = 0;
		SoundData.channels[i].volume_right = 0;
		SoundData.channels[i].loop         = false;
		SoundData.channels[i].envx         = 0;
	}

	FilterTaps[0] = 0;
	FilterTaps[1] = 0;
	FilterTaps[2] = 0;
	FilterTaps[3] = 0;
	FilterTaps[4] = 0;
	FilterTaps[5] = 0;
	FilterTaps[6] = 0;
	FilterTaps[7] = 0;
	so.mute_sound = true;
	SetSoundControl(255);
}

void SetPlaybackRate(uint32_t playback_rate)
{
	so.playback_rate = playback_rate;

	// SNESAPU
	SetAPUDSPOpt(2, 16, so.playback_rate, 0);
}

bool8 InitSound(int mode, bool8 stereo, int buffer_size)
{
	SetSoundControl(255);
	so.playback_rate = 0;
	ResetSound();

	if (!(mode & 7))
		return 1;

	SetSoundMute(true);
	return !!OpenSoundDevice(mode, stereo, buffer_size);
}

void SetSoundControl(int sound_switch)
{
	so.sound_switch = sound_switch;

	for (int i = 0; i < 8; i++)
	{
		if (sound_switch & (1 << i))
			mix[i].mFlg &= ~MFLG_MUTE;
		else
			mix[i].mFlg |= MFLG_MUTE;
	}
}
