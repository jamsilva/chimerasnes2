#ifndef CHIMERASNES_CX4_H_
#define CHIMERASNES_CX4_H_

extern int16_t CX4WFXVal;
extern int16_t CX4WFYVal;
extern int16_t CX4WFZVal;
extern int16_t CX4WFX2Val;
extern int16_t CX4WFY2Val;
extern int16_t CX4WFDist;
extern int16_t CX4WFScale;
extern int16_t CX41FXVal;
extern int16_t CX41FYVal;
extern int16_t CX41FAngleRes;
extern int16_t CX41FDist;
extern int16_t CX41FDistVal;

void  CX4TransfWireFrame();
void  CX4TransfWireFrame2();
void  CX4CalcWireFrame();
void  CX4Op0D();
void  CX4Op15();
void  CX4Op1F();
void  InitCX4();
void  SetCX4(uint8_t, uint16_t);
uint8_t GetCX4(uint16_t);

uint8_t* GetBasePointerCX4(uint16_t);
uint8_t* GetMemPointerCX4(uint16_t);

static inline uint8_t* CX4GetMemPointer(uint32_t Address)
{
	return (Memory.ROM + ((Address & 0xff0000) >> 1) + (Address & 0x7fff));
}

#endif
