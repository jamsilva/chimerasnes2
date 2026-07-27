#include <time.h>

#include "utils/state.h"

#include "chisnes.h"
#include "cpuexec.h"
#include "memmap.h"
#include "srtc.h"
#include "spc7110dec.h"

enum
{
	RTCM_READY   = 0,
	RTCM_COMMAND = 1,
	RTCM_READ    = 2,
	RTCM_WRITE   = 3
};

SSRTCSnap srtcsnap;
static const uint32_t months[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

static inline uint32_t srtc_leap_check(uint32_t year)
{
	uint32_t y_div4 = !(year & 3);
	uint32_t cent_q;
	uint8_t  y_div100;
	divmod(year, 100, &cent_q, &y_div100);
	y_div100 ^= 1;
	uint32_t y_div400 = (!(cent_q & 3)) & y_div100;
	return y_div400 ^ y_div100 ^ y_div4;
}

static void srtc_update_time(void)
{
	time_t rtc_time = Read32u(RTCData.reg + 16);
	time_t current_time = time(0);

	/* sizeof(time_t) is platform-dependent; though memory::cartrtc needs to be platform-agnostic.
	 * yet platforms with 32-bit signed time_t will overflow every ~68 years. handle this by
	 * accounting for overflow at the cost of 1-bit precision (to catch underflow). this will allow
	 * memory::cartrtc timestamp to remain valid for up to ~34 years from the last update, even if
	 * time_t overflows. calculation should be valid regardless of number representation, time_t size,
	 * or whether time_t is signed or unsigned. */
	time_t max_time = (time_t) -1;
	time_t diff = (current_time >= rtc_time) ? (current_time - rtc_time) : (max_time - rtc_time + current_time + 1); /* compensate for overflow */

	if (diff > (max_time >> 1))
		diff = 0; /* compensate for underflow */

	if (diff > 0)
	{
		uint32_t tmp;
		uint32_t days;
		uint32_t second  = RTCData.reg[0] + RTCData.reg[1] * 10 + diff;
		uint32_t minute  = RTCData.reg[2] + RTCData.reg[3] * 10;
		uint32_t hour    = RTCData.reg[4] + RTCData.reg[5] * 10;
		uint32_t day     = RTCData.reg[6] + RTCData.reg[7] * 10 - 1;
		uint32_t month   = RTCData.reg[8] - 1;
		uint32_t year    = RTCData.reg[9] + RTCData.reg[10] * 10 + RTCData.reg[11] * 100 + 1000;
		uint32_t weekday = RTCData.reg[12];

		while (second >= 60)
		{
			uint8_t tmonth;
			second -= 60;
			minute++;

			if (minute < 60)
				continue;

			minute = 0;
			hour++;

			if (hour < 24)
				continue;

			hour = 0;
			day++;
			weekday++;
			divmod(month, 12, &tmp, &tmonth);
			days = months[tmonth] + ((tmonth == 1) & srtc_leap_check(year));

			if (day < days)
				continue;

			day = 0;
			month++;

			if (month < 12)
				continue;

			month = 0;
			year++;
		}

		day++;
		month++;
		year -= 1000;
		divmod(second, 10, &tmp, RTCData.reg);
		RTCData.reg[1]  = (uint8_t) tmp;
		divmod(minute, 10, &tmp, RTCData.reg + 2);
		RTCData.reg[3]  = (uint8_t) tmp;
		divmod(hour,   10, &tmp, RTCData.reg + 4);
		RTCData.reg[5]  = (uint8_t) tmp;
		divmod(day,    10, &tmp, RTCData.reg + 6);
		RTCData.reg[7]  = (uint8_t) tmp;
		RTCData.reg[8]  = month;
		divmod(year,   10, &tmp, RTCData.reg + 9);
		divmod(tmp,    10, &tmp, RTCData.reg + 10);
		RTCData.reg[11] = (uint8_t) tmp;
		divmod(weekday, 7, &tmp, RTCData.reg + 12);
	}

	Write32u(RTCData.reg + 16, (uint32_t) current_time);
}

/* returns day of week for specified date - eg 0 = Sunday, 1 = Monday, ... 6 = Saturday */
/* usage: weekday(2008, 1, 1) returns weekday of January 1st, 2008 */
static uint32_t srtc_weekday(uint32_t year, uint32_t month, uint32_t day)
{
	uint8_t  weekday;
	uint32_t tmp;
	uint32_t y   = 1900u;
	uint32_t m   = 1u; /* epoch is 1900-01-01 */
	uint32_t sum = 0u; /* number of days passed since epoch */
	year  = Max32u(1900u,             year);
	month = Max32u(1u,    Min32u(12u, month));
	day   = Max32u(1u,    Min32u(31u, day));

	while (y < year)
	{
		sum += 365 + srtc_leap_check(y);
		y++;
	}

	while (m < month)
	{
		uint32_t days = months[m - 1];

		if (days == 28)
			days += srtc_leap_check(y);

		sum += days;
		m++;
	}

	sum += day;
	divmod(sum, 7, &tmp, &weekday);
	return weekday;
}

void SetSRTC(uint8_t data, uint16_t address)
{
	uint32_t i;
	address &= 0xffff;

	if (address != 0x2801)
		return;

	data &= 0x0f; /* only the low four bits are used */

	if (data == 0x0d)
	{
		srtcsnap.rtc_mode = RTCM_READ;
		srtcsnap.rtc_index = -1;
		return;
	}

	if (data == 0x0e)
	{
		srtcsnap.rtc_mode = RTCM_COMMAND;
		return;
	}

	if (data == 0x0f)
		return; /* unknown behavior */

	if (srtcsnap.rtc_mode == RTCM_WRITE)
	{
		uint32_t day, month, year;

		if (srtcsnap.rtc_index < 0 || srtcsnap.rtc_index > 11)
			return;

		RTCData.reg[srtcsnap.rtc_index++] = data;

		if (srtcsnap.rtc_index != 12) /* day of week is automatically calculated and written */
			return;

		day = RTCData.reg[6] + RTCData.reg[7] * 10;
		month = RTCData.reg[8];
		year = RTCData.reg[9] + RTCData.reg[10] * 10 + RTCData.reg[11] * 100 + 1000;
		RTCData.reg[srtcsnap.rtc_index++] = srtc_weekday(year, month, day);
		return;
	}

	if (srtcsnap.rtc_mode != RTCM_COMMAND)
		return;

	if (data == 0)
	{
		srtcsnap.rtc_mode = RTCM_WRITE;
		srtcsnap.rtc_index = 0;
		return;
	}

	srtcsnap.rtc_mode = RTCM_READY;

	if (data != 4) /* unknown behavior */
		return;

	srtcsnap.rtc_index = -1;

	for (i = 0; i < 13; i++)
		RTCData.reg[i] = 0;
}

uint8_t GetSRTC(uint16_t address)
{
	address &= 0xffff;

	if (address != 0x2800)
		return CPU.OpenBus;

	if (srtcsnap.rtc_mode != RTCM_READ)
		return 0x00;

	if (srtcsnap.rtc_index < 0)
	{
		srtc_update_time();
		srtcsnap.rtc_index++;
		return 0x0f;
	}
	else if (srtcsnap.rtc_index > 12)
	{
		srtcsnap.rtc_index = -1;
		return 0x0f;
	}

	return RTCData.reg[srtcsnap.rtc_index++];
}

void SRTCInit(void)
{
	spc7110dec_init();
	memset(RTCData.reg, 0, sizeof(RTCData.reg));
	SRTCReset();
}

void SRTCReset(void)
{
	srtcsnap.rtc_mode  = RTCM_READ;
	srtcsnap.rtc_index = -1;
	srtc_update_time();
}

size_t SRTCSaveSize(void)
{
	return sizeof(RTCData.reg);
}

void SRTCSave(uint8_t** buffer)
{
	SaveToBuffer(buffer, RTCData.reg, sizeof(RTCData.reg));
}

void SRTCLoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, RTCData.reg, sizeof(RTCData.reg));
	srtc_update_time();
}
