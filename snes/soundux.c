#include <stdbool.h>

#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "apu.h"
#include "snesapu.h"

extern int8_t FilterTaps[8];

void SetFilterCoefficient(int tap, int8_t value)
{
	FilterTaps[tap & 7] = value;
	SoundData.no_filter = (FilterTaps[0] == 127 || FilterTaps[0] == 0) && FilterTaps[1] == 0 && FilterTaps[2] == 0 && FilterTaps[3] == 0 && FilterTaps[4] == 0 && FilterTaps[5] == 0 && FilterTaps[6] == 0 && FilterTaps[7] == 0;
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
		SoundData.channels[i].state           = SOUND_SILENT;
		SoundData.channels[i].mode            = MODE_NONE;
		SoundData.channels[i].type            = SOUND_SAMPLE;
		SoundData.channels[i].volume_left     = 0;
		SoundData.channels[i].volume_right    = 0;
		SoundData.channels[i].hertz           = 0;
		SoundData.channels[i].count           = 0;
		SoundData.channels[i].loop            = false;
		SoundData.channels[i].envx_target     = 0;
		SoundData.channels[i].env_error       = 0;
		SoundData.channels[i].erate           = 0;
		SoundData.channels[i].envx            = 0;
		SoundData.channels[i].envxx           = 0;
		SoundData.channels[i].left_vol_level  = 0;
		SoundData.channels[i].right_vol_level = 0;
		SoundData.channels[i].direction       = 0;
		SoundData.channels[i].attack_rate     = 0;
		SoundData.channels[i].decay_rate      = 0;
		SoundData.channels[i].sustain_rate    = 0;
		SoundData.channels[i].release_rate    = 0;
		SoundData.channels[i].sustain_level   = 0;
		SoundData.echo_ptr                    = 0;
		SoundData.echo_feedback               = 0;
		SoundData.echo_buffer_size            = 1;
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
	so.noise_gen  = 1;
	SetSoundControl(255);
	so.samples_mixed_so_far = 0;
	so.play_position        = 0;
	so.err_counter          = 0;

	SoundData.master_volume_left  = 0;
	SoundData.master_volume_right = 0;
	SoundData.echo_volume_left    = 0;
	SoundData.echo_volume_right   = 0;
	SoundData.echo_enable         = 0;
	SoundData.echo_write_enabled  = 0;
	SoundData.echo_channel_enable = 0;
	SoundData.pitch_mod           = 0;
	SoundData.master_volume[0]    = 0;
	SoundData.master_volume[1]    = 0;
	SoundData.echo_volume[0]      = 0;
	SoundData.echo_volume[1]      = 0;
	SoundData.noise_hertz         = 0;
	SoundData.no_filter           = true;
}

void SetPlaybackRate(uint32_t playback_rate)
{
	so.playback_rate = playback_rate;

	// SNESAPU
	SetAPUDSPOpt(2, 16, so.playback_rate, 0);
}

bool8 InitSound(int mode, bool8 stereo, int buffer_size)
{
	so.sound_fd = -1;
	SetSoundControl(255);

	so.playback_rate = 0;
	so.buffer_size   = 0;
	so.encoded       = false;

	ResetSound();

	if (!(mode & 7))
		return (1);

	SetSoundMute(true);
	if (!OpenSoundDevice(mode, stereo, buffer_size))
	{
		return (0);
	}

	return (1);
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

int GetSoundControl()
{
	return so.sound_switch;
}
