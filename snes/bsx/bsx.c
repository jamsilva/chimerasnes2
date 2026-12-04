#include "bsx.h"

#include "utils/buffer.h"
#include "utils/state.h"

#include "new/file.h"

#include "cpuexec.h"
#include "getset.h"
#include "memmap.h"

enum
{
	BIOS_SIZE   = 0x100000,
	FLASH_SIZE  = 0x100000,
	BSXPPUBASE  = 0x2180,
	BIOS_MASK   = BIOS_SIZE - 1,
	FLASH_MASK  = FLASH_SIZE - 1,
	SRAM_MASK   = SRAM_SIZE - 1,
	SECONDS_REG = 10,
	MINUTES_REG = 11,
	HOURS_REG   = 12
};

typedef struct
{
	BIT(     BSXMemoryPack);
	BIT(     dirty);        /* Changed register values */
	BIT(     dirty2);       /* Changed register values */
	BIT(     bootup);       /* Start in BIOS mapping */
	BIT(     flash_enable); /* Flash state */
	BIT(     write_enable); /* ROM write protection */
	BIT(     read_enable);  /* Allow card vendor reading */
	BIT(     flash_mode);
	uint8_t  out_index;
	uint8_t  MMC[16];
	uint8_t  prevMMC[16];
	uint8_t  output[32];
	uint8_t  PPU[32];
	uint8_t  test2192[32];
	uint32_t flash_command; /* Flash command */
	uint32_t FlashMask;
	uint32_t old_write;     /* Previous flash write address */
	uint32_t new_write;     /* Current flash write address */
	uint8_t* BIOSROM;
	uint8_t* PSRAM;
	uint8_t* MapROM;
	uint8_t* FlashROM;
}  SBSX;

static SBSX BSX;
static uint8_t SaveBuf[0x20 + 0x538] = {0};

static const uint8_t flashcard[20] = /* flash card vendor information */
{0x4D, 0x00, 0x50, 0x00, /* vendor id */
 0x00, 0x00,             /* ? */
 0x1A, 0x00,             /* 2MB Flash (1MB = 0x2A) */
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

static const uint8_t init2192[32] = /* FIXME */
{
	00, 00, 00, 00, 00, /* unknown */
	01, 01, 00, 00, 00,
	50,                 /* seconds */
	 6,                 /* minutes */
	 9,                 /* hours */
	10, 10, 10, 10, 10, /* unknown */
	10, 10, 10, 10, 10, /* dummy */
	00, 00, 00, 00, 00, 00, 00, 00, 00
};

static void    BSX_Map_SNES          (void);
static void    BSX_Map_LoROM         (void);
static void    BSX_Map_HiROM         (void);
static void    BSX_Map_MMC           (void);
static void    BSX_Map_FlashIO       (void);
static void    BSX_Map_SRAM          (void);
static void    BSX_Map_PSRAM         (void);
static void    BSX_Map_BIOS          (void);
static void    BSX_Map_RAM           (void);
static void    BSX_Map_Dirty         (void);
static void    BSX_Remap             (void);
static void    BSX_Map               (void);
static uint8_t BSX_Get_Bypass_FlashIO(uint16_t offset);
static void    BSX_Set_Bypass_FlashIO(uint16_t offset, uint8_t byte);
static bool    BSX_LoadBIOS          (void);
static void    map_psram_mirror_sub  (uint32_t bank);
static bool    is_bsx                (const uint8_t* p);

static void BSX_Map_SNES(void)
{
	/* These maps will be partially overwritten */
	int32_t c;

	for (c = 0; c < 0x400; c += 16) /* Banks 00->3F and 80->BF */
	{
		Memory->Map[c + 0] = Memory->Map[c + 0x800] = Memory->RAM;
		Memory->Map[c + 1] = Memory->Map[c + 0x801] = Memory->RAM;
		Memory->BlockMapType[c + 0] = Memory->BlockMapType[c + 0x800] = MAP_TYPE_RAM;
		Memory->BlockMapType[c + 1] = Memory->BlockMapType[c + 0x801] = MAP_TYPE_RAM;
		Memory->Map[c + 2] = Memory->Map[c + 0x802] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 3] = Memory->Map[c + 0x803] = (uint8_t*) MAP_PPU;
		Memory->Map[c + 4] = Memory->Map[c + 0x804] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 5] = Memory->Map[c + 0x805] = (uint8_t*) MAP_CPU;
		Memory->Map[c + 6] = Memory->Map[c + 0x806] = (uint8_t*) MAP_NONE;
		Memory->Map[c + 7] = Memory->Map[c + 0x807] = (uint8_t*) MAP_NONE;
	}
}

static void BSX_Map_LoROM(void)
{
	/* These maps will be partially overwritten */
	int32_t i, c;

	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c + 8; i < c + 16; i++) /* Banks 00->3F and 80->BF */
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = BSX.MapROM + ((c << 11) & BSX.FlashMask) - 0x8000;
			Memory->BlockMapType[i] = Memory->BlockMapType[i + 0x800] = BSX.write_enable ? MAP_TYPE_RAM : MAP_TYPE_ROM;
		}

		/* Banks 00->3F, 40->7F, 80->BF and C0->FF */
		for (i = c; i < c + 8; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = BSX.MapROM + ((c << 11) & BSX.FlashMask);

		for (i = c + 8; i < c + 16; i++)
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = BSX.MapROM + ((c << 11) & BSX.FlashMask) - 0x8000;

		for (i = c; i < c + 16; i++)
			Memory->BlockMapType[i + 0x400] = Memory->BlockMapType[i + 0xc00] = BSX.write_enable ? MAP_TYPE_RAM : MAP_TYPE_ROM;
	}
}

static void BSX_Map_HiROM(void)
{
	/* These maps will be partially overwritten */
	int32_t i, c;

	for (c = 0; c < 0x400; c += 16)
	{
		for (i = c + 8; i < c + 16; i++) /* Banks 00->3F and 80->BF */
		{
			Memory->Map[i] = Memory->Map[i + 0x800] = BSX.MapROM + ((c << 12) & BSX.FlashMask);
			Memory->BlockMapType[i] = Memory->BlockMapType[i + 0x800] = BSX.write_enable ? MAP_TYPE_RAM : MAP_TYPE_ROM;
		}

		for (i = c; i < c + 16; i++) /* Banks 40->7F and C0->FF */
		{
			Memory->Map[i + 0x400] = Memory->Map[i + 0xc00] = BSX.MapROM + ((c << 12) & BSX.FlashMask);
			Memory->BlockMapType[i + 0x400] = Memory->BlockMapType[i + 0xc00] = BSX.write_enable ? MAP_TYPE_RAM : MAP_TYPE_ROM;
		}
	}
}

static void BSX_Map_MMC(void)
{
	int32_t c;

	for (c = 0x10; c < 0xf0; c += 0x10) /* Banks 01->0E:5000-5FFF */
	{
		Memory->Map[c + 5] = (uint8_t*) MAP_BSX;
		Memory->BlockMapType[c + 5] = MAP_TYPE_I_O;
	}
}

static void BSX_Map_FlashIO(void)
{
	int32_t c;

	if (!BSX.MMC[0x0c] && !BSX.MMC[0x0d])
		return;

	for (c = 0; c < 16; c++) /* Bank C0:0000, 2AAA, 5555, FF00-FF1F */
	{
		Memory->Map[c + 0xc00] = (uint8_t*) MAP_BSX;
		Memory->BlockMapType[c + 0xc00] = MAP_TYPE_RAM;
	}
}

static void BSX_Map_SRAM(void)
{
	int32_t c;

	for (c = 0x100; c < 0x180; c += 16) /* Banks 10->17:5000-5FFF */
	{
		Memory->Map[c + 5] = (uint8_t*) Memory->SRAM + ((c & 0x70) << 8) - 0x5000;
		Memory->BlockMapType[c + 5] = MAP_TYPE_RAM;
	}
}

static void map_psram_mirror_sub(uint32_t bank)
{
	int32_t i, c;
	bank <<= 4;

	if (BSX.MMC[0x02])
	{
		for (c = 0; c < 0x100; c += 16) /* HiROM */
		{
			for (i = c; i < c + 16; i++)
			{
				Memory->Map[i + bank] = BSX.PSRAM + ((c << 12) & SRAM_MASK);
				Memory->BlockMapType[i + bank] = MAP_TYPE_RAM;
			}
		}

		return;
	}

	for (c = 0; c < 0x100; c += 16) /* LoROM */
	{
		for (i = c; i < c + 8; i++)
			Memory->Map[i + bank] = BSX.PSRAM + ((c << 11) & SRAM_MASK);

		for (i = c + 8; i < c + 16; i++)
			Memory->Map[i + bank] = BSX.PSRAM + ((c << 11) & SRAM_MASK) - 0x8000;

		for (i = c; i < c + 16; i++)
			Memory->BlockMapType[i + bank] = MAP_TYPE_RAM;
	}
}

static void BSX_Map_PSRAM(void)
{
	int32_t c;

	/* FIXME: could be toggled by $03 */
	for (c = 0; c < 0x80; c++) /* Banks 70->77:0000-FFFF */
	{
		Memory->Map[c + 0x700] = BSX.PSRAM + (((c & 0x70) << 12) & SRAM_MASK);
		Memory->BlockMapType[c + 0x700] = MAP_TYPE_RAM;
	}

	for (c = 0x200; c < 0x400; c += 16) /* Banks 20->3F:6000-7FFF mirrors 70->77:6000-7FFF */
	{
		Memory->Map[c + 6] = BSX.PSRAM + (((c & 0x70) << 12) & SRAM_MASK);
		Memory->Map[c + 7] = BSX.PSRAM + (((c & 0x70) << 12) & SRAM_MASK);
		Memory->BlockMapType[c + 6] = MAP_TYPE_RAM;
		Memory->BlockMapType[c + 7] = MAP_TYPE_RAM;
	}

	if (!BSX.MMC[0x05])
		map_psram_mirror_sub(0x40); /* Banks 40->4F:0000-FFFF mirrors 70->77:0000-7FFF */

	if (!BSX.MMC[0x06])
		map_psram_mirror_sub(0x50); /* Banks 50->5F:0000-FFFF mirrors 70->77:0000-7FFF */

	if (!BSX.MMC[0x03]) /* FIXME */
		map_psram_mirror_sub(0x60); /* Banks 60->6F:0000-FFFF mirrors 70->77:0000-7FFF (?) */
}

static void BSX_Map_BIOS(void)
{
	int32_t i, c;

	if (BSX.MMC[0x07]) /* Banks 00->1F:8000-FFFF */
	{
		for (c = 0; c < 0x200; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i] = BSX.BIOSROM + ((c << 11) & BIOS_MASK) - 0x8000;
				Memory->BlockMapType[i] = MAP_TYPE_ROM;
			}
		}
	}

	if (!BSX.MMC[0x08])
		return;

	for (c = 0; c < 0x200; c += 16)  /* Banks 80->9F:8000-FFFF */
	{
		for (i = c + 8; i < c + 16; i++)
		{
			Memory->Map[i + 0x800] = BSX.BIOSROM + ((c << 11) & BIOS_MASK) - 0x8000;
			Memory->BlockMapType[i + 0x800] = MAP_TYPE_ROM;
		}
	}
}

static void BSX_Map_RAM(void)
{
	int32_t c;

	for (c = 0; c < 16; c++) /* Banks 7E->7F */
	{
		Memory->Map[c + 0x7e0] = Memory->RAM;
		Memory->Map[c + 0x7f0] = Memory->RAM + 0x10000;
		Memory->BlockMapType[c + 0x7e0] = Memory->BlockMapType[c + 0x7f0] = MAP_TYPE_RAM;
	}
}

static void BSX_Map_Dirty(void) /* for the quick bank change */
{
	int32_t i, c;

	/* Banks 00->1F and 80->9F:8000-FFFF */
	if (BSX.MMC[0x02])
	{
		for (c = 0; c < 0x200; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i] = Memory->Map[i + 0x800] = BSX.MapROM + ((c << 12) & BSX.FlashMask);
				Memory->BlockMapType[i] = Memory->BlockMapType[i + 0x800] = BSX.write_enable ? MAP_TYPE_RAM : MAP_TYPE_ROM;
			}
		}
	}
	else
	{
		for (c = 0; c < 0x200; c += 16)
		{
			for (i = c + 8; i < c + 16; i++)
			{
				Memory->Map[i] = Memory->Map[i + 0x800] = BSX.MapROM + ((c << 11) & BSX.FlashMask) - 0x8000;
				Memory->BlockMapType[i] = Memory->BlockMapType[i + 0x800] = BSX.write_enable ? MAP_TYPE_RAM : MAP_TYPE_ROM;
			}
		}
	}
}

void BSX_Remap(void)
{
	if (BSX.MMC[0x01])
	{
		BSX.MapROM = BSX.PSRAM;
		BSX.FlashMask = SRAM_MASK;
	}
	else
	{
		BSX.MapROM = BSX.FlashROM;
		BSX.FlashMask = FLASH_MASK;
	}

	BSX_Map_SNES();

	if (BSX.MMC[0x02])
		BSX_Map_HiROM();
	else
		BSX_Map_LoROM();

	BSX_Map_PSRAM();
	BSX_Map_SRAM();
	BSX_Map_RAM();
	BSX_Map_BIOS();
	BSX_Map_FlashIO();
	BSX_Map_MMC();
}

static void BSX_Map(void)
{
	CPU.WaitAddress = 0xffffffff;
	CPU.WaitCounter = 1;
	CPU.PCBase = NULL;
	memcpy(BSX.prevMMC, BSX.MMC, sizeof(BSX.MMC));

	if (BSX.dirty2 && !BSX.dirty) /* Do a quick bank change */
	{
		BSX_Map_Dirty();
		BSX_Map_BIOS();
		BSX.dirty2 = false;
		return;
	}

	BSX_Remap();

	/* Monitor new register changes */
	BSX.dirty  = false;
	BSX.dirty2 = false;
}

static uint8_t BSX_Get_Bypass_FlashIO(uint16_t offset)
{
	if (BSX.MMC[0x02])
		return BSX.MapROM[offset];
	else
		return BSX.MapROM[offset & ~0x8000];
}

static void BSX_Set_Bypass_FlashIO(uint16_t offset, uint8_t byte)
{
	if (BSX.MMC[0x02])
		BSX.MapROM[offset] = byte;
	else
		BSX.MapROM[offset & ~0x8000] = byte;
}

uint8_t GetBSX(uint32_t address)
{
	uint8_t bank = (address >> 16) & 0xff;
	uint16_t offset = address & 0xffff;

	if ((bank >= 0x01 && bank <= 0x0e) && offset == 0x5000) /* MMC */
		return BSX.MMC[bank];

	if (bank != 0xc0) /* Flash IO */
		return 0;

	switch (offset) /* note: may be more registers, purposes unknown */
	{
		case 0x0002:
		case 0x5555:
			if (BSX.flash_enable)
				return 0x80; /* status register? */

			break;
		case 0xff00:
		case 0xff02:
		case 0xff04:
		case 0xff06:
		case 0xff08:
		case 0xff0a:
		case 0xff0c:
		case 0xff0e:
		case 0xff10:
		case 0xff12: /* return Flash vendor information */
			if (BSX.read_enable)
				return flashcard[offset - 0xff00];

			break;
		default:
			break;
	}

	return BSX_Get_Bypass_FlashIO(offset); /* default: read-through mode */
}

void SetBSX(uint8_t byte, uint32_t address)
{
	uint8_t  bank   = (address >> 16) & 0xff;
	uint16_t offset = address & 0xffff;

	if ((bank >= 0x01 && bank <= 0x0e) && offset == 0x5000) /* MMC */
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
			case 0x0a:
			case 0x0b:
			case 0x0c:
			case 0x0d:
				if (BSX.MMC[bank] == byte)
					return;

				BSX.MMC[bank] = byte;
				BSX.dirty     = true;
				return;
			case 0x07:
			case 0x08:
				if (BSX.MMC[bank] == byte)
					return;

				BSX.MMC[bank] = byte;
				BSX.dirty2    = true;
				return;
			case 0x0e:
				BSX.MMC[bank] = byte;

				if (byte && (BSX.dirty | BSX.dirty2))
					BSX_Map();

				return;
		}
	}

	if (bank != 0xc0) 	/* Flash IO */
		return;

	BSX.old_write = BSX.new_write;
	BSX.new_write = address;

	if (BSX.old_write == BSX.new_write && BSX.write_enable) /* ???: double writes to the desired address will bypass Flash registers */
	{
		BSX_Set_Bypass_FlashIO(offset, byte);
		return;
	}

	switch (offset) /* flash command handling - note: incomplete */
	{
		case 0x0000:
			BSX.flash_command <<= 8;
			BSX.flash_command |= byte;

			if ((BSX.flash_command & 0xffff) != 0x38d0)
				return;

			/* retrieve information about the Flash card */
			BSX.flash_enable = true;
			BSX.read_enable = true;
			return;
		case 0x2aaa:
			BSX.flash_command <<= 8;
			BSX.flash_command |= byte;
			return;
		case 0x5555:
			BSX.flash_command <<= 8;
			BSX.flash_command |= byte;

			switch (BSX.flash_command)
			{
				case 0xaa55f0: /* turn off Flash IO */
					BSX.flash_enable = false;
					BSX.write_enable = false;
					BSX.read_enable = false;
					return;
				case 0xaa55a0: /* enable writing to flash */
					BSX.old_write = 0;
					BSX.new_write = 0;
					BSX.flash_enable = true;
					BSX.write_enable = true;
					BSX_Map();
					return;
				case 0xaa5570: /* turn on write-protection */
					BSX.write_enable = false;
					BSX_Map();
					return;
				case 0xaa5580:
				case 0xaa5510: /* ??? */
					return;
			}

			return;
	}
}

uint8_t GetBSXPPU(uint16_t address)
{
	uint8_t t;
	uint16_t ticks;

	switch (address) /* known read registers */
	{
		case 0x2188: /* Test register low? (r/w) */
		case 0x2189: /* Test register high? (r/w) */
		case 0x218a:
		case 0x218c:
		case 0x218e: /* Transmission number low? (r/w) */
		case 0x218f: /* Transmission number high? (r/w) */
		case 0x2190: /* Status register? (r) */
		case 0x2194: /* Reset? (r/w) */
		case 0x2196: /* Unknown (r) */
		case 0x2197: /* Unknown (r/w) */
		case 0x2199: /* Modem protocol? (r/w) */
			return BSX.PPU[address - BSXPPUBASE];
		case 0x2192: /* Data register? (r/w) */
			if (BSX.out_index == 0 || BSX.out_index == 1) /* test */
			{
				t = 0;
				BSX.out_index++;
			}
			else
				t = BSX.test2192[BSX.out_index++];

			BSX.out_index &= 0x1f;
			ticks = Read16u(BSX.test2192) + 1;

			if (ticks >= 1000)
			{
				ticks = 0;
				BSX.test2192[SECONDS_REG]++;
			}

			if (BSX.test2192[SECONDS_REG] >= 60)
			{
				BSX.test2192[SECONDS_REG] = 0;
				BSX.test2192[MINUTES_REG]++;
			}

			if (BSX.test2192[MINUTES_REG] >= 60)
			{
				BSX.test2192[MINUTES_REG] = 0;
				BSX.test2192[HOURS_REG]++;
			}

			if (BSX.test2192[HOURS_REG] >= 24)
				BSX.test2192[HOURS_REG] = 0;

			Write16u(BSX.test2192, ticks);
			return t;
		case 0x2193: /* Transmission status? (r/w) */
			return BSX.PPU[0x2193 - BSXPPUBASE] & ~0x0c; /* Data ready when bits 2/3 clear? */
		default:
			return CPU.OpenBus;
	}
}

void SetBSXPPU(uint8_t byte, uint16_t address)
{
	switch (address) /* known write registers */
	{
		case 0x2188: /* Test register low? (r/w) */
		case 0x2189: /* Test register high? (r/w) */
		case 0x218a:
		case 0x218b:
		case 0x218c:
		case 0x218e: /* Transmission number low? (r/w) */
		case 0x2193: /* Transmission status? (r/w) */
		case 0x2194: /* Reset? (r/w) */
		case 0x2197: /* Unknown (r/w) */
		case 0x2199: /* Modem protocol? (r/w) - Lots of modem strings written here when  connection is lost or no uplink established */
			BSX.PPU[address - BSXPPUBASE] = byte;
			break;
		case 0x218f: /* Transmission number high? (r/w) */
			BSX.PPU[0x218f - BSXPPUBASE] = byte;
			/* ? */
			BSX.PPU[0x218e - BSXPPUBASE] >>= 1;
			BSX.PPU[0x218e - BSXPPUBASE] = BSX.PPU[0x218f - BSXPPUBASE] - BSX.PPU[0x218e - BSXPPUBASE];
			BSX.PPU[0x218f - BSXPPUBASE] >>= 1;
			BSX.PPU[0x2190 - BSXPPUBASE] = 0x80;
			break;
		case 0x2191: /* Strobe assert? (w) */
			BSX.PPU[0x2191 - BSXPPUBASE] = byte;
			BSX.out_index                = 0;
			break;
		case 0x2192: /* Data register? (r/w) */
			BSX.PPU[0x2192 - BSXPPUBASE] = 0x01; /* ? */
			BSX.PPU[0x2190 - BSXPPUBASE] = 0x80; /* ? */
			break;
	}
}

uint8_t* GetBasePointerBSX(uint32_t address)
{
	(void) address;
	return Memory->ROM;
}

static bool BSX_LoadBIOS(void)
{
	FILE* fp;
	size_t size;

	if (!Settings.LoadBSXBIOS)
		return false;

	fp = OpenSystemFile("BS-X.bin");

	if (!fp)
		fp = OpenSystemFile("BS-X.bios");

	if (!fp)
		return false;

	size = fread(BSX.BIOSROM, 1, BIOS_SIZE, fp);
	fclose(fp);
	return size == BIOS_SIZE;
}

static bool is_BSX_BIOS(const uint8_t* data, uint32_t size)
{
	return size == BIOS_SIZE && !strncmp((char*) (data + 0x7fc0), "Satellaview BS-X     ", 21);
}

bool InitBSX(void)
{
	BSX.BIOSROM = Memory->ROM + 0x300000;
	BSX.PSRAM = Memory->ROM + 0x400000;

	if (is_BSX_BIOS(Memory->ROM, Memory->CalculatedSize)) /* BS-X itself */
	{
		Settings.Chip = BSFW;
		Memory->LoROM  = true;
		memmove(BSX.BIOSROM, Memory->ROM, BIOS_SIZE);
		BSX.flash_mode = false;
		BSX.FlashMask = FLASH_MASK;
		BSX.bootup = true;
	}
	else
	{
		bool r1 = is_bsx(Memory->ROM + 0x7fc0);
		bool r2 = is_bsx(Memory->ROM + 0xffc0);

		if (r1 | r2) /* BS games */
		{
			Settings.Chip = BS;
			Memory->LoROM = r1;
			uint8_t* header = r1 ? Memory->ROM + 0x7fc0 : Memory->ROM + 0xffc0;
			int32_t mps = 0;
			BSX.flash_mode = (header[0x18] & 0xef) == 0x20 ? false : true;
			BSX.FlashMask = (header[0x19] & 0x20) ? SRAM_MASK : FLASH_MASK;

			while (!(header[0x10] & (1 << mps))) /* fix memory pack position bits */
				mps++;

			header[0x10] = header[0x10] >> mps;
			BSX.BSXMemoryPack = Memory->CalculatedSize;

			if (BSX_LoadBIOS() && is_BSX_BIOS(BSX.BIOSROM, BIOS_SIZE))
				Settings.Chip = BS;
			else
				memset(BSX.BIOSROM, 0, BIOS_SIZE);
		}
	}

	if ((Settings.Chip & BS) != BS)
		return false;

	BSX.MapROM = NULL;
	BSX.FlashROM = Memory->ROM;
	memcpy(BSX.test2192, init2192, sizeof(init2192));
	Settings.SRAMInitialValue = 0x00;
	return true;
}

void ResetBSX(bool full)
{
	if (Settings.Chip == BSFW)
		memset(Memory->ROM, 0, FLASH_SIZE);

	if (BSX.BSXMemoryPack == 0)
	{
		BSX.flash_mode = false;
		BSX.FlashMask = FLASH_MASK;
		BSX.bootup = true;
	}
	else
	{
		uint8_t* header = Memory->LoROM ? Memory->ROM + 0x7fc0 : Memory->ROM + 0xffc0;
		BSX.flash_mode = ((header[0x18] & 0xef) != 0x20);
		BSX.FlashMask = (header[0x19] & 0x20) ? SRAM_MASK : FLASH_MASK;
		BSX.bootup = full;

		if (!is_BSX_BIOS(BSX.BIOSROM, BIOS_SIZE))
			BSX.bootup = false;

		if (BSX.bootup)
		{
			BSX.flash_mode = false;
			BSX.FlashMask = FLASH_MASK;
		}
	}

	if (full)
		memset(BSX.PSRAM, 0, 0x80000);

	memset(BSX.PPU, 0, sizeof(BSX.PPU));
	memset(BSX.MMC, 0, sizeof(BSX.MMC));
	memset(BSX.prevMMC, 0, sizeof(BSX.prevMMC));
	BSX.dirty = false;
	BSX.dirty2 = false;
	BSX.flash_enable = false;
	BSX.write_enable = false;
	BSX.read_enable = false;
	BSX.flash_command = 0;
	BSX.old_write = 0;
	BSX.new_write = 0;
	BSX.out_index = 0;
	memset(BSX.output, 0, sizeof(BSX.output));

	if (!BSX.bootup)
	{
		BSX.MMC[0x02] = BSX.flash_mode ? 0x80 : 0;

		if (BSX.FlashMask == SRAM_MASK) /* per BIOS: run from PSRAM or flash card */
		{
			memcpy(BSX.PSRAM, BSX.FlashROM, SRAM_SIZE);
			BSX.MMC[0x01] = 0x80;
			BSX.MMC[0x03] = 0x80;
			BSX.MMC[0x04] = 0x80;
			BSX.MMC[0x0c] = 0x80;
			BSX.MMC[0x0d] = 0x80;
		}
		else
		{
			BSX.MMC[0x03] = 0x80;
			BSX.MMC[0x05] = 0x80;
			BSX.MMC[0x06] = 0x80;
		}

		BSX.MMC[0x0e] = 0x80;
	}
	else /* starting from the BIOS */
		BSX.MMC[0x07] = BSX.MMC[0x08] = 0x80;

	BSX_Map();
	CPU.Registers.PBPC = CPUGetWord(0xfffc, WRAP_NONE);
	CPUSetPCBase(CPU.Registers.PCw);
}

bool BSXLoadUserData(void)
{
	FILE* fp;

	if (!Settings.LoadBSXBIOS)
		return false;

	fp = OpenSaveFile("BS-X.bsr", "rb");

	if (!fp)
		return false;

	(void) fread(SaveBuf, 1, 0x20 + 0x538,  fp);
	memcpy(Memory->SRAM,          SaveBuf,        0x20);
	memcpy(Memory->SRAM + 0x96a,  SaveBuf + 0x20, 0x538);
	memcpy(Memory->SRAM + 0x3000, SaveBuf,        0x20);
	memcpy(Memory->SRAM + 0x396a, SaveBuf + 0x20, 0x538);
	fclose(fp);
	return true;
}

bool BSXSaveUserData(void)
{
	FILE* fp;

	if (!Settings.LoadBSXBIOS || !BSX.bootup)
		return false;

	if (!memcmp(SaveBuf,        Memory->SRAM,         0x20) &&
	    !memcmp(SaveBuf + 0x20, Memory->SRAM + 0x96a, 0x538))
		return true;

	fp = OpenSaveFile("BS-X.bsr", "wb");

	if (!fp)
		return false;

	memcpy(SaveBuf,        Memory->SRAM,         0x20);
	memcpy(SaveBuf + 0x20, Memory->SRAM + 0x96a, 0x538);
	(void) fwrite(SaveBuf, 1, 0x20 + 0x538,  fp);
	fclose(fp);
	return true;
}

static inline bool valid_normal_bank(uint8_t bankbyte)
{
	switch (bankbyte)
	{
		case 32:
		case 33:
		case 48:
		case 49:
			return true;
		default:
			return false;
	}
}

static bool is_bsx(const uint8_t* p)
{
	if (p[26] != 0x33 && p[26] != 0xff)
		return false;

	if (p[21] && (p[21] & 131) != 128)
		return false;

	if (!valid_normal_bank(p[24]))
		return false;

	uint8_t m = p[22];

	if (!m && !p[23])
		return false;

	if (m == 0xff && p[23] == 0xff)
		return true;

	if(!(m & 0xf) && ((m >> 4) < 13))
		return true;

	return false;
}

size_t BSXSaveSize(void)
{
	return offsetof(SBSX, BIOSROM);
}

void BSXSave(uint8_t** buffer)
{
	SaveToBuffer(buffer, &BSX, offsetof(SBSX, BIOSROM));
}

void BSXLoad(const uint8_t** buffer)
{
	LoadFromBuffer(buffer, &BSX, offsetof(SBSX, BIOSROM));
	BSX_Remap();
}
