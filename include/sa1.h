#ifndef CHISNES_SA1_H_
#define CHISNES_SA1_H_

#include "new_sa1.h"

uint8_t  SA1GetByte(uint32_t address);
void     SA1SetByte(uint8_t byte, uint32_t address);
uint16_t SA1GetWord(uint32_t address, wrap_t w);
void     SA1SetWord(uint16_t Word, uint32_t address, wrap_t w, writeorder_t o);
void     SA1SetPCBase(uint32_t address);
uint8_t  SA1Get(uint16_t address);
void     SA1Set(uint8_t byte, uint16_t address);
void     SA1Init();
void     SA1MainLoop();
void     SA1PostLoadState();

#endif
