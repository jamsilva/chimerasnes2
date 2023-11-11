#ifndef CHISNES_SOUND_H_
#define CHISNES_SOUND_H_

enum
{
	SOUND_SAMPLE = 0,
	SOUND_NOISE,
	SOUND_EXTRA_NOISE,
	SOUND_MUTE
};
enum
{
	SOUND_SILENT,
	SOUND_ATTACK,
	SOUND_DECAY,
	SOUND_SUSTAIN,
	SOUND_RELEASE,
	SOUND_GAIN,
	SOUND_INCREASE_LINEAR,
	SOUND_INCREASE_BENT_LINE,
	SOUND_DECREASE_LINEAR,
	SOUND_DECREASE_EXPONENTIAL
};

enum
{
	MODE_NONE = SOUND_SILENT,
	MODE_ADSR,
	MODE_RELEASE = SOUND_RELEASE,
	MODE_GAIN,
	MODE_INCREASE_LINEAR,
	MODE_INCREASE_BENT_LINE,
	MODE_DECREASE_LINEAR,
	MODE_DECREASE_EXPONENTIAL
};

enum
{
	INT_NONE = 0,
	INT_LINEAR,
	INT_CUBIC,
	INT_GAUSS,
	INT_SINC,
	INT_LAST
};

#define SNES_SAMPLE_RATE    32000
#define MAX_SAMPLE_RATE     48000
#define MAX_ENVELOPE_HEIGHT 127
#define ENVELOPE_SHIFT      7
#define MAX_VOLUME          127
#define VOLUME_SHIFT        7
#define VOL_DIV             128
#define SOUND_DECODE_LENGTH 16

#define NUM_CHANNELS 8
#define FIRBUF       16
#define SYNCBUF      RATE_64K

#define SOUND_BUFS 4

typedef struct
{
	int    sound_fd;
	int    sound_switch;
	int    playback_rate;
	int    buffer_size;
	int    noise_gen;
	bool8  mute_sound;
	bool8  encoded;
	int32_t  samples_mixed_so_far;
	int32_t  play_position;
	uint64_t err_counter;
	uint32_t err_rate;
} SoundStatus;

extern SoundStatus so;

typedef struct
{
	int               state;
	int               type;
	short             volume_left;
	short             volume_right;
	uint32_t            hertz;
	uint32_t            frequency;
	uint32_t            count;
	bool8             loop;
	unsigned char     Filter;
	int               envx;
	short             left_vol_level;
	short             right_vol_level;
	short             envx_target;
	unsigned long int env_error;
	unsigned long     erate;
	int               direction;
	unsigned long     attack_rate;
	unsigned long     decay_rate;
	unsigned long     sustain_rate;
	unsigned long     release_rate;
	unsigned long     sustain_level;
	signed short      sample;
	int16_t             decoded[16];
	signed short      previous16[2];
	signed short*     block;
	uint16_t            sample_number;
	bool8             last_block;
	bool8             needs_decode;
	uint32_t            block_pointer;
	uint32_t            sample_pointer;
	int32_t*            echo_buf_ptr;
	int               mode;
	int32_t             envxx;
	signed short      next_sample;
	int32_t             interpolate;
	int32_t             previous[2];
	int32_t  chkMode;
} Channel;

typedef struct
{
	short master_volume_left;
	short master_volume_right;
	short echo_volume_left;
	short echo_volume_right;
	int   echo_enable;
	int   echo_feedback;
	int   echo_ptr;
	int   echo_buffer_size;
	int   echo_write_enabled;
	int   echo_channel_enable;
	int   pitch_mod;
	Channel channels[NUM_CHANNELS];
	bool8   no_filter;
	int     master_volume[2];
	int     echo_volume[2];
	int     noise_hertz;
} SSoundData;

extern SSoundData SoundData;

void  SetSoundControl(int sound_switch);
int   GetSoundControl();
bool8 SetSoundMute(bool8 mute);
void  SetFilterCoefficient(int tap, int8_t value);
void  ResetSound();
void  MixSamples(uint8_t* buffer, int sample_count);
void  MixSamplesO(uint8_t* buffer, int sample_count, int byte_offset);
void  GenerateSound();
bool8 OpenSoundDevice(int, bool8, int);
void  SetPlaybackRate(uint32_t rate);

#endif
