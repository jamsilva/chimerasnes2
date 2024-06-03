#ifndef CHISNES_CONTROLS2_H_
#define CHISNES_CONTROLS2_H_

#include "utils/base.h"

enum
{
	k_HD = 0x80000000,

	k_JP = 0x01000000,
	k_MO = 0x02000000,
	k_SS = 0x04000000,
	k_LG = 0x08000000,

	k_BT = 0x00100000,
	k_PT = 0x00200000,
	k_PS = 0x00400000,

	k_C1 = 0x00000100,
	k_C2 = 0x00000200,
	k_C3 = 0x00000400,
	k_C4 = 0x00000800,
	k_C5 = 0x00001000,
	k_C6 = 0x00002000,
	k_C7 = 0x00004000,
	k_C8 = 0x00008000
};

void     SetupDefaultKeymap();
void     ChangeInputDevice();
void     ProcessInput();
uint32_t ReadJoypad(int32_t which1_0_to_7);
uint32_t ReadPseudoPointer();

#endif
