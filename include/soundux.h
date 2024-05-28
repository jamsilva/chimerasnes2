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
	int      envx;
	int16_t  decoded[16];
	uint32_t block_pointer;
	uint32_t sample_pointer;
} Channel;

typedef struct
{
	Channel channels[NUM_CHANNELS];
} SSoundData;

extern SSoundData SoundData;

void  SetFilterCoefficient(int tap, int8_t value);
void  ResetSound();
void  MixSamples(uint8_t* buffer, int sample_count);
bool8 OpenSoundDevice(bool8, int);

#endif
