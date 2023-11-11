#pragma once

#include "basedefs.h"

#define PRE(x)    CONCAT(NAME, x)
#define POST(x)   CONCAT(x, NAME)
#define IN(a, b)  CONCAT(a, CONCAT(NAME, b))
