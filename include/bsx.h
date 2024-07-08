#pragma once

#include "utils/base.h"

uint8_t  GetBSX           (uint32_t address);
void     SetBSX           (uint8_t byte, uint32_t address);
uint8_t  GetBSXPPU        (uint16_t address);
void     SetBSXPPU        (uint8_t byte, uint16_t address);
uint8_t* GetBasePointerBSX(uint32_t address);
bool     InitBSX          (void);
void     ResetBSX         (void);
void     BSXPostLoadState (void);
bool     BSXLoadUserData  (void);
bool     BSXSaveUserData  (void);
