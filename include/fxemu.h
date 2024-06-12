#ifndef CHISNES_FXEMU_H_
#define CHISNES_FXEMU_H_

#include "utils/base.h"

uint8_t FXGet(uint16_t address);
void    FXSet(uint8_t byte, uint16_t address);
void    FXExecute(bool setOneLineDone);
void    FXReset(void); /* Reset the FxChip */
void    FXComputeScreenPointers(void);
#endif
