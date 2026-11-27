#pragma once

#include "libretro.h"

extern retro_environment_t EnvironmentCall;

enum
{
	FRAMESKIP_DISABLED = 0,
	FRAMESKIP_AUTO     = 1,
	FRAMESKIP_MANUAL   = 2
};

void SetFrameskipConfig        (uint8_t type, uint8_t threshold);
void SetAudioBuffStatusCallback(void);
void SetCoreOptions            (void);
void UpdateCoreOptions         (bool firstRun);
