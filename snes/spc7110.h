#ifndef CHISNES_SPC7110_H_
#define CHISNES_SPC7110_H_

#define SPC7110_DECOMP_BUFFER_SIZE 64

typedef struct SSPC7110Snapshot
{
	uint8_t r4801;
	uint8_t r4802;
	uint8_t r4803;
	uint8_t r4804;
	uint8_t r4805;
	uint8_t r4806;
	uint8_t r4807;
	uint8_t r4808;
	uint8_t r4809;
	uint8_t r480a;
	uint8_t r480b;
	uint8_t r480c;

	uint8_t r4811;
	uint8_t r4812;
	uint8_t r4813;
	uint8_t r4814;
	uint8_t r4815;
	uint8_t r4816;
	uint8_t r4817;
	uint8_t r4818;

	uint8_t r481x;

	bool8 r4814_latch; // bool
	bool8 r4815_latch; // bool

	uint8_t r4820;
	uint8_t r4821;
	uint8_t r4822;
	uint8_t r4823;
	uint8_t r4824;
	uint8_t r4825;
	uint8_t r4826;
	uint8_t r4827;
	uint8_t r4828;
	uint8_t r4829;
	uint8_t r482a;
	uint8_t r482b;
	uint8_t r482c;
	uint8_t r482d;
	uint8_t r482e;
	uint8_t r482f;

	uint8_t r4830;
	uint8_t r4831;
	uint8_t r4832;
	uint8_t r4833;
	uint8_t r4834;

	uint32_t dx_offset; // unsigned
	uint32_t ex_offset; // unsigned
	uint32_t fx_offset; // unsigned

	uint8_t r4840;
	uint8_t r4841;
	uint8_t r4842;

	int32_t  rtc_state; // enum RTC_State
	int32_t  rtc_mode;  // enum RTC_Mode
	uint32_t rtc_index; // unsigned

	uint32_t decomp_mode;   // unsigned
	uint32_t decomp_offset; // unsigned

	uint8_t decomp_buffer[SPC7110_DECOMP_BUFFER_SIZE];

	uint32_t decomp_buffer_rdoffset; // unsigned
	uint32_t decomp_buffer_wroffset; // unsigned
	uint32_t decomp_buffer_length;   // unsigned

	struct
	{
		uint8_t index;
		uint8_t invert;
	} context[32];
} SSPC7110Snapshot;

extern SSPC7110Snapshot s7snap;

void   InitSPC7110();
void   ResetSPC7110();
void   SPC7110PreSaveState();
void   SPC7110PostLoadState(int);
void   SetSPC7110(uint8_t, uint16_t);
uint8_t  GetSPC7110(uint16_t);
uint8_t  GetSPC7110Byte(uint32_t);
uint8_t* GetBasePointerSPC7110(uint32_t);
void   SyncSPC7110RTC(time_t);

#endif
