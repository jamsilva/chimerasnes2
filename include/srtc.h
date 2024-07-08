#pragma once

#include "utils/base.h"

typedef struct
{
	uint8_t reg[20];
} SRTCData;

typedef struct
{
	int32_t  rtc_index;
	uint32_t rtc_mode;
} SSRTCSnap;

extern SRTCData  RTCData;
extern SSRTCSnap srtcsnap;

void    InitSRTC         (void);
void    ResetSRTC        (void);
void    SetSRTC          (uint8_t data, uint16_t address);
uint8_t GetSRTC          (uint16_t address);
void    SRTCPostLoadState(void);
