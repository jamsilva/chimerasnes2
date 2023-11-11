#include <stdbool.h>

#include "chisnes.h"
#include "memmap.h"
#include "apu.h"
#include "soundux.h"
#include "snesapu.h"
#include "display.h"
#include <math.h>
#include "resampler.h"

typedef float       f32;
typedef double      f64;
typedef long double f80;

const static struct
{
	int   o;
	uint8_t m;
} chs[8] = { { 0x00, 0x01 }, { 0x10, 0x02 }, { 0x20, 0x04 }, { 0x30, 0x08 }, { 0x40, 0x10 }, { 0x50, 0x20 }, { 0x60, 0x40 }, { 0x70, 0x80 } };

#undef M_PIl
#define M_PIl 3.1415926535897932384626433832795029L /* pi */

#define SA_SNESINT

/***********************************************************************
  Defines
***********************************************************************/

// Envelope mode masks
#define E_TYPE 0x01 // Type of adj: Constant(1/64 or 1/256) / Exp.(255/256)
#define E_DIR  0x02 // Direction: Decrease / Increase
#define E_DEST 0x04 // Destination: Default(0 or 1) / Other(x/8 or .75)
#define E_ADSR 0x08 // Envelope mode: Gain/ADSR
#define E_IDLE 0x80 // Envelope speed is set to 0

#define E_DEC    0x00 // Linear decrease
#define E_EXP    0x01 // Exponential decrease
#define E_INC    0x02 // Linear increase
#define E_BENT   0x06 // Bent line increase
#define E_REL    0x08 // Release mode
#define E_SUST   0x09 // Sustain mode
#define E_ATT    0x0A // Attack mode
#define E_DECAY  0x0D // Decay mode
#define E_DIRECT 0x87 // Direct gain

// Envelope adjustment rates ------------------
#define A_GAIN  (1 << E_SHIFT)         // Amount to adjust envelope values
#define A_LIN   ((128 * A_GAIN) / 64)  // Linear rate to increase/decrease envelope
#define A_KOF   ((128 * A_GAIN) / 256) // Rate to decrease envelope during release
#define A_BENT  ((128 * A_GAIN) / 256) // Rate to increase envelope after bend
#define A_NOATT (64 * A_GAIN)          // Rate to increase if attack rate is set to 0ms
#define A_EXP   0                      // Rate to decrease envelope exponentially (Not used)

// Envelope destination values ----------------
#define D_MAX    ((128 * A_GAIN) - 1)     // Maximum envelope value
#define D_ATTACK ((128 * A_GAIN) - 1)     // Destination of attack rate
#define D_BENT   ((128 * A_GAIN * 3) / 4) // First destination of bent line
#define D_EXP    ((128 * A_GAIN) / 8)     // Minimum decay destination value
#define D_MIN    0                        // Minimum envelope value

// Others -------------------------------------
#define T_EXP 600 // 1->1/10, eVal*255/256, T_EXP times.

#undef ABS
#define ABS(a) ((a) < 0 ? -(a) : (a))

static inline signed sclip4(signed x)
{
	return (((x & 0xf) ^ 0x8) - 0x8);
}

static inline signed sclip15(signed x)
{
	return (((x & 0x7fff) ^ 0x4000) - 0x4000);
}

static inline signed sclip16(signed x)
{
	return (((x & 0xffff) ^ 0x8000) - 0x8000);
}

static inline signed sclamp15(signed x)
{
	return (x > 0x3fff) ? 0x3fff : (x < -0x4000) ? -0x4000 : x;
}

static inline signed sclamp16(signed x)
{
	return (x > 0x7fff) ? 0x7fff : (x < -0x8000) ? -0x8000 : x;
}

/***********************************************************************
  Variables
***********************************************************************/

static int   brrTab[256];
static int16_t gaussTab[1024];

static const int16_t gaussPre[1024] =
{
	    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,//s0
	   16,   16,   16,   16,   16,   16,   16,   16,   16,   16,   16,   32,   32,   32,   32,   32,
	   32,   32,   48,   48,   48,   48,   48,   64,   64,   64,   64,   64,   80,   80,   80,   80,
	   96,   96,   96,   96,  112,  112,  112,  128,  128,  128,  144,  144,  144,  160,  160,  160,
	  176,  176,  176,  192,  192,  208,  208,  224,  224,  240,  240,  240,  256,  256,  272,  272,
	  288,  304,  304,  320,  320,  336,  336,  352,  368,  368,  384,  384,  400,  416,  432,  432,
	  448,  464,  464,  480,  496,  512,  512,  528,  544,  560,  576,  576,  592,  608,  624,  640,
	  656,  672,  688,  704,  720,  736,  752,  768,  784,  800,  816,  832,  848,  864,  880,  896,
	  928,  944,  960,  976,  992, 1024, 1040, 1056, 1072, 1104, 1120, 1136, 1168, 1184, 1216, 1232,
	 1248, 1280, 1296, 1328, 1344, 1376, 1392, 1424, 1440, 1472, 1504, 1520, 1552, 1584, 1600, 1632,
	 1664, 1696, 1712, 1744, 1776, 1808, 1840, 1872, 1888, 1920, 1952, 1984, 2016, 2048, 2080, 2112,
	 2144, 2192, 2224, 2256, 2288, 2320, 2352, 2400, 2432, 2464, 2496, 2544, 2576, 2608, 2656, 2688,
	 2736, 2768, 2800, 2848, 2880, 2928, 2976, 3008, 3056, 3088, 3136, 3184, 3216, 3264, 3312, 3360,
	 3392, 3440, 3488, 3536, 3584, 3632, 3680, 3728, 3776, 3824, 3872, 3920, 3968, 4016, 4064, 4112,
	 4160, 4208, 4272, 4320, 4368, 4416, 4480, 4528, 4576, 4640, 4688, 4752, 4800, 4864, 4912, 4976,
	 5024, 5088, 5136, 5200, 5248, 5312, 5376, 5424, 5488, 5552, 5616, 5664, 5728, 5792, 5856, 5920,//e0
	 5984, 6048, 6096, 6160, 6224, 6288, 6352, 6416, 6480, 6560, 6624, 6688, 6752, 6816, 6880, 6944,//s1
	 7024, 7088, 7152, 7216, 7296, 7360, 7424, 7504, 7568, 7632, 7712, 7776, 7856, 7920, 7984, 8064,
	 8128, 8208, 8272, 8352, 8432, 8496, 8576, 8640, 8720, 8800, 8864, 8944, 9008, 9088, 9168, 9232,
	 9312, 9392, 9472, 9536, 9616, 9696, 9776, 9840, 9920,10000,10080,10160,10240,10304,10384,10464,
	10544,10624,10704,10784,10848,10928,11008,11088,11168,11248,11328,11408,11488,11568,11648,11712,
	11792,11872,11952,12032,12112,12192,12272,12352,12432,12512,12592,12672,12752,12832,12896,12976,
	13056,13136,13216,13296,13376,13456,13536,13616,13680,13760,13840,13920,14000,14080,14144,14224,
	14304,14384,14464,14528,14608,14688,14768,14832,14912,14992,15056,15136,15216,15280,15360,15440,
	15504,15584,15648,15728,15808,15872,15952,16016,16080,16160,16224,16304,16368,16432,16512,16576,
	16640,16720,16784,16848,16912,16976,17056,17120,17184,17248,17312,17376,17440,17504,17568,17632,
	17696,17744,17808,17872,17936,18000,18048,18112,18176,18224,18288,18336,18400,18448,18512,18560,
	18624,18672,18720,18784,18832,18880,18928,18976,19040,19088,19136,19184,19232,19280,19312,19360,
	19408,19456,19504,19536,19584,19632,19664,19712,19744,19792,19824,19856,19904,19936,19968,20016,
	20048,20080,20112,20144,20176,20208,20240,20272,20304,20320,20352,20384,20400,20432,20464,20480,
	20512,20528,20544,20576,20592,20608,20640,20656,20672,20688,20704,20720,20736,20752,20752,20768,
	20784,20800,20800,20816,20832,20832,20848,20848,20848,20864,20864,20864,20864,20864,20880,20880,//e1
	20880,20880,20864,20864,20864,20864,20864,20848,20848,20848,20832,20832,20816,20800,20800,20784,//s2
	20768,20752,20752,20736,20720,20704,20688,20672,20656,20640,20608,20592,20576,20544,20528,20512,
	20480,20464,20432,20400,20384,20352,20320,20304,20272,20240,20208,20176,20144,20112,20080,20048,
	20016,19968,19936,19904,19856,19824,19792,19744,19712,19664,19632,19584,19536,19504,19456,19408,
	19360,19312,19280,19232,19184,19136,19088,19040,18976,18928,18880,18832,18784,18720,18672,18624,
	18560,18512,18448,18400,18336,18288,18224,18176,18112,18048,18000,17936,17872,17808,17744,17696,
	17632,17568,17504,17440,17376,17312,17248,17184,17120,17056,16976,16912,16848,16784,16720,16640,
	16576,16512,16432,16368,16304,16224,16160,16080,16016,15952,15872,15808,15728,15648,15584,15504,
	15440,15360,15280,15216,15136,15056,14992,14912,14832,14768,14688,14608,14528,14464,14384,14304,
	14224,14144,14080,14000,13920,13840,13760,13680,13616,13536,13456,13376,13296,13216,13136,13056,
	12976,12896,12832,12752,12672,12592,12512,12432,12352,12272,12192,12112,12032,11952,11872,11792,
	11712,11648,11568,11488,11408,11328,11248,11168,11088,11008,10928,10848,10784,10704,10624,10544,
	10464,10384,10304,10240,10160,10080,10000, 9920, 9840, 9776, 9696, 9616, 9536, 9472, 9392, 9312,
	 9232, 9168, 9088, 9008, 8944, 8864, 8800, 8720, 8640, 8576, 8496, 8432, 8352, 8272, 8208, 8128,
	 8064, 7984, 7920, 7856, 7776, 7712, 7632, 7568, 7504, 7424, 7360, 7296, 7216, 7152, 7088, 7024,
	 6944, 6880, 6816, 6752, 6688, 6624, 6560, 6480, 6416, 6352, 6288, 6224, 6160, 6096, 6048, 5984,//e2
	 5920, 5856, 5792, 5728, 5664, 5616, 5552, 5488, 5424, 5376, 5312, 5248, 5200, 5136, 5088, 5024,//s3
	 4976, 4912, 4864, 4800, 4752, 4688, 4640, 4576, 4528, 4480, 4416, 4368, 4320, 4272, 4208, 4160,
	 4112, 4064, 4016, 3968, 3920, 3872, 3824, 3776, 3728, 3680, 3632, 3584, 3536, 3488, 3440, 3392,
	 3360, 3312, 3264, 3216, 3184, 3136, 3088, 3056, 3008, 2976, 2928, 2880, 2848, 2800, 2768, 2736,
	 2688, 2656, 2608, 2576, 2544, 2496, 2464, 2432, 2400, 2352, 2320, 2288, 2256, 2224, 2192, 2144,
	 2112, 2080, 2048, 2016, 1984, 1952, 1920, 1888, 1872, 1840, 1808, 1776, 1744, 1712, 1696, 1664,
	 1632, 1600, 1584, 1552, 1520, 1504, 1472, 1440, 1424, 1392, 1376, 1344, 1328, 1296, 1280, 1248,
	 1232, 1216, 1184, 1168, 1136, 1120, 1104, 1072, 1056, 1040, 1024,  992,  976,  960,  944,  928,
	  896,  880,  864,  848,  832,  816,  800,  784,  768,  752,  736,  720,  704,  688,  672,  656,
	  640,  624,  608,  592,  576,  576,  560,  544,  528,  512,  512,  496,  480,  464,  464,  448,
	  432,  432,  416,  400,  384,  384,  368,  368,  352,  336,  336,  320,  320,  304,  304,  288,
	  272,  272,  256,  256,  240,  240,  240,  224,  224,  208,  208,  192,  192,  176,  176,  176,
	  160,  160,  160,  144,  144,  144,  128,  128,  128,  112,  112,  112,   96,   96,   96,   96,
	   80,   80,   80,   80,   64,   64,   64,   64,   64,   48,   48,   48,   48,   48,   32,   32,
	   32,   32,   32,   32,   32,   16,   16,   16,   16,   16,   16,   16,   16,   16,   16,   16,
	    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0//e3
};

// Register write handler prototypes
static void RADSR1(int, uint8_t);
static void RADSR2(int, uint8_t);
static void REDl(int, uint8_t);
static void REFB(int, uint8_t);
static void REFBM(int, uint8_t);
static void REVolL(int, uint8_t);
static void REVolLM(int, uint8_t);
static void REVolR(int, uint8_t);
static void REVolRM(int, uint8_t);
static void RNOn(int, uint8_t);
static void RFCI(int, uint8_t);
static void RFlg(int, uint8_t);
static void RESA(int, uint8_t);
static void RGain(int, uint8_t);
static void RKOn(int, uint8_t);
static void RKOf(int, uint8_t);
static void RDir(int, uint8_t);
static void RMVolL(int, uint8_t);
static void RMVolLM(int, uint8_t);
static void RMVolR(int, uint8_t);
static void RMVolRM(int, uint8_t);
static void RNull(int, uint8_t);
static void RPMOn(int, uint8_t);
static void RPitch(int, uint8_t);
static void RSrcn(int, uint8_t);
static void RVolL(int, uint8_t);
static void RVolLM(int, uint8_t);
static void RVolR(int, uint8_t);
static void RVolRM(int, uint8_t);
static void REndX(int, uint8_t);

// Jump table for DSP register writes (see DSPIn)
static void (*dspRegs[0x80])(int, uint8_t) = { RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, RMVolL, REFB, RNull, RFCI, RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, RMVolR, RNull, RNull, RFCI, RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, REVolL, RPMOn, RNull, RFCI, RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, REVolR, RNOn, RNull, RFCI, RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, RKOn, RNull, RNull, RFCI, RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, RKOf, RDir, RNull, RFCI, RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, RFlg, RESA, RNull, RFCI, RVolL, RVolR, RPitch, RPitch, RSrcn, RADSR1, RADSR2, RGain, RNull, RNull, RNull, RNull, REndX, REDl, RNull, RFCI };

// Registers that require special handling for output type
static void (*dspRegsI[8])(int, uint8_t) = { // Integer
	RVolL, RVolR, RMVolL, RMVolR, REVolL, REVolR, REFB, RFCI
};

static void (*dspRegsM[8])(int, uint8_t) = { // Monaural
	RVolLM, RVolRM, RMVolLM, RMVolRM, REVolLM, REVolRM, REFBM, RFCI
};

// Frequency table -------------------------
const static uint32_t freqTab[32] = { 0,    2048, 1536, 1280, // Number of samples between updates.  Used to determine
	                                1024, 768,  640,        // envelope rates and noise frequencies
	                                512,  384,  320,  256,  192, 160, 128, 96, 80, 64, 48, 40, 32, 24, 20, 16, 12, 10, 8, 6, 5, 4, 3, 2, 1 };

const static uint16_t rate_table[32] = { 0x0000, 0x000F, 0x0014, 0x0018, 0x001E, 0x0028, 0x0030, 0x003C, 0x0050, 0x0060, 0x0078, 0x00A0, 0x00C0, 0x00F0, 0x0140, 0x0180, 0x01E0, 0x0280, 0x0300, 0x03C0, 0x0500, 0x0600, 0x0780, 0x0A00, 0x0C00, 0x0F00, 0x1400, 0x1800, 0x1E00, 0x2800, 0x3C00, 0x7800 };

const int16_t gaussian_table[512] =
{
	0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
	1,    1,    1,    1,    1,    1,    1,    1,    1,    1,    1,    2,    2,    2,    2,    2,
	2,    2,    3,    3,    3,    3,    3,    4,    4,    4,    4,    4,    5,    5,    5,    5,
	6,    6,    6,    6,    7,    7,    7,    8,    8,    8,    9,    9,    9,   10,   10,   10,
	11,   11,   11,   12,   12,   13,   13,   14,   14,   15,   15,   15,   16,   16,   17,   17,
	18,   19,   19,   20,   20,   21,   21,   22,   23,   23,   24,   24,   25,   26,   27,   27,
	28,   29,   29,   30,   31,   32,   32,   33,   34,   35,   36,   36,   37,   38,   39,   40,
	41,   42,   43,   44,   45,   46,   47,   48,   49,   50,   51,   52,   53,   54,   55,   56,
	58,   59,   60,   61,   62,   64,   65,   66,   67,   69,   70,   71,   73,   74,   76,   77,
	78,   80,   81,   83,   84,   86,   87,   89,   90,   92,   94,   95,   97,   99,  100,  102,
	104,  106,  107,  109,  111,  113,  115,  117,  118,  120,  122,  124,  126,  128,  130,  132,
	134,  137,  139,  141,  143,  145,  147,  150,  152,  154,  156,  159,  161,  163,  166,  168,
	171,  173,  175,  178,  180,  183,  186,  188,  191,  193,  196,  199,  201,  204,  207,  210,
	212,  215,  218,  221,  224,  227,  230,  233,  236,  239,  242,  245,  248,  251,  254,  257,
	260,  263,  267,  270,  273,  276,  280,  283,  286,  290,  293,  297,  300,  304,  307,  311,
	314,  318,  321,  325,  328,  332,  336,  339,  343,  347,  351,  354,  358,  362,  366,  370,
	374,  378,  381,  385,  389,  393,  397,  401,  405,  410,  414,  418,  422,  426,  430,  434,
	439,  443,  447,  451,  456,  460,  464,  469,  473,  477,  482,  486,  491,  495,  499,  504,
	508,  513,  517,  522,  527,  531,  536,  540,  545,  550,  554,  559,  563,  568,  573,  577,
	582,  587,  592,  596,  601,  606,  611,  615,  620,  625,  630,  635,  640,  644,  649,  654,
	659,  664,  669,  674,  678,  683,  688,  693,  698,  703,  708,  713,  718,  723,  728,  732,
	737,  742,  747,  752,  757,  762,  767,  772,  777,  782,  787,  792,  797,  802,  806,  811,
	816,  821,  826,  831,  836,  841,  846,  851,  855,  860,  865,  870,  875,  880,  884,  889,
	894,  899,  904,  908,  913,  918,  923,  927,  932,  937,  941,  946,  951,  955,  960,  965,
	969,  974,  978,  983,  988,  992,  997, 1001, 1005, 1010, 1014, 1019, 1023, 1027, 1032, 1036,
	1040, 1045, 1049, 1053, 1057, 1061, 1066, 1070, 1074, 1078, 1082, 1086, 1090, 1094, 1098, 1102,
	1106, 1109, 1113, 1117, 1121, 1125, 1128, 1132, 1136, 1139, 1143, 1146, 1150, 1153, 1157, 1160,
	1164, 1167, 1170, 1174, 1177, 1180, 1183, 1186, 1190, 1193, 1196, 1199, 1202, 1205, 1207, 1210,
	1213, 1216, 1219, 1221, 1224, 1227, 1229, 1232, 1234, 1237, 1239, 1241, 1244, 1246, 1248, 1251,
	1253, 1255, 1257, 1259, 1261, 1263, 1265, 1267, 1269, 1270, 1272, 1274, 1275, 1277, 1279, 1280,
	1282, 1283, 1284, 1286, 1287, 1288, 1290, 1291, 1292, 1293, 1294, 1295, 1296, 1297, 1297, 1298,
	1299, 1300, 1300, 1301, 1302, 1302, 1303, 1303, 1303, 1304, 1304, 1304, 1304, 1304, 1305, 1305,
};

// -----------------------------------------
static uint8_t* pAPURAM;       // -> APU RAM
static uint8_t  src_buffer[9]; // Temporary

// Mixing ----------------------------------
VoiceMix          mix[8];      // Mixing settings for each voice and waveform playback
static uint8_t      voiceKon;    // Voices that are currently being key on, == APU.KeyedChannels
static uint8_t      voiceKoff;   //
static uint32_t     rateTab[32]; // Update Rate Table
static Resampler  resampler;
static int        lag;

// DSP Options ----------------------
static int8_t   dspChn;   // Number of channels being output
static int8_t   dspSize;  // Size of samples in bytes
static int32_t  dspRate;  // Output sample rate
static int32_t  realRate; // Real output sample rate, not emulated rate
static uint32_t pitchAdj; // Amount to adjust pitch rates [16.16]
static uint8_t  dspOpts;  // Option flags passed to SetDSPOpt

// Prototypes for functions that will go in dspDecmp
static inline void UnpckSrc(uint8_t, uint16_t*, int16_t*, int32_t*, int32_t*);

// Volume ----------------------------------
static int32_t volAdj;   // Amount to adjust main volumes [-15.16]
static int32_t volMainL; // Main volume
static int32_t volMainR;
static int32_t volEchoL; // Echo volume
static int32_t volEchoR;

// Echo ------------------------------------
static uint32_t echoStart; // Echo Start Address
static uint32_t echoDel;   // Size of delay (in bytes)
static uint32_t echoCur;   // Current sample in echo area
static int32_t  echoFB;    // Echo feedback

// Noise -----------------------------------
static int16_t noise_ctr;
static int16_t noise_rate;
static int   noise;

// Echo filtering --------------------------
uint8_t        firCur;  // Index of the first sample to feed into the filter
static uint8_t disEcho; // 0 if echo is enabled

// Storage buffers -------------------------
int16_t        Loop[FIRBUF];
int8_t         FilterTaps[8];

// Other
static uint32_t      dsp_counter;
static SSoundData* sd;
static Channel*    channel[NUM_CHANNELS];

// Used for converting envelope mode flags to Snes9x's enum
static int SAtoEMode[256];

/***********************************************************************
  Code
***********************************************************************/

static inline uint8_t DSP_GET_BYTE(uint16_t addr)
{
	return pAPURAM[addr];
}

static inline uint16_t DSP_GET_WORD(uint16_t addr)
{
	return (DSP_GET_BYTE(addr) | (DSP_GET_BYTE(addr + 1) << 8));
}

static inline void DSP_SET_BYTE(uint16_t addr, uint8_t data)
{
	if (addr >= 0xf0 && addr <= 0xff)
		return;

	pAPURAM[addr] = data;
}

static inline void DSP_SET_WORD(uint16_t addr, uint16_t data)
{
	DSP_SET_BYTE(addr, data);
	DSP_SET_BYTE(addr + 1, data >> 8);
}

static inline uint16_t DSP_GET_SRC(int i)
{
	return DSP_GET_WORD((APU.DSP[APU_DIR] << 8) + (APU.DSP[chs[i].o + APU_SRCN] << 2));
}

static inline uint16_t DSP_GET_SRC_LOOP(int i)
{
	return DSP_GET_WORD((APU.DSP[APU_DIR] << 8) + (APU.DSP[chs[i].o + APU_SRCN] << 2) + 2);
}

static inline uint8_t* DSP_GET_SRC_P(uint16_t addr)
{
	if (addr <= (0x10000 - 9))
		return &pAPURAM[addr];

	int len = 0x10000 - addr;
	memcpy(src_buffer, &pAPURAM[addr], (size_t) len);
	memcpy(src_buffer + len, pAPURAM, (size_t) (9 - len));
	return src_buffer;
}

static inline uint16_t DSP_GET_PITCH(int i)
{
	return ((APU.DSP[chs[i].o + APU_P_HIGH] << 8) | APU.DSP[chs[i].o + APU_P_LOW]) & FREQUENCY_MASK;
}

// Start Waveform Decompression
//  Called when a voice is keyed on to set up the internal data for waveform
//  mixing, and decompress the first block.
static inline void StartSrc(int ch)
{
	mix[ch].mFlg &= ~MFLG_END;

	// Initialize interpolation
	memset(&mix[ch].sBuf[0x10], 0, sizeof(int16_t) * 16);

	mix[ch].bCur = DSP_GET_SRC(ch);
	mix[ch].sIdx = -9;
	mix[ch].sP1  = 0;
	mix[ch].sP2  = 0;
}

static inline void ChgSilence(int ch);

static inline void UpdateSrc(int ch, bool8 firstblk)
{
	if (!firstblk)
	{
		if ((mix[ch].bHdr & 1))
		{
			// Loop?
			if (mix[ch].bHdr & 2)
				APU.DSP[APU_ENDX] |= chs[ch].m;
			mix[ch].bCur = DSP_GET_SRC_LOOP(ch);
		}
	}

	mix[ch].bHdr = DSP_GET_BYTE(mix[ch].bCur);

	// Is this the end block?
	if ((mix[ch].bHdr & 1) && !(mix[ch].bHdr & 2))
	{
		APU.DSP[APU_ENDX] |= chs[ch].m;
		mix[ch].mFlg |= MFLG_END;
		ChgSilence(ch);
	}

	if (!(mix[ch].mFlg & MFLG_OFF))
		UnpckSrc(mix[ch].bHdr, &mix[ch].bCur, &mix[ch].sBuf[mix[ch].sIdx & 0x10], &mix[ch].sP1, &mix[ch].sP2);
	else
		mix[ch].bCur += 9;
}

static inline void SetNoiseHertz()
{
	noise_rate = rate_table[APU.DSP[APU_FLG] & 0x1f];
}

// #define APU_VOL_LEFT 0x00
// #define APU_VOL_RIGHT 0x01
// #define APU_P_LOW 0x02
// #define APU_P_HIGH 0x03
// #define APU_SRCN 0x04
// #define APU_ADSR1 0x05
// #define APU_ADSR2 0x06
// #define APU_GAIN 0x07
static inline void InitReg(int reg, uint8_t val)
{
	APU.DSP[reg] = val;
	int i        = ((reg) &0x70) >> 4;
	/* if(~reg & 0x08) the is in dsp.voice */
	if (!((~(reg)) & MFLG_OFF & mix[i].mFlg))
		(*dspRegs[reg])(i, val);
}

bool8 InitAPUDSP()
{
	int i, c;

	pAPURAM = IAPU.RAM; // Save pointer to SPC RAM

	sd = &SoundData;
	for (i = 0; i < NUM_CHANNELS; i++)
	{
		channel[i] = &sd->channels[i];
	}

	// Reset values so SetDSPOpt will create new ones
	dspChn   = -1;
	dspSize  = -1;
	dspRate  = -1;
	realRate = SNES_SAMPLE_RATE;
	dspOpts  = 0;
	disEcho  = 0;

	// Erase all mixer settings
	for (i = 0; i < 8; i++)
		memset(&mix[i], 0, sizeof(VoiceMix));

	// Set pointers to reasonable default values. Otherwise savestates cause
	// SEGVs!
	for (i = 0; i < 8; i++)
	{
		mix[i].sIdx = 0;
		mix[i].bCur = DSP_GET_SRC(i);
	}

	// Build a look-up table for all possible expanded values in a BRR block.
	// range 0-12
	for (i = 0; i < 13; i++)
	{
		for (c = 0; c < 16; c++)
			brrTab[(i << 4) + c] = (int) ((int16_t) (c << 12) >> 12) << i >> 1;
	}
	// range 13-15
	for (i = 13; i < 16; i++)
	{
		for (c = 0; c < 16; c++)
			brrTab[(i << 4) + c] = (int) ((int16_t) (c << 12) >> 12) & ~0x7ff;
	}

	// Interleave Gaussian table ---------------
	for (i = 0; i < 256; i++)
	{
		gaussTab[(i << 2) + 3] = gaussPre[i + 0];
		gaussTab[(i << 2) + 2] = gaussPre[i + 256];
		gaussTab[(i << 2) + 1] = gaussPre[i + 512];
		gaussTab[(i << 2) + 0] = gaussPre[i + 768];
	}

	// Create SAtoEMode table
	for (i = 0; i < 256; i++)
		SAtoEMode[i] = SOUND_SILENT;
	SAtoEMode[E_IDLE]   = SOUND_SILENT;
	SAtoEMode[E_ATT]    = SOUND_ATTACK;
	SAtoEMode[E_DECAY]  = SOUND_DECAY;
	SAtoEMode[E_SUST]   = SOUND_SUSTAIN;
	SAtoEMode[E_REL]    = SOUND_RELEASE;
	SAtoEMode[E_DIRECT] = SOUND_GAIN;
	SAtoEMode[E_INC]    = SOUND_INCREASE_LINEAR;
	SAtoEMode[E_BENT]   = SOUND_INCREASE_BENT_LINE;
	SAtoEMode[E_DEC]    = SOUND_DECREASE_LINEAR;
	SAtoEMode[E_EXP]    = SOUND_DECREASE_EXPONENTIAL;

	SAtoEMode[E_ATT | E_IDLE]   = SOUND_GAIN;
	SAtoEMode[E_DECAY | E_IDLE] = SOUND_GAIN;
	SAtoEMode[E_SUST | E_IDLE]  = SOUND_GAIN;

	SAtoEMode[E_DEC | E_IDLE]  = SOUND_GAIN;
	SAtoEMode[E_EXP | E_IDLE]  = SOUND_GAIN;
	SAtoEMode[E_INC | E_IDLE]  = SOUND_GAIN;
	SAtoEMode[E_BENT | E_IDLE] = SOUND_GAIN;

	SAtoEMode[E_REL | E_IDLE] = SOUND_GAIN;

	resampler_init(&resampler, SYNCBUF << 1);
	SetAPUDSPOpt(2, 16, SNES_SAMPLE_RATE, 0);

	return true;
}

void DeinitAPUDSP()
{
	resampler_deinit(&resampler);
}

void SetAPUDSPOpt(int numChn, int bits, int32_t rate, int opts)
{
	int   i;
	bool8 fixVol = false;

	//=========================================
	// Verify parameters

	// numChn
	if (numChn == -1)
		numChn = dspChn;
	else
		numChn = numChn != 1 ? 2 : 1;

	// bits
	if (bits == -1)
		bits = dspSize;
	else
	{
		switch (bits)
		{
		case 8:
			break;
		case 16:
			break;
		case 24:
			break;
		case 32:
			break;
		case -32:
			break;
		default:
			bits = 16;
			break;
		}
		bits >>= 3;
	}

	// rate
	if (rate == -1)
		rate = (dspOpts & DSP_ANALOG) ? realRate : dspRate;
	else
		rate = (rate >= 8000 && rate <= 192000) ? rate : SNES_SAMPLE_RATE;

	// opts
	if (opts == -1)
		opts = dspOpts;

	// Reverse stereo
	if ((dspOpts & DSP_REVERSE) ^ (opts & DSP_REVERSE)) // Did reverse flag change?
		fixVol = true;

	// Disable echo ----------------------------
	disEcho = (disEcho & ~DSP_NOECHO) | (opts & DSP_NOECHO);

	// Save option flags
	dspOpts = (uint8_t) opts;

	SetAPUDSPAmp(FIXED_POINT);

	//=========================================
	// Calculate sample rate change
	realRate = rate;
	dspOpts  = rate < SNES_SAMPLE_RATE ? (dspOpts & ~DSP_ANALOG) : dspOpts;

	// Has sample rate changed?
	if (rate != dspRate)
	{
		dspRate = rate;

		pitchAdj = FIXED_POINT << 4;

		uint64_t r, rr;

		r          = (uint64_t) 0x1000 * pitchAdj;
		rateTab[0] = 0;
		for (i = 1; i < 32; i++)
		{
			rr         = r / freqTab[i];
			rateTab[i] = (uint32_t) ((rr >> FIXED_POINT_SHIFT) + ((rr & FIXED_POINT_REMAINDER) ? 1 : 0));
		}

		// Adjust voice rates
		for (i = 0; i < 7; i++)
		{
			mix[i].mOrgP    = DSP_GET_PITCH(i);
			r               = (uint64_t) mix[i].mOrgP * pitchAdj;
			mix[i].mOrgRate = (uint32_t) ((r >> FIXED_POINT_SHIFT) + ((r & FIXED_POINT_REMAINDER) ? 1 : 0));
			mix[i].mRate    = mix[i].mOrgRate;
			mix[i].mDec     = 0;
			mix[i].eRate    = rateTab[mix[i].eRIdx];
			mix[i].eDec     = 0;
		}

		double time_ratio = (double) RATE_64K / (dspRate * 2);
		resampler_time_ratio(&resampler, time_ratio);
	}

	//=========================================
	// Set sample size
	if (bits != dspSize)
		dspSize = bits;

	//=========================================
	// Set number of channels
	if (numChn != dspChn)
	{
		dspChn = numChn;
		fixVol = true;
	}

	//=========================================
	// Fixup volume handlers
	if (fixVol)
	{
		// Setup registers
		void (**regs)(int, uint8_t);
		regs = dspChn == 1 ? dspRegsM : dspRegsI;

		if (!(dspOpts & DSP_REVERSE))
		{
			for (i = 0; i < 8; i++)
			{
				dspRegs[chs[i].o + APU_VOL_LEFT]  = regs[0]; // VOLL handler
				dspRegs[chs[i].o + APU_VOL_RIGHT] = regs[1]; // VOLR handler
			}
			dspRegs[APU_MVOL_LEFT]  = regs[2]; // MVOLL handler
			dspRegs[APU_MVOL_RIGHT] = regs[3]; // MVOLR handler
			dspRegs[APU_EVOL_LEFT]  = regs[4]; // EVOLL handler
			dspRegs[APU_EVOL_RIGHT] = regs[5]; // EVOLR handler
		}
		else
		{
			// Reverse, e.g. put VOLL in VOLR slot
			for (i = 0; i < 8; i++)
			{
				dspRegs[chs[i].o + APU_VOL_LEFT]  = regs[1]; // VOLR handler
				dspRegs[chs[i].o + APU_VOL_RIGHT] = regs[0]; // VOLL handler
			}
			dspRegs[APU_MVOL_LEFT]  = regs[3]; // MVOLR handler
			dspRegs[APU_MVOL_RIGHT] = regs[2]; // MVOLL handler
			dspRegs[APU_EVOL_LEFT]  = regs[5]; // EVOLR handler
			dspRegs[APU_EVOL_RIGHT] = regs[4]; // EVOLL handler
		}
		for (i = 0; i < 8; i++)
			dspRegs[chs[i].o + APU_C0] = regs[7]; // FC handler
		dspRegs[APU_EFB] = regs[6];               // EFB handler

		// Fix volumes and filter
		for (i = 0; i < 8; i++)
		{
			InitReg(chs[i].o + APU_VOL_LEFT, APU.DSP[chs[i].o + APU_VOL_LEFT]);
			InitReg(chs[i].o + APU_VOL_RIGHT, APU.DSP[chs[i].o + APU_VOL_RIGHT]);
			InitReg(chs[i].o + APU_C0, APU.DSP[chs[i].o + APU_C0]);
		}
		InitReg(APU_MVOL_LEFT, APU.DSP[APU_MVOL_LEFT]);
		InitReg(APU_MVOL_RIGHT, APU.DSP[APU_MVOL_RIGHT]);
		InitReg(APU_EVOL_LEFT, APU.DSP[APU_EVOL_LEFT]);
		InitReg(APU_EVOL_RIGHT, APU.DSP[APU_EVOL_RIGHT]);

		// Fix feedback level
		InitReg(APU_EFB, APU.DSP[APU_EFB]);
	}
}

void ResetAPUDSP()
{
	int i;

	for (i = 0; i < 8; i++)
	{
		// Voice is inactive
		mix[i].mFlg &= (MFLG_MUTE | MFLG_OFF);
		mix[i].mFlg |= MFLG_OFF;
	}

	// Disable echo
	disEcho &= DSP_NOECHO;

	// Disable echo if all taps are 0
	disEcho |= 1;

	// Erase DSP Registers ---------------------
	memset(APU.DSP, 0, 0x80);

	APU.DSP[APU_KON]  = 0;
	APU.DSP[APU_KOFF] = 0;

	// Place DSP in power up mode
	APU.DSP[APU_FLG] = APU_SOFT_RESET | APU_MUTE | APU_ECHO_DISABLED;

	APU.KeyedChannels = 0;

	dsp_counter = 0;

	// Erase internal mixing settings
	// We'll just save-and-restore mFlg instead of selectively zeroing
	for (i = 0; i < 8; i++)
	{
		// Set pointers to reasonable default values. Otherwise savestates
		// cause SEGVs!
		mix[i].bCur = DSP_GET_SRC(i);
		mix[i].bHdr = DSP_GET_BYTE(mix[i].bCur);

		// Envelope
		ChgSilence(i);
		mix[i].eDec = 0;

		// Samples
		memset(mix[i].sBuf, 0, sizeof(int16_t) * 32);
		mix[i].sIdx = 0;
		mix[i].sP1  = 0;
		mix[i].sP2  = 0;

		// Mixing
		mix[i].mChnL = 0;
		mix[i].mChnR = 0;
		RPitch(i, APU.DSP[chs[i].o + APU_P_LOW]);
		mix[i].mDec = 0;
		mix[i].mOut = 0;
	}

	// Erase global volume settings
	volMainL = 0;
	volMainR = 0;
	volEchoL = 0;
	volEchoR = 0;

	// Erase noise settings
	noise_ctr  = 0;
	noise_rate = 0;
	noise      = 0x4000;

	// Reset echo variables
	echoStart = 0;
	echoCur   = 0;
	echoDel   = 2; // Delay 1 sample
	echoFB    = 0;

	// Echo filter
	memset(Loop, 0, sizeof(int16_t) * FIRBUF); // Erase filter memory
	memset(FilterTaps, 0, sizeof(int8_t) * 8); // Reset filter coefficients

	// Reset filter variables
	firCur = 0;

	// Disable voices
	voiceKon  = 0;
	voiceKoff = 0;
}

void StoreAPUDSP()
{
	int i;

	APU.KeyedChannels = voiceKon;

	sd->master_volume_left  = (short) (int8_t) APU.DSP[APU_MVOL_LEFT];
	sd->master_volume_right = (short) (int8_t) APU.DSP[APU_MVOL_RIGHT];
	sd->echo_volume_left    = (short) (int8_t) APU.DSP[APU_EVOL_LEFT];
	sd->echo_volume_right   = (short) (int8_t) APU.DSP[APU_EVOL_RIGHT];
	sd->echo_enable         = APU.DSP[APU_EON];
	sd->echo_feedback       = (int) (int8_t) APU.DSP[APU_EFB];

	sd->echo_buffer_size = (512 * (APU.DSP[APU_EDL] & 0x0f) * SNES_SAMPLE_RATE) / SNES_SAMPLE_RATE;
	sd->echo_buffer_size <<= 1;

	sd->echo_ptr = 0;

	sd->echo_write_enabled  = (APU.DSP[APU_FLG] & APU_ECHO_DISABLED) == 0;
	sd->echo_channel_enable = APU.DSP[APU_EON];
	sd->pitch_mod           = APU.DSP[APU_PMON];

	// no_filter
	SetFilterCoefficient(0, (int) (signed char) APU.DSP[APU_C0]);

	sd->master_volume[0] = sd->master_volume_left;
	sd->master_volume[1] = sd->master_volume_right;
	sd->echo_volume[0]   = sd->echo_volume_left;
	sd->echo_volume[1]   = sd->echo_volume_right;

	uint32_t freq, f;

	freq = freqTab[APU.DSP[APU_FLG] & 0x1f];
	if (freq > 0)
	{
		f               = (SNES_SAMPLE_RATE << FIXED_POINT_SHIFT) / freq;
		sd->noise_hertz = (int) ((f >> FIXED_POINT_SHIFT) + ((f & FIXED_POINT_REMAINDER) ? 1 : 0));
	}
	else
		sd->noise_hertz = 0;

	for (i = 0; i < 8; i++)
	{
		int32_t eVal;

		if (mix[i].mFlg & MFLG_OFF)
		{ // Channel is inactive
			channel[i]->state = SOUND_SILENT;
			channel[i]->mode  = MODE_NONE;
		}
		else
		{
			channel[i]->state = SAtoEMode[mix[i].eMode];
			if (mix[i].mFlg & MFLG_KOFF) // Key off state
				channel[i]->mode = MODE_RELEASE;
			else
			{
				if (APU.DSP[chs[i].o + APU_ADSR1] & 0x80) // ADSR mode
					channel[i]->mode = MODE_ADSR;
				else
				{                                               // GAIN mode
					if (!(APU.DSP[chs[i].o + APU_GAIN] & 0x80)) // Direct mode
						channel[i]->mode = MODE_GAIN;
					else
					{ // Indirect mode
						switch (APU.DSP[chs[i].o + APU_GAIN] & 0x60)
						{
						case 0x00:
							channel[i]->mode = MODE_DECREASE_LINEAR;
							break;

						case 0x20:
							channel[i]->mode = MODE_DECREASE_EXPONENTIAL;
							break;

						case 0x40:
							channel[i]->mode = MODE_INCREASE_LINEAR;
							break;

						case 0x60:
							channel[i]->mode = MODE_INCREASE_BENT_LINE;
							break;
						}
					}
				}
			}
		}

		channel[i]->type         = (APU.DSP[APU_NON] & chs[i].m) ? SOUND_NOISE : SOUND_SAMPLE;
		channel[i]->volume_left  = (short) (int8_t) APU.DSP[chs[i].o + APU_VOL_LEFT];
		channel[i]->volume_right = (short) (int8_t) APU.DSP[chs[i].o + APU_VOL_RIGHT];
		channel[i]->hertz        = ((uint32_t) DSP_GET_PITCH(i) * SNES_SAMPLE_RATE) >> 12;
		channel[i]->frequency    = (uint32_t) (((int64_t) (channel[i]->type == SOUND_NOISE ? sd->noise_hertz : channel[i]->hertz) * FIXED_POINT) / SNES_SAMPLE_RATE);

		channel[i]->count = 0;

		eVal = mix[i].eVal;
		if (eVal > D_ATTACK)
			eVal = D_ATTACK;
		else if (eVal < 0)
			eVal = 0;

		channel[i]->envx            = eVal >> E_SHIFT;
		channel[i]->envxx           = (channel[i]->envx << 24); // #define ENVX_SHIFT 24
		channel[i]->left_vol_level  = (channel[i]->envx * channel[i]->volume_left) / 128;
		channel[i]->right_vol_level = (channel[i]->envx * channel[i]->volume_right) / 128;

		switch (mix[i].eMode)
		{
		case E_ATT:
			// Attack mode
			// channel[i]->envx_target = MAX_ENVELOPE_HEIGHT;
			channel[i]->envx_target = mix[i].eDest >> E_SHIFT;
			break;

		case E_DECAY:
			// Decay mode
			// channel[i]->envx_target = (MAX_ENVELOPE_HEIGHT * ((APU.DSP[chs[i].o + APU_ADSR2] >> 5) + 1)) >> 3;
			channel[i]->envx_target = mix[i].eDest >> E_SHIFT;
			break;

		case E_SUST:
			// Sustain mode
			// channel[i]->envx_target = MAX_ENVELOPE_HEIGHT / 10;
			channel[i]->envx_target = mix[i].eDest >> E_SHIFT;
			break;

		default:
			channel[i]->envx_target = 0;
			break;
		}

		channel[i]->env_error = mix[i].eDec;
		if (so.playback_rate > 0)
			channel[i]->erate = mix[i].eRate * SNES_SAMPLE_RATE / so.playback_rate;
		else
			channel[i]->erate = 0;

		channel[i]->direction = mix[i].eRate == 0 ? 0 : ((mix[i].eMode & E_DIR) ? 1 : -1);

		if ((APU.DSP[chs[i].o + APU_ADSR1] & 0xF) < 0x0F)
		{
			f                       = freqTab[((APU.DSP[chs[i].o + APU_ADSR1] & 0xF) << 1) + 1];
			channel[i]->attack_rate = (unsigned long) (f << 1);
		}
		else
			channel[i]->attack_rate = (unsigned long) 1;

		// 1->1/10, eVal*255/256, T_EXP times.
		f                      = freqTab[((APU.DSP[chs[i].o + APU_ADSR1] & 0x70) >> 3) + 0x10];
		channel[i]->decay_rate = (unsigned long) (f * T_EXP / (SNES_SAMPLE_RATE / 1000));

		if ((APU.DSP[chs[i].o + APU_ADSR2] & 0x1F) > 0)
		{
			f                        = freqTab[APU.DSP[chs[i].o + APU_ADSR2] & 0x1F];
			channel[i]->sustain_rate = (unsigned long) (f * T_EXP / (SNES_SAMPLE_RATE / 1000));
		}
		else
			channel[i]->sustain_rate = ~0;

		channel[i]->release_rate  = 8;
		channel[i]->sustain_level = (APU.DSP[chs[i].o + APU_ADSR2] >> 5) + 1;
		channel[i]->interpolate   = 0;

		if (mix[i].sIdx >= 0)
		{
			memcpy(channel[i]->decoded, &mix[i].sBuf[mix[i].sIdx & 0x10], sizeof(int16_t) * 16);
			channel[i]->sample         = mix[i].sBuf[mix[i].sIdx];
			channel[i]->next_sample    = mix[i].sBuf[mix[i].sIdx + 1];
			channel[i]->sample_pointer = (uint32_t) (mix[i].sIdx & 0x0f);
		}
		else
		{
			memset(channel[i]->decoded, 0, sizeof(int16_t) * 16);
			channel[i]->sample         = 0;
			channel[i]->next_sample    = 0;
			channel[i]->sample_pointer = (uint32_t) (mix[i].sIdx & 0xff);
		}

		channel[i]->Filter     = mix[i].bHdr;
		channel[i]->last_block = (channel[i]->Filter & 1) != 0;
		channel[i]->loop       = (channel[i]->Filter & 2) != 0;

		channel[i]->previous[0]   = mix[i].sP1;
		channel[i]->previous[1]   = mix[i].sP2;
		channel[i]->previous16[0] = (signed short) mix[i].sP1;
		channel[i]->previous16[1] = (signed short) mix[i].sP2;
		channel[i]->block         = (signed short*) &channel[i]->decoded[channel[i]->sample_pointer];
		channel[i]->sample_number = APU.DSP[chs[i].o + APU_SRCN];
		channel[i]->needs_decode  = false;
		channel[i]->block_pointer = (uint32_t) mix[i].bCur;

		channel[i]->echo_buf_ptr = NULL;

		channel[i]->chkMode = 0;
	}

	// Store 0xf3
	pAPURAM[0xf3] = APU.DSP[pAPURAM[0xf2] & 0x7f];
}

static const uint8_t toSAEMode[10] = {
	E_IDLE,   // SOUND_SILENT
	E_ATT,    // SOUND_ATTACK
	E_DECAY,  // SOUND_DECAY
	E_SUST,   // SOUND_SUSTAIN
	E_REL,    // SOUND_RELEASE
	E_DIRECT, // SOUND_GAIN
	E_INC,    // SOUND_INCREASE_LINEAR
	E_BENT,   // SOUND_INCREASE_BENT_LINE
	E_DEC,    // SOUND_DECREASE_LINEAR
	E_EXP     // SOUND_DECREASE_EXPONENTIAL
};

// Restore DSP's State of Operation
void RestoreAPUDSP()
{
	int i;

	voiceKon  = APU.KeyedChannels;
	voiceKoff = APU.DSP[APU_KOFF];

	for (i = 0; i < 8; i++)
	{
		mix[i].bCur = (uint16_t) (channel[i]->block_pointer & 0xffff);
		mix[i].bHdr = (uint8_t) channel[i]->Filter;
		memset(&mix[i].sBuf[0x10], 0, sizeof(int16_t) * 16);
		memcpy(mix[i].sBuf, channel[i]->decoded, sizeof(int16_t) * 16);
		mix[i].sP1 = (int32_t) channel[i]->previous16[0];
		mix[i].sP2 = (int32_t) channel[i]->previous16[1];

		if (channel[i]->sample_pointer <= 255 && channel[i]->sample_pointer >= 247)
			mix[i].sIdx = (int8_t) (channel[i]->sample_pointer & 0xff);
		else
			mix[i].sIdx = (int8_t) (channel[i]->sample_pointer & 0x0f);

		uint8_t mFlg = ((mix[i].mFlg & MFLG_MUTE) | ((channel[i]->last_block && !channel[i]->loop) ? MFLG_END : 0) | (channel[i]->state == SOUND_SILENT ? MFLG_OFF : 0) | (channel[i]->mode == MODE_RELEASE ? MFLG_KOFF : 0));

		if (mFlg & MFLG_OFF)
			mFlg &= ~(MFLG_KOFF | MFLG_END);

		mix[i].mFlg = mFlg;

		InitReg(chs[i].o + APU_VOL_LEFT, APU.DSP[chs[i].o + APU_VOL_LEFT]);
		InitReg(chs[i].o + APU_VOL_RIGHT, APU.DSP[chs[i].o + APU_VOL_RIGHT]);
		InitReg(chs[i].o + APU_P_LOW, APU.DSP[chs[i].o + APU_P_LOW]);

		mix[i].eMode = toSAEMode[channel[i]->state];

		// Default to release mode settings
		mix[i].eRIdx = 31;
		mix[i].eRate = rateTab[mix[i].eRIdx];
		mix[i].eDec  = 0;
		mix[i].eAdj  = A_KOF;
		mix[i].eDest = D_MIN;
		mix[i].eVal  = channel[i]->envx << E_SHIFT;
		InitReg(chs[i].o + APU_ADSR1, APU.DSP[chs[i].o + APU_ADSR1]);

		mix[i].mOut = (int32_t) (int8_t) APU.DSP[chs[i].o + APU_OUTX] << 8;
		mix[i].mDec = 0;
	}
	// Setup global paramaters
	InitReg(APU_MVOL_LEFT, APU.DSP[APU_MVOL_LEFT]);
	InitReg(APU_MVOL_RIGHT, APU.DSP[APU_MVOL_RIGHT]);
	InitReg(APU_EVOL_LEFT, APU.DSP[APU_EVOL_LEFT]);
	InitReg(APU_EVOL_RIGHT, APU.DSP[APU_EVOL_RIGHT]);

	// Don't "APU_SOFT_RESET"
	uint8_t flg = APU.DSP[APU_FLG];
	RFlg((APU_FLG & 0x70) >> 4, flg & ~APU_SOFT_RESET);
	APU.DSP[APU_FLG] = flg;

	InitReg(APU_ESA, APU.DSP[APU_ESA]);
	InitReg(APU_EFB, APU.DSP[APU_EFB]);
	InitReg(APU_EDL, APU.DSP[APU_EDL]);

	for (i = 0; i < 8; i++)
		InitReg(chs[i].o + APU_C0, APU.DSP[chs[i].o + APU_C0]);
}

void RestoreSPCFile()
{
	int i;

	for (i = 0; i < 8; i++)
	{
		mix[i].eVal = APU.DSP[chs[i].o + APU_ENVX] << E_SHIFT;
		// mix[i].mOut = (int32_t)(int8_t)APU.DSP[chs[i].o + APU_OUTX] << 8;
	}

	// Setup global paramaters
	InitReg(APU_MVOL_LEFT, APU.DSP[APU_MVOL_LEFT]);
	InitReg(APU_MVOL_RIGHT, APU.DSP[APU_MVOL_RIGHT]);
	InitReg(APU_EVOL_LEFT, APU.DSP[APU_EVOL_LEFT]);
	InitReg(APU_EVOL_RIGHT, APU.DSP[APU_EVOL_RIGHT]);

	// Don't "APU_SOFT_RESET"
	uint8_t flg = APU.DSP[APU_FLG];
	RFlg((APU_FLG & 0x70) >> 4, flg & ~APU_SOFT_RESET);
	APU.DSP[APU_FLG] = flg;

	InitReg(APU_ESA, APU.DSP[APU_ESA]);
	InitReg(APU_EFB, APU.DSP[APU_EFB]);
	InitReg(APU_EDL, APU.DSP[APU_EDL]);

	for (i = 0; i < 8; i++)
		InitReg(chs[i].o + APU_C0, APU.DSP[chs[i].o + APU_C0]);

	// Start Voices
	InitReg(APU_KON, APU.DSP[APU_KON]);
}

// DSP Pre-Amplification Level
void SetAPUDSPAmp(int32_t amp)
{
	volAdj = amp;

	// Update global volumes
	InitReg(APU_MVOL_LEFT, APU.DSP[APU_MVOL_LEFT]);
	InitReg(APU_MVOL_RIGHT, APU.DSP[APU_MVOL_RIGHT]);
	InitReg(APU_EVOL_LEFT, APU.DSP[APU_EVOL_LEFT]);
	InitReg(APU_EVOL_RIGHT, APU.DSP[APU_EVOL_RIGHT]);
}

static inline void ChgSus(int i)
{
	mix[i].eRIdx = APU.DSP[chs[i].o + APU_ADSR2] & 0x1f;
	if (rateTab[mix[i].eRIdx] == 0 || mix[i].eVal <= D_MIN)
	{
		mix[i].eMode = E_IDLE | E_SUST;
		mix[i].eDec  = 0;
	}
	else
		mix[i].eMode = E_SUST;
	mix[i].eRate = rateTab[mix[i].eRIdx];
	mix[i].eAdj  = A_EXP;
	mix[i].eDest = D_MIN;
}

static inline void ChgDec(int i)
{
	uint8_t sl    = APU.DSP[chs[i].o + APU_ADSR2] >> 5;
	int32_t eDest = (int32_t) (sl + 1) * D_EXP;
	if (sl == 7 || mix[i].eVal <= eDest)
	{
		ChgSus(i);
		return;
	}
	mix[i].eRIdx = ((APU.DSP[chs[i].o + APU_ADSR1] & 0x70) >> 3) + 0x10;
	mix[i].eRate = rateTab[mix[i].eRIdx];
	mix[i].eAdj  = A_EXP;
	mix[i].eDest = eDest;
	mix[i].eMode = E_DECAY;
}

static inline void ChgAtt(int i)
{
	uint8_t ar = APU.DSP[chs[i].o + APU_ADSR1] & 0x0f;

	if (mix[i].eVal >= D_ATTACK)
	{
		ChgDec(i);
		return;
	}
	mix[i].eRIdx = (ar << 1) + 1;
	mix[i].eRate = rateTab[mix[i].eRIdx];
	mix[i].eAdj  = ar == 0x0f ? A_NOATT : A_LIN;
	mix[i].eDest = D_ATTACK;
	mix[i].eMode = E_ATT;
}

static inline void ChgADSR(int i)
{
	switch (mix[i].eMode)
	{
	case E_ATT:
		ChgAtt(i);
		break;

	case E_DECAY:
		ChgDec(i);
		break;

	case E_SUST:
	case (E_IDLE | E_SUST):
		if (mix[i].eVal > D_MIN)
			ChgSus(i);
		break;
	}
}

static inline void ChgGain(int i)
{
	// Is gain direct?
	if (!(APU.DSP[chs[i].o + APU_GAIN] & 0x80))
	{
		mix[i].eMode = E_DIRECT;
		mix[i].eRIdx = 0;
		mix[i].eRate = rateTab[mix[i].eRIdx];
		mix[i].eAdj  = A_EXP;
		mix[i].eVal = mix[i].eDest = (int32_t) (APU.DSP[chs[i].o + APU_GAIN] & 0x7f) * A_GAIN;
		return;
	}

	switch (APU.DSP[chs[i].o + APU_GAIN] & 0x60)
	{
	case 0x00:
		// GainDec
		mix[i].eRIdx = APU.DSP[chs[i].o + APU_GAIN] & 0x1f;
		if (rateTab[mix[i].eRIdx] == 0 || mix[i].eVal <= D_MIN)
		{
			mix[i].eMode = E_IDLE | E_DEC;
			mix[i].eDec  = 0;
		}
		else
			mix[i].eMode = E_DEC;
		mix[i].eRate = rateTab[mix[i].eRIdx];
		mix[i].eAdj  = A_LIN;
		mix[i].eDest = D_MIN;
		break;

	case 0x20:
		// GainExp
		mix[i].eRIdx = APU.DSP[chs[i].o + APU_GAIN] & 0x1f;
		if (rateTab[mix[i].eRIdx] == 0 || mix[i].eVal <= D_MIN)
		{
			mix[i].eMode = E_IDLE | E_EXP;
			mix[i].eDec  = 0;
		}
		else
			mix[i].eMode = E_EXP;
		mix[i].eRate = rateTab[mix[i].eRIdx];
		mix[i].eAdj  = A_EXP;
		mix[i].eDest = D_MIN;
		break;

	case 0x40:
		// GainInc
		mix[i].eRIdx = APU.DSP[chs[i].o + APU_GAIN] & 0x1f;
		if (rateTab[mix[i].eRIdx] == 0 || mix[i].eVal >= D_ATTACK)
		{
			mix[i].eMode = E_IDLE | E_INC;
			mix[i].eDec  = 0;
		}
		else
			mix[i].eMode = E_INC;
		mix[i].eRate = rateTab[mix[i].eRIdx];
		mix[i].eAdj  = A_LIN;
		mix[i].eDest = D_ATTACK;
		break;

	case 0x60:
		// GainBent
		mix[i].eRIdx = APU.DSP[chs[i].o + APU_GAIN] & 0x1f;
		if (rateTab[mix[i].eRIdx] == 0 || mix[i].eVal >= D_ATTACK)
		{
			mix[i].eMode = E_IDLE | E_BENT;
			mix[i].eDec  = 0;
		}
		else
			mix[i].eMode = E_BENT;
		mix[i].eRate = rateTab[mix[i].eRIdx];
		if (mix[i].eVal < D_BENT)
		{
			mix[i].eAdj  = A_LIN;
			mix[i].eDest = D_BENT;
		}
		else
		{
			mix[i].eAdj  = A_BENT;
			mix[i].eDest = D_ATTACK;
		}
		break;
	}
}

// Start Envelope
//  Called when a voice is keyed on to set up the internal data to begin
//  envelope modification based on the values in ADSR/Gain.
static inline void StartEnv(int i)
{
	if ((mix[i].mFlg & (MFLG_OFF | MFLG_END)) || (mix[i].eMode & E_IDLE))
		mix[i].eDec = 0;

	if (APU.DSP[chs[i].o + APU_ADSR1] & 0x80)
		ChgAtt(i);
	else
		ChgGain(i);
}

static inline void UpdateEnv(int i)
{
	// Is the adjustment exponential? (mode 1, 9, or D)
	// E_EXP, E_SUST, E_DECAY
	if (mix[i].eMode & E_TYPE)
	{
		if (mix[i].eVal > mix[i].eDest)
		{
			// mix[i].eVal = (mix[i].eVal * 255) / 256;
			mix[i].eVal--;
			mix[i].eVal -= mix[i].eVal >> 8;
			if (mix[i].eVal > mix[i].eDest)
				return;
			if (mix[i].eVal < mix[i].eDest)
				mix[i].eVal = mix[i].eDest;
		}
	}
	// Linear increase (mode 2, 6, or A)
	// E_INC, E_BENT, E_ATT
	else if (mix[i].eMode & E_DIR)
	{
		if (mix[i].eVal < mix[i].eDest)
		{
			mix[i].eVal += mix[i].eAdj;
			if (mix[i].eVal < mix[i].eDest)
				return;
			if (mix[i].eVal > mix[i].eDest)
				mix[i].eVal = mix[i].eDest;
		}
	}
	// Linear decrease (mode 0 or 8)
	// E_DEC, E_REL
	else
	{
		if (mix[i].eVal > mix[i].eDest)
		{
			if (mix[i].eVal >= mix[i].eAdj)
				mix[i].eVal -= mix[i].eAdj;
			else
				mix[i].eVal = mix[i].eDest;
			if (mix[i].eVal > mix[i].eDest)
				return;
		}
		if (mix[i].eMode == E_REL)
		{ // Is voice in release mode?
			mix[i].mFlg |= MFLG_OFF;
			mix[i].mFlg &= ~MFLG_KOFF;
		}
	}

	// Is envelope in ADSR mode?
	// E_REL, E_SUST, E_ATT, E_DECAY
	if (mix[i].eMode & E_ADSR)
	{
		// Change adjustment mode
		switch (mix[i].eMode)
		{
		case E_ATT:
			if (mix[i].eVal >= mix[i].eDest)
				ChgDec(i);
			return;

		case E_DECAY:
			if (mix[i].eVal <= mix[i].eDest)
				ChgSus(i);
			return;

		case E_SUST:
			break;

		case E_REL:
			break;
		}
	}
	// Is gain in bent line mode? No, it's constant
	else if (mix[i].eMode & E_DEST)
	{
		if (mix[i].eDest == D_BENT)
		{
			mix[i].eAdj  = A_BENT;
			mix[i].eDest = D_ATTACK;
			return;
		}
	}
	mix[i].eMode |= E_IDLE;
	mix[i].eVal = mix[i].eDest; // clip eVal
	mix[i].eDec = 0;
}

static inline void CalcEnv(int i)
{
	if (!(mix[i].eMode & E_IDLE))
	{
		uint32_t e = (mix[i].eDec += mix[i].eRate) >> FIXED_POINT_SHIFT;
		mix[i].eDec &= FIXED_POINT_REMAINDER;
		for (; e; e--)
		{
			UpdateEnv(i);
			if (mix[i].eMode & E_IDLE)
				break;
		}
	}
}

static inline void ChgSilence(int ch)
{
	mix[ch].eMode = E_DIRECT;
	mix[ch].eRIdx = 0;
	mix[ch].eRate = rateTab[mix[ch].eRIdx];
	mix[ch].eAdj  = A_EXP;
	mix[ch].eVal = mix[ch].eDest = D_MIN;
	mix[ch].mFlg |= MFLG_OFF;
	mix[ch].mFlg &= (MFLG_MUTE | MFLG_OFF);
}

static inline void ChgRelease(int ch)
{
	mix[ch].eRIdx = 0x1f; // 1->0 8ms
	mix[ch].eRate = rateTab[mix[ch].eRIdx];
	mix[ch].eAdj  = A_KOF;
	mix[ch].eDest = D_MIN;
	mix[ch].eMode = E_REL;
	mix[ch].mFlg |= MFLG_KOFF; // Flag voice as keying off
}

static inline void ProcessSrc(int i)
{
	// Waveform Resizing
	int8_t sc = (int8_t) ((mix[i].mDec += mix[i].mRate) >> FIXED_POINT_SHIFT);
	mix[i].mDec &= FIXED_POINT_REMAINDER;
	int8_t sIdx = mix[i].sIdx + sc;

	if (sIdx < 0)
	{
		mix[i].sIdx = sIdx;
		return;
	}

	sIdx &= 0x1f;

	bool8 firstblk = false;
	if (mix[i].sIdx < 0)
		firstblk = true;

	// It needs next 16 samples?
	if (firstblk || ((mix[i].sIdx ^ sIdx) & 0x10))
	{
		mix[i].sIdx = sIdx;
		UpdateSrc(i, firstblk);
	}
	else
		mix[i].sIdx = sIdx;
}

// DSP Data Port
void SetAPUDSP(uint8_t address, uint8_t data)
{
	// Writes to 80-FFh have no effect (reads are mirrored from lower mem)
	if (address & 0x80)
		return;

	switch (address)
	{
	case APU_KON:
	case APU_KOFF:
		InitReg(address, data);
		break;

	case APU_FLG:
		RFlg((address & 0x70) >> 4, data);
		break;

	case APU_ENDX:
		REndX((address & 0x70) >> 4, data);
		break;

	default:
		if (data != APU.DSP[address])
			InitReg(address, data);
		break;
	}
}

/***********************************************************************
  DSP Register Handlers
***********************************************************************/

// Channel volume
static void RVolL(int i, uint8_t val)
{
	mix[i].mChnL = (int32_t) (int8_t) val;
}

static void RVolLM(int i, uint8_t val)
{
	mix[i].mChnL = (int32_t) ABS((int8_t) val);
}

static void RVolR(int i, uint8_t val)
{
	mix[i].mChnR = (int32_t) (int8_t) val;
}

static void RVolRM(int i, uint8_t val)
{
	mix[i].mChnR = (int32_t) ABS((int8_t) val);
}

// Pitch
static void RPitch(int i, uint8_t)
{
	mix[i].mOrgP    = DSP_GET_PITCH(i);
	uint64_t r        = (uint64_t) mix[i].mOrgP * pitchAdj;
	mix[i].mOrgRate = (uint32_t) ((r >> FIXED_POINT_SHIFT) + ((r & FIXED_POINT_REMAINDER) ? 1 : 0));
}

static void RSrcn(int, uint8_t)
{
	/* Do nothing */
}

// Envelope
static void RADSR1(int i, uint8_t val)
{
	// MFLG_OFF was checked in InitReg()
	if (mix[i].mFlg & MFLG_KOFF)
		return;

	if (APU.DSP[chs[i].o + APU_ADSR1] & 0x80)
		ChgADSR(i);
	else
		ChgGain(i);
}

static void RADSR2(int i, uint8_t val)
{
	// MFLG_OFF was checked in InitReg()
	if ((mix[i].mFlg & MFLG_KOFF) || !(APU.DSP[chs[i].o + APU_ADSR1] & 0x80))
		return;
	ChgADSR(i);
}

static void RGain(int i, uint8_t)
{
	// MFLG_OFF was checked in InitReg()
	if ((mix[i].mFlg & MFLG_KOFF) || (APU.DSP[chs[i].o + APU_ADSR1] & 0x80))
		return;
	ChgGain(i);
}

// Main volumes
static void RMVolL(int, uint8_t val)
{
	if (Settings.DisableMasterVolume)
		val = 127;
	volMainL = ((int32_t) (int8_t) val * volAdj) >> FIXED_POINT_SHIFT;
}

static void RMVolLM(int, uint8_t val)
{
	if (Settings.DisableMasterVolume)
		val = 127;
	// Multiply by 1/2 sqrt 2 to help average
	volMainL = (int32_t) (((int64_t) ABS((int8_t) val) * 46341 * volAdj) >> (FIXED_POINT_SHIFT + 16));
}

static void RMVolR(int, uint8_t val)
{
	if (Settings.DisableMasterVolume)
		val = 127;
	volMainR = ((int32_t) (int8_t) val * volAdj) >> FIXED_POINT_SHIFT;
}

static void RMVolRM(int, uint8_t val)
{
	if (Settings.DisableMasterVolume)
		val = 127;
	// Multiply by 1/2 sqrt 2 to help average
	volMainR = (int32_t) (((int64_t) ABS((int8_t) val) * 46341 * volAdj) >> (FIXED_POINT_SHIFT + 16));
}

static void REVolL(int, uint8_t val)
{
	volEchoL = ((int32_t) (int8_t) val * volAdj) >> FIXED_POINT_SHIFT;
}

static void REVolLM(int, uint8_t val)
{
	// Multiply by 1/2 sqrt 2 to help average
	volEchoL = (int32_t) (((int64_t) ABS((int8_t) val) * 46341 * volAdj) >> (FIXED_POINT_SHIFT + 16));
}

static void REVolR(int, uint8_t val)
{
	volEchoR = ((int32_t) (int8_t) val * volAdj) >> FIXED_POINT_SHIFT;
}

static void REVolRM(int, uint8_t val)
{
	// Multiply by 1/2 sqrt 2 to help average
	volEchoR = (int32_t) (((int64_t) ABS((int8_t) val) * 46341 * volAdj) >> (FIXED_POINT_SHIFT + 16));
}

// Echo settings
static void REFB(int, uint8_t val)
{
	echoFB = (int32_t) (int8_t) val;
}

static void REFBM(int, uint8_t val)
{
	echoFB = (int32_t) (int8_t) val;
}

static void REDl(int, uint8_t val)
{
	val &= 0x0f;
	if (val == 0)
		echoDel = 2;
	else
		echoDel = ((uint32_t) (val << 4) * 32) << 1;
}

static void RFCI(int i, uint8_t val)
{
	FilterTaps[i] = (int8_t) val;
}

// Key On/Off
static void RKOn(int idx, uint8_t val)
{
	voiceKon = val;
}

static void RKOf(int, uint8_t val)
{
	voiceKoff = val;
}

static void RDir(int, uint8_t)
{
}

static void RPMOn(int, uint8_t)
{
}

static void RNOn(int, uint8_t)
{
}

static void RFlg(int, uint8_t al)
{
	// Disable echo
	disEcho          = (disEcho & ~APU_ECHO_DISABLED) | (al & APU_ECHO_DISABLED);
	APU.DSP[APU_FLG] = al;
	SetNoiseHertz();
}

static void RESA(int, uint8_t val)
{
	echoStart = (val * 64) << 1;
}

static void REndX(int, uint8_t)
{
	APU.DSP[APU_ENDX] = 0;
}

// Null register
static void RNull(int, uint8_t)
{
	/* Do nothing */
}

// Noise Generator
//  Generates white noise samples (into noise)
static inline void NoiseGen()
{
	noise_ctr += noise_rate;

	if (noise_ctr >= 0x7800)
	{
		noise_ctr -= 0x7800;
		int feedback = (noise << 13) ^ (noise << 14);
		noise        = (feedback & 0x4000) ^ (noise >> 1);
	}
}

// Pitch Modulation
//
// Changes the pitch based on the output of the previous voice:
//
//  P' = (P * (OUTX + 32768)) >> 15
//
// Pitch modulation in the SNES uses the full 16-bit sample value, not the 8-bit value in OUTX as
// previously believed.
static inline void PitchMod(int i)
{
	int32_t t = ((mix[i - 1].mOut + 32768) * mix[i].mOrgP) >> 15;

	if (t > 0x3FFF)
		t = 0x3FFF;
	else if (t < 0)
		t = 0;

	uint64_t r     = (uint64_t) t * pitchAdj;
	mix[i].mRate = (uint32_t) ((r >> FIXED_POINT_SHIFT) + ((r & FIXED_POINT_REMAINDER) ? 1 : 0));
}

static inline int32_t GetCurSample(int ch)
{
	if (mix[ch].sIdx < 0)
		return 0;

	// Gaussian Interpolation
	int mDec = (mix[ch].mDec >> 8) << 2;
	int32_t cursample = (int32_t) (int16_t) ((((int32_t) mix[ch].sBuf[(mix[ch].sIdx - 3) & 0x1f] * gaussTab[mDec + 0]) >> 16)	//d0
					+ (((int32_t) mix[ch].sBuf[(mix[ch].sIdx - 2) & 0x1f] * gaussTab[mDec + 1]) >> 16)	//d1
					+ (((int32_t) mix[ch].sBuf[(mix[ch].sIdx - 1) & 0x1f] * gaussTab[mDec + 2]) >> 16)	//d2
					+ (((int32_t) mix[ch].sBuf[mix[ch].sIdx] * gaussTab[mDec + 3]) >> 16));	//d3
	cursample += cursample;
	return cursample;
}

static inline int32_t ProcessSample(int ch)
{
	// Pitch Modulation
	if (APU.DSP[APU_PMON] & ~APU.DSP[APU_NON] & ~chs[0].m & chs[ch].m)
		PitchMod(ch);
	else
		mix[ch].mRate = mix[ch].mOrgRate;

	// Waveform Resizing
	ProcessSrc(ch);

	int32_t eVal = mix[ch].eVal;

	if (eVal > D_ATTACK)
		eVal = D_ATTACK;
	else if (eVal < D_MIN)
		eVal = D_MIN;

	int32_t cursample;

	if (!(APU.DSP[APU_NON] & chs[ch].m))
		mix[ch].mOut = cursample = ((GetCurSample(ch) * eVal) >> (E_SHIFT + 7)) & ~1;
	else
		mix[ch].mOut = cursample = (((int) ((int16_t) (noise << 1)) * eVal) >> (E_SHIFT + 7)) & ~1;

	return cursample;
}

/* Finite Impulse Response Echo Filter - Filters the echo using an eight tap FIR filter:
 *         7
 *        ---
 *    x = \   c  * s
 *        /    n    n
 *        ---
 *        n=0
 *
 *    x = output sample
 *    c = filter coefficient (-.7)
 *    s = unfiltered sample
 *    n = 0 is the oldest sample and 7 is the most recent
 *
 * FIR filters are based on the sample rate. This was fine in the SNES, because the sample rate was
 * always 32kHz, but in the case of an emulator the sample rate can change. So measures have to be
 * taken to ensure the filter will have the same effect, regardless of the output sample rate.
 * To overcome this problem, I figured each tap of the filter is applied every 31250ns. So the
 * solution is to calculate when 31250ns have gone by, and use the sample at that point. Of course
 * this method really only works if the output rate is a multiple of 32k. In order to get accurate
 * results, some sort of interpolation method needs to be introduced. I went the cheap route and used
 * linear interpolation. */
static inline void FIRFilter(int32_t* l, int32_t* r)
{
	int32_t tmpl = 0;
	int32_t tmpr = 0;
	uint8_t fi   = firCur; /* Reset decimal overflow, so filtering is consistant */

	for (int i = 0; i < 8; i++)
	{
		tmpl += (Loop[fi + 0] * FilterTaps[i]) >> 6;
		tmpr += (Loop[fi + 1] * FilterTaps[i]) >> 6;
		fi = (fi - 2) & (FIRBUF - 2);
	}

	*l = tmpl;
	*r = tmpr;
}

static inline void ECHOFilter(int32_t* l, int32_t* r, int32_t ll, int32_t rr)
{
	Loop[firCur + 0] = (int16_t) DSP_GET_WORD((echoStart + echoCur + 0) << 1) >> 1;
	Loop[firCur + 1] = (int16_t) DSP_GET_WORD((echoStart + echoCur + 1) << 1) >> 1;
	FIRFilter(l, r); /* Filter echo */
	firCur = (firCur + 2) & (FIRBUF - 2);

	if (!(APU.DSP[APU_FLG] & APU_ECHO_DISABLED)) /* Add feedback */
	{
		DSP_SET_WORD((echoStart + echoCur + 0) << 1, sclamp16(ll + ((*l * echoFB) >> 7)) & ~1);
		DSP_SET_WORD((echoStart + echoCur + 1) << 1, sclamp16(rr + ((*r * echoFB) >> 7)) & ~1);
	}

	echoCur = (echoCur + 2) % echoDel;
}

void ClearSamples()
{
	resampler_clear(&resampler);
}

void SetBufferSize(int ms)
{
	resampler_resize(&resampler, 65 * ms * 2);
}

//**************************************************************************************************
// Emulate DSP
//
// Emulates the DSP of the SNES
//
void EmuAPUDSP(uint8_t* pBuf, int32_t num)
{
	static int16_t s[SYNCBUF * 2];

	if (resampler_avail(&resampler) >= (num << 1) + lag)
	{
		resampler_read(&resampler, s, (num << 1));

		if (lag != 0)
			lag = 0;
	}
	else
	{
		memset(s, 0, num * sizeof(int16_t) * 2);

		if (lag == 0)
			lag = (num << 1) - resampler_avail(&resampler);
	}

	for (int cnt = 0; cnt < num; cnt++, pBuf += (dspSize * dspChn))
	{
		int16_t l, r;

		// Render sound buffer
		switch (dspChn)
		{
		case 1: // mono
			switch (dspSize)
			{
			case 1: // 8bit
				l = (int16_t) (((((int32_t) s[(cnt << 1) + 0] + s[(cnt << 1) + 1]) * 181) >> 16) + 128);

				if (l < 0)
					l = 0;
				else if (l > 255)
					l = 255;

				pBuf[0] = (uint8_t) l;
				break;

			case 2: // 16bit
				l                  = (int16_t) ((((int32_t) s[(cnt << 1) + 0] + s[(cnt << 1) + 1]) * 181) >> 8);
				((int16_t*) pBuf)[0] = l;
				break;
			}
			break;

		case 2: // stereo
			switch (dspSize)
			{
			case 1:                                                     // 8bit
				l = (int16_t) (((int32_t) s[(cnt << 1) + 0] + 32768) >> 8); // Unsign sample
				r = (int16_t) (((int32_t) s[(cnt << 1) + 1] + 32768) >> 8); // Unsign sample

				if (l < 0)
					l = 0;
				else if (l > 255)
					l = 255;

				if (r < 0)
					r = 0;
				else if (r > 255)
					r = 255;

				pBuf[0] = (uint8_t) l;
				pBuf[1] = (uint8_t) r;
				break;

			case 2: // 16bit
				((int16_t*) pBuf)[0] = s[(cnt << 1) + 0];
				((int16_t*) pBuf)[1] = s[(cnt << 1) + 1];
				break;
			}
			break;
		}
	}
}

void smpdsp_run()
{
	if ((dsp_counter++ & 1) == 0)
	{
		for (int ch = 0; ch < 8; ch++)
		{
			if (APU.DSP[APU_FLG] & APU_SOFT_RESET)
			{
				if (!(mix[ch].mFlg & MFLG_OFF))
					ChgSilence(ch);
			}
			if (voiceKoff & chs[ch].m)
			{
				if (!(mix[ch].mFlg & (MFLG_OFF | MFLG_KOFF)))
				{
					ChgRelease(ch);
				}
			}
			if (voiceKon & chs[ch].m)
			{
				// Set channel volume
				(*dspRegs[chs[ch].o + APU_VOL_LEFT])(ch, APU.DSP[chs[ch].o + APU_VOL_LEFT]);
				(*dspRegs[chs[ch].o + APU_VOL_RIGHT])(ch, APU.DSP[chs[ch].o + APU_VOL_RIGHT]);

				// Set pitch
				RPitch(ch, APU.DSP[chs[ch].o + APU_P_LOW]);

				StartEnv(ch);

				// Start waveform decompression
				mix[ch].mFlg &= ~(MFLG_KOFF | MFLG_OFF); // Reset flags
				StartSrc(ch);
			}
		}
		APU.DSP[APU_ENDX] &= ~voiceKon;
		voiceKon = 0;
	}

	// Generate Noise
	NoiseGen();

	// Erase current samples
	int32_t MixSampleL = 0, MixSampleR = 0;
	int32_t EchoSampleL = 0, EchoSampleR = 0;

	for (int ch = 0; ch < 8; ch++)
	{
		int32_t cursample = ProcessSample(ch);

		// Is the current voice active?
		if (!(mix[ch].mFlg & MFLG_OFF))
		{
			// Mixing
			if (cursample != 0 && !(mix[ch].mFlg & MFLG_MUTE))
			{
				MixSampleL += (cursample * mix[ch].mChnL) >> 7; // Add to master samples
				MixSampleR += (cursample * mix[ch].mChnR) >> 7;
				if (APU.DSP[APU_EON] & chs[ch].m) // Is echo on?
				{
					EchoSampleL += (cursample * mix[ch].mChnL) >> 7;
					EchoSampleR += (cursample * mix[ch].mChnR) >> 7;
				}
			}

			// Envelope Calculation
			CalcEnv(ch);

		} // if(!(mix[i].mFlg & MFLG_OFF))
		else
			mix[ch].mOut = 0;

		int32_t eVal = mix[ch].eVal >> E_SHIFT;

		if (eVal > 0x7f)
			eVal = 0x7f;
		else if (eVal < 0)
			eVal = 0;

		APU.DSP[chs[ch].o + APU_ENVX] = eVal;
		APU.DSP[chs[ch].o + APU_OUTX] = mix[ch].mOut >> 8;
	} // for(i = 0; i < 8; i++)

	int32_t l, r;
	ECHOFilter(&l, &r, EchoSampleL, EchoSampleR);

	if (!(APU.DSP[APU_FLG] & APU_MUTE)) // Is the DSP not muted?
	{
		// Multiply samples by main volume
		MixSampleL = (MixSampleL * volMainL) >> 7;
		MixSampleR = (MixSampleR * volMainR) >> 7;

		if (!(disEcho & DSP_NOECHO))
		{
			MixSampleL += (l * volEchoL) >> 7;
			MixSampleR += (r * volEchoR) >> 7;
		}
	}
	else
	{ // if(APU.DSP[APU_FLG] & APU_MUTE)
		MixSampleL = 0;
		MixSampleR = 0;
	}

	WriteSamples(MixSampleL, MixSampleR);
}

void WriteSamples0(int32_t l, int32_t r)
{
	int16_t s[2];
	s[0] = sclamp16(l);
	s[1] = sclamp16(r);
	resampler_push(&resampler, s, 2);
}

// Decompress Sound Source
//
// Decompresses a 9-byte bit-rate reduced block into 16 16-bit samples
//
// In:
//   blk_hdr     = Block header
//   xsample_blk = Sample Block
//   output_buf  = Output buffer
//   smp_1       = Last sample of previous block
//   smp_2       = Next to last sample
//
// Out:
//   xsample_blk = Next Block
//   smp_1       = Last sample
//   smp_2       = Next to last sample
static inline int UnpckSrcFilter(int f, int p1, int p2)
{
	switch (f)
	{
	case 1:
		// Method1 - [Delta]+[Smp-1](15/16)
		return ((p1 >> 1) + ((-p1) >> 5));
	case 2:
		// Method2 - [Delta]+[Smp-1](61/32)-[Smp-2](15/16)
		return (p1 - (p2 >> 1) + (p2 >> 5) + ((p1 * -3) >> 6));
	case 3:
		// Method3 - [Delta]+[Smp-1](115/64)-[Smp-2](13/16)
		return (p1 - (p2 >> 1) + ((p1 * -13) >> 7) + (((p2 >> 1) * 3) >> 4));
	}
	// Method0 - [Smp]
	return 0;
}

static void UnpckSrc(uint8_t blk_hdr, uint16_t* xsample_blk, int16_t* output_buf, int32_t* smp_1, int32_t* smp_2)
{
	uint8_t* sample_blk = DSP_GET_SRC_P(*xsample_blk) + 1; /* skip header */
	int32_t tmp1 = *smp_1;
	int32_t tmp2 = *smp_2;
	const int* BRR_row = &brrTab[(blk_hdr & 0xf0)];
	int f = (blk_hdr & 0x0c) >> 2;
	*xsample_blk += 9;

	for (int i = 0; i < 8; i++)
	{
		tmp2          = BRR_row[sample_blk[0] >> 4] + UnpckSrcFilter(f, tmp1, tmp2);
		tmp2          = (int16_t) (sclamp16(tmp2) << 1);
		output_buf[0] = tmp2;
		tmp1          = BRR_row[sample_blk[0] & 0x0f] + UnpckSrcFilter(f, tmp2, tmp1);
		tmp1          = (int16_t) (sclamp16(tmp1) << 1);
		output_buf[1] = tmp1;
		sample_blk++;
		output_buf += 2;
	}

	*smp_1 = tmp1;
	*smp_2 = tmp2;
}
