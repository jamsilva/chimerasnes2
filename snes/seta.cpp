#include "chisnes.h"
#include "seta.h"

uint8_t (*GetSETA)(uint32_t)       = &GetST010;
void (*SetSETA)(uint32_t, uint8_t) = &SetST010;

uint8_t GetSetaDSP(uint32_t Address)
{
	return (GetSETA(Address));
}

void SetSetaDSP(uint8_t Byte, uint32_t Address)
{
	SetSETA(Address, Byte);
}
