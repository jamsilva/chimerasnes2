#ifndef CHISNES_FXEMU_H_
#define CHISNES_FXEMU_H_

// The FxInfo_s structure, the link between the FxEmulator and the Snes Emulator
typedef struct
{
	uint32_t vFlags;
	uint8_t* pvRegisters; // 768 bytes located in the memory at address 0x3000
	uint32_t nRamBanks;   // Number of 64kb-banks in GSU-RAM/BackupRAM (banks 0x70-0x73)
	uint8_t* pvRam;       // Pointer to GSU-RAM
	uint32_t nRomBanks;   // Number of 32kb-banks in Cart-ROM
	uint8_t* pvRom;       // Pointer to Cart-ROM
	uint32_t speedPerLine;
	bool8  oneLineDone;
} FxInfo_s;

extern FxInfo_s SuperFX;

void   InitSuperFX();
void   SetSuperFX(uint8_t, uint16_t);
uint8_t  GetSuperFX(uint16_t);
void   fx_flushCache();
void   fx_computeScreenPointers();
uint32_t fx_run(uint32_t);

#define FX_BREAKPOINT            (-1)
#define FX_ERROR_ILLEGAL_ADDRESS (-2)

void ResetSuperFX();
void SuperFXExec();

#endif
