#pragma once

#include "libretro.h"

extern retro_environment_t EnvironmentCall;

void SetCoreOptions   (void);
void UpdateCoreOptions(bool firstRun);
