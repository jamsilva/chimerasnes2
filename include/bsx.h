#pragma once

#include "utils/base.h"

uint8_t  GetBSX           (uint32_t address);
void     SetBSX           (uint8_t byte, uint32_t address);
uint8_t  GetBSXPPU        (uint16_t address);
void     SetBSXPPU        (uint8_t byte, uint16_t address);
uint8_t* GetBasePointerBSX(uint32_t address);
bool     InitBSX          (void);
void     ResetBSX         (bool full);
bool     BSXLoadUserData  (void);
bool     BSXSaveUserData  (void);
size_t   BSXSaveSize      (void);
void     BSXSave          (uint8_t** buffer);
void     BSXLoad          (const uint8_t** buffer);
