#pragma once

#include "basedefs.h"

enum /* Version of the SNES chips for the original SNES model; model 2 (Mini / Jr.) increased each by 1 */
{
	CPU_VER  = 2, /* S-CPU  aka 5A22 */
	PPU1_VER = 1, /* S-PPU1 aka 5C77 */
	PPU2_VER = 3  /* S-PPU2 aka 5C78 */
};
