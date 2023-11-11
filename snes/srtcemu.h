#ifndef CHISNES_SRTCEMU_H_
#define CHISNES_SRTCEMU_H_

typedef struct SRTC
{
	public:
	void     update_time();
	unsigned weekday(unsigned year, unsigned month, unsigned day);

	void init();
	void enable();
	void power();
	void reset();

	uint8_t mmio_read(unsigned addr);
	void  mmio_write(unsigned addr, uint8_t data);

	SRTC();

	static const unsigned months[12];

	enum RTC_Mode
	{
		RTCM_Ready,
		RTCM_Command,
		RTCM_Read,
		RTCM_Write
	} rtc_mode;
	signed rtc_index;
} SRTC;

#endif
