#ifndef CHISNES_SRTC_H_
#define CHISNES_SRTC_H_

typedef struct
{
	uint8_t reg[20];
} SRTCData;

// for snapshot only
typedef struct
{
	int32_t rtc_mode;  // enum RTC_Mode
	int32_t rtc_index; // signed
} SSRTCSnapshot;

extern SRTCData      RTCData;
extern SSRTCSnapshot srtcsnap;

void  InitSRTC();
void  ResetSRTC();
void  SRTCPreSaveState();
void  SRTCPostLoadState(int);
void  SetSRTC(uint8_t, uint16_t);
uint8_t GetSRTC(uint16_t);
void  SyncSRTC(time_t);

#endif
