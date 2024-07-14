#include "new/sdsp.h"

sdsp_state_t sdsp_state;

static const uint8_t sdsp_initial_regs[] =
{0x45, 0x8B, 0x5A, 0x9A, 0xE4, 0x82, 0x1B, 0x78, 0x00, 0x00, 0xAA, 0x96, 0x89, 0x0E, 0xE0, 0x80,
 0x2A, 0x49, 0x3D, 0xBA, 0x14, 0xA0, 0xAC, 0xC5, 0x00, 0x00, 0x51, 0xBB, 0x9C, 0x4E, 0x7B, 0xFF,
 0xF4, 0xFD, 0x57, 0x32, 0x37, 0xD9, 0x42, 0x22, 0x00, 0x00, 0x5B, 0x3C, 0x9F, 0x1B, 0x87, 0x9A,
 0x6F, 0x27, 0xAF, 0x7B, 0xE5, 0x68, 0x0A, 0xD9, 0x00, 0x00, 0x9A, 0xC5, 0x9C, 0x4E, 0x7B, 0xFF,
 0xEA, 0x21, 0x78, 0x4F, 0xDD, 0xED, 0x24, 0x14, 0x00, 0x00, 0x77, 0xB1, 0xD1, 0x36, 0xC1, 0x67,
 0x52, 0x57, 0x46, 0x3D, 0x59, 0xF4, 0x87, 0xA4, 0x00, 0x00, 0x7E, 0x44, 0x9C, 0x4E, 0x7B, 0xFF,
 0x75, 0xF5, 0x06, 0x97, 0x10, 0xC3, 0x24, 0xBB, 0x00, 0x00, 0x7B, 0x7A, 0xE0, 0x60, 0x12, 0x0F,
 0xF7, 0x74, 0x1C, 0xE5, 0x39, 0x3D, 0x73, 0xC1, 0x00, 0x00, 0x7A, 0xB3, 0xFF, 0x4E, 0x7B, 0xFF};

static const int16_t sdsp_sinc[] =
{ 39,  -315,   666, 15642,   666,  -315,    39,   -38,
  38,  -302,   613, 15642,   718,  -328,    41,   -38,
  36,  -288,   561, 15641,   772,  -342,    42,   -38,
  35,  -275,   510, 15639,   826,  -355,    44,   -38,
  33,  -263,   459, 15636,   880,  -369,    46,   -38,
  32,  -250,   408, 15632,   935,  -383,    47,   -38,
  31,  -237,   358, 15628,   990,  -396,    49,   -38,
  29,  -224,   309, 15622,  1046,  -410,    51,   -38,
  28,  -212,   259, 15616,  1103,  -425,    53,   -38,
  27,  -200,   211, 15609,  1159,  -439,    54,   -38,
  25,  -188,   163, 15601,  1216,  -453,    56,   -38,
  24,  -175,   115, 15593,  1274,  -467,    58,   -38,
  23,  -164,    68, 15583,  1332,  -482,    60,   -38,
  22,  -152,    22, 15573,  1391,  -496,    62,   -37,
  21,  -140,   -24, 15562,  1450,  -511,    64,   -37,
  19,  -128,   -70, 15550,  1509,  -526,    66,   -37,
  18,  -117,  -115, 15538,  1569,  -540,    68,   -37,
  17,  -106,  -159, 15524,  1629,  -555,    70,   -37,
  16,   -94,  -203, 15510,  1690,  -570,    72,   -36,
  15,   -83,  -247, 15495,  1751,  -585,    74,   -36,
  14,   -72,  -289, 15479,  1813,  -600,    76,   -36,
  13,   -62,  -332, 15462,  1875,  -616,    79,   -36,
  12,   -51,  -374, 15445,  1937,  -631,    81,   -35,
  11,   -40,  -415, 15426,  2000,  -646,    83,   -35,
  11,   -30,  -456, 15407,  2063,  -662,    85,   -35,
  10,   -20,  -496, 15387,  2127,  -677,    88,   -34,
   9,    -9,  -536, 15366,  2191,  -693,    90,   -34,
   8,     1,  -576, 15345,  2256,  -708,    92,   -34,
   7,    10,  -614, 15323,  2321,  -724,    95,   -33,
   7,    20,  -653, 15300,  2386,  -740,    97,   -33,
   6,    30,  -690, 15276,  2451,  -755,    99,   -33,
   5,    39,  -728, 15251,  2517,  -771,   102,   -32,
   5,    49,  -764, 15226,  2584,  -787,   104,   -32,
   4,    58,  -801, 15200,  2651,  -803,   107,   -32,
   3,    67,  -836, 15173,  2718,  -819,   109,   -31,
   3,    76,  -871, 15145,  2785,  -835,   112,   -31,
   2,    85,  -906, 15117,  2853,  -851,   115,   -30,
   2,    93,  -940, 15087,  2921,  -867,   117,   -30,
   1,   102,  -974, 15057,  2990,  -883,   120,   -29,
   1,   110, -1007, 15027,  3059,  -899,   122,   -29,
   0,   118, -1039, 14995,  3128,  -915,   125,   -29,
   0,   127, -1071, 14963,  3198,  -931,   128,   -28,
  -1,   135, -1103, 14930,  3268,  -948,   131,   -28,
  -1,   142, -1134, 14896,  3338,  -964,   133,   -27,
  -1,   150, -1164, 14862,  3409,  -980,   136,   -27,
  -2,   158, -1194, 14827,  3480,  -996,   139,   -26,
  -2,   165, -1224, 14791,  3551, -1013,   142,   -26,
  -3,   172, -1253, 14754,  3622, -1029,   144,   -25,
  -3,   179, -1281, 14717,  3694, -1045,   147,   -25,
  -3,   187, -1309, 14679,  3766, -1062,   150,   -24,
  -3,   193, -1337, 14640,  3839, -1078,   153,   -24,
  -4,   200, -1363, 14601,  3912, -1094,   156,   -23,
  -4,   207, -1390, 14561,  3985, -1110,   159,   -23,
  -4,   213, -1416, 14520,  4058, -1127,   162,   -22,
  -4,   220, -1441, 14479,  4131, -1143,   165,   -22,
  -4,   226, -1466, 14437,  4205, -1159,   168,   -22,
  -5,   232, -1490, 14394,  4279, -1175,   171,   -21,
  -5,   238, -1514, 14350,  4354, -1192,   174,   -21,
  -5,   244, -1537, 14306,  4428, -1208,   177,   -20,
  -5,   249, -1560, 14261,  4503, -1224,   180,   -20,
  -5,   255, -1583, 14216,  4578, -1240,   183,   -19,
  -5,   260, -1604, 14169,  4653, -1256,   186,   -19,
  -5,   265, -1626, 14123,  4729, -1272,   189,   -18,
  -5,   271, -1647, 14075,  4805, -1288,   192,   -18,
  -5,   276, -1667, 14027,  4881, -1304,   195,   -17,
  -6,   280, -1687, 13978,  4957, -1320,   198,   -17,
  -6,   285, -1706, 13929,  5033, -1336,   201,   -16,
  -6,   290, -1725, 13879,  5110, -1352,   204,   -16,
  -6,   294, -1744, 13829,  5186, -1368,   207,   -15,
  -6,   299, -1762, 13777,  5263, -1383,   210,   -15,
  -6,   303, -1779, 13726,  5340, -1399,   213,   -14,
  -6,   307, -1796, 13673,  5418, -1414,   216,   -14,
  -6,   311, -1813, 13620,  5495, -1430,   219,   -13,
  -5,   315, -1829, 13567,  5573, -1445,   222,   -13,
  -5,   319, -1844, 13512,  5651, -1461,   225,   -13,
  -5,   322, -1859, 13458,  5728, -1476,   229,   -12,
  -5,   326, -1874, 13402,  5806, -1491,   232,   -12,
  -5,   329, -1888, 13347,  5885, -1506,   235,   -11,
  -5,   332, -1902, 13290,  5963, -1521,   238,   -11,
  -5,   335, -1915, 13233,  6041, -1536,   241,   -10,
  -5,   338, -1928, 13176,  6120, -1551,   244,   -10,
  -5,   341, -1940, 13118,  6199, -1566,   247,   -10,
  -5,   344, -1952, 13059,  6277, -1580,   250,    -9,
  -5,   347, -1964, 13000,  6356, -1595,   253,    -9,
  -5,   349, -1975, 12940,  6435, -1609,   256,    -8,
  -4,   352, -1986, 12880,  6514, -1623,   259,    -8,
  -4,   354, -1996, 12819,  6594, -1637,   262,    -8,
  -4,   356, -2005, 12758,  6673, -1651,   265,    -7,
  -4,   358, -2015, 12696,  6752, -1665,   268,    -7,
  -4,   360, -2024, 12634,  6831, -1679,   271,    -7,
  -4,   362, -2032, 12572,  6911, -1693,   274,    -6,
  -4,   364, -2040, 12509,  6990, -1706,   277,    -6,
  -4,   366, -2048, 12445,  7070, -1719,   280,    -6,
  -3,   367, -2055, 12381,  7149, -1732,   283,    -5,
  -3,   369, -2062, 12316,  7229, -1745,   286,    -5,
  -3,   370, -2068, 12251,  7308, -1758,   289,    -5,
  -3,   371, -2074, 12186,  7388, -1771,   291,    -4,
  -3,   372, -2079, 12120,  7467, -1784,   294,    -4,
  -3,   373, -2084, 12054,  7547, -1796,   297,    -4,
  -3,   374, -2089, 11987,  7626, -1808,   300,    -4,
  -2,   375, -2094, 11920,  7706, -1820,   303,    -3,
  -2,   376, -2098, 11852,  7785, -1832,   305,    -3,
  -2,   376, -2101, 11785,  7865, -1844,   308,    -3,
  -2,   377, -2104, 11716,  7944, -1855,   311,    -3,
  -2,   377, -2107, 11647,  8024, -1866,   313,    -2,
  -2,   378, -2110, 11578,  8103, -1877,   316,    -2,
  -2,   378, -2112, 11509,  8182, -1888,   318,    -2,
  -1,   378, -2113, 11439,  8262, -1899,   321,    -2,
  -1,   378, -2115, 11369,  8341, -1909,   323,    -2,
  -1,   378, -2116, 11298,  8420, -1920,   326,    -2,
  -1,   378, -2116, 11227,  8499, -1930,   328,    -1,
  -1,   378, -2116, 11156,  8578, -1940,   331,    -1,
  -1,   378, -2116, 11084,  8656, -1949,   333,    -1,
  -1,   377, -2116, 11012,  8735, -1959,   335,    -1,
  -1,   377, -2115, 10940,  8814, -1968,   337,    -1,
  -1,   377, -2114, 10867,  8892, -1977,   340,    -1,
  -1,   376, -2112, 10795,  8971, -1985,   342,    -1,
   0,   375, -2111, 10721,  9049, -1994,   344,    -1,
   0,   375, -2108, 10648,  9127, -2002,   346,     0,
   0,   374, -2106, 10574,  9205, -2010,   348,     0,
   0,   373, -2103, 10500,  9283, -2018,   350,     0,
   0,   372, -2100, 10426,  9360, -2025,   352,     0,
   0,   371, -2097, 10351,  9438, -2032,   354,     0,
   0,   370, -2093, 10276,  9515, -2039,   355,     0,
   0,   369, -2089, 10201,  9592, -2046,   357,     0,
   0,   367, -2084, 10126,  9669, -2052,   359,     0,
   0,   366, -2080, 10050,  9745, -2058,   360,     0,
   0,   365, -2075,  9974,  9822, -2064,   362,     0,
   0,   363, -2070,  9898,  9898, -2070,   363,     0,
   0,   362, -2064,  9822,  9974, -2075,   365,     0,
   0,   360, -2058,  9745, 10050, -2080,   366,     0,
   0,   359, -2052,  9669, 10126, -2084,   367,     0,
   0,   357, -2046,  9592, 10201, -2089,   369,     0,
   0,   355, -2039,  9515, 10276, -2093,   370,     0,
   0,   354, -2032,  9438, 10351, -2097,   371,     0,
   0,   352, -2025,  9360, 10426, -2100,   372,     0,
   0,   350, -2018,  9283, 10500, -2103,   373,     0,
   0,   348, -2010,  9205, 10574, -2106,   374,     0,
   0,   346, -2002,  9127, 10648, -2108,   375,     0,
  -1,   344, -1994,  9049, 10721, -2111,   375,     0,
  -1,   342, -1985,  8971, 10795, -2112,   376,    -1,
  -1,   340, -1977,  8892, 10867, -2114,   377,    -1,
  -1,   337, -1968,  8814, 10940, -2115,   377,    -1,
  -1,   335, -1959,  8735, 11012, -2116,   377,    -1,
  -1,   333, -1949,  8656, 11084, -2116,   378,    -1,
  -1,   331, -1940,  8578, 11156, -2116,   378,    -1,
  -1,   328, -1930,  8499, 11227, -2116,   378,    -1,
  -2,   326, -1920,  8420, 11298, -2116,   378,    -1,
  -2,   323, -1909,  8341, 11369, -2115,   378,    -1,
  -2,   321, -1899,  8262, 11439, -2113,   378,    -1,
  -2,   318, -1888,  8182, 11509, -2112,   378,    -2,
  -2,   316, -1877,  8103, 11578, -2110,   378,    -2,
  -2,   313, -1866,  8024, 11647, -2107,   377,    -2,
  -3,   311, -1855,  7944, 11716, -2104,   377,    -2,
  -3,   308, -1844,  7865, 11785, -2101,   376,    -2,
  -3,   305, -1832,  7785, 11852, -2098,   376,    -2,
  -3,   303, -1820,  7706, 11920, -2094,   375,    -2,
  -4,   300, -1808,  7626, 11987, -2089,   374,    -3,
  -4,   297, -1796,  7547, 12054, -2084,   373,    -3,
  -4,   294, -1784,  7467, 12120, -2079,   372,    -3,
  -4,   291, -1771,  7388, 12186, -2074,   371,    -3,
  -5,   289, -1758,  7308, 12251, -2068,   370,    -3,
  -5,   286, -1745,  7229, 12316, -2062,   369,    -3,
  -5,   283, -1732,  7149, 12381, -2055,   367,    -3,
  -6,   280, -1719,  7070, 12445, -2048,   366,    -4,
  -6,   277, -1706,  6990, 12509, -2040,   364,    -4,
  -6,   274, -1693,  6911, 12572, -2032,   362,    -4,
  -7,   271, -1679,  6831, 12634, -2024,   360,    -4,
  -7,   268, -1665,  6752, 12696, -2015,   358,    -4,
  -7,   265, -1651,  6673, 12758, -2005,   356,    -4,
  -8,   262, -1637,  6594, 12819, -1996,   354,    -4,
  -8,   259, -1623,  6514, 12880, -1986,   352,    -4,
  -8,   256, -1609,  6435, 12940, -1975,   349,    -5,
  -9,   253, -1595,  6356, 13000, -1964,   347,    -5,
  -9,   250, -1580,  6277, 13059, -1952,   344,    -5,
 -10,   247, -1566,  6199, 13118, -1940,   341,    -5,
 -10,   244, -1551,  6120, 13176, -1928,   338,    -5,
 -10,   241, -1536,  6041, 13233, -1915,   335,    -5,
 -11,   238, -1521,  5963, 13290, -1902,   332,    -5,
 -11,   235, -1506,  5885, 13347, -1888,   329,    -5,
 -12,   232, -1491,  5806, 13402, -1874,   326,    -5,
 -12,   229, -1476,  5728, 13458, -1859,   322,    -5,
 -13,   225, -1461,  5651, 13512, -1844,   319,    -5,
 -13,   222, -1445,  5573, 13567, -1829,   315,    -5,
 -13,   219, -1430,  5495, 13620, -1813,   311,    -6,
 -14,   216, -1414,  5418, 13673, -1796,   307,    -6,
 -14,   213, -1399,  5340, 13726, -1779,   303,    -6,
 -15,   210, -1383,  5263, 13777, -1762,   299,    -6,
 -15,   207, -1368,  5186, 13829, -1744,   294,    -6,
 -16,   204, -1352,  5110, 13879, -1725,   290,    -6,
 -16,   201, -1336,  5033, 13929, -1706,   285,    -6,
 -17,   198, -1320,  4957, 13978, -1687,   280,    -6,
 -17,   195, -1304,  4881, 14027, -1667,   276,    -5,
 -18,   192, -1288,  4805, 14075, -1647,   271,    -5,
 -18,   189, -1272,  4729, 14123, -1626,   265,    -5,
 -19,   186, -1256,  4653, 14169, -1604,   260,    -5,
 -19,   183, -1240,  4578, 14216, -1583,   255,    -5,
 -20,   180, -1224,  4503, 14261, -1560,   249,    -5,
 -20,   177, -1208,  4428, 14306, -1537,   244,    -5,
 -21,   174, -1192,  4354, 14350, -1514,   238,    -5,
 -21,   171, -1175,  4279, 14394, -1490,   232,    -5,
 -22,   168, -1159,  4205, 14437, -1466,   226,    -4,
 -22,   165, -1143,  4131, 14479, -1441,   220,    -4,
 -22,   162, -1127,  4058, 14520, -1416,   213,    -4,
 -23,   159, -1110,  3985, 14561, -1390,   207,    -4,
 -23,   156, -1094,  3912, 14601, -1363,   200,    -4,
 -24,   153, -1078,  3839, 14640, -1337,   193,    -3,
 -24,   150, -1062,  3766, 14679, -1309,   187,    -3,
 -25,   147, -1045,  3694, 14717, -1281,   179,    -3,
 -25,   144, -1029,  3622, 14754, -1253,   172,    -3,
 -26,   142, -1013,  3551, 14791, -1224,   165,    -2,
 -26,   139,  -996,  3480, 14827, -1194,   158,    -2,
 -27,   136,  -980,  3409, 14862, -1164,   150,    -1,
 -27,   133,  -964,  3338, 14896, -1134,   142,    -1,
 -28,   131,  -948,  3268, 14930, -1103,   135,    -1,
 -28,   128,  -931,  3198, 14963, -1071,   127,     0,
 -29,   125,  -915,  3128, 14995, -1039,   118,     0,
 -29,   122,  -899,  3059, 15027, -1007,   110,     1,
 -29,   120,  -883,  2990, 15057,  -974,   102,     1,
 -30,   117,  -867,  2921, 15087,  -940,    93,     2,
 -30,   115,  -851,  2853, 15117,  -906,    85,     2,
 -31,   112,  -835,  2785, 15145,  -871,    76,     3,
 -31,   109,  -819,  2718, 15173,  -836,    67,     3,
 -32,   107,  -803,  2651, 15200,  -801,    58,     4,
 -32,   104,  -787,  2584, 15226,  -764,    49,     5,
 -32,   102,  -771,  2517, 15251,  -728,    39,     5,
 -33,    99,  -755,  2451, 15276,  -690,    30,     6,
 -33,    97,  -740,  2386, 15300,  -653,    20,     7,
 -33,    95,  -724,  2321, 15323,  -614,    10,     7,
 -34,    92,  -708,  2256, 15345,  -576,     1,     8,
 -34,    90,  -693,  2191, 15366,  -536,    -9,     9,
 -34,    88,  -677,  2127, 15387,  -496,   -20,    10,
 -35,    85,  -662,  2063, 15407,  -456,   -30,    11,
 -35,    83,  -646,  2000, 15426,  -415,   -40,    11,
 -35,    81,  -631,  1937, 15445,  -374,   -51,    12,
 -36,    79,  -616,  1875, 15462,  -332,   -62,    13,
 -36,    76,  -600,  1813, 15479,  -289,   -72,    14,
 -36,    74,  -585,  1751, 15495,  -247,   -83,    15,
 -36,    72,  -570,  1690, 15510,  -203,   -94,    16,
 -37,    70,  -555,  1629, 15524,  -159,  -106,    17,
 -37,    68,  -540,  1569, 15538,  -115,  -117,    18,
 -37,    66,  -526,  1509, 15550,   -70,  -128,    19,
 -37,    64,  -511,  1450, 15562,   -24,  -140,    21,
 -37,    62,  -496,  1391, 15573,    22,  -152,    22,
 -38,    60,  -482,  1332, 15583,    68,  -164,    23,
 -38,    58,  -467,  1274, 15593,   115,  -175,    24,
 -38,    56,  -453,  1216, 15601,   163,  -188,    25,
 -38,    54,  -439,  1159, 15609,   211,  -200,    27,
 -38,    53,  -425,  1103, 15616,   259,  -212,    28,
 -38,    51,  -410,  1046, 15622,   309,  -224,    29,
 -38,    49,  -396,   990, 15628,   358,  -237,    31,
 -38,    47,  -383,   935, 15632,   408,  -250,    32,
 -38,    46,  -369,   880, 15636,   459,  -263,    33,
 -38,    44,  -355,   826, 15639,   510,  -275,    35,
 -38,    42,  -342,   772, 15641,   561,  -288,    36,
 -38,    41,  -328,   718, 15642,   613,  -302,    38};

static const uint16_t sdsp_counter_rates[] =
{SDSP_COUNTER_RANGE + 1, 2048, 1536, 1280, 1024, 768, 640, 512,
                    384,  320,  256,  192,  160, 128,  96,  80,
                     64,   48,   40,   32,   24,  20,  16,  12,
                     10,    8,    6,    5,    4,   3,   2,   1};

static const uint16_t sdsp_counter_offsets[] =
{1,   0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 536, 0, 1040,
 0,   0};

static inline void sdsp_write_samples(int16_t l, int16_t r)
{
	sample_t* out = sdsp_state.out;
	out[0] = l;
	out[1] = r;
	out += 2;

	if (out >= sdsp_state.out_end)
	{
		out = sdsp_state.extra;
		sdsp_state.out_end = sdsp_state.extra + EXTRA_BUFFER_SIZE;
	}

	sdsp_state.out = out;
}

void sdsp_set_output(sample_t* out, uint16_t size)
{
	if (!out)
	{
		out  = sdsp_state.extra;
		size = EXTRA_BUFFER_SIZE;
	}

	sdsp_state.out_begin = out;
	sdsp_state.out       = out;
	sdsp_state.out_end   = out + size;
}

/* Volume registers and efb are signed! Easy to forget int8_t cast.
 * Prefixes are to avoid accidental use of locals with same names. */

static inline int16_t sdsp_interpolate(const sdsp_voice_t* v)
{
	int32_t out, offset;
	const int16_t* in;
	const int16_t* filt;

	if (!v->env)
		return 0;

	in = &v->buf[(v->interp_pos >> 12) + v->buf_pos];
	offset = (v->interp_pos & 0xFF0) >> 1;
	filt = sdsp_sinc + offset;
	out  = filt[0] * in[0];
	out += filt[1] * in[1];
	out += filt[2] * in[2];
	out += filt[3] * in[3];
	out += filt[4] * in[4];
	out += filt[5] * in[5];
	out += filt[6] * in[6];
	out += filt[7] * in[7];
	out >>= 14;
	return Clamp16s(out);
}

/* Counters */

static inline void sdsp_run_counters(void)
{
	if (--sdsp_state.counter < 0)
		sdsp_state.counter = SDSP_COUNTER_RANGE - 1;
}

static inline uint16_t sdsp_read_counter(uint8_t rate)
{
	return (sdsp_state.counter + sdsp_counter_offsets[rate]) % sdsp_counter_rates[rate];
}

/* Envelope */

static inline void sdsp_run_envelope(sdsp_voice_t* v)
{
	uint8_t rate;
	uint8_t env_data;
	int16_t env = v->env;

	if (v->env_mode == SDSP_ENV_RELEASE) /* 60% */
	{
		env -= 0x8;

		if (env < 0)
			env = 0;

		v->env = env;
		return;
	}

	env_data = v->regs[SDSP_V_ADSR1];

	if (sdsp_state.t_adsr0 & 0x80) /* 99% ADSR */
	{
		if (v->env_mode >= SDSP_ENV_DECAY) /* 99% */
		{
			env--;
			env -= env >> 8;
			rate = env_data & 0x1F;

			if (v->env_mode == SDSP_ENV_DECAY) /* 1% */
				rate = ((sdsp_state.t_adsr0 >> 3) & 0x0E) + 0x10;
		}
		else /* SDSP_ENV_ATTACK */
		{
			rate = (sdsp_state.t_adsr0 & 0x0F) * 2 + 1;
			env += (rate < 31) ? 0x20 : 0x400;
		}
	}
	else /* GAIN */
	{
		uint8_t mode;
		env_data = v->regs[SDSP_V_GAIN];
		mode = env_data >> 5;

		if (mode < 4) /* direct */
		{
			env = env_data * 0x10;
			rate = 31;
		}
		else
		{
			rate = env_data & 0x1F;

			if (mode == 4) /* 4: linear decrease */
			{
				env -= 0x20;
			}
			else if (mode < 6) /* 5: exponential decrease */
			{
				env--;
				env -= env >> 8;
			}
			else /* 6,7: linear increase */
			{
				env += 0x20;

				if (mode > 6 && (uint16_t) v->hidden_env >= 0x600) /* 7: two-slope linear increase */
					env += 0x8 - 0x20;
			}
		}
	}

	if ((env >> 8) == (env_data >> 5) && v->env_mode == SDSP_ENV_DECAY) /* Sustain level */
		v->env_mode = SDSP_ENV_SUSTAIN;

	v->hidden_env = env;

	if ((uint16_t) env > 0x7FF) /* unsigned cast because linear decrease going negative also triggers this */
	{
		env = (env < 0 ? 0 : 0x7FF);

		if (v->env_mode == SDSP_ENV_ATTACK)
			v->env_mode = SDSP_ENV_DECAY;
	}

	if (!sdsp_read_counter(rate))
		v->env = env; /* nothing else is controlled by the counter */
}

/* BRR Decoding */

static inline void sdsp_decode_brr(sdsp_voice_t* v)
{
	const int32_t header = sdsp_state.t_brr_header;
	int32_t nybbles = (sdsp_state.t_brr_byte << 8) + sdsp_state.ram[(v->brr_addr + v->brr_offset + 1) & 0xFFFF]; /* Arrange the four input nybbles in 0xABCD order for easy decoding */
	int16_t* pos = &v->buf[v->buf_pos];
	int16_t* end;
	v->buf_pos += 4;

	if (v->buf_pos >= SDSP_BRR_BUF_SIZE) /* Write to next four samples in circular buffer */
		v->buf_pos = 0;

	for (end = pos + 4; pos < end; pos++, nybbles = ShiftLeft32s(nybbles, 4)) /* Decode four samples */
	{
		const int32_t shift = header >> 4;
		const int32_t filter = header & 0x0C;
		const int16_t p1 = pos[SDSP_BRR_BUF_SIZE - 1];
		const int16_t p2 = pos[SDSP_BRR_BUF_SIZE - 2] >> 1;
		int32_t s = ShiftRight32s(SignExtend16s(nybbles), 12); /* Extract nybble and sign-extend */
		s = ShiftRight32s(ShiftLeft32s(s, shift), 1); /* Shift sample based on header */

		if (shift >= 0xD) /* handle invalid range */
			s = ShiftLeft32s(ShiftRight32s(s, 25), 11); /* same as: s = (s < 0 ? -0x800 : 0) */

		if (filter >= 8) /* Apply IIR filter (8 is the most commonly used) */
		{
			s += p1;
			s -= p2;

			if (filter == 8) /* s += p1 * 0.953125 - p2 * 0.46875 */
			{
				s +=  p2 >> 4;
				s += (p1 * -3) >> 6;
			}
			else /* s += p1 * 0.8984375 - p2 * 0.40625 */
			{
				s += (p1 * -13) >> 7;
				s += (p2 *  3)  >> 4;
			}
		}
		else if (filter) /* s += p1 * 0.46875 */
		{
			s +=   p1  >> 1;
			s += (-p1) >> 5;
		}

		pos[SDSP_BRR_BUF_SIZE] = pos[0] = ShiftLeft16s(Clamp16s(s), 1); /* Adjust and write sample; second copy simplifies wrap-around */
	}
}

/* Misc */

static inline void sdsp_misc_27(void)
{
	sdsp_state.t_pmon = sdsp_state.regs[SDSP_R_PMON] & 0xFE; /* voice 0 doesn't support PMON */
}

static inline void sdsp_misc_28(void)
{
	sdsp_state.t_non = sdsp_state.regs[SDSP_R_NON];
	sdsp_state.t_eon = sdsp_state.regs[SDSP_R_EON];
	sdsp_state.t_dir = sdsp_state.regs[SDSP_R_DIR];
}

static inline void sdsp_misc_29(void)
{
	sdsp_state.every_other_sample = !sdsp_state.every_other_sample;

	if (sdsp_state.every_other_sample)
		sdsp_state.new_kon &= ~sdsp_state.kon; /* clears KON 63 clocks after it was last read */
}

static inline void sdsp_misc_30(void)
{
	if (sdsp_state.every_other_sample)
	{
		sdsp_state.kon = sdsp_state.new_kon;
		sdsp_state.t_koff = sdsp_state.regs[SDSP_R_KOFF];
	}

	sdsp_run_counters();

	if (!sdsp_read_counter(sdsp_state.regs[SDSP_R_FLG] & 0x1F)) /* Noise */
	{
		int32_t feedback = (sdsp_state.noise << 13) ^ (sdsp_state.noise << 14);
		sdsp_state.noise = (feedback & 0x4000) ^ (sdsp_state.noise >> 1);
	}
}

/* Voices */

static inline void sdsp_voice_v1(const sdsp_voice_t* v)
{
	sdsp_state.t_dir_addr = (sdsp_state.t_dir << 8) + (sdsp_state.t_srcn << 2);
	sdsp_state.t_srcn = v->regs[SDSP_V_SRCN];
}

static inline void sdsp_voice_v2(const sdsp_voice_t* v)
{
	const uint8_t* entry = sdsp_state.ram + sdsp_state.t_dir_addr; /* Read sample pointer (ignored if not needed) */

	if (!v->kon_delay)
		entry += 2;

	sdsp_state.t_brr_next_addr = Read16u(entry);
	sdsp_state.t_adsr0 = v->regs[SDSP_V_ADSR0];
	sdsp_state.t_pitch = v->regs[SDSP_V_PITCHL]; /* Read pitch, spread over two clocks */
}

static inline void sdsp_voice_v3a(const sdsp_voice_t* v)
{
	sdsp_state.t_pitch += (v->regs[SDSP_V_PITCHH] & 0x3F) << 8;
}

static inline void sdsp_voice_v3b(const sdsp_voice_t* v) /* Read BRR header and byte */
{
	sdsp_state.t_brr_byte = sdsp_state.ram[(v->brr_addr + v->brr_offset) & 0xFFFF];
	sdsp_state.t_brr_header = sdsp_state.ram[v->brr_addr]; /* brr_addr doesn't need masking */
}

static void sdsp_voice_v3c(sdsp_voice_t* v)
{
	int16_t output;

	if (sdsp_state.t_pmon & v->vbit) /* Pitch modulation using previous voice's output */
		sdsp_state.t_pitch += ((sdsp_state.t_output >> 5) * sdsp_state.t_pitch) >> 10;

	if (v->kon_delay)
	{
		if (v->kon_delay == 5) /* Get ready to start BRR decoding on next sample */
		{
			v->brr_addr = sdsp_state.t_brr_next_addr;
			v->brr_offset = 1;
			v->buf_pos = 0;
			sdsp_state.t_brr_header = 0; /* header is ignored on this sample */
		}

		v->env = 0; /* Envelope is never run during KON */
		v->hidden_env = 0;
		v->interp_pos = 0;

		if (--v->kon_delay & 3) /* Disable BRR decoding until last three samples */
			v->interp_pos = 0x4000;

		sdsp_state.t_pitch = 0; /* Pitch is never added during KON */
	}

	if (sdsp_state.t_non & v->vbit) /* Noise */
		output = (int16_t) (sdsp_state.noise << 1);
	else
		output = sdsp_interpolate(v); /* Gaussian interpolation */

	sdsp_state.t_output = (output * v->env) >> 11; /* Apply envelope */
	v->t_envx_out = (uint8_t) (v->env >> 4);

	if (sdsp_state.regs[SDSP_R_FLG] & 0x80 || (sdsp_state.t_brr_header & 3) == 1) /* Immediate silence due to end of sample or soft sdsp_reset */
	{
		v->env_mode = SDSP_ENV_RELEASE;
		v->env = 0;
	}

	if (sdsp_state.every_other_sample)
	{
		if (sdsp_state.t_koff & v->vbit) /* KOFF */
			v->env_mode = SDSP_ENV_RELEASE;

		if (sdsp_state.kon & v->vbit) /* KON */
		{
			v->kon_delay = 5;
			v->env_mode = SDSP_ENV_ATTACK;
		}
	}

	if (!v->kon_delay) /* Run envelope for next sample */
		sdsp_run_envelope(v);
}

static inline void sdsp_voice_output(const sdsp_voice_t* const v, uint8_t ch)
{
	int32_t amp = (sdsp_state.t_output * (int8_t) v->regs[SDSP_V_VOLL + ch]) >> 7; /* Apply left/right volume */
	sdsp_state.t_main_out[ch] = Clamp16s(sdsp_state.t_main_out[ch] + amp); /* Add to output total */

	if (sdsp_state.t_eon & v->vbit) /* Optionally add to echo total */
		sdsp_state.t_echo_out[ch] = Clamp16s(sdsp_state.t_echo_out[ch] + amp);
}

static void sdsp_voice_v4(sdsp_voice_t* v)
{
	sdsp_state.t_looped = 0;

	if (v->interp_pos >= 0x4000) /* Decode BRR */
	{
		sdsp_decode_brr(v);
		v->brr_offset += 2;

		if (v->brr_offset >= SDSP_BRR_BLOCK_SIZE) /* Start decoding next BRR block */
		{
			v->brr_addr = (v->brr_addr + SDSP_BRR_BLOCK_SIZE) & 0xFFFF;

			if (sdsp_state.t_brr_header & 1)
			{
				v->brr_addr = sdsp_state.t_brr_next_addr;
				sdsp_state.t_looped = v->vbit;
			}

			v->brr_offset = 1;
		}
	}

	v->interp_pos = (v->interp_pos & 0x3FFF) + sdsp_state.t_pitch; /* Apply pitch */

	if (v->interp_pos > 0x7FFF) /* Keep from getting too far ahead (when using pitch modulation) */
		v->interp_pos = 0x7FFF;

	sdsp_voice_output(v, 0); /* Output left */
}

static inline void sdsp_voice_v5(const sdsp_voice_t* v)
{
	uint8_t endx_buf;
	sdsp_voice_output(v, 1); /* Output right */
	endx_buf = sdsp_state.regs[SDSP_R_ENDX] | sdsp_state.t_looped; /* ENDX, OUTX, and ENVX won't update if you wrote to them 1-2 clocks earlier */

	if (v->kon_delay == 5) /* Clear bit in ENDX if KON just began */
		endx_buf &= ~v->vbit;

	sdsp_state.endx_buf = endx_buf;
}

static inline void sdsp_voice_v6(void)
{
	sdsp_state.outx_buf = (uint8_t) (sdsp_state.t_output >> 8);
}

static inline void sdsp_voice_v7(const sdsp_voice_t* v)
{
	sdsp_state.regs[SDSP_R_ENDX] = sdsp_state.endx_buf; /* Update ENDX */
	sdsp_state.envx_buf = v->t_envx_out;
}

static inline void sdsp_voice_v8(const sdsp_voice_t* v)
{
	v->regs[SDSP_V_OUTX] = sdsp_state.outx_buf; /* Update OUTX */
}

static inline void sdsp_voice_v9(const sdsp_voice_t* v)
{
	v->regs[SDSP_V_ENVX] = sdsp_state.envx_buf; /* Update ENVX */
}

static inline void sdsp_voice_v3(sdsp_voice_t* v) /* Most voices do all these in one clock, so make a handy composite */
{
	sdsp_voice_v3a(v);
	sdsp_voice_v3b(v);
	sdsp_voice_v3c(v);
}

/* Common combinations of voice steps on different voices. This greatly reduces
 * code size and allows everything to be inlined in these functions. */
static void sdsp_voice_v7_v4_v1(sdsp_voice_t* v)
{
	sdsp_voice_v7(v);
	sdsp_voice_v1(v + 3);
	sdsp_voice_v4(v + 1);
}

static void sdsp_voice_v8_v5_v2(const sdsp_voice_t* v)
{
	sdsp_voice_v8(v);
	sdsp_voice_v5(v + 1);
	sdsp_voice_v2(v + 2);
}

static void sdsp_voice_v9_v6_v3(sdsp_voice_t* v)
{
	sdsp_voice_v9(v);
	sdsp_voice_v6();
	sdsp_voice_v3(v + 2);
}

/* Echo */

static inline uint8_t* sdsp_echo_ptr(uint8_t ch) /* Current echo buffer pointer for left/right channel */
{
	return sdsp_state.echo_ram + sdsp_state.t_echo_ptr + (ch << 1);
}

static inline int16_t sdsp_calc_fir(uint8_t i, uint8_t ch) /* Calculate FIR point for left/right channel */
{
	return (sdsp_state.echo_hist_pos[i + 1][ch] * (int8_t) sdsp_state.regs[SDSP_R_FIR + i * 0x10]) >> 6;
}

static inline void sdsp_echo_read(uint8_t ch)
{
	int16_t s = Read16s(sdsp_echo_ptr(ch));
	sdsp_state.echo_hist_pos[0][ch] = sdsp_state.echo_hist_pos[8][ch] = s >> 1; /* second copy simplifies wrap-around handling */
}

static inline void sdsp_echo_22(void)
{
	int16_t l, r;

	if (++sdsp_state.echo_hist_pos >= sdsp_state.echo_hist + SDSP_ECHO_HIST_SIZE) /* History */
		sdsp_state.echo_hist_pos = sdsp_state.echo_hist;

	sdsp_state.t_echo_ptr = ((sdsp_state.t_esa << 8) + sdsp_state.echo_offset) & 0xFFFF;
	sdsp_echo_read(0);

	/* FIR (using l and r temporaries below helps compiler optimize) */
	l = sdsp_calc_fir(0, 0);
	r = sdsp_calc_fir(0, 1);
	sdsp_state.t_echo_in[0] = l;
	sdsp_state.t_echo_in[1] = r;
}

static inline void sdsp_echo_23(void)
{
	int32_t l = sdsp_calc_fir(1, 0) + sdsp_calc_fir(2, 0);
	int32_t r = sdsp_calc_fir(1, 1) + sdsp_calc_fir(2, 1);
	sdsp_state.t_echo_in[0] += l;
	sdsp_state.t_echo_in[1] += r;
	sdsp_echo_read(1);
}

static inline void sdsp_echo_24(void)
{
	int32_t l = sdsp_calc_fir(3, 0) + sdsp_calc_fir(4, 0) + sdsp_calc_fir(5, 0);
	int32_t r = sdsp_calc_fir(3, 1) + sdsp_calc_fir(4, 1) + sdsp_calc_fir(5, 1);
	sdsp_state.t_echo_in[0] += l;
	sdsp_state.t_echo_in[1] += r;
}

static inline void sdsp_echo_25(void)
{
	int32_t l = (int16_t) (sdsp_state.t_echo_in[0] + sdsp_calc_fir(6, 0));
	int32_t r = (int16_t) (sdsp_state.t_echo_in[1] + sdsp_calc_fir(6, 1));
	l += (int16_t) sdsp_calc_fir(7, 0);
	r += (int16_t) sdsp_calc_fir(7, 1);
	sdsp_state.t_echo_in[0] = Clamp16s(l);
	sdsp_state.t_echo_in[1] = Clamp16s(r);
}

static inline int16_t sdsp_echo_output(uint8_t ch)
{
	return Clamp16s(((sdsp_state.t_main_out[ch] * (int8_t) sdsp_state.regs[SDSP_R_MVOLL + ch * 0x10]) >> 7) +
	      (int16_t) ((sdsp_state.t_echo_in[ch]  * (int8_t) sdsp_state.regs[SDSP_R_EVOLL + ch * 0x10]) >> 7));
}

static inline void sdsp_echo_26(void)
{
	int32_t l, r;
	sdsp_state.t_main_out[0] = sdsp_echo_output(0); /* Left output volumes (save sample for next clock so we can output both together) */

	/* Echo feedback */
	l = sdsp_state.t_echo_out[0] + (int16_t) ((sdsp_state.t_echo_in[0] * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 7);
	r = sdsp_state.t_echo_out[1] + (int16_t) ((sdsp_state.t_echo_in[1] * (int8_t) sdsp_state.regs[SDSP_R_EFB]) >> 7);
	sdsp_state.t_echo_out[0] = Clamp16s(l);
	sdsp_state.t_echo_out[1] = Clamp16s(r);
}

static inline void sdsp_echo_27(void)
{
	int16_t l, r; /* Output */

	/* TODO: global muting isn't this simple (turns DAC on and off
	 * or something, causing small ~37-sample pulse when first muted) */
	if (sdsp_state.regs[SDSP_R_FLG] & 0x40)
	{
		l = 0;
		r = 0;
	}
	else
	{
		l = sdsp_state.t_main_out[0];
		r = sdsp_echo_output(1);
	}

	sdsp_state.t_main_out[0] = 0;
	sdsp_state.t_main_out[1] = 0;
	sdsp_write_samples(l, r); /* Output sample to DAC */
}

static inline void sdsp_echo_28(void)
{
	sdsp_state.t_echo_enabled = sdsp_state.regs[SDSP_R_FLG];
}

static inline void sdsp_echo_write(uint8_t ch)
{
	if (!(sdsp_state.t_echo_enabled & 0x20))
		Write16u(sdsp_echo_ptr(ch), sdsp_state.t_echo_out[ch]);

	sdsp_state.t_echo_out[ch] = 0;
}

static inline void sdsp_echo_29(void)
{
	sdsp_state.t_esa = sdsp_state.regs[SDSP_R_ESA];

	if (!sdsp_state.echo_offset)
		sdsp_state.echo_length = (sdsp_state.regs[SDSP_R_EDL] & 0x0F) * 0x800;

	sdsp_state.echo_offset += 4;

	if (sdsp_state.echo_offset >= sdsp_state.echo_length)
		sdsp_state.echo_offset = 0;

	sdsp_echo_write(0); /* Write left echo */
	sdsp_state.t_echo_enabled = sdsp_state.regs[SDSP_R_FLG];
}

static inline void sdsp_echo_30(void)
{
	sdsp_echo_write(1); /* Write right echo */
}

/* Timing */

void sdsp_run(int16_t clock_count)
{
	uint8_t phase = sdsp_state.phase;
	sdsp_state.phase = (phase + clock_count) & 31;

	while (clock_count > 0)
	{
		switch (phase)
		{
			case 0:
				sdsp_voice_v5(sdsp_state.voices);
				sdsp_voice_v2(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 1:
				sdsp_voice_v6();
				sdsp_voice_v3(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 2:
				sdsp_voice_v7_v4_v1(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 3:
				sdsp_voice_v8_v5_v2(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 4:
				sdsp_voice_v9_v6_v3(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 5:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 6:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 7:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 1);

				if (!--clock_count)
					break;

				fallthrough;
			case 8:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough;
			case 9:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough;
			case 10:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 2);

				if (!--clock_count)
					break;

				fallthrough;
			case 11:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough;
			case 12:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough;
			case 13:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 3);

				if (!--clock_count)
					break;

				fallthrough;
			case 14:
				sdsp_voice_v7_v4_v1(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough;
			case 15:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough;
			case 16:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 4);

				if (!--clock_count)
					break;

				fallthrough;
			case 17:
				sdsp_voice_v1(sdsp_state.voices);
				sdsp_voice_v7(sdsp_state.voices + 5);
				sdsp_voice_v4(sdsp_state.voices + 6);

				if (!--clock_count)
					break;

				fallthrough;
			case 18:
				sdsp_voice_v8_v5_v2(sdsp_state.voices + 5);

				if (!--clock_count)
					break;

				fallthrough;
			case 19:
				sdsp_voice_v9_v6_v3(sdsp_state.voices + 5);

				if (!--clock_count)
					break;

				fallthrough;
			case 20:
				sdsp_voice_v1(sdsp_state.voices + 1);
				sdsp_voice_v7(sdsp_state.voices + 6);
				sdsp_voice_v4(sdsp_state.voices + 7);

				if (!--clock_count)
					break;

				fallthrough;
			case 21:
				sdsp_voice_v8(sdsp_state.voices + 6);
				sdsp_voice_v5(sdsp_state.voices + 7);
				sdsp_voice_v2(sdsp_state.voices);

				if (!--clock_count)
					break;

				fallthrough;
			case 22:
				sdsp_voice_v3a(sdsp_state.voices);
				sdsp_voice_v9(sdsp_state.voices + 6);
				sdsp_voice_v6();
				sdsp_echo_22();

				if (!--clock_count)
					break;

				fallthrough;
			case 23:
				sdsp_voice_v7(sdsp_state.voices + 7);
				sdsp_echo_23();

				if (!--clock_count)
					break;

				fallthrough;
			case 24:
				sdsp_voice_v8(sdsp_state.voices + 7);
				sdsp_echo_24();

				if (!--clock_count)
					break;

				fallthrough;
			case 25:
				sdsp_voice_v3b(sdsp_state.voices);
				sdsp_voice_v9(sdsp_state.voices + 7);
				sdsp_echo_25();

				if (!--clock_count)
					break;

				fallthrough;
			case 26:
				sdsp_echo_26();

				if (!--clock_count)
					break;

				fallthrough;
			case 27:
				sdsp_misc_27();
				sdsp_echo_27();

				if (!--clock_count)
					break;

				fallthrough;
			case 28:
				sdsp_misc_28();
				sdsp_echo_28();

				if (!--clock_count)
					break;

				fallthrough;
			case 29:
				sdsp_misc_29();
				sdsp_echo_29();

				if (!--clock_count)
					break;

				fallthrough;
			case 30:
				sdsp_misc_30();
				sdsp_voice_v3c(sdsp_state.voices);
				sdsp_echo_30();

				if (!--clock_count)
					break;

				fallthrough;
			case 31:
				sdsp_voice_v4(sdsp_state.voices);
				sdsp_voice_v1(sdsp_state.voices + 2);
				--clock_count; /* Checked by the while condition */
		}
	}
}

/* Setup */

void sdsp_init(uint8_t* ram64k)
{
	sdsp_state.ram = ram64k;
	sdsp_set_output(NULL, 0);
	sdsp_reset();
	sdsp_enable_echo_ram_separation(false);
}

void sdsp_soft_reset_common(void)
{
	sdsp_state.noise = 0x4000;
	sdsp_state.echo_hist_pos = sdsp_state.echo_hist;
	sdsp_state.every_other_sample = 1;
	sdsp_state.echo_offset = 0;
	sdsp_state.phase = 0;
	sdsp_state.counter = 0;
}

void sdsp_load(void)
{
	int32_t i;
	memcpy(sdsp_state.regs, sdsp_initial_regs, SDSP_REGISTER_COUNT);

	for (i = SDSP_VOICE_COUNT; --i >= 0;) /* Internal state */
	{
		sdsp_voice_t* v = sdsp_state.voices + i;
		v->brr_offset = 1;
		v->vbit = BIT_AT(i);
		v->regs = sdsp_state.regs + i * 0x10;
	}

	sdsp_state.new_kon = sdsp_state.regs[SDSP_R_KON];
	sdsp_state.t_dir = sdsp_state.regs[SDSP_R_DIR];
	sdsp_state.t_esa = sdsp_state.regs[SDSP_R_ESA];
	sdsp_soft_reset_common();
}
