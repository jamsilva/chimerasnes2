#pragma once

#include "utils/base.h"

/* event.c */
void DoHEventProcessingNoFX(void);
void DoHEventProcessingFX  (void);

/* state.c */
void   PPUReset   (bool full);
size_t PPUSaveSize(void);
void   PPUSave    (uint8_t** buffer);
void   PPULoad    (const uint8_t** buffer);
