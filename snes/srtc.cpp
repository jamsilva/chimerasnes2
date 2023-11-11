#include <limits>

#include "snes9x.h"
#include "memmap.h"
#include "srtc.h"
#include "display.h"

#define memory_cartrtc_read(a)		RTCData.reg[(a)]
#define memory_cartrtc_write(a, b)	{ RTCData.reg[(a)] = (b); }
#define cpu_regs_mdr				OpenBus

static inline unsigned max (unsigned a, unsigned b)
{
	return ((a > b) ? a : b);
}

static inline unsigned min (unsigned a, unsigned b)
{
	return ((a < b) ? a : b);
}

#include "srtcemu.h"
#include "srtcemu.cpp"

static SRTC	srtcemu;

void S9xInitSRTC (void)
{
	srtcemu.power();
	memset(RTCData.reg, 0, 20);
}

void S9xResetSRTC (void)
{
	srtcemu.reset();
}

void S9xSetSRTC (uint8 data, uint16 address)
{
	srtcemu.mmio_write(address, data);
}

uint8 S9xGetSRTC (uint16 address)
{
	return (srtcemu.mmio_read(address));
}

void S9xSRTCPreSaveState (void)
{
	srtcsnap.rtc_mode  = (int32) srtcemu.rtc_mode;
	srtcsnap.rtc_index = (int32) srtcemu.rtc_index;
}

void S9xSRTCPostLoadState (int)
{
	srtcemu.rtc_mode  = (SRTC::RTC_Mode) srtcsnap.rtc_mode;
	srtcemu.rtc_index = (signed)         srtcsnap.rtc_index;

	srtcemu.update_time();
}

void S9xSyncSRTC(time_t st)
{
  struct tm *rtc_time = localtime(&st);

  memory_cartrtc_write( 0, rtc_time->tm_sec % 10);
  memory_cartrtc_write( 1, rtc_time->tm_sec / 10);
  memory_cartrtc_write( 2, rtc_time->tm_min % 10);
  memory_cartrtc_write( 3, rtc_time->tm_min / 10);
  memory_cartrtc_write( 4, rtc_time->tm_hour % 10);
  memory_cartrtc_write( 5, rtc_time->tm_hour / 10);
  memory_cartrtc_write( 6, rtc_time->tm_mday % 10);
  memory_cartrtc_write( 7, rtc_time->tm_mday / 10);
  memory_cartrtc_write( 8, rtc_time->tm_mon + 1);
  memory_cartrtc_write( 9, rtc_time->tm_year % 10);
  memory_cartrtc_write(10, (rtc_time->tm_year / 10) % 10);
  memory_cartrtc_write(11, (rtc_time->tm_year / 100) + 9);
  memory_cartrtc_write(12, rtc_time->tm_wday);

  time_t current_time = time(0);

  memory_cartrtc_write(16, current_time >>  0);
  memory_cartrtc_write(17, current_time >>  8);
  memory_cartrtc_write(18, current_time >> 16);
  memory_cartrtc_write(19, current_time >> 24);
}
