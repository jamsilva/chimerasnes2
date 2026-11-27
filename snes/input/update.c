#include "new/input.h"

#include "new/config.h"

#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "cpuexec.h"

enum
{
	JUSTIFIER_SELECT = BIT_AT(3)
};

SControlState ControlState;
uint8_t ControlConfig        = JOYPAD;
uint8_t PendingControlConfig = JOYPAD;

static inline uint8_t FlagIOBit(uint8_t n)
{
	return Memory->FillRAM[0x4213] & (0x40 << n);
}

static inline void DoGunLatch(int16_t x, int16_t y)
{
	x += 40;

	if (x > 295)
		x = 295;
	else if (x < 40)
		x = 40;

	if (y > PPU.ScreenHeight - 1)
		y = PPU.ScreenHeight - 1;
	else if (y < 0)
		y = 0;

	PPU.GunHLatch = (uint16_t)  x;
	PPU.GunVLatch = (uint16_t) (y + 1);
}

static inline void DoMACSRifleLatch(int16_t x, int16_t y)
{
	PPU.GunHLatch = (uint16_t) (x + 76);
	PPU.GunVLatch = (uint16_t) (y + 42);
}

void SetJoypadLatch(bool latch)
{
	bool prevLatch = ControlState.latch;
	ControlState.latch = latch;

	if (prevLatch == latch)
		return;

	if (prevLatch) /* 1 written, plug in new controllers now */
	{
		if (ControlConfig == PendingControlConfig)
			return;

		ControlConfig = PendingControlConfig;
		ControlState.miscButtons[0] = (ControlConfig >= MOUSE_PORT1 && ControlConfig <= MICE);
		ControlState.miscButtons[1] = (ControlConfig == MICE);
		return;
	}

	memset(ControlState.readIndex, 0, sizeof(ControlState.readIndex));

	if (ControlConfig == JUSTIFIERS)
		ControlState.miscButtons[0] ^= JUSTIFIER_SELECT;
}

/* prevent ReadIndex from overflowing (only latching resets it)
 * otherwise $4016/7 reads will start returning input data again. */
static inline uint8_t IncreaseReadIdx(int32_t n, uint8_t i)
{
	uint8_t oldVal = ControlState.readIndex[n][i];

	if (oldVal < 255)
		ControlState.readIndex[n][i]++;

	return oldVal;
}

static inline uint8_t ReadJOYSERnLatched(uint8_t n)
{
	uint8_t mouse = n;

	if ((n == 1 && ControlConfig == MOUSE_PORT1) ||
	    (n == 0 && ControlConfig != MULTI8 && ControlConfig != MICE))
		return !!(ControlState.joypadButtons[0] & 0x8000);

	switch (ControlConfig)
	{
		case MULTI8:
		case MULTI5:
			return 2;
		case JOYPADS:
			return !!(ControlState.joypadButtons[n] & 0x8000);
		case MOUSE_PORT2:
			mouse = 0;
			fallthrough();
		case MOUSE_PORT1:
		case MICE:
			ControlState.miscButtons[mouse] += 0x10;

			if ((ControlState.miscButtons[mouse] & 0x30) == 0x30)
				ControlState.miscButtons[mouse] &= ~0x30;

			return 0;
		case SUPERSCOPE:
		case JUSTIFIER:
		case JUSTIFIERS:
			return 0;
		case MACSRIFLE:
			return !!ControlState.miscButtons[0];
		case JOYPAD:
		default:
			return 0;
	}
}

uint8_t ReadJOYSERn(uint8_t n)
{
	uint8_t bits = (CPU.OpenBus & ~3) | ((n == 1) ? 0x1c : 0);
	uint8_t multiBase = 1;
	uint8_t mouse = n;
	uint8_t i, read;

	if (ControlState.latch)
		return bits | ReadJOYSERnLatched(n);

	if ((n == 1 && ControlConfig == MOUSE_PORT1) ||
	    (n == 0 && ControlConfig != MOUSE_PORT1 && ControlConfig != MULTI8 && ControlConfig != MICE))
	{
		read = IncreaseReadIdx(n, 0);
		return bits | ((read >= 16) || (ControlState.joypadButtons[0] & (0x8000 >> read)));
	}

	switch (ControlConfig)
	{
		case MULTI8:
			multiBase = 4 * n;
			fallthrough();
		case MULTI5:
			read = IncreaseReadIdx(n, FlagIOBit(n) ? 0 : 1);
			multiBase += FlagIOBit(n) ? 0 : 2;

			for (i = 0; i < 2; i++)
				bits |= ((read >= 16) || (ControlState.joypadButtons[multiBase + i] & (0x8000 >> read))) << i;

			return bits;
		case JOYPADS:
			read = IncreaseReadIdx(n, 0);
			return bits | ((read >= 16) || (ControlState.joypadButtons[n] & (0x8000 >> read)));
		case MOUSE_PORT2:
			mouse = 0;
			fallthrough();
		case MOUSE_PORT1:
		case MICE:
			read = IncreaseReadIdx(n, 0);

			if (read < 8)
				return bits;
			else if (read < 16)
				return bits | (uint8_t) !!(ControlState.miscButtons[mouse] & (0x00008000 >> read));
			else if (read < 24)
				return bits | (uint8_t) !!(ControlState.y[mouse]           & (0x00800000 >> read));
			else if (read < 32)
				return bits | (uint8_t) !!(ControlState.x[mouse]           & (0x80000000 >> read));

			return bits | 1;
		case SUPERSCOPE:
			read = IncreaseReadIdx(n, 0);
			return bits | ((read >= 8) || (ControlState.miscButtons[0] & (0x80 >> read)));
		case JUSTIFIER:
		case JUSTIFIERS:
			read = IncreaseReadIdx(n, 0);

			if (read < 24)
				return bits | (uint8_t) !!((0xaa7000 >> read) & 1);
			else if (read < 32)
				return bits | (uint8_t) !!(ControlState.miscButtons[0] & (0x80000000 >> read));

			return bits | 1;
		case MACSRIFLE:
			return bits | (uint8_t) !!ControlState.miscButtons[0];
		case JOYPAD:
		default:
			return bits;
	}
}

void DoAutoJoypad(void)
{
	uint8_t i, j;
	uint8_t multiBase = 1;
	SetJoypadLatch(true);
	SetJoypadLatch(false);

	switch (ControlConfig)
	{
		case MULTI8:
			j = FlagIOBit(0) ? 0 : 2;

			for (i = 0; i < 8; i += 4, j++)
				Write16u(Memory->FillRAM + 0x4218 + i, ControlState.joypadButtons[j]);

			ControlState.readIndex[0][!FlagIOBit(0)] = 16;
			break;
		case MOUSE_PORT1:
		case MICE:
			Write16u(Memory->FillRAM + 0x4218, ControlState.miscButtons[0]);
			Write16u(Memory->FillRAM + 0x421c, 0);
			ControlState.readIndex[0][0] = 16;
			break;
		case MULTI5:
		case MOUSE_PORT2:
		case JOYPAD:
		case JOYPADS:
		case SUPERSCOPE:
		case MACSRIFLE:
		case JUSTIFIER:
		case JUSTIFIERS:
			Write16u(Memory->FillRAM + 0x4218, ControlState.joypadButtons[0]);
			Write16u(Memory->FillRAM + 0x421c, 0);
			ControlState.readIndex[0][0] = 16;
			break;
		default:
			break;
	}

	switch (ControlConfig)
	{
		case MULTI8:
			multiBase = 4;
			fallthrough();
		case MULTI5:
			j = FlagIOBit(1) ? multiBase : multiBase + 2;

			for (i = 0; i < 8; i += 4, j++)
				Write16u(Memory->FillRAM + 0x421a + i, ControlState.joypadButtons[j]);

			ControlState.readIndex[1][!FlagIOBit(1)] = 16;
			break;
		case MOUSE_PORT2:
		case MICE:
			Write16u(Memory->FillRAM + 0x421a, ControlState.miscButtons[ControlConfig == MICE]);
			Write16u(Memory->FillRAM + 0x421e, 0);
			ControlState.readIndex[1][0] = 16;
			break;
		case JOYPAD:
			Write16u(Memory->FillRAM + 0x421a, 0);
			Write16u(Memory->FillRAM + 0x421e, 0);
			break;
		case MOUSE_PORT1:
		case JOYPADS:
			Write16u(Memory->FillRAM + 0x421a, ControlState.joypadButtons[1]);
			Write16u(Memory->FillRAM + 0x421e, 0);
			ControlState.readIndex[1][0] = 16;
			break;
		case SUPERSCOPE:
		case MACSRIFLE:
			Memory->FillRAM[0x421a] = 0xff;
			Memory->FillRAM[0x421b] = ControlState.miscButtons[0];
			Write16u(Memory->FillRAM + 0x421e, 0);
			ControlState.readIndex[1][0] = 16;
			break;
		case JUSTIFIER:
		case JUSTIFIERS:
			Write16u(Memory->FillRAM + 0x421a, 0x000e);
			Write16u(Memory->FillRAM + 0x421e, 0);
			ControlState.readIndex[1][0] = 16;
			break;
		default:
			break;
	}
}

void ControlEOF(void)
{
	uint8_t justifierIndex;

	switch (ControlConfig)
	{
		case JOYPAD:
		case JOYPADS:
		case MULTI5:
		case MULTI8:
		case MOUSE_PORT1:
		case MOUSE_PORT2:
		case MICE:
			PPU.GunHLatch = 0;
			PPU.GunVLatch = 1000; /* i.e., never latch */
			return;
		case SUPERSCOPE:
			DoGunLatch(ControlState.x[0], ControlState.y[0]);
			DrawCrosshair(ControlState.crosshairs, ControlState.x[0], ControlState.y[0]);
			return;
		case JUSTIFIER:
			ControlState.miscButtons[0] &= ~JUSTIFIER_SELECT;
			fallthrough();
		case JUSTIFIERS:
			justifierIndex = !!(ControlState.miscButtons[0] & JUSTIFIER_SELECT);
			DoGunLatch(ControlState.x[justifierIndex], ControlState.y[justifierIndex]);
			DrawCrosshair(ControlState.crosshairs + 1, ControlState.x[0], ControlState.y[0]);

			if (ControlConfig == JUSTIFIERS)
				DrawCrosshair(ControlState.crosshairs + 2, ControlState.x[1], ControlState.y[1]);

			return;
		case MACSRIFLE:
			DoMACSRifleLatch(ControlState.x[0], ControlState.y[0]);
			DrawCrosshair(ControlState.crosshairs + 3, ControlState.x[0], ControlState.y[0]);
			return;
		default:
			return;
	}
}

void ControlsReset(bool full)
{
	memset(ControlState.readIndex, 0, sizeof(ControlState.readIndex));
	ControlState.latch = false;

	if (!full)
		return;

	ControlState.miscButtons[1] &= ~0x30;

	if (ControlConfig >= MOUSE_PORT1 && ControlConfig <= MICE)
		ControlState.miscButtons[0] &= ~0x30;
	else if (ControlConfig == JUSTIFIERS)
		ControlState.miscButtons[0] &= ~JUSTIFIER_SELECT;
}
