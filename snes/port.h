#ifndef _PORT_H_
#define _PORT_H_

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <memory.h>
#include <time.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>

#include <stdint.h>
typedef uint8_t bool8;

#ifndef PATH_MAX
	#define PATH_MAX 1024
#endif

#define _MAX_DRIVE 1
#define _MAX_DIR   PATH_MAX
#define _MAX_FNAME PATH_MAX
#define _MAX_EXT   PATH_MAX
#define _MAX_PATH  PATH_MAX

void _splitpath(const char*, char*, char*, char*, char*);
void _makepath(char*, const char*, const char*, const char*, const char*);

#define SLASH_STR  "/"
#define SLASH_CHAR '/'

#ifndef SIG_PF
	#define SIG_PF void (*)(int)
#endif

#if defined(__i386__) || defined(__i486__) || defined(__i586__) || defined(__i686__) || defined(__x86_64__) || defined(__alpha__) || defined(__MIPSEL__) || defined(_M_IX86)
	#define LSB_FIRST
	#define FAST_LSB_WORD_ACCESS
#else
	#define MSB_FIRST
#endif

// Convenient definition
#define FIXED_POINT           0x10000
#define FIXED_POINT_REMAINDER 0xffff
#define FIXED_POINT_SHIFT     16

#include "pixform.h"

#endif
