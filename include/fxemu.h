#pragma once

#include "utils/base.h"

uint8_t FXGet(uint16_t address);
void    FXSet(uint8_t byte, uint16_t address);
void    FXExecute(bool setOneLineDone);
void    FXReset(void); /* Reset the FxChip */
void    FXComputeScreenPointers(void);
size_t  FXSaveSize(void);
void    FXSave(uint8_t** buffer);
void    FXLoad(const uint8_t** buffer);
