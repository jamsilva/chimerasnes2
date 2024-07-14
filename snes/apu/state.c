#include "new/apu.h"
#include "new/sdsp.h"
#include "new/ssmp.h"

#include "utils/state.h"

size_t APUSaveSize(void)
{
	return offsetof(apu_state_t,  landing_buffer) +
	       offsetof(ssmp_state_t, buf_begin) +
	       offsetof(sdsp_state_t, voices) + offsetof(sdsp_voice_t, regs) * SDSP_VOICE_COUNT;
}

void APUSave(uint8_t** buffer)
{
	int32_t i;
	SaveToBuffer(buffer, &apu_state,  offsetof(apu_state_t, landing_buffer));
	SaveToBuffer(buffer, &ssmp_state, offsetof(ssmp_state_t, buf_begin));
	SaveToBuffer(buffer, &sdsp_state, offsetof(sdsp_state_t, voices));

	for (i = 0; i < SDSP_VOICE_COUNT; i++)
		SaveToBuffer(buffer, sdsp_state.voices + i, offsetof(sdsp_voice_t, regs));
}

void APULoad(const uint8_t** buffer)
{
	int32_t i;
	LoadFromBuffer(buffer, &apu_state,  offsetof(apu_state_t, landing_buffer));
	LoadFromBuffer(buffer, &ssmp_state, offsetof(ssmp_state_t, buf_begin));
	LoadFromBuffer(buffer, &sdsp_state, offsetof(sdsp_state_t, voices));

	for (i = 0; i < SDSP_VOICE_COUNT; i++)
		LoadFromBuffer(buffer, sdsp_state.voices + i, offsetof(sdsp_voice_t, regs));
}
