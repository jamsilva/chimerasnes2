#ifndef CHISNES_SOUND_H_
#define CHISNES_SOUND_H_

#define SNES_SAMPLE_RATE 32000

#define NUM_CHANNELS 8

typedef struct
{
	BIT(     mode_release);
	BIT(     loop);
	BIT(     last_block);
	uint8_t  Filter;
	int16_t  decoded[16];
	int32_t  envx;
	uint32_t block_pointer;
	uint32_t sample_pointer;
} Channel;

typedef struct
{
	Channel channels[NUM_CHANNELS];
} SSoundData;

extern SSoundData SoundData;

void SetFilterCoefficient(int32_t tap, int8_t value);
void ResetSound();
void MixSamples(uint8_t* buffer, int32_t sample_count);
bool OpenSoundDevice(bool, int32_t);

#endif
