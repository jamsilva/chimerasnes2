#ifndef CHISNES_BSX_H_
#define CHISNES_BSX_H_

#include "utils/base.h"
#include <time.h>

typedef struct
{
	bool     BSXMemoryPack;
	bool     BSXInitialized;
	bool     dirty;         // Changed register values
	bool     dirty2;        // Changed register values
	bool     bootup;        // Start in bios mapping
	bool     flash_enable;  // Flash state
	bool     write_enable;  // ROM write protection
	bool     read_enable;   // Allow card vendor reading
	uint32_t flash_command; // Flash command
	uint32_t old_write;     // Previous flash write address
	uint32_t new_write;     // Current flash write address
	uint8_t  out_index;
	uint8_t  output[32];
	uint8_t  PPU[32];
	uint8_t  MMC[16];
	uint8_t  prevMMC[16];
	uint8_t  test2192[32];
}  SBSX;

extern SBSX BSX;

uint8_t  GetBSX(uint32_t);
void     SetBSX(uint8_t, uint32_t);
uint8_t  GetBSXPPU(uint16_t);
void     SetBSXPPU(uint8_t, uint16_t);
uint8_t* GetBasePointerBSX(uint32_t);
void     InitBSX();
void     ResetBSX(bool full);
void     BSXPostLoadState();
void     SyncBSXRTC(time_t);

#define BSX_NO_INITIALIZED   0
#define BSX_YES_INITIALIZED  1
#define BSX_LOAD_INITIALIZED 2

#endif
