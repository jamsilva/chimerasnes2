#ifndef CHISNES_BSX_H_
#define CHISNES_BSX_H_

#include "utils/base.h"

typedef struct
{
	BIT(     first);
	BIT(     pf_latch_enable);
	BIT(     dt_latch_enable);
	uint8_t  count;
	uint16_t queue;
	FILE*    file;
} stream_t;

typedef struct
{
	BIT(     dirty);        /* Changed register values */
	BIT(     dirty2);       /* Changed register values */
	BIT(     write_enable); /* ROM write protection */
	BIT(     read_enable);  /* Allow card vendor reading */
	BIT(     flash_csr);
	BIT(     flash_gsr);
	BIT(     flash_bsr);
	BIT(     flash_mode);
	uint8_t  out_index;
	uint8_t  MMC[16];
	uint8_t  prevMMC[16];
	uint8_t  PPU[32];
	uint32_t flash_command; /* Flash command */
	uint32_t old_write;     /* Previous flash write address */
	uint32_t new_write;     /* Current flash write address */
	stream_t sat_stream1;
	stream_t sat_stream2;
} SBSX;

extern SBSX BSX;

uint8_t  GetBSX(uint32_t address);
void     SetBSX(uint8_t byte, uint32_t address);
uint8_t  GetBSXPPU(uint16_t address);
void     SetBSXPPU(uint8_t byte, uint16_t address);
uint8_t* GetBasePointerBSX(uint32_t address);
void     InitBSX();
void     ResetBSX();
void     BSXPostLoadState();

#endif
