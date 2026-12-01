#include "chisnes.h"
#include "dsp.h"
#include "memmap.h"

static void (*SetDSP3)(void);

static const uint16_t DSP3_DataROM[1024] =
{0x8000, 0x4000, 0x2000, 0x1000, 0x0800, 0x0400, 0x0200, 0x0100,
 0x0080, 0x0040, 0x0020, 0x0010, 0x0008, 0x0004, 0x0002, 0x0001,
 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080, 0x0100,
 0x0000, 0x000f, 0x0400, 0x0200, 0x0140, 0x0400, 0x0200, 0x0040,
 0x007d, 0x007e, 0x007e, 0x007b, 0x007c, 0x007d, 0x007b, 0x007c,
 0x0002, 0x0020, 0x0030, 0x0000, 0x000d, 0x0019, 0x0026, 0x0032,
 0x003e, 0x004a, 0x0056, 0x0062, 0x006d, 0x0079, 0x0084, 0x008e,
 0x0098, 0x00a2, 0x00ac, 0x00b5, 0x00be, 0x00c6, 0x00ce, 0x00d5,
 0x00dc, 0x00e2, 0x00e7, 0x00ec, 0x00f1, 0x00f5, 0x00f8, 0x00fb,
 0x00fd, 0x00ff, 0x0100, 0x0100, 0x0100, 0x00ff, 0x00fd, 0x00fb,
 0x00f8, 0x00f5, 0x00f1, 0x00ed, 0x00e7, 0x00e2, 0x00dc, 0x00d5,
 0x00ce, 0x00c6, 0x00be, 0x00b5, 0x00ac, 0x00a2, 0x0099, 0x008e,
 0x0084, 0x0079, 0x006e, 0x0062, 0x0056, 0x004a, 0x003e, 0x0032,
 0x0026, 0x0019, 0x000d, 0x0000, 0xfff3, 0xffe7, 0xffdb, 0xffce,
 0xffc2, 0xffb6, 0xffaa, 0xff9e, 0xff93, 0xff87, 0xff7d, 0xff72,
 0xff68, 0xff5e, 0xff54, 0xff4b, 0xff42, 0xff3a, 0xff32, 0xff2b,
 0xff25, 0xff1e, 0xff19, 0xff14, 0xff0f, 0xff0b, 0xff08, 0xff05,
 0xff03, 0xff01, 0xff00, 0xff00, 0xff00, 0xff01, 0xff03, 0xff05,
 0xff08, 0xff0b, 0xff0f, 0xff13, 0xff18, 0xff1e, 0xff24, 0xff2b,
 0xff32, 0xff3a, 0xff42, 0xff4b, 0xff54, 0xff5d, 0xff67, 0xff72,
 0xff7c, 0xff87, 0xff92, 0xff9e, 0xffa9, 0xffb5, 0xffc2, 0xffce,
 0xffda, 0xffe7, 0xfff3, 0x002b, 0x007f, 0x0020, 0x00ff, 0xff00,
 0xffbe, 0x0000, 0x0044, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffc1, 0x0001, 0x0002, 0x0045,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffc5, 0x0003, 0x0004, 0x0005, 0x0047, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffca, 0x0006, 0x0007, 0x0008,
 0x0009, 0x004a, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffd0, 0x000a, 0x000b, 0x000c, 0x000d, 0x000e, 0x004e, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffd7, 0x000f, 0x0010, 0x0011,
 0x0012, 0x0013, 0x0014, 0x0053, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffdf, 0x0015, 0x0016, 0x0017, 0x0018, 0x0019, 0x001a, 0x001b,
 0x0059, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffe8, 0x001c, 0x001d, 0x001e,
 0x001f, 0x0020, 0x0021, 0x0022, 0x0023, 0x0060, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xfff2, 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002a,
 0x002b, 0x002c, 0x0068, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xfffd, 0x002d, 0x002e, 0x002f,
 0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0071,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffc7, 0x0037, 0x0038, 0x0039, 0x003a, 0x003b, 0x003c, 0x003d,
 0x003e, 0x003f, 0x0040, 0x0041, 0x007b, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffd4, 0x0000, 0x0001, 0x0002,
 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000a,
 0x000b, 0x0044, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffe2, 0x000c, 0x000d, 0x000e, 0x000f, 0x0010, 0x0011, 0x0012,
 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018, 0x0050, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xfff1, 0x0019, 0x001a, 0x001b,
 0x001c, 0x001d, 0x001e, 0x001f, 0x0020, 0x0021, 0x0022, 0x0023,
 0x0024, 0x0025, 0x0026, 0x005d, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffcb, 0x0027, 0x0028, 0x0029, 0x002a, 0x002b, 0x002c, 0x002d,
 0x002e, 0x002f, 0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035,
 0x006b, 0x0000, 0x0000, 0x0000, 0xffdc, 0x0000, 0x0001, 0x0002,
 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000a,
 0x000b, 0x000c, 0x000d, 0x000e, 0x000f, 0x0044, 0x0000, 0x0000,
 0xffee, 0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016,
 0x0017, 0x0018, 0x0019, 0x001a, 0x001b, 0x001c, 0x001d, 0x001e,
 0x001f, 0x0020, 0x0054, 0x0000, 0xffee, 0x0021, 0x0022, 0x0023,
 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002a, 0x002b,
 0x002c, 0x002d, 0x002e, 0x002f, 0x0030, 0x0031, 0x0032, 0x0065,
 0xffbe, 0x0000, 0xfeac, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffc1, 0x0001, 0x0002, 0xfead,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffc5, 0x0003, 0x0004, 0x0005, 0xfeaf, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffca, 0x0006, 0x0007, 0x0008,
 0x0009, 0xfeb2, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffd0, 0x000a, 0x000b, 0x000c, 0x000d, 0x000e, 0xfeb6, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffd7, 0x000f, 0x0010, 0x0011,
 0x0012, 0x0013, 0x0014, 0xfebb, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffdf, 0x0015, 0x0016, 0x0017, 0x0018, 0x0019, 0x001a, 0x001b,
 0xfec1, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffe8, 0x001c, 0x001d, 0x001e,
 0x001f, 0x0020, 0x0021, 0x0022, 0x0023, 0xfec8, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xfff2, 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002a,
 0x002b, 0x002c, 0xfed0, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xfffd, 0x002d, 0x002e, 0x002f,
 0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0xfed9,
 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffc7, 0x0037, 0x0038, 0x0039, 0x003a, 0x003b, 0x003c, 0x003d,
 0x003e, 0x003f, 0x0040, 0x0041, 0xfee3, 0x0000, 0x0000, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xffd4, 0x0000, 0x0001, 0x0002,
 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000a,
 0x000b, 0xfeac, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffe2, 0x000c, 0x000d, 0x000e, 0x000f, 0x0010, 0x0011, 0x0012,
 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018, 0xfeb8, 0x0000,
 0x0000, 0x0000, 0x0000, 0x0000, 0xfff1, 0x0019, 0x001a, 0x001b,
 0x001c, 0x001d, 0x001e, 0x001f, 0x0020, 0x0021, 0x0022, 0x0023,
 0x0024, 0x0025, 0x0026, 0xfec5, 0x0000, 0x0000, 0x0000, 0x0000,
 0xffcb, 0x0027, 0x0028, 0x0029, 0x002a, 0x002b, 0x002c, 0x002d,
 0x002e, 0x002f, 0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035,
 0xfed3, 0x0000, 0x0000, 0x0000, 0xffdc, 0x0000, 0x0001, 0x0002,
 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000a,
 0x000b, 0x000c, 0x000d, 0x000e, 0x000f, 0xfeac, 0x0000, 0x0000,
 0xffee, 0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016,
 0x0017, 0x0018, 0x0019, 0x001a, 0x001b, 0x001c, 0x001d, 0x001e,
 0x001f, 0x0020, 0xfebc, 0x0000, 0xffee, 0x0021, 0x0022, 0x0023,
 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002a, 0x002b,
 0x002c, 0x002d, 0x002e, 0x002f, 0x0030, 0x0031, 0x0032, 0xfecd,
 0x0154, 0x0218, 0x0110, 0x00b0, 0x00cc, 0x00b0, 0x0088, 0x00b0,
 0x0044, 0x00b0, 0x0000, 0x00b0, 0x00fe, 0xff07, 0x0002, 0x00ff,
 0x00f8, 0x0007, 0x00fe, 0x00ee, 0x07ff, 0x0200, 0x00ef, 0xf800,
 0x0700, 0x00ee, 0xffff, 0xffff, 0xffff, 0x0000, 0x0000, 0x0001,
 0x0001, 0x0001, 0x0001, 0x0000, 0x0000, 0xffff, 0xffff, 0xffff,
 0xffff, 0x0000, 0x0000, 0x0001, 0x0001, 0x0001, 0x0001, 0x0000,
 0x0000, 0xffff, 0xffff, 0x0000, 0xffff, 0x0001, 0x0000, 0x0001,
 0x0001, 0x0000, 0x0000, 0xffff, 0xffff, 0xffff, 0xffff, 0x0000,
 0xffff, 0x0001, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000, 0xffff,
 0xffff, 0xffff, 0x0000, 0x0000, 0x0000, 0x0044, 0x0088, 0x00cc,
 0x0110, 0x0154, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff};

static bool DSP3_GetBits       (uint8_t);
static void DSP3_TestMemory    (void);
static void DSP3_DumpDataROM   (void);
static void DSP3_MemoryDump    (void);
static void DSP3_Coordinate    (void);
static void DSP3_Command       (void);
static void DSP3_Decode_Data   (void);
static void DSP3_Decode_Tree   (void);
static void DSP3_Decode_Symbols(void);
static void DSP3_Decode        (void);
static void DSP3_Decode_A      (void);
static void DSP3_Convert       (void);
static void DSP3_Convert_A     (void);
static void DSP3_OP03          (void);
static void DSP3_OP06          (void);
static void DSP3_OP07          (void);
static void DSP3_OP07_A        (void);
static void DSP3_OP07_B        (void);
static void DSP3_OP0C          (void);
static void DSP3_OP10          (void);
static void DSP3_OP1C          (void);
static void DSP3_OP1C_A        (void);
static void DSP3_OP1C_B        (void);
static void DSP3_OP1C_C        (void);
static void DSP3_OP1E          (void);
static void DSP3_OP1E_A        (void);
static void DSP3_OP1E_A1       (void);
static void DSP3_OP1E_A2       (void);
static void DSP3_OP1E_A3       (void);
static void DSP3_OP1E_B        (void);
static void DSP3_OP1E_B1       (void);
static void DSP3_OP1E_B2       (void);
static void DSP3_OP1E_C        (void);
static void DSP3_OP1E_C1       (void);
static void DSP3_OP1E_C2       (void);
static void DSP3_OP1E_D        (int16_t, int16_t*, int16_t*);
static void DSP3_OP1E_D1       (int16_t, int16_t*, int16_t*);
static void DSP3_OP3E          (void);

void DSP3Reset(void)
{
	DSP.v._3.DR = 0x0080;
	DSP.v._3.SR = 0x0084;
	SetDSP3 = &DSP3_Command;
}

static void DSP3_TestMemory(void)
{
	DSP.v._3.DR = 0x0000;
	SetDSP3 = &DSP3Reset;
}

static void DSP3_DumpDataROM(void)
{
	DSP.v._3.DR = DSP3_DataROM[DSP.v._3.MemoryIndex++];

	if (DSP.v._3.MemoryIndex == 1024)
		SetDSP3 = &DSP3Reset;
}

static void DSP3_MemoryDump(void)
{
	DSP.v._3.MemoryIndex = 0;
	SetDSP3 = &DSP3_DumpDataROM;
	DSP3_DumpDataROM();
}

static void DSP3_OP06(void)
{
	DSP.v._3.WinLo = (uint8_t)  DSP.v._3.DR;
	DSP.v._3.WinHi = (uint8_t) (DSP.v._3.DR >> 8);
	DSP3Reset();
}

static void DSP3_OP03(void)
{
	int16_t Lo = (uint8_t)  DSP.v._3.DR;
	int16_t Hi = (uint8_t) (DSP.v._3.DR >> 8);
	int16_t Ofs = (DSP.v._3.WinLo * Hi << 1) + (Lo << 1);
	DSP.v._3.DR = Ofs >> 1;
	SetDSP3 = &DSP3Reset;
}

static void DSP3_OP07_B(void)
{
	int16_t Ofs = (DSP.v._3.WinLo * DSP.v._3.AddHi << 1) + (DSP.v._3.AddLo << 1);
	DSP.v._3.DR = Ofs >> 1;
	SetDSP3 = &DSP3Reset;
}

static void DSP3_OP07_A(void)
{
	int16_t Lo = (uint8_t)  DSP.v._3.DR;
	int16_t Hi = (uint8_t) (DSP.v._3.DR >> 8);

	if (Lo & 1)
		Hi += (DSP.v._3.AddLo & 1);

	DSP.v._3.AddLo += Lo;
	DSP.v._3.AddHi += Hi;

	if (DSP.v._3.AddLo < 0)
		DSP.v._3.AddLo += DSP.v._3.WinLo;
	else if (DSP.v._3.AddLo >= DSP.v._3.WinLo)
		DSP.v._3.AddLo -= DSP.v._3.WinLo;

	if (DSP.v._3.AddHi < 0)
		DSP.v._3.AddHi += DSP.v._3.WinHi;
	else if (DSP.v._3.AddHi >= DSP.v._3.WinHi)
		DSP.v._3.AddHi -= DSP.v._3.WinHi;

	DSP.v._3.DR = DSP.v._3.AddLo | (DSP.v._3.AddHi << 8) | ((DSP.v._3.AddHi >> 8) & 0xff);
	SetDSP3 = &DSP3_OP07_B;
}

static void DSP3_OP07(void)
{
	uint32_t dataOfs = ((DSP.v._3.DR << 1) + 0x03b2) & 0x03ff;
	DSP.v._3.AddHi = DSP3_DataROM[dataOfs];
	DSP.v._3.AddLo = DSP3_DataROM[dataOfs + 1];
	SetDSP3 = &DSP3_OP07_A;
	DSP.v._3.SR = 0x0080;
}

static void DSP3_Coordinate(void)
{
	DSP.v._3.Index++;

	switch (DSP.v._3.Index)
	{
		case 3:
			if (DSP.v._3.DR == 0xffff)
				DSP3Reset();

			break;
		case 4:
			DSP.v._3.X = DSP.v._3.DR;
			break;
		case 5:
			DSP.v._3.Y = DSP.v._3.DR;
			DSP.v._3.DR = 1;
			break;
		case 6:
			DSP.v._3.DR = DSP.v._3.X;
			break;
		case 7:
			DSP.v._3.DR = DSP.v._3.Y;
			DSP.v._3.Index = 0;
			break;
	}
}

static void DSP3_Convert_A(void)
{
	if (DSP.v._3.BMIndex < 8)
	{
		DSP.v._3.Bitmap[DSP.v._3.BMIndex++] = (uint8_t)  DSP.v._3.DR;
		DSP.v._3.Bitmap[DSP.v._3.BMIndex++] = (uint8_t) (DSP.v._3.DR >> 8);

		if (DSP.v._3.BMIndex == 8)
		{
			for (int32_t i = 0; i < 8; i++)
			{
				for (int32_t j = 0; j < 8; j++)
				{
					DSP.v._3.Bitplane[j] <<= 1;
					DSP.v._3.Bitplane[j] |= (DSP.v._3.Bitmap[i] >> j) & 1;
				}
			}

			DSP.v._3.BPIndex = 0;
			DSP.v._3.Count--;
		}
	}

	if (DSP.v._3.BMIndex == 8)
	{
		if (DSP.v._3.BPIndex == 8)
		{
			if (!DSP.v._3.Count)
				DSP3Reset();

			DSP.v._3.BMIndex = 0;
		}
		else
		{
			DSP.v._3.DR = DSP.v._3.Bitplane[DSP.v._3.BPIndex++];
			DSP.v._3.DR |= DSP.v._3.Bitplane[DSP.v._3.BPIndex++] << 8;
		}
	}
}

static void DSP3_Convert(void)
{
	DSP.v._3.Count = DSP.v._3.DR;
	DSP.v._3.BMIndex = 0;
	SetDSP3 = &DSP3_Convert_A;
}

static bool DSP3_GetBits(uint8_t Count)
{
	if (!DSP.v._3.BitsLeft)
	{
		DSP.v._3.BitsLeft = Count;
		DSP.v._3.ReqBits = 0;
	}

	do
	{
		if (!DSP.v._3.BitCount)
		{
			DSP.v._3.SR = 0xC0;
			return false;
		}

		DSP.v._3.ReqBits <<= 1;

		if (DSP.v._3.ReqData & 0x8000)
			DSP.v._3.ReqBits++;

		DSP.v._3.ReqData <<= 1;
		DSP.v._3.BitCount--;
		DSP.v._3.BitsLeft--;
	} while (DSP.v._3.BitsLeft);

	return true;
}

static void DSP3_Decode_Data(void)
{
	if (!DSP.v._3.BitCount)
	{
		if (DSP.v._3.SR & 0x40)
		{
			DSP.v._3.ReqData = DSP.v._3.DR;
			DSP.v._3.BitCount += 16;
		}
		else
		{
			DSP.v._3.SR = 0xC0;
			return;
		}
	}

	if (DSP.v._3.LZCode == 1)
	{
		if (!DSP3_GetBits(1))
			return;

		if (DSP.v._3.ReqBits)
			DSP.v._3.LZLength = 12;
		else
			DSP.v._3.LZLength = 8;

		DSP.v._3.LZCode++;
	}

	if (DSP.v._3.LZCode == 2)
	{
		if (!DSP3_GetBits(DSP.v._3.LZLength))
			return;

		DSP.v._3.LZCode = 0;
		DSP.v._3.Outwords--;

		if (!DSP.v._3.Outwords)
			SetDSP3 = &DSP3Reset;

		DSP.v._3.SR = 0x80;
		DSP.v._3.DR = DSP.v._3.ReqBits;
		return;
	}

	if (DSP.v._3.BaseCode == 0xffff)
	{
		if (!DSP3_GetBits(DSP.v._3.BaseLength))
			return;

		DSP.v._3.BaseCode = DSP.v._3.ReqBits;
	}

	if (!DSP3_GetBits(DSP.v._3.CodeLengths[DSP.v._3.BaseCode]))
		return;

	DSP.v._3.Symbol = DSP.v._3.Codes[DSP.v._3.CodeOffsets[DSP.v._3.BaseCode] + DSP.v._3.ReqBits];
	DSP.v._3.BaseCode = 0xffff;

	if (DSP.v._3.Symbol & 0xff00)
	{
		DSP.v._3.Symbol += 0x7f02;
		DSP.v._3.LZCode++;
	}
	else
	{
		DSP.v._3.Outwords--;

		if (!DSP.v._3.Outwords)
			SetDSP3 = &DSP3Reset;
	}

	DSP.v._3.SR = 0x80;
	DSP.v._3.DR = DSP.v._3.Symbol;
}

static void DSP3_Decode_Tree(void)
{
	if (!DSP.v._3.BitCount)
	{
		DSP.v._3.ReqData = DSP.v._3.DR;
		DSP.v._3.BitCount += 16;
	}

	if (!DSP.v._3.BaseCodes)
	{
		DSP3_GetBits(1);

		if (DSP.v._3.ReqBits)
		{
			DSP.v._3.BaseLength = 3;
			DSP.v._3.BaseCodes = 8;
		}
		else
		{
			DSP.v._3.BaseLength = 2;
			DSP.v._3.BaseCodes = 4;
		}
	}

	while (DSP.v._3.BaseCodes)
	{
		if (!DSP3_GetBits(3))
			return;

		DSP.v._3.ReqBits++;
		DSP.v._3.CodeLengths[DSP.v._3.Index] = (uint8_t) DSP.v._3.ReqBits;
		DSP.v._3.CodeOffsets[DSP.v._3.Index] = DSP.v._3.Symbol;
		DSP.v._3.Index++;
		DSP.v._3.Symbol += BIT_AT(DSP.v._3.ReqBits);
		DSP.v._3.BaseCodes--;
	}

	DSP.v._3.BaseCode = 0xffff;
	DSP.v._3.LZCode = 0;
	SetDSP3 = &DSP3_Decode_Data;

	if (DSP.v._3.BitCount)
		DSP3_Decode_Data();
}

static void DSP3_Decode_Symbols(void)
{
	DSP.v._3.ReqData = DSP.v._3.DR;
	DSP.v._3.BitCount += 16;

	do
	{
		if (DSP.v._3.BitCommand == 0xffff)
		{
			if (!DSP3_GetBits(2))
				return;

			DSP.v._3.BitCommand = DSP.v._3.ReqBits;
		}

		switch (DSP.v._3.BitCommand)
		{
			case 0:
				if (!DSP3_GetBits(9))
					return;

				DSP.v._3.Symbol = DSP.v._3.ReqBits;
				break;
			case 1:
				DSP.v._3.Symbol++;
				break;
			case 2:
				if (!DSP3_GetBits(1))
					return;

				DSP.v._3.Symbol += 2 + DSP.v._3.ReqBits;
				break;
			case 3:
				if (!DSP3_GetBits(4))
					return;

				DSP.v._3.Symbol += 4 + DSP.v._3.ReqBits;
				break;
		}

		DSP.v._3.BitCommand = 0xffff;
		DSP.v._3.Codes[DSP.v._3.Index++] = DSP.v._3.Symbol;
		DSP.v._3.Codewords--;
	} while (DSP.v._3.Codewords);

	DSP.v._3.Index = 0;
	DSP.v._3.Symbol = 0;
	DSP.v._3.BaseCodes = 0;
	SetDSP3 = &DSP3_Decode_Tree;

	if (DSP.v._3.BitCount)
		DSP3_Decode_Tree();
}

static void DSP3_Decode_A(void)
{
	DSP.v._3.Outwords = DSP.v._3.DR;
	SetDSP3 = &DSP3_Decode_Symbols;
	DSP.v._3.BitCount = 0;
	DSP.v._3.BitsLeft = 0;
	DSP.v._3.Symbol = 0;
	DSP.v._3.Index = 0;
	DSP.v._3.BitCommand = 0xffff;
	DSP.v._3.SR = 0xC0;
}

static void DSP3_Decode(void)
{
	DSP.v._3.Codewords = DSP.v._3.DR;
	SetDSP3 = &DSP3_Decode_A;
}

/* Opcodes 1E/3E bit-perfect to 'dsp3-intro' log, source adapted from SD Gundam X/G-Next */
static void DSP3_OP3E(void)
{
	DSP.v._3.op3e_x = (uint8_t) (DSP.v._3.DR & 0x00ff);
	DSP.v._3.op3e_y = (uint8_t) ((DSP.v._3.DR & 0xff00) >> 8);
	DSP3_OP03();
	DSP.v._3.op1e_terrain[DSP.v._3.DR] = 0x00;
	DSP.v._3.op1e_cost[DSP.v._3.DR] = 0xff;
	DSP.v._3.op1e_weight[DSP.v._3.DR] = 0;
	DSP.v._3.op1e_max_search_radius = 0;
	DSP.v._3.op1e_max_path_radius = 0;
}

static void DSP3_OP1E(void)
{
	DSP.v._3.op1e_min_radius = (uint8_t) (DSP.v._3.DR & 0x00ff);
	DSP.v._3.op1e_max_radius = (uint8_t) ((DSP.v._3.DR & 0xff00) >> 8);

	if (DSP.v._3.op1e_min_radius == 0)
		DSP.v._3.op1e_min_radius++;

	if (DSP.v._3.op1e_max_search_radius >= DSP.v._3.op1e_min_radius)
		DSP.v._3.op1e_min_radius = DSP.v._3.op1e_max_search_radius + 1;

	if (DSP.v._3.op1e_max_radius > DSP.v._3.op1e_max_search_radius)
		DSP.v._3.op1e_max_search_radius = DSP.v._3.op1e_max_radius;

	DSP.v._3.op1e_lcv_radius = DSP.v._3.op1e_min_radius;
	DSP.v._3.op1e_lcv_steps = DSP.v._3.op1e_min_radius;
	DSP.v._3.op1e_lcv_turns = 6;
	DSP.v._3.op1e_turn = 0;
	DSP.v._3.op1e_x = DSP.v._3.op3e_x;
	DSP.v._3.op1e_y = DSP.v._3.op3e_y;

	for (int32_t lcv = 0; lcv < DSP.v._3.op1e_min_radius; lcv++)
		DSP3_OP1E_D(DSP.v._3.op1e_turn, &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);

	DSP3_OP1E_A();
}

static void DSP3_OP1E_A(void)
{
	if (DSP.v._3.op1e_lcv_steps == 0)
	{
		DSP.v._3.op1e_lcv_radius++;
		DSP.v._3.op1e_lcv_steps = DSP.v._3.op1e_lcv_radius;
		DSP.v._3.op1e_x = DSP.v._3.op3e_x;
		DSP.v._3.op1e_y = DSP.v._3.op3e_y;

		for (int32_t lcv = 0; lcv < DSP.v._3.op1e_lcv_radius; lcv++)
			DSP3_OP1E_D(DSP.v._3.op1e_turn, &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);
	}

	if (DSP.v._3.op1e_lcv_radius > DSP.v._3.op1e_max_radius)
	{
		DSP.v._3.op1e_turn++;
		DSP.v._3.op1e_lcv_turns--;
		DSP.v._3.op1e_lcv_radius = DSP.v._3.op1e_min_radius;
		DSP.v._3.op1e_lcv_steps = DSP.v._3.op1e_min_radius;
		DSP.v._3.op1e_x = DSP.v._3.op3e_x;
		DSP.v._3.op1e_y = DSP.v._3.op3e_y;

		for (int32_t lcv = 0; lcv < DSP.v._3.op1e_min_radius; lcv++)
			DSP3_OP1E_D(DSP.v._3.op1e_turn, &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);
	}

	if (DSP.v._3.op1e_lcv_turns == 0)
	{
		DSP.v._3.DR = 0xffff;
		DSP.v._3.SR = 0x0080;
		SetDSP3 = &DSP3_OP1E_B;
		return;
	}

	DSP.v._3.DR = (uint8_t) (DSP.v._3.op1e_x) | ((uint8_t) (DSP.v._3.op1e_y) << 8);
	DSP3_OP03();
	DSP.v._3.op1e_cell = DSP.v._3.DR;
	DSP.v._3.SR = 0x0080;
	SetDSP3 = &DSP3_OP1E_A1;
}

static void DSP3_OP1E_A1(void)
{
	DSP.v._3.SR = 0x0084;
	SetDSP3 = &DSP3_OP1E_A2;
}

static void DSP3_OP1E_A2(void)
{
	DSP.v._3.op1e_terrain[DSP.v._3.op1e_cell] = (uint8_t) (DSP.v._3.DR & 0x00ff);
	DSP.v._3.SR = 0x0084;
	SetDSP3 = &DSP3_OP1E_A3;
}

static void DSP3_OP1E_A3(void)
{
	DSP.v._3.op1e_cost[DSP.v._3.op1e_cell] = (uint8_t) (DSP.v._3.DR & 0x00ff);

	if (DSP.v._3.op1e_lcv_radius != 1)
		DSP.v._3.op1e_weight[DSP.v._3.op1e_cell] = 0xff;
	else if (DSP.v._3.op1e_terrain[DSP.v._3.op1e_cell] & 1)
		DSP.v._3.op1e_weight[DSP.v._3.op1e_cell] = 0xff;
	else
		DSP.v._3.op1e_weight[DSP.v._3.op1e_cell] = DSP.v._3.op1e_cost[DSP.v._3.op1e_cell];

	DSP3_OP1E_D((int16_t) (DSP.v._3.op1e_turn + 2), &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);
	DSP.v._3.op1e_lcv_steps--;
	DSP.v._3.SR = 0x0080;
	DSP3_OP1E_A();
}

static void DSP3_OP1E_B(void)
{
	DSP.v._3.op1e_x = DSP.v._3.op3e_x;
	DSP.v._3.op1e_y = DSP.v._3.op3e_y;
	DSP.v._3.op1e_lcv_radius = 1;
	DSP.v._3.op1e_search = 0;
	DSP3_OP1E_B1();
	SetDSP3 = &DSP3_OP1E_C;
}

static void DSP3_OP1E_B1(void)
{
	while (DSP.v._3.op1e_lcv_radius < DSP.v._3.op1e_max_radius)
	{
		DSP.v._3.op1e_y--;
		DSP.v._3.op1e_lcv_turns = 6;
		DSP.v._3.op1e_turn = 5;

		while (DSP.v._3.op1e_lcv_turns)
		{
			DSP.v._3.op1e_lcv_steps = DSP.v._3.op1e_lcv_radius;

			while (DSP.v._3.op1e_lcv_steps)
			{
				DSP3_OP1E_D1(DSP.v._3.op1e_turn, &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);

				if (0 <= DSP.v._3.op1e_y && DSP.v._3.op1e_y < DSP.v._3.WinHi && 0 <= DSP.v._3.op1e_x && DSP.v._3.op1e_x < DSP.v._3.WinLo)
				{
					DSP.v._3.DR = (uint8_t) (DSP.v._3.op1e_x) | ((uint8_t) (DSP.v._3.op1e_y) << 8);
					DSP3_OP03();
					DSP.v._3.op1e_cell = DSP.v._3.DR;

					if (DSP.v._3.op1e_cost[DSP.v._3.op1e_cell] < 0x80 && DSP.v._3.op1e_terrain[DSP.v._3.op1e_cell] < 0x40)
						DSP3_OP1E_B2(); /* end cell perimeter */
				}

				DSP.v._3.op1e_lcv_steps--;
			} /* end search line */

			DSP.v._3.op1e_turn--;

			if (DSP.v._3.op1e_turn == 0)
				DSP.v._3.op1e_turn = 6;

			DSP.v._3.op1e_lcv_turns--;
		} /* end circle search */
		DSP.v._3.op1e_lcv_radius++;
	} /* end radius search */
}

static void DSP3_OP1E_B2(void)
{
	int16_t path = 0xff;
	int16_t lcv_turns = 6;

	while (lcv_turns)
	{
		int16_t cell;
		int16_t x = DSP.v._3.op1e_x;
		int16_t y = DSP.v._3.op1e_y;
		DSP3_OP1E_D1(lcv_turns, &x, &y);
		DSP.v._3.DR = (uint8_t) (x) | ((uint8_t) (y) << 8);
		DSP3_OP03();
		cell = DSP.v._3.DR;

		if (y >= 0 && y < DSP.v._3.WinHi && x >= 0 && x < DSP.v._3.WinLo)
			if (DSP.v._3.op1e_terrain[cell] < 0x80 || DSP.v._3.op1e_weight[cell] == 0)
				if (DSP.v._3.op1e_weight[cell] < path)
					path = DSP.v._3.op1e_weight[cell];

		lcv_turns--;
	}

	if (path != 0xff)
		DSP.v._3.op1e_weight[DSP.v._3.op1e_cell] = path + DSP.v._3.op1e_cost[DSP.v._3.op1e_cell];
}

static void DSP3_OP1E_C(void)
{
	DSP.v._3.op1e_min_radius = (uint8_t) (DSP.v._3.DR & 0x00ff);
	DSP.v._3.op1e_max_radius = (uint8_t) ((DSP.v._3.DR & 0xff00) >> 8);

	if (DSP.v._3.op1e_min_radius == 0)
		DSP.v._3.op1e_min_radius++;

	if (DSP.v._3.op1e_max_path_radius >= DSP.v._3.op1e_min_radius)
		DSP.v._3.op1e_min_radius = DSP.v._3.op1e_max_path_radius + 1;

	if (DSP.v._3.op1e_max_radius > DSP.v._3.op1e_max_path_radius)
		DSP.v._3.op1e_max_path_radius = DSP.v._3.op1e_max_radius;

	DSP.v._3.op1e_lcv_radius = DSP.v._3.op1e_min_radius;
	DSP.v._3.op1e_lcv_steps = DSP.v._3.op1e_min_radius;
	DSP.v._3.op1e_lcv_turns = 6;
	DSP.v._3.op1e_turn = 0;
	DSP.v._3.op1e_x = DSP.v._3.op3e_x;
	DSP.v._3.op1e_y = DSP.v._3.op3e_y;

	for (int32_t lcv = 0; lcv < DSP.v._3.op1e_min_radius; lcv++)
		DSP3_OP1E_D(DSP.v._3.op1e_turn, &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);

	DSP3_OP1E_C1();
}

static void DSP3_OP1E_C1(void)
{
	if (DSP.v._3.op1e_lcv_steps == 0)
	{
		DSP.v._3.op1e_lcv_radius++;
		DSP.v._3.op1e_lcv_steps = DSP.v._3.op1e_lcv_radius;
		DSP.v._3.op1e_x = DSP.v._3.op3e_x;
		DSP.v._3.op1e_y = DSP.v._3.op3e_y;

		for (int32_t lcv = 0; lcv < DSP.v._3.op1e_lcv_radius; lcv++)
			DSP3_OP1E_D(DSP.v._3.op1e_turn, &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);
	}

	if (DSP.v._3.op1e_lcv_radius > DSP.v._3.op1e_max_radius)
	{
		DSP.v._3.op1e_turn++;
		DSP.v._3.op1e_lcv_turns--;
		DSP.v._3.op1e_lcv_radius = DSP.v._3.op1e_min_radius;
		DSP.v._3.op1e_lcv_steps = DSP.v._3.op1e_min_radius;
		DSP.v._3.op1e_x = DSP.v._3.op3e_x;
		DSP.v._3.op1e_y = DSP.v._3.op3e_y;

		for (int32_t lcv = 0; lcv < DSP.v._3.op1e_min_radius; lcv++)
			DSP3_OP1E_D(DSP.v._3.op1e_turn, &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);
	}

	if (DSP.v._3.op1e_lcv_turns == 0)
	{
		DSP.v._3.DR = 0xffff;
		DSP.v._3.SR = 0x0080;
		SetDSP3 = &DSP3Reset;
		return;
	}

	DSP.v._3.DR = (uint8_t) (DSP.v._3.op1e_x) | ((uint8_t) (DSP.v._3.op1e_y) << 8);
	DSP3_OP03();
	DSP.v._3.op1e_cell = DSP.v._3.DR;
	DSP.v._3.SR = 0x0080;
	SetDSP3 = &DSP3_OP1E_C2;
}

static void DSP3_OP1E_C2(void)
{
	DSP.v._3.DR = DSP.v._3.op1e_weight[DSP.v._3.op1e_cell];
	DSP3_OP1E_D((int16_t) (DSP.v._3.op1e_turn + 2), &DSP.v._3.op1e_x, &DSP.v._3.op1e_y);
	DSP.v._3.op1e_lcv_steps--;
	DSP.v._3.SR = 0x0084;
	SetDSP3 = &DSP3_OP1E_C1;
}

static void DSP3_OP1E_D(int16_t move, int16_t* lo, int16_t* hi)
{
	uint32_t dataOfs = ((move << 1) + 0x03b2) & 0x03ff;
	int16_t Lo = (uint8_t) *lo;
	int16_t Hi = (uint8_t) *hi;
	DSP.v._3.AddHi = DSP3_DataROM[dataOfs];
	DSP.v._3.AddLo = DSP3_DataROM[dataOfs + 1];

	if (Lo & 1)
		Hi += (DSP.v._3.AddLo & 1);

	DSP.v._3.AddLo += Lo;
	DSP.v._3.AddHi += Hi;

	if (DSP.v._3.AddLo < 0)
		DSP.v._3.AddLo += DSP.v._3.WinLo;
	else if (DSP.v._3.AddLo >= DSP.v._3.WinLo)
		DSP.v._3.AddLo -= DSP.v._3.WinLo;

	if (DSP.v._3.AddHi < 0)
		DSP.v._3.AddHi += DSP.v._3.WinHi;
	else if (DSP.v._3.AddHi >= DSP.v._3.WinHi)
		DSP.v._3.AddHi -= DSP.v._3.WinHi;

	*lo = DSP.v._3.AddLo;
	*hi = DSP.v._3.AddHi;
}

static void DSP3_OP1E_D1(int16_t move, int16_t* lo, int16_t* hi)
{
	static const uint16_t HiAdd[] =
	{0x00, 0xFF, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00,
	 0x00, 0xFF, 0xFF, 0x00, 0x01, 0x00, 0xFF, 0x00};

	static const uint16_t LoAdd[] = {0x00, 0x00, 0x01, 0x01, 0x00, 0xFF, 0xFF, 0x00};

	int16_t Lo = (uint8_t) *lo;
	int16_t Hi = (uint8_t) *hi;

	if (*lo & 1)
		DSP.v._3.AddHi = HiAdd[move + 8];
	else
		DSP.v._3.AddHi = HiAdd[move + 0];

	DSP.v._3.AddLo = LoAdd[move];

	if (Lo & 1)
		Hi += (DSP.v._3.AddLo & 1);

	DSP.v._3.AddLo += Lo;
	DSP.v._3.AddHi += Hi;
	*lo = DSP.v._3.AddLo;
	*hi = DSP.v._3.AddHi;
}

static void DSP3_OP10(void)
{
	if (DSP.v._3.DR == 0xffff)
		DSP3Reset();
}

static void DSP3_OP0C(void) /* absorb 2 bytes */
{
	DSP.v._3.DR = 0;
	SetDSP3 = &DSP3Reset;
}

static void DSP3_OP1C_C(void) /* return 2 bytes */
{
	DSP.v._3.DR = 0;
	SetDSP3 = &DSP3Reset;
}

static void DSP3_OP1C_B(void) /* return 2 bytes */
{
	DSP.v._3.DR = 0;
	SetDSP3 = &DSP3_OP1C_C;
}

static void DSP3_OP1C_A(void) /* absorb 2 bytes */
{
	SetDSP3 = &DSP3_OP1C_B;
}

static void DSP3_OP1C(void) /* absorb 2 bytes */
{
	SetDSP3 = &DSP3_OP1C_A;
}

static void DSP3_Command(void)
{
	if (DSP.v._3.DR >= 0x40)
		return;

	switch (DSP.v._3.DR)
	{
		case 0x02:
			SetDSP3 = &DSP3_Coordinate;
			break;
		case 0x03:
			SetDSP3 = &DSP3_OP03;
			break;
		case 0x06:
			SetDSP3 = &DSP3_OP06;
			break;
		case 0x07:
			SetDSP3 = &DSP3_OP07;
			return;
		case 0x0c:
			SetDSP3 = &DSP3_OP0C;
			break;
		case 0x0f:
			SetDSP3 = &DSP3_TestMemory;
			break;
		case 0x10:
			SetDSP3 = &DSP3_OP10;
			break;
		case 0x18:
			SetDSP3 = &DSP3_Convert;
			break;
		case 0x1c:
			SetDSP3 = &DSP3_OP1C;
			break;
		case 0x1e:
			SetDSP3 = &DSP3_OP1E;
			break;
		case 0x1f:
			SetDSP3 = &DSP3_MemoryDump;
			break;
		case 0x38:
			SetDSP3 = &DSP3_Decode;
			break;
		case 0x3e:
			SetDSP3 = &DSP3_OP3E;
			break;
		default:
			return;
	}

	DSP.v._3.SR = 0x0080;
	DSP.v._3.Index = 0;
}

void DSP3SetByte(uint8_t byte, uint16_t address)
{
	if (address >= DSP.boundary)
		return;

	if (DSP.v._3.SR & 0x04)
	{
		DSP.v._3.DR = (DSP.v._3.DR & 0xff00) + byte;
		SetDSP3();
	}
	else
	{
		DSP.v._3.SR ^= 0x10;

		if (DSP.v._3.SR & 0x10)
		{
			DSP.v._3.DR = (DSP.v._3.DR & 0xff00) + byte;
			return;
		}

		DSP.v._3.DR = (DSP.v._3.DR & 0x00ff) + (byte << 8);
		SetDSP3();
	}
}

uint8_t DSP3GetByte(uint16_t address)
{
	uint8_t byte;

	if (address >= DSP.boundary)
		return (uint8_t) DSP.v._3.SR;

	if (DSP.v._3.SR & 0x04)
	{
		byte = (uint8_t) DSP.v._3.DR;
		SetDSP3();
	}
	else
	{
		DSP.v._3.SR ^= 0x10;

		if (DSP.v._3.SR & 0x10)
			return (uint8_t) DSP.v._3.DR;

		byte = (uint8_t) (DSP.v._3.DR >> 8);
		SetDSP3();
	}

	return byte;
}

static void (*const DSP3StateTable[])(void) =
{
	&DSP3_Command,
	&DSP3Reset,
	&DSP3_DumpDataROM,
	&DSP3_OP06,
	&DSP3_OP03,
	&DSP3_OP07_B,
	&DSP3_OP07_A,
	&DSP3_OP07,
	&DSP3_Coordinate,
	&DSP3_Convert_A,
	&DSP3_Convert,
	&DSP3_Decode_Data,
	&DSP3_Decode_Tree,
	&DSP3_Decode_Symbols,
	&DSP3_Decode_A,
	&DSP3_Decode,
	&DSP3_OP3E,
	&DSP3_OP1E,
	&DSP3_OP1E_A1,
	&DSP3_OP1E_A2,
	&DSP3_OP1E_A3,
	&DSP3_OP1E_B,
	&DSP3_OP1E_C,
	&DSP3_OP1E_C1,
	&DSP3_OP1E_C2,
	&DSP3_OP10,
	&DSP3_OP0C,
	&DSP3_OP1C_C,
	&DSP3_OP1C_B,
	&DSP3_OP1C_A,
	&DSP3_OP1C,
	&DSP3_MemoryDump
};

uint8_t DSP3GetRunState(void)
{
	for (uint8_t i = 0; i < (uint8_t) (sizeof(DSP3StateTable) / sizeof(*DSP3StateTable)); i++)
		if (DSP3StateTable[i] == SetDSP3)
			return i;

	return 0;
}

void DSP3SetRunState(uint8_t state)
{
	if (state < (uint8_t) (sizeof(DSP3StateTable) / sizeof(*DSP3StateTable)))
		SetDSP3 = DSP3StateTable[state];
	else
		SetDSP3 = &DSP3_Command;
}
