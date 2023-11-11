#ifndef CHISNES_GETSET_H_
#define CHISNES_GETSET_H_

#include <stdint.h>

#include "memmap.h"

extern uint8_t OpenBus;

uint8_t GetByte(uint32_t Address);
uint16_t GetWord(uint32_t Address, s9xwrap_t w);
void SetByte(uint8_t Byte, uint32_t Address);
void SetWord(uint16_t Word, uint32_t Address, s9xwrap_t w, s9xwriteorder_t o);
void SetPCBase(uint32_t Address);
uint8_t* GetBasePointer(uint32_t Address);
uint8_t* GetMemPointer(uint32_t Address);
#endif
