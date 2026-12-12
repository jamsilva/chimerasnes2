#pragma once

#include "utils/base.h"
#include "utils/state.h"

enum
{
	MSU1_REVISION        = 0x02,
	MSU1_FLAG_REVISION   = 0x07,
	MSU1_FLAG_AUDIO_ERR  = 0x08,
	MSU1_FLAG_PLAYING    = 0x10,
	MSU1_FLAG_REPEATING  = 0x20,
	MSU1_FLAG_AUDIO_BUSY = 0x40,
	MSU1_FLAG_DATA_BUSY  = 0x80
};

enum
{
	MSU1_CMD_PLAY   = 0x01,
	MSU1_CMD_REPEAT = 0x02,
	MSU1_CMD_RESUME = 0x04
};

typedef struct
{
	uint8_t  status;
	uint8_t  volume;
	uint8_t  control;
	uint8_t  pad;
	uint16_t trackSeek;
	uint16_t currentTrack;
	uint32_t resumeTrack;
	uint32_t dataSeek;
	uint32_t dataPos;
	uint32_t audioPos;
	uint32_t resumePos;
	uint32_t loopPos;
	uint32_t audioPhase;
} SMSU1;

extern SMSU1 MSU1;

bool    MSU1Init         (void);
void    MSU1Deinit       (void);
void    MSU1Reset        (void);
uint8_t MSU1GetByte      (uint16_t addr);
void    MSU1SetByte      (uint8_t byte, uint16_t addr);
bool    MSU1OpenTrack    (uint16_t track, uint32_t startSample);
void    MSU1MixSamples   (int16_t* buffer, size_t sampleCount);
void    MSU1ReadDataBlock(uint8_t* dst, uint32_t len);
void    MSU1SeekData     (uint32_t offset);
size_t  MSU1SaveSize     (void);
void    MSU1Save         (uint8_t** ptr);
void    MSU1Load         (const uint8_t** ptr);
