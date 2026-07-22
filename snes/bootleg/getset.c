#include "new/bootleg.h"
#include "new/cpu.h"

typedef struct SBootlegProtection
{
	union
	{
		uint8_t      bitswapLatch;
		BIT_ARRAY(8, aluState);
	};

	uint8_t (*get)(const struct SBootlegProtection* bp, uint32_t address);
	void    (*set)(struct SBootlegProtection* bp, uint8_t byte, uint32_t address);
} SBootlegProtection;

#define FUNC_TO_BIT(func) BIT_AT((func) - 2)
#define ALU_PORT(address)  (((address) >> 8) & 0x7)

enum
{
	ALU_CLEAR     = 0,
	ALU_DATA0     = 2,
	ALU_BIT_DATA0 = FUNC_TO_BIT(ALU_DATA0),
	ALU_DATA1     = 3,
	ALU_BIT_DATA1 = FUNC_TO_BIT(ALU_DATA1),
	ALU_DATA2     = 4,
	ALU_BIT_DATA2 = FUNC_TO_BIT(ALU_DATA2),
	ALU_DATA3     = 5,
	ALU_BIT_DATA3 = FUNC_TO_BIT(ALU_DATA3),
	ALU_DATA_BITS = ALU_BIT_DATA0 | ALU_BIT_DATA1 | ALU_BIT_DATA2 | ALU_BIT_DATA3,
	ALU_DIR       = 6,
	ALU_BIT_DIR   = FUNC_TO_BIT(ALU_DIR),
	ALU_FUNC      = 7,
	ALU_BIT_FUNC  = FUNC_TO_BIT(ALU_FUNC)
};

SBootlegProtection* BootlegProtection(void)
{
	static SBootlegProtection BootlegProtection;
	return &BootlegProtection;
}

uint8_t BootlegFixedGet(const SBootlegProtection* bp, uint32_t address)
{
	(void) bp;
	uint16_t offset = address & 0xffff;

	switch (offset & 3)
	{
		case 0:  return 0x55;
		case 1:  return 0x0F;
		case 2:  return 0xAA;
		default: return 0xF0;
	}
}

void BootlegFixedSet(SBootlegProtection* bp, uint8_t byte, uint32_t address)
{
	(void) bp;
	(void) byte;
	(void) address;
}

uint8_t BootlegBitswapGet(const SBootlegProtection* bp, uint32_t address)
{
	(void) address;
	return bp->bitswapLatch;
}

void BootlegBitswapSet(SBootlegProtection* bp, uint8_t byte, uint32_t address)
{
	(void) address;

	/* Convert bits 76543210 to 06712345 */
	bp->bitswapLatch = ((byte & BIT_AT(7)) >> 2) |
					    (byte & BIT_AT(6))       |
					   ((byte & BIT_AT(5)) >> 5) |
					   ((byte & BIT_AT(4)) >> 3) |
					   ((byte & BIT_AT(3)) >> 1) |
					   ((byte & BIT_AT(2)) << 1) |
					   ((byte & BIT_AT(1)) << 3) |
					   ((byte & BIT_AT(0)) << 7);
}

uint8_t BootlegALUGet(const SBootlegProtection* bp, uint32_t address)
{
	uint8_t port = ALU_PORT(address);
	uint8_t data = bp->aluState & ALU_DATA_BITS; /* Get current data bits */

	if (port != 0x01) /* Not 0x81xx - Read result */
		return CPU.OpenBus;

	if (bp->aluState & ALU_BIT_FUNC) /* Function = Shift */
	{
		if (bp->aluState & ALU_BIT_DIR) /* Direction = Right/Down */
			return data >> 1;

		return (data << 1) & ALU_DATA_BITS; /* Direction = Left/Up */
	}

	/* Function = Count */
	if (bp->aluState & ALU_BIT_DIR) /* Direction = Down/Right (minus) */
		return (data - 1) & ALU_DATA_BITS;

	return (data + 1) & ALU_DATA_BITS; /* Direction = Up/Left (plus) */
}

void BootlegALUSet(SBootlegProtection* bp, uint8_t byte, uint32_t address)
{
	(void) byte;
	uint8_t port = ALU_PORT(address);

	switch (port)
	{
		case ALU_CLEAR: /* 0x80xx - Clear all bits */
			bp->aluState = 0;
			break;
		case ALU_DATA0: /* 0x82xx - Set Data bit0 */
			bp->aluState |= ALU_BIT_DATA0;
			break;
		case ALU_DATA1: /* 0x83xx - Set Data bit1 */
			bp->aluState |= ALU_BIT_DATA1;
			break;
		case ALU_DATA2: /* 0x84xx - Set Data bit2 */
			bp->aluState |= ALU_BIT_DATA2;
			break;
		case ALU_DATA3: /* 0x85xx - Set Data bit3 */
			bp->aluState |= ALU_BIT_DATA3;
			break;
		case ALU_DIR: /* 0x86xx - Set ALU Direction */
			bp->aluState |= ALU_BIT_DIR;
			break;
		case ALU_FUNC: /* 0x87xx - Set ALU Function */
			bp->aluState |= ALU_BIT_FUNC;
			break;
		default:
			break;
	}
}

uint8_t BootlegGet(uint32_t address)
{
	SBootlegProtection* bp = BootlegProtection();
	return bp->get(bp, address);
}

void BootlegSet(uint8_t byte, uint32_t address)
{
	SBootlegProtection* bp = BootlegProtection();
	bp->set(bp, byte, address);
}

void SetBootlegType(uint8_t type)
{
	SBootlegProtection* bp = BootlegProtection();
	memset(bp, 0, sizeof(SBootlegProtection));
	
	switch (type)
	{
		case BOOTLEG_FIXED:
			bp->get = &BootlegFixedGet;
			bp->set = &BootlegFixedSet;
			return;
		case BOOTLEG_BITSWAP:
			bp->get = &BootlegBitswapGet;
			bp->set = &BootlegBitswapSet;
			return;
		case BOOTLEG_ALU:
			bp->get = &BootlegALUGet;
			bp->set = &BootlegALUSet;
			return;
	}
}
