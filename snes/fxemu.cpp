#include "chisnes.h"
#include "memmap.h"
#include "fxinst.h"
#include "fxemu.h"
#include "cpuexec.h"
#include "ppu.h"

static void   FxReset(FxInfo_s*);
static void   fx_readRegisterSpace();
static void   fx_writeRegisterSpace();
static void   fx_updateRamBank(uint8_t);
static void   fx_dirtySCBR();
static bool8  fx_checkStartAddress();
static uint32_t FxEmulate(uint32_t);
static void   FxCacheWriteAccess(uint16_t);
static void   FxFlushCache();

void InitSuperFX()
{
	memset((uint8_t*) &FxRegs, 0, sizeof(FxRegs_s));
}

void ResetSuperFX()
{
	// FIXME: Snes9x can't execute CPU and SuperFX at a time. Don't ask me what is 0.417 :P
	SuperFX.speedPerLine = (uint32_t) (0.417 * 10.5e6 * ((1.0 / (float) Memory.ROMFramesPerSecond) / ((float) (Timings.V_Max))));
	SuperFX.oneLineDone  = false;
	SuperFX.vFlags       = 0;
	FxReset(&SuperFX);
}

void SetSuperFX(uint8_t byte, uint16_t address)
{
	switch (address)
	{
	case 0x3030:
		if ((Memory.FillRAM[0x3030] ^ byte) & FLG_G)
		{
			Memory.FillRAM[0x3030] = byte;
			if (byte & FLG_G)
			{
				if (!SuperFX.oneLineDone)
				{
					SuperFXExec();
					SuperFX.oneLineDone = true;
				}
			}
			else
				FxFlushCache();
		}
		else
			Memory.FillRAM[0x3030] = byte;

		break;

	case 0x3031:
		Memory.FillRAM[0x3031] = byte;
		break;

	case 0x3033:
		Memory.FillRAM[0x3033] = byte;
		break;

	case 0x3034:
		Memory.FillRAM[0x3034] = byte & 0x7f;
		break;

	case 0x3036:
		Memory.FillRAM[0x3036] = byte & 0x7f;
		break;

	case 0x3037:
		Memory.FillRAM[0x3037] = byte;
		break;

	case 0x3038:
		Memory.FillRAM[0x3038] = byte;
		fx_dirtySCBR();
		break;

	case 0x3039:
		Memory.FillRAM[0x3039] = byte;
		break;

	case 0x303a:
		Memory.FillRAM[0x303a] = byte;
		break;

	case 0x303b:
		break;

	case 0x303c:
		Memory.FillRAM[0x303c] = byte;
		fx_updateRamBank(byte);
		break;

	case 0x303f:
		Memory.FillRAM[0x303f] = byte;
		break;

	case 0x301f:
		Memory.FillRAM[0x301f] = byte;
		Memory.FillRAM[0x3000 + GSU_SFR] |= FLG_G;
		if (!SuperFX.oneLineDone)
		{
			SuperFXExec();
			SuperFX.oneLineDone = true;
		}

		break;

	default:
		Memory.FillRAM[address] = byte;
		if (address >= 0x3100)
			FxCacheWriteAccess(address);

		break;
	}
}

uint8_t GetSuperFX(uint16_t address)
{
	uint8_t byte;

	byte = Memory.FillRAM[address];
	if (address == 0x3030)
		CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
	if (address == 0x3031)
	{
		ClearIRQSource(GSU_IRQ_SOURCE);
		Memory.FillRAM[0x3031] = byte & 0x7f;
	}

	return (byte);
}

void SuperFXExec()
{
	if ((Memory.FillRAM[0x3000 + GSU_SFR] & FLG_G) && (Memory.FillRAM[0x3000 + GSU_SCMR] & 0x18) == 0x18)
	{
		FxEmulate((Memory.FillRAM[0x3000 + GSU_CLSR] & 1) ? SuperFX.speedPerLine * 2 : SuperFX.speedPerLine);

		uint16_t GSUStatus = Memory.FillRAM[0x3000 + GSU_SFR] | (Memory.FillRAM[0x3000 + GSU_SFR + 1] << 8);
		if ((GSUStatus & (FLG_G | FLG_IRQ)) == FLG_IRQ)
			SetIRQSource(GSU_IRQ_SOURCE);
	}
}

static void FxReset(FxInfo_s* psFxInfo)
{
	// Clear all internal variables
	memset((uint8_t*) &FxRegs, 0, sizeof(FxRegs_s));

	// Set default registers
	FxRegs.pvSreg = FxRegs.pvDreg = &R0;

	// Set RAM and ROM pointers
	FxRegs.pvRegisters       = psFxInfo->pvRegisters;
	FxRegs.nRamBanks         = psFxInfo->nRamBanks;
	FxRegs.pvRam             = psFxInfo->pvRam;
	FxRegs.nRomBanks         = psFxInfo->nRomBanks;
	FxRegs.pvRom             = psFxInfo->pvRom;
	FxRegs.vPrevScreenHeight = ~0;
	FxRegs.vPrevMode         = ~0;

	// The GSU can't access more than 2mb (16mbits)
	if (FxRegs.nRomBanks > 0x20)
		FxRegs.nRomBanks = 0x20;

	// Clear FxChip space
	memset(FxRegs.pvRegisters, 0, 0x300);

	// Set FxChip version Number
	FxRegs.pvRegisters[0x3b] = 0;

	// Make ROM bank table
	for (int i = 0; i < 256; i++)
	{
		uint32_t b = i & 0x7f;

		if (b >= 0x40)
		{
			if (FxRegs.nRomBanks > 1)
				b %= FxRegs.nRomBanks;
			else
				b &= 1;

			FxRegs.apvRomBank[i] = &FxRegs.pvRom[b << 16];
		}
		else
		{
			b %= FxRegs.nRomBanks * 2;
			FxRegs.apvRomBank[i] = &FxRegs.pvRom[(b << 16) + 0x200000];
		}
	}

	// Make RAM bank table
	for (int i = 0; i < 4; i++)
	{
		FxRegs.apvRamBank[i]        = &FxRegs.pvRam[(i % FxRegs.nRamBanks) << 16];
		FxRegs.apvRomBank[0x70 + i] = FxRegs.apvRamBank[i];
	}

	// Start with a nop in the pipe
	FxRegs.vPipe = 0x01;

	// Set pointer to GSU cache
	FxRegs.pvCache = &FxRegs.pvRegisters[0x100];

	fx_readRegisterSpace();
}

static void fx_readRegisterSpace()
{
	static uint32_t avHeight[] = { 128, 160, 192, 256 };
	static uint32_t avMult[]   = { 16, 32, 32, 64 };

	uint8_t* p;
	int    n;

	FxRegs.vErrorCode = 0;

	// Update R0-R15
	p = FxRegs.pvRegisters;
	for (int i = 0; i < 16; i++)
	{
		FxRegs.avReg[i] = *p++;
		FxRegs.avReg[i] += ((uint32_t) (*p++)) << 8;
	}

	// Update other registers
	p              = FxRegs.pvRegisters;
	FxRegs.vStatusReg = (uint32_t) p[GSU_SFR];
	FxRegs.vStatusReg |= ((uint32_t) p[GSU_SFR + 1]) << 8;
	FxRegs.vPrgBankReg   = (uint32_t) p[GSU_PBR];
	FxRegs.vRomBankReg   = (uint32_t) p[GSU_ROMBR];
	FxRegs.vRamBankReg   = ((uint32_t) p[GSU_RAMBR]) & (FX_RAM_BANKS - 1);
	FxRegs.vCacheBaseReg = (uint32_t) p[GSU_CBR];
	FxRegs.vCacheBaseReg |= ((uint32_t) p[GSU_CBR + 1]) << 8;

	// Update status variables
	FxRegs.vZero     = !(FxRegs.vStatusReg & FLG_Z);
	FxRegs.vSign     = (FxRegs.vStatusReg & FLG_S) << 12;
	FxRegs.vOverflow = (FxRegs.vStatusReg & FLG_OV) << 16;
	FxRegs.vCarry    = (FxRegs.vStatusReg & FLG_CY) >> 2;

	// Set bank pointers
	FxRegs.pvRamBank = FxRegs.apvRamBank[FxRegs.vRamBankReg & 0x3];
	FxRegs.pvRomBank = FxRegs.apvRomBank[FxRegs.vRomBankReg];
	FxRegs.pvPrgBank = FxRegs.apvRomBank[FxRegs.vPrgBankReg];

	// Set screen pointers
	FxRegs.pvScreenBase = &FxRegs.pvRam[USEX8(p[GSU_SCBR]) << 10];
	n                = (int) (!!(p[GSU_SCMR] & 0x04));
	n |= ((int) (!!(p[GSU_SCMR] & 0x20))) << 1;
	FxRegs.vScreenHeight = FxRegs.vScreenRealHeight = avHeight[n];
	FxRegs.vMode                                 = p[GSU_SCMR] & 0x03;

	if (n == 3)
		FxRegs.vScreenSize = (256 / 8) * (256 / 8) * 32;
	else
		FxRegs.vScreenSize = (FxRegs.vScreenHeight / 8) * (256 / 8) * avMult[FxRegs.vMode];

	if (FxRegs.vPlotOptionReg & 0x10) // OBJ Mode (for drawing into sprites)
		FxRegs.vScreenHeight = 256;

	if (FxRegs.pvScreenBase + FxRegs.vScreenSize > FxRegs.pvRam + (FxRegs.nRamBanks * 65536))
		FxRegs.pvScreenBase = FxRegs.pvRam + (FxRegs.nRamBanks * 65536) - FxRegs.vScreenSize;

	FxRegs.pfPlot = fx_PlotTable[FxRegs.vMode];
	FxRegs.pfRpix = fx_PlotTable[FxRegs.vMode + 5];

	fx_OpcodeTable[0x04c] = FxRegs.pfPlot;
	fx_OpcodeTable[0x14c] = FxRegs.pfRpix;
	fx_OpcodeTable[0x24c] = FxRegs.pfPlot;
	fx_OpcodeTable[0x34c] = FxRegs.pfRpix;

	fx_computeScreenPointers();

	// fx_backupCache();
}

static void fx_writeRegisterSpace()
{
	uint8_t* p;

	p = FxRegs.pvRegisters;
	for (int i = 0; i < 16; i++)
	{
		*p++ = (uint8_t) FxRegs.avReg[i];
		*p++ = (uint8_t) (FxRegs.avReg[i] >> 8);
	}

	// Update status register
	if (USEX16(FxRegs.vZero) == 0)
		SF(Z);
	else
		CF(Z);

	if (FxRegs.vSign & 0x8000)
		SF(S);
	else
		CF(S);

	if (FxRegs.vOverflow >= 0x8000 || FxRegs.vOverflow < -0x8000)
		SF(OV);
	else
		CF(OV);

	if (FxRegs.vCarry)
		SF(CY);
	else
		CF(CY);

	p              = FxRegs.pvRegisters;
	p[GSU_SFR]     = (uint8_t) FxRegs.vStatusReg;
	p[GSU_SFR + 1] = (uint8_t) (FxRegs.vStatusReg >> 8);
	p[GSU_PBR]     = (uint8_t) FxRegs.vPrgBankReg;
	p[GSU_ROMBR]   = (uint8_t) FxRegs.vRomBankReg;
	p[GSU_RAMBR]   = (uint8_t) FxRegs.vRamBankReg;
	p[GSU_CBR]     = (uint8_t) FxRegs.vCacheBaseReg;
	p[GSU_CBR + 1] = (uint8_t) (FxRegs.vCacheBaseReg >> 8);

	// fx_restoreCache();
}

// Update RamBankReg and RAM Bank pointer
static void fx_updateRamBank(uint8_t byte)
{
	// Update BankReg and Bank pointer
	FxRegs.vRamBankReg = (uint32_t) byte & (FX_RAM_BANKS - 1);
	FxRegs.pvRamBank   = FxRegs.apvRamBank[byte & 0x3];
}

// SCBR write seen. We need to update our cached screen pointers
static void fx_dirtySCBR()
{
	FxRegs.vSCBRDirty = true;
}

static bool8 fx_checkStartAddress()
{
	// Check if we start inside the cache
	if (FxRegs.bCacheActive && R15 >= FxRegs.vCacheBaseReg && R15 < (FxRegs.vCacheBaseReg + 512))
		return (true);

	/*
	// Check if we're in an unused area
	if (FxRegs.vPrgBankReg < 0x40 && R15 < 0x8000)
	    return (false);
	*/

	if (FxRegs.vPrgBankReg >= 0x60 && FxRegs.vPrgBankReg <= 0x6f)
		return (false);

	if (FxRegs.vPrgBankReg >= 0x74)
		return (false);

	// Check if we're in RAM and the RAN flag is not set
	if (FxRegs.vPrgBankReg >= 0x70 && FxRegs.vPrgBankReg <= 0x73 && !(SCMR & (1 << 3)))
		return (false);

	// If not, we're in ROM, so check if the RON flag is set
	if (!(SCMR & (1 << 4)))
		return (false);

	return (true);
}

// Execute until the next stop instruction
static uint32_t FxEmulate(uint32_t nInstructions)
{
	uint32_t vCount;

	// Read registers and initialize GSU session
	fx_readRegisterSpace();

	// Check if the start address is valid
	if (!fx_checkStartAddress())
	{
		CF(G);
		fx_writeRegisterSpace();
		/*
		FxRegs.vIllegalAddress = (FxRegs.vPrgBankReg << 24) | R15;
		return (FX_ERROR_ILLEGAL_ADDRESS);
		*/

		return (0);
	}

	// Execute GSU session
	CF(IRQ);

	/*
	if (FxRegs.bBreakPoint)
	    vCount = fx_run_to_breakpoint(nInstructions);
	else
	*/
	vCount = fx_run(nInstructions);

	// Store GSU registers
	fx_writeRegisterSpace();

	// Check for error code
	if (FxRegs.vErrorCode)
		return (FxRegs.vErrorCode);
	else
		return (vCount);
}

void fx_computeScreenPointers()
{
	if (FxRegs.vMode != FxRegs.vPrevMode || FxRegs.vPrevScreenHeight != FxRegs.vScreenHeight || FxRegs.vSCBRDirty)
	{
		FxRegs.vSCBRDirty = false;

		// Make a list of pointers to the start of each screen column
		switch (FxRegs.vScreenHeight)
		{
		case 128:
			switch (FxRegs.vMode)
			{
			case 0:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 4);
					FxRegs.x[i]         = i << 8;
				}

				break;

			case 1:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 5);
					FxRegs.x[i]         = i << 9;
				}

				break;

			case 2:
			case 3:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 6);
					FxRegs.x[i]         = i << 10;
				}

				break;
			}

			break;

		case 160:
			switch (FxRegs.vMode)
			{
			case 0:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 4);
					FxRegs.x[i]         = (i << 8) + (i << 6);
				}

				break;

			case 1:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 5);
					FxRegs.x[i]         = (i << 9) + (i << 7);
				}

				break;

			case 2:
			case 3:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 6);
					FxRegs.x[i]         = (i << 10) + (i << 8);
				}

				break;
			}

			break;

		case 192:
			switch (FxRegs.vMode)
			{
			case 0:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 4);
					FxRegs.x[i]         = (i << 8) + (i << 7);
				}

				break;

			case 1:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 5);
					FxRegs.x[i]         = (i << 9) + (i << 8);
				}

				break;

			case 2:
			case 3:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + (i << 6);
					FxRegs.x[i]         = (i << 10) + (i << 9);
				}

				break;
			}

			break;

		case 256:
			switch (FxRegs.vMode)
			{
			case 0:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + ((i & 0x10) << 9) + ((i & 0xf) << 8);
					FxRegs.x[i]         = ((i & 0x10) << 8) + ((i & 0xf) << 4);
				}

				break;

			case 1:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + ((i & 0x10) << 10) + ((i & 0xf) << 9);
					FxRegs.x[i]         = ((i & 0x10) << 9) + ((i & 0xf) << 5);
				}

				break;

			case 2:
			case 3:
				for (int i = 0; i < 32; i++)
				{
					FxRegs.apvScreen[i] = FxRegs.pvScreenBase + ((i & 0x10) << 11) + ((i & 0xf) << 10);
					FxRegs.x[i]         = ((i & 0x10) << 10) + ((i & 0xf) << 6);
				}

				break;
			}

			break;
		}

		FxRegs.vPrevMode         = FxRegs.vMode;
		FxRegs.vPrevScreenHeight = FxRegs.vScreenHeight;
	}
}

// Write access to the cache
static void FxCacheWriteAccess(uint16_t vAddress)
{
	if ((vAddress & 0x00f) == 0x00f)
		FxRegs.vCacheFlags |= 1 << ((vAddress & 0x1f0) >> 4);
}

static void FxFlushCache()
{
	FxRegs.vCacheFlags   = 0;
	FxRegs.vCacheBaseReg = 0;
	FxRegs.bCacheActive  = false;
}

void fx_flushCache()
{
	FxRegs.vCacheFlags  = 0;
	FxRegs.bCacheActive = false;
}
