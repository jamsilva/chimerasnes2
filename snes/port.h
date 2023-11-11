#ifndef _PORT_H_
#define _PORT_H_

#ifdef HAVE_CONFIG_H
	#include <config.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <memory.h>
#include <time.h>
#include <string.h>
#ifdef HAVE_STRINGS_H
	#include <strings.h>
#endif
#include <sys/types.h>

#ifndef snes9x_types_defined
	#define snes9x_types_defined
typedef unsigned char bool8;
		#include <stdint.h>
		typedef intptr_t pint;
		typedef int8_t   int8;
		typedef uint8_t  uint8;
		typedef int16_t  int16;
		typedef uint16_t uint16;
		typedef int32_t  int32;
		typedef uint32_t uint32;
		typedef int64_t  int64;
		typedef uint64_t uint64;
#endif         // snes9x_types_defined

#ifndef TRUE
	#define TRUE 1
#endif
#ifndef FALSE
	#define FALSE 0
#endif

#define START_EXTERN_C \
	extern "C"         \
	{
#define END_EXTERN_C }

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

#ifdef FAST_LSB_WORD_ACCESS
	#define READ_WORD(s)      (*(uint16*) (s))
	#define READ_3WORD(s)     (*(uint32*) (s) &0x00ffffff)
	#define READ_DWORD(s)     (*(uint32*) (s))
	#define WRITE_WORD(s, d)  *(uint16*) (s) = (d)
	#define WRITE_3WORD(s, d) *(uint16*) (s) = (uint16) (d), *((uint8*) (s) + 2) = (uint8) ((d) >> 16)
	#define WRITE_DWORD(s, d) *(uint32*) (s) = (d)
#else
	#define READ_WORD(s)      (*(uint8*) (s) | (*((uint8*) (s) + 1) << 8))
	#define READ_3WORD(s)     (*(uint8*) (s) | (*((uint8*) (s) + 1) << 8) | (*((uint8*) (s) + 2) << 16))
	#define READ_DWORD(s)     (*(uint8*) (s) | (*((uint8*) (s) + 1) << 8) | (*((uint8*) (s) + 2) << 16) | (*((uint8*) (s) + 3) << 24))
	#define WRITE_WORD(s, d)  *(uint8*) (s) = (uint8) (d), *((uint8*) (s) + 1) = (uint8) ((d) >> 8)
	#define WRITE_3WORD(s, d) *(uint8*) (s) = (uint8) (d), *((uint8*) (s) + 1) = (uint8) ((d) >> 8), *((uint8*) (s) + 2) = (uint8) ((d) >> 16)
	#define WRITE_DWORD(s, d) *(uint8*) (s) = (uint8) (d), *((uint8*) (s) + 1) = (uint8) ((d) >> 8), *((uint8*) (s) + 2) = (uint8) ((d) >> 16), *((uint8*) (s) + 3) = (uint8) ((d) >> 24)
#endif

#define SWAP_WORD(s)  (s) = (((s) &0xff) << 8) | (((s) &0xff00) >> 8)
#define SWAP_DWORD(s) (s) = (((s) &0xff) << 24) | (((s) &0xff00) << 8) | (((s) &0xff0000) >> 8) | (((s) &0xff000000) >> 24)

// Convenient definition
#define FIXED_POINT           0x10000
#define FIXED_POINT_REMAINDER 0xffff
#define FIXED_POINT_SHIFT     16

#include "pixform.h"

#endif
