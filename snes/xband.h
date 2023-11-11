#ifndef CHISNES_XBAND_H_
#define CHISNES_XBAND_H_

START_EXTERN_C
uint8  GetXBAND(uint32 Address);
void   SetXBAND(uint8 Byte, uint32 Address);
uint8* GetBasePointerXBAND(uint32 Address);
uint8* GetMemPointerXBAND(uint32 Address);
void   ResetXBAND(bool8 full);
END_EXTERN_C

#endif
