#ifndef CHISNES_CX4_H_
#define CHISNES_CX4_H_

#include "utils/base.h"

void     InitCX4();
uint8_t  GetCX4(uint16_t Address);
void     SetCX4(uint8_t byte, uint16_t Address);
uint8_t* GetBasePointerCX4(uint16_t Address);
uint8_t* GetMemPointerCX4(uint16_t Address);

#endif
