#ifndef CHISNES_SOUND_H_
#define CHISNES_SOUND_H_

#define SNES_SAMPLE_RATE    32000

#define NUM_CHANNELS 8
#define FIRBUF       16
#define SYNCBUF      RATE_64K

typedef struct
{
	int      sound_switch;
	int      playback_rate;
	bool8    mute_sound;
} SoundStatus;

extern SoundStatus so;

typedef struct
{
	short         volume_left;
	short         volume_right;
	bool8         loop;
	unsigned char Filter;
	int           envx;
	int16_t       decoded[16];
	bool8         last_block;
	uint32_t      block_pointer;
	uint32_t      sample_pointer;
	bool          mode_release;
	int32_t       previous[2];
} Channel;

typedef struct
{
	Channel channels[NUM_CHANNELS];
} SSoundData;

extern SSoundData SoundData;

void  SetSoundControl(int sound_switch);
bool8 SetSoundMute(bool8 mute);
void  SetFilterCoefficient(int tap, int8_t value);
void  ResetSound();
void  MixSamples(uint8_t* buffer, int sample_count);
void  MixSamplesO(uint8_t* buffer, int sample_count, int byte_offset);
void  GenerateSound();
bool8 OpenSoundDevice(int, bool8, int);
void  SetPlaybackRate(uint32_t rate);

#endif
