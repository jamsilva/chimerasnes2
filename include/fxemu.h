#ifndef CHISNES_FXEMU_H_
#define CHISNES_FXEMU_H_

#include "utils/base.h"

/* The FXInfo_s structure, the link between the FX emulator and the SNES Emulator */
typedef struct
{
	bool     oneLineDone;
	uint32_t speedPerLine;
} FXInfo_s;

extern FXInfo_s SuperFX;

uint8_t GetSuperFX(uint16_t address);
void    SetSuperFX(uint8_t Byte, uint16_t Address);
void    SuperFXExec(bool setOneLineDone);
void    FxReset(void); /* Reset the FxChip */
void    fx_computeScreenPointers(void);
#endif
