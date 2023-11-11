#include <stdbool.h>

#include "chisnes.h"
#include "memmap.h"
#include "display.h"
#include "bsx.h"
#include "cpuexec.h"
#include "new/config.h"

#define BIOS_SIZE  0x100000
#define FLASH_SIZE 0x100000
#define BSRAM_SIZE 0x80000

#define BSXPPUBASE 0x2180

typedef struct
{
	int hours;
	int minutes;
	int seconds;
	int ticks;
} SBSX_RTC;

static SBSX_RTC BSX_RTC;

// flash card vendor information
static const uint8_t flashcard[20] =
{
	0x4D, 0x00, 0x50, 0x00,	// vendor id
	0x00, 0x00,				// ?
//	0x2B, 0x00,				// 2MB Flash (1MB = 0x2A)
	0x2A, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

static const uint8_t init2192[32] = // FIXME
{
	00, 00, 00, 00, 00,		// unknown
	01, 01, 00, 00, 00,
	00,						// seconds (?)
	00,						// minutes
	00,						// hours
	10, 10, 10, 10, 10,		// unknown
	10, 10, 10, 10, 10,		// dummy
	00, 00, 00, 00, 00, 00, 00, 00, 00
};

static bool  FlashMode;
static uint32_t FlashSize;
static uint8_t *MapROM, *FlashROM;

static void  BSX_Map_SNES();
static void  BSX_Map_LoROM();
static void  BSX_Map_HiROM();
static void  BSX_Map_MMC();
static void  BSX_Map_FlashIO();
static void  BSX_Map_SRAM();
static void  BSX_Map_BSRAM();
static void  BSX_Map_BIOS();
static void  BSX_Map_RAM();
static void  BSX_Map_Dirty();
static void  BSX_Map();
static void  BSX_Set_Bypass_FlashIO(uint16_t, uint8_t);
static uint8_t BSX_Get_Bypass_FlashIO(uint16_t);
static bool BSX_LoadBIOS();
static void  map_psram_mirror_sub(uint32_t);
static int   is_bsx(unsigned char*);

static void BSX_Map_SNES()
{
	// These maps will be partially overwritten

	int c;

	// Banks 00->3F and 80->BF
	for (c = 0; c < 0x400; c += 16)
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockIsRAM[c + 0] = Memory->BlockIsRAM[c + 0x800] = true;
		Memory->BlockIsRAM[c + 1] = Memory->BlockIsRAM[c + 0x801] = true;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;
	}
}

static void BSX_Map_LoROM()
{
	// These maps will be partially overwritten

	int i, c;

	// Banks 00->3F and 80->BF
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &MapROM[(c << 11) % FlashSize] - 0x8000;
			Memory->BlockIsRAM[i] = Memory->BlockIsRAM[i + 0x800] = BSX.write_enable;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = !BSX.write_enable;
		}
	}

	// Banks 40->7F and C0->FF
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 8; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xC00] = &MapROM[(c << 11) % FlashSize];

		for (i = c + 8; i < c + 16; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xC00] = &MapROM[(c << 11) % FlashSize] - 0x8000;

		for (i = c; i < c + 16; i++)
		{
			Memory->BlockIsRAM[i + 0x400] = Memory->BlockIsRAM[i + 0xC00] = BSX.write_enable;
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xC00] = !BSX.write_enable;
		}
	}
}

static void BSX_Map_HiROM()
{
	// These maps will be partially overwritten

	int i, c;

	// Banks 00->3F and 80->BF
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = &MapROM[(c << 12) % FlashSize];
			Memory->BlockIsRAM[i] = Memory->BlockIsRAM[i + 0x800] = BSX.write_enable;
			Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = !BSX.write_enable;
		}
	}

	// Banks 40->7F and C0->FF
	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c; i < c + 16; i++)
		{
			Memory->Map[i + 0x400] = Memory->Map[i + 0xC00] = &MapROM[(c << 12) % FlashSize];
			Memory->BlockIsRAM[i + 0x400] = Memory->BlockIsRAM[i + 0xC00] = BSX.write_enable;
			Memory->BlockIsROM[i + 0x400] = Memory->BlockIsROM[i + 0xC00] = !BSX.write_enable;
		}
	}
}

static void BSX_Map_MMC()
{
	int c;

	// Banks 01->0E:5000-5FFF
	for (c = 0x010; c < 0x0F0; c += 16)
	{
		Memory->Map[c + 5]        = (uint8_t*) MAP_BSX;
		Memory->BlockIsRAM[c + 5] = Memory->BlockIsROM[c + 5] = false;
	}
}

static void BSX_Map_FlashIO()
{
	int c;

	if (BSX.MMC[0x0C] || BSX.MMC[0x0D])
	{
		// Bank C0:0000, 2AAA, 5555, FF00-FF1F
		for (c = 0; c < 16; c++)
		{
			Memory->Map[c + 0xC00]        = (uint8_t*) MAP_BSX;
			Memory->BlockIsRAM[c + 0xC00] = true;
			Memory->BlockIsROM[c + 0xC00] = false;
		}
	}
}

static void BSX_Map_SRAM()
{
	int c;

	// Banks 10->17:5000-5FFF
	for (c = 0x100; c < 0x180; c += 16)
	{
		Memory->Map[c + 5]        = (uint8_t*) Memory->SRAM + ((c & 0x70) << 8) - 0x5000;
		Memory->BlockIsRAM[c + 5] = true;
		Memory->BlockIsROM[c + 5] = false;
	}
}

static void map_psram_mirror_sub(uint32_t bank)
{
	int i, c;

	bank <<= 4;

	if (BSX.MMC[0x02])
	{
		for (c = 0; c < 0x100; c += 16)
		{
			for (i = c; i < c + 16; i++)
			{
				Memory->Map[i + bank]        = &Memory->BSRAM[(c << 12) % BSRAM_SIZE];
				Memory->BlockIsRAM[i + bank] = true;
				Memory->BlockIsROM[i + bank] = false;
			}
		}
	}
	else
	{
		for (c = 0; c < 0x100; c += 16)
		{
			for (i = c; i < c + 8; i++)
				Memory->Map[i + bank] = &Memory->BSRAM[(c << 11) % BSRAM_SIZE];

			for (i = c + 8; i < c + 16; i++)
				Memory->Map[i + bank] = &Memory->BSRAM[(c << 11) % BSRAM_SIZE] - 0x8000;

			for (i = c; i < c + 16; i++)
			{
				Memory->BlockIsRAM[i + bank] = true;
				Memory->BlockIsROM[i + bank] = false;
			}
		}
	}
}

static void BSX_Map_BSRAM()
{
	int c;

	// Banks 70->77:0000-FFFF
	// FIXME: could be toggled by $03
	for (c = 0; c < 0x80; c++)
	{
		Memory->Map[c + 0x700]        = &Memory->BSRAM[((c & 0x70) << 12) % BSRAM_SIZE];
		Memory->BlockIsRAM[c + 0x700] = true;
		Memory->BlockIsROM[c + 0x700] = false;
	}

	// Banks 20->3F:6000-7FFF mirrors 70->77:6000-7FFF
	for (c = 0x200; c < 0x400; c += 16)
	{
		Memory->Map[c + 6]        = &Memory->BSRAM[((c & 0x70) << 12) % BSRAM_SIZE];
		Memory->Map[c + 7]        = &Memory->BSRAM[((c & 0x70) << 12) % BSRAM_SIZE];
		Memory->BlockIsRAM[c + 6] = true;
		Memory->BlockIsRAM[c + 7] = true;
		Memory->BlockIsROM[c + 6] = false;
		Memory->BlockIsROM[c + 7] = false;
	}

	if (!BSX.MMC[0x05])
		// Banks 40->4F:0000-FFFF mirrors 70->77:0000-7FFF
		map_psram_mirror_sub(0x40);

	if (!BSX.MMC[0x06])
		// Banks 50->5F:0000-FFFF mirrors 70->77:0000-7FFF
		map_psram_mirror_sub(0x50);

	// FIXME
	if (!BSX.MMC[0x03])
		// Banks 60->6F:0000-FFFF mirrors 70->77:0000-7FFF (?)
		map_psram_mirror_sub(0x60);
}

static void BSX_Map_BIOS()
{
	int i, c;

	// Banks 00->1F:8000-FFFF
	if (BSX.MMC[0x07])
	{
		for (c = 0; c < 0x200; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i]        = &Memory->BIOSROM[(c << 11) % BIOS_SIZE] - 0x8000;
				Memory->BlockIsRAM[i] = false;
				Memory->BlockIsROM[i] = true;
			}
		}
	}

	// Banks 80->9F:8000-FFFF
	if (BSX.MMC[0x08])
	{
		for (c = 0; c < 0x200; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i + 0x800]        = &Memory->BIOSROM[(c << 11) % BIOS_SIZE] - 0x8000;
				Memory->BlockIsRAM[i + 0x800] = false;
				Memory->BlockIsROM[i + 0x800] = true;
			}
		}
	}
}

static void BSX_Map_RAM()
{
	int c;

	// Banks 7E->7F
	for (c = 0; c < 16; c++)
	{
		Memory->Map[c + 0x7E0]        = Memory->RAM;
		Memory->Map[c + 0x7F0]        = Memory->RAM + 0x10000;
		Memory->BlockIsRAM[c + 0x7E0] = true;
		Memory->BlockIsRAM[c + 0x7F0] = true;
		Memory->BlockIsROM[c + 0x7E0] = false;
		Memory->BlockIsROM[c + 0x7F0] = false;
	}
}

static void BSX_Map_Dirty()
{
	// for the quick bank change

	int i, c;

	// Banks 00->1F and 80->9F:8000-FFFF
	if (BSX.MMC[0x02])
	{
		for (c = 0; c < 0x200; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i] = Memory->Map[i + 0x800] = &MapROM[(c << 12) % FlashSize];
				Memory->BlockIsRAM[i] = Memory->BlockIsRAM[i + 0x800] = BSX.write_enable;
				Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = !BSX.write_enable;
			}
		}
	}
	else
	{
		for (c = 0; c < 0x200; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i] = Memory->Map[i + 0x800] = &MapROM[(c << 11) % FlashSize] - 0x8000;
				Memory->BlockIsRAM[i] = Memory->BlockIsRAM[i + 0x800] = BSX.write_enable;
				Memory->BlockIsROM[i] = Memory->BlockIsROM[i + 0x800] = !BSX.write_enable;
			}
		}
	}
}

static void BSX_Map()
{
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
	CPU.PCBase      = NULL;

	memcpy(BSX.prevMMC, BSX.MMC, sizeof(BSX.MMC));

	// Do a quick bank change
	if (BSX.dirty2 && !BSX.dirty)
	{
		BSX_Map_Dirty();
		BSX_Map_BIOS();

		BSX.dirty2 = false;

		map_WriteProtectROM();
		return;
	}

	if (BSX.MMC[0x01])
	{
		MapROM    = Memory->BSRAM;
		FlashSize = BSRAM_SIZE;
	}
	else
	{
		MapROM    = FlashROM;
		FlashSize = FLASH_SIZE;
	}

	BSX_Map_SNES();

	if (BSX.MMC[0x02])
		BSX_Map_HiROM();
	else
		BSX_Map_LoROM();

	BSX_Map_BSRAM();
	BSX_Map_SRAM();
	BSX_Map_RAM();

	BSX_Map_BIOS();
	BSX_Map_FlashIO();
	BSX_Map_MMC();

	// Monitor new register changes
	BSX.dirty  = false;
	BSX.dirty2 = false;

	map_WriteProtectROM();
}

static uint8_t BSX_Get_Bypass_FlashIO(uint16_t offset)
{
	if (BSX.MMC[0x02])
		return (MapROM[offset]);
	else
	{
		if (offset < 0x8000)
			return (MapROM[offset]);
		else
			return (MapROM[offset - 0x8000]);
	}
}

static void BSX_Set_Bypass_FlashIO(uint16_t offset, uint8_t byte)
{
	if (BSX.MMC[0x02])
		MapROM[offset] = byte;
	else
	{
		if (offset < 0x8000)
			MapROM[offset] = byte;
		else
			MapROM[offset - 0x8000] = byte;
	}
}

uint8_t GetBSX(uint32_t address)
{
	uint8_t  bank   = (address >> 16) & 0xFF;
	uint16_t offset = address & 0xFFFF;
	uint8_t  t      = 0;

	// MMC
	if ((bank >= 0x01 && bank <= 0x0E) && (offset == 0x5000))
		return (BSX.MMC[bank]);

	// Flash IO
	if (bank == 0xC0)
	{
		// default: read-through mode
		t = BSX_Get_Bypass_FlashIO(offset);

		// note: may be more registers, purposes unknown
		switch (offset)
		{
		case 0x0002:
			if (BSX.flash_enable)
				t = 0x80; // status register?
			break;

		case 0x5555:
			if (BSX.flash_enable)
				t = 0x80; // ???
			break;

		case 0xFF00:
		case 0xFF02:
		case 0xFF04:
		case 0xFF06:
		case 0xFF08:
		case 0xFF0A:
		case 0xFF0C:
		case 0xFF0E:
		case 0xFF10:
		case 0xFF12:
			// return flash vendor information
			if (BSX.read_enable)
				t = flashcard[offset - 0xFF00];
			break;
		}
	}

	return (t);
}

void SetBSX(uint8_t byte, uint32_t address)
{
	uint8_t  bank   = (address >> 16) & 0xFF;
	uint16_t offset = address & 0xFFFF;

	// MMC
	if ((bank >= 0x01 && bank <= 0x0E) && (offset == 0x5000))
	{
		switch (bank)
		{
		case 0x01:
		case 0x02:
		case 0x03:
		case 0x04:
		case 0x05:
		case 0x06:
		case 0x09:
		case 0x0A:
		case 0x0B:
		case 0x0C:
		case 0x0D:
			if (BSX.MMC[bank] != byte)
			{
				BSX.MMC[bank] = byte;
				BSX.dirty     = true;
			}
			break;

		case 0x07:
		case 0x08:
			if (BSX.MMC[bank] != byte)
			{
				BSX.MMC[bank] = byte;
				BSX.dirty2    = true;
			}
			break;

		case 0x0E:
			BSX.MMC[bank] = byte;
			if (byte && (BSX.dirty || BSX.dirty2))
			{
				BSX_Map();
			}
			break;
		}
	}

	// Flash IO
	if (bank == 0xC0)
	{
		BSX.old_write = BSX.new_write;
		BSX.new_write = address;

		// ???: double writes to the desired address will bypass
		// flash registers
		if (BSX.old_write == BSX.new_write && BSX.write_enable)
		{
			BSX_Set_Bypass_FlashIO(offset, byte);
			return;
		}

		// flash command handling
		// note: incomplete
		switch (offset)
		{
		case 0x0000:
			BSX.flash_command <<= 8;
			BSX.flash_command |= byte;
			if ((BSX.flash_command & 0xFFFF) == 0x38D0)
			{
				// retrieve information about the flash card
				BSX.flash_enable = true;
				BSX.read_enable  = true;
			}
			break;

		case 0x2AAA:
			BSX.flash_command <<= 8;
			BSX.flash_command |= byte;
			break;

		case 0x5555:
			BSX.flash_command <<= 8;
			BSX.flash_command |= byte;

			switch (BSX.flash_command & 0xFFFFFF)
			{
			case 0xAA55F0:
				// turn off flash i/o
				BSX.flash_enable = false;
				BSX.write_enable = false;
				BSX.read_enable  = false;
				break;

			case 0xAA55A0:
				// enable writing to flash
				BSX.old_write    = 0;
				BSX.new_write    = 0;
				BSX.flash_enable = true;
				BSX.write_enable = true;
				BSX_Map();
				break;

			case 0xAA5570:
				// turn on write-protection
				BSX.write_enable = false;
				BSX_Map();
				break;

			case 0xAA5580:
			case 0xAA5510:
				// ???
				break;
			}

			break;
		}
	}
}

uint8_t GetBSXPPU(uint16_t address)
{
	uint8_t t;

	// known read registers
	switch (address)
	{
	// Test register low? (r/w)
	case 0x2188:
		t = BSX.PPU[0x2188 - BSXPPUBASE];
		break;

	// Test register high? (r/w)
	case 0x2189:
		t = BSX.PPU[0x2189 - BSXPPUBASE];
		break;

	case 0x218A:
		t = BSX.PPU[0x218A - BSXPPUBASE];
		break;

	case 0x218C:
		t = BSX.PPU[0x218C - BSXPPUBASE];
		break;

	// Transmission number low? (r/w)
	case 0x218E:
		t = BSX.PPU[0x218E - BSXPPUBASE];
		break;

	// Transmission number high? (r/w)
	case 0x218F:
		t = BSX.PPU[0x218F - BSXPPUBASE];
		break;

	// Status register? (r)
	case 0x2190:
		t = BSX.PPU[0x2190 - BSXPPUBASE];
		break;

	// Data register? (r/w)
	case 0x2192:
		t = BSX.PPU[0x2192 - BSXPPUBASE];

		// test
		if (BSX.out_index == 0 || BSX.out_index == 1)
		{
			t = 0;
			BSX.out_index++;
		}
		else
			t = BSX.test2192[BSX.out_index++];

		if (BSX.out_index == 32)
			BSX.out_index = 0;

		BSX_RTC.ticks++;
		if (BSX_RTC.ticks >= 1000)
		{
			BSX_RTC.ticks = 0;
			BSX_RTC.seconds++;
		}
		if (BSX_RTC.seconds >= 60)
		{
			BSX_RTC.seconds = 0;
			BSX_RTC.minutes++;
		}
		if (BSX_RTC.minutes >= 60)
		{
			BSX_RTC.minutes = 0;
			BSX_RTC.hours++;
		}
		if (BSX_RTC.hours >= 24)
			BSX_RTC.hours = 0;

		BSX.test2192[0]  = BSX_RTC.ticks & 0xFF;
		BSX.test2192[1]  = (BSX_RTC.ticks & 0xFF00) >> 8;
		BSX.test2192[10] = BSX_RTC.seconds;
		BSX.test2192[11] = BSX_RTC.minutes;
		BSX.test2192[12] = BSX_RTC.hours;

		break;

	// Transmission status? (r/w)
	case 0x2193:
		// Data ready when bits 2/3 clear?
		t = BSX.PPU[0x2193 - BSXPPUBASE] & ~0x0C;
		break;

	// Reset? (r/w)
	case 0x2194:
		t = BSX.PPU[0x2194 - BSXPPUBASE];
		break;

	// Unknown (r)
	case 0x2196:
		t = BSX.PPU[0x2196 - BSXPPUBASE];
		break;

	// Unknown (r/w)
	case 0x2197:
		t = BSX.PPU[0x2197 - BSXPPUBASE];
		break;

	// Modem protocol? (r/w)
	case 0x2199:
		t = BSX.PPU[0x2199 - BSXPPUBASE];
		break;

	default:
		t = CPU.OpenBus;
		break;
	}

	return (t);
}

void SetBSXPPU(uint8_t byte, uint16_t address)
{
	// known write registers
	switch (address)
	{
	// Test register low? (r/w)
	case 0x2188:
		BSX.PPU[0x2188 - BSXPPUBASE] = byte;
		break;

	// Test register high? (r/w)
	case 0x2189:
		BSX.PPU[0x2189 - BSXPPUBASE] = byte;
		break;

	case 0x218A:
		BSX.PPU[0x218A - BSXPPUBASE] = byte;
		break;

	case 0x218B:
		BSX.PPU[0x218B - BSXPPUBASE] = byte;
		break;

	case 0x218C:
		BSX.PPU[0x218C - BSXPPUBASE] = byte;
		break;

	// Transmission number low? (r/w)
	case 0x218E:
		BSX.PPU[0x218E - BSXPPUBASE] = byte;
		break;

	// Transmission number high? (r/w)
	case 0x218F:
		BSX.PPU[0x218F - BSXPPUBASE] = byte;

		// ?
		BSX.PPU[0x218E - BSXPPUBASE] >>= 1;
		BSX.PPU[0x218E - BSXPPUBASE] = BSX.PPU[0x218F - BSXPPUBASE] - BSX.PPU[0x218E - BSXPPUBASE];
		BSX.PPU[0x218F - BSXPPUBASE] >>= 1;

		BSX.PPU[0x2190 - BSXPPUBASE] = 0x80; // ?
		break;

	// Strobe assert? (w)
	case 0x2191:
		BSX.PPU[0x2191 - BSXPPUBASE] = byte;
		BSX.out_index                = 0;
		break;

	// Data register? (r/w)
	case 0x2192:
		BSX.PPU[0x2192 - BSXPPUBASE] = 0x01; // ?
		BSX.PPU[0x2190 - BSXPPUBASE] = 0x80; // ?
		break;

	// Transmission status? (r/w)
	case 0x2193:
		BSX.PPU[0x2193 - BSXPPUBASE] = byte;
		break;

	// Reset? (r/w)
	case 0x2194:
		BSX.PPU[0x2194 - BSXPPUBASE] = byte;
		break;

	// Unknown (r/w)
	case 0x2197:
		BSX.PPU[0x2197 - BSXPPUBASE] = byte;
		break;

	// Modem protocol? (r/w)
	case 0x2199:
		// Lots of modem strings written here when
		// connection is lost or no uplink established
		BSX.PPU[0x2199 - BSXPPUBASE] = byte;
		break;
	}
}

uint8_t* GetBasePointerBSX(uint32_t address)
{
	return (MapROM);
}

static bool BSX_LoadBIOS()
{
	FILE* fp;
	bool r = false;

	fp = fopen(Memory->BSXBIOSROMFileName, "rb");

	if (fp)
	{
		size_t size;

		size = fread((void*) Memory->BIOSROM, 1, BIOS_SIZE + 0x200, fp);
		fclose(fp);
		if (size == BIOS_SIZE)
			r = true;
		else if (size == BIOS_SIZE + 0x200)
		{
			memmove(&Memory->BIOSROM[0], &Memory->BIOSROM[0x200], BIOS_SIZE);
			memset(&Memory->BIOSROM[BIOS_SIZE], 0, 0x200);
			r = true;
		}
	}

	return (r);
}

void InitBSX()
{
	if (!memcmp(&Memory->ROM[0x7FC0], "Satellaview BS-X     ", 21))
	{
		// BS-X itself

		Settings.Chip = BSFW;
		Memory->LoROM  = true;
		Memory->HiROM  = false;

		memmove(Memory->BIOSROM, Memory->ROM, BIOS_SIZE);
		Memory->calc_ofs = Memory->BIOSROM - Memory->ROM;

		FlashMode = false;
		FlashSize = FLASH_SIZE;

		BSX.bootup = true;
	}
	else
	{
		int r1, r2;

		r1 = (is_bsx(Memory->ROM + 0x7FC0) == 1);
		r2 = (is_bsx(Memory->ROM + 0xFFC0) == 1);

		/* BS Zooっと麻雀 ロム認識*/
		if ((strncmp((char*) &Memory->ROM[0xffc0], "Ｚｏｏっと麻雀！", 16) == 0) || (strncmp((char*) &Memory->ROM[0xffc0], "Zooっと麻雀!IVT", 15) == 0))
		{
			r1 = false;
			r2 = true;
		}
		/* 再BS探偵倶楽部 ロム認識*/
		else if (strncmp((char*) &Memory->ROM[0xffc0], "再BS探偵倶楽部", 14) == 0)
		{
			r1 = false;
			r2 = true;
		}

		if (r1 | r2)
		{
			// BS games
			Settings.Chip = BS;

			Memory->LoROM = r1 ? true : false;
			Memory->HiROM = r2 ? true : false;

			uint8_t* header = r1 ? Memory->ROM + 0x7FC0 : Memory->ROM + 0xFFC0;

			FlashMode = (header[0x18] & 0xEF) == 0x20 ? false : true;
			FlashSize = (header[0x19] & 0x20) ? BSRAM_SIZE : FLASH_SIZE;

			// fix memory pack position bits
			int mps = 0;
			while (!(header[0x10] & (1 << mps)))
				mps++;
			header[0x10] = header[0x10] >> mps;

			Settings.RAMInitialValue = 0x00;

			Memory->BSXMemoryPack = Memory->CalculatedSize;

			if (!BSX_LoadBIOS())
				memset(Memory->BIOSROM, 0, BIOS_SIZE);
		}
	}

	if ((Settings.Chip & BS) == BS)
	{
		MapROM   = NULL;
		FlashROM = Memory->ROM;

		time_t     t;
		struct tm* tmr;

		t   = time(NULL);
		tmr = localtime(&t);

		BSX_RTC.ticks = 0;
		memcpy(BSX.test2192, init2192, sizeof(init2192));
		BSX.test2192[10] = BSX_RTC.seconds = tmr->tm_sec;
		BSX.test2192[11] = BSX_RTC.minutes = tmr->tm_min;
		BSX.test2192[12] = BSX_RTC.hours = tmr->tm_hour;
		Settings.SRAMInitialValue   = 0x00;
	}
}

void ResetBSX(bool full)
{
	if (Settings.Chip == BSFW)
		memset(Memory->ROM, 0, FLASH_SIZE);

	if (Memory->BSXMemoryPack == 0)
	{
		FlashMode = false;
		FlashSize = FLASH_SIZE;

		BSX.bootup = true;
	}
	else
	{
		uint8_t* header = Memory->LoROM ? Memory->ROM + 0x7FC0 : Memory->ROM + 0xFFC0;

		FlashMode = (header[0x18] & 0xEF) == 0x20 ? false : true;
		FlashSize = (header[0x19] & 0x20) ? BSRAM_SIZE : FLASH_SIZE;

		BSX.bootup = (full && Memory->BSXInitialized == BSX_YES_INITIALIZED);

		if (memcmp(&Memory->BIOSROM[0x7FC0], "Satellaview BS-X     ", 21))
			BSX.bootup = false;

		if (BSX.bootup)
		{
			FlashMode = false;
			FlashSize = FLASH_SIZE;
		}
	}

	if (full)
		memset(Memory->BSRAM, Settings.RAMInitialValue, 0x80000);

	memset(BSX.PPU, 0, sizeof(BSX.PPU));
	memset(BSX.MMC, 0, sizeof(BSX.MMC));
	memset(BSX.prevMMC, 0, sizeof(BSX.prevMMC));

	BSX.dirty         = false;
	BSX.dirty2        = false;
	BSX.flash_enable  = false;
	BSX.write_enable  = false;
	BSX.read_enable   = false;
	BSX.flash_command = 0;
	BSX.old_write     = 0;
	BSX.new_write     = 0;

	BSX.out_index = 0;
	memset(BSX.output, 0, sizeof(BSX.output));

	// starting from the bios
	if (BSX.bootup)
		BSX.MMC[0x07] = BSX.MMC[0x08] = 0x80;
	else
	{
		BSX.MMC[0x02] = FlashMode ? 0x80 : 0;

		// per bios: run from psram or flash card
		if (FlashSize == BSRAM_SIZE)
		{
			memcpy(Memory->BSRAM, FlashROM, BSRAM_SIZE);

			BSX.MMC[0x01] = 0x80;
			BSX.MMC[0x03] = 0x80;
			BSX.MMC[0x04] = 0x80;
			BSX.MMC[0x0C] = 0x80;
			BSX.MMC[0x0D] = 0x80;
		}
		else
		{
			BSX.MMC[0x03] = 0x80;
			BSX.MMC[0x05] = 0x80;
			BSX.MMC[0x06] = 0x80;
		}

		BSX.MMC[0x0E] = 0x80;
	}

	BSX_Map();

	// memmap was changed
	CPU.Registers.PCw = CPUGetWord(0xFFFC, WRAP_NONE);
	CPUSetPCBase(CPU.Registers.PCw);

	Memory->BSXInitialized = BSX_YES_INITIALIZED;
}

void BSXPostLoadState()
{
	uint8_t temp[16], temp1[16];
	bool pd1, pd2;

	pd1 = BSX.dirty;
	pd2 = BSX.dirty2;

	memcpy(temp, BSX.MMC, sizeof(BSX.MMC));
	memcpy(temp1, BSX.prevMMC, sizeof(BSX.MMC));

	memcpy(BSX.MMC, BSX.prevMMC, sizeof(BSX.MMC));

	// force remap all
	BSX.dirty  = true;
	BSX.dirty2 = true;

	BSX_Map();

	memcpy(BSX.MMC, temp, sizeof(BSX.MMC));
	memcpy(BSX.prevMMC, temp1, sizeof(BSX.MMC));

	BSX.dirty  = pd1;
	BSX.dirty2 = pd2;

	BSX_RTC.ticks   = (BSX.test2192[1] << 8) | BSX.test2192[0];
	BSX_RTC.seconds = BSX.test2192[10];
	BSX_RTC.minutes = BSX.test2192[11];
	BSX_RTC.hours   = BSX.test2192[12];
}

static bool valid_normal_bank(unsigned char bankbyte)
{
	switch (bankbyte)
	{
	case 32:
	case 33:
	case 48:
	case 49:
		return true;
		break;
	}

	return false;
}

static int is_bsx(unsigned char* p)
{
	if ((p[26] == 0x33 || p[26] == 0xFF) && (!p[21] || (p[21] & 131) == 128) && valid_normal_bank(p[24]))
	{
		unsigned char m = p[22];

		if (!m && !p[23])
			return (2);

		if ((m == 0xFF && p[23] == 0xFF) || (!(m & 0xF) && ((m >> 4) - 1 < 12)))
			return (1);
	}

	return (0);
}

void SyncBSXRTC(time_t st)
{
	struct tm* tmr = localtime(&st);

	BSX_RTC.ticks = 0;
	memcpy(BSX.test2192, init2192, sizeof(init2192));
	BSX.test2192[10] = BSX_RTC.seconds = tmr->tm_sec;
	BSX.test2192[11] = BSX_RTC.minutes = tmr->tm_min;
	BSX.test2192[12] = BSX_RTC.hours = tmr->tm_hour;
}
