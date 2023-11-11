#ifndef CHISNES_GETSET_H_
#define CHISNES_GETSET_H_

#include <stdint.h>

#include "memmap.h"

uint8_t GetByte(uint32_t Address);
uint16_t GetWord(uint32_t Address, wrap_t w);
void SetByte(uint8_t Byte, uint32_t Address);
void SetWord(uint16_t Word, uint32_t Address, wrap_t w, writeorder_t o);
void SetPCBase(uint32_t Address);
uint8_t* GetBasePointer(uint32_t Address);
uint8_t* GetMemPointer(uint32_t Address);
#endif
