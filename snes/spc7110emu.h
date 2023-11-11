#ifndef CHISNES_SPC7110EMU_H_
#define CHISNES_SPC7110EMU_H_

#include "spc7110dec.h"

typedef struct SPC7110C
{
	public:
	void init();
	void enable();
	void power();
	void reset();

	unsigned datarom_addr(unsigned addr);

	unsigned data_pointer();
	unsigned data_adjust();
	unsigned data_increment();
	void     set_data_pointer(unsigned addr);
	void     set_data_adjust(unsigned addr);

	void   update_time(int offset = 0);
	time_t create_time();

	uint8_t mmio_read(unsigned addr);
	void  mmio_write(unsigned addr, uint8_t data);

	uint8_t read(unsigned addr);
	void  write(unsigned addr, uint8_t data);

	// spc7110decomp
	void  decomp_init();
	uint8_t decomp_read();

	SPC7110C();

	//==================
	// decompression unit
	//==================
	uint8_t r4801; // compression table low
	uint8_t r4802; // compression table high
	uint8_t r4803; // compression table bank
	uint8_t r4804; // compression table index
	uint8_t r4805; // decompression buffer index low
	uint8_t r4806; // decompression buffer index high
	uint8_t r4807; //???
	uint8_t r4808; //???
	uint8_t r4809; // compression length low
	uint8_t r480a; // compression length high
	uint8_t r480b; // decompression control register
	uint8_t r480c; // decompression status

	SPC7110Decomp decomp;

	//==============
	// data port unit
	//==============
	uint8_t r4811; // data pointer low
	uint8_t r4812; // data pointer high
	uint8_t r4813; // data pointer bank
	uint8_t r4814; // data adjust low
	uint8_t r4815; // data adjust high
	uint8_t r4816; // data increment low
	uint8_t r4817; // data increment high
	uint8_t r4818; // data port control register

	uint8_t r481x;

	bool8 r4814_latch;
	bool8 r4815_latch;

	//=========
	// math unit
	//=========
	uint8_t r4820; // 16-bit multiplicand B0, 32-bit dividend B0
	uint8_t r4821; // 16-bit multiplicand B1, 32-bit dividend B1
	uint8_t r4822; // 32-bit dividend B2
	uint8_t r4823; // 32-bit dividend B3
	uint8_t r4824; // 16-bit multiplier B0
	uint8_t r4825; // 16-bit multiplier B1
	uint8_t r4826; // 16-bit divisor B0
	uint8_t r4827; // 16-bit divisor B1
	uint8_t r4828; // 32-bit product B0, 32-bit quotient B0
	uint8_t r4829; // 32-bit product B1, 32-bit quotient B1
	uint8_t r482a; // 32-bit product B2, 32-bit quotient B2
	uint8_t r482b; // 32-bit product B3, 32-bit quotient B3
	uint8_t r482c; // 16-bit remainder B0
	uint8_t r482d; // 16-bit remainder B1
	uint8_t r482e; // math control register
	uint8_t r482f; // math status

	//===================
	// memory mapping unit
	//===================
	uint8_t r4830; // SRAM write enable
	uint8_t r4831; //$[d0-df]:[0000-ffff] mapping
	uint8_t r4832; //$[e0-ef]:[0000-ffff] mapping
	uint8_t r4833; //$[f0-ff]:[0000-ffff] mapping
	uint8_t r4834; //???

	unsigned dx_offset;
	unsigned ex_offset;
	unsigned fx_offset;

	//====================
	// real-time clock unit
	//====================
	uint8_t r4840; // RTC latch
	uint8_t r4841; // RTC index/data port
	uint8_t r4842; // RTC status

	enum RTC_State
	{
		RTCS_Inactive,
		RTCS_ModeSelect,
		RTCS_IndexSelect,
		RTCS_Write
	} rtc_state;

	enum RTC_Mode
	{
		RTCM_Linear  = 0x03,
		RTCM_Indexed = 0x0c
	} rtc_mode;

	unsigned rtc_index;

	static const unsigned months[12];
} SPC7110C;

#endif
