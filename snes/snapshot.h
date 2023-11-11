#ifndef CHISNES_SNAPSHOT_H_
#define CHISNES_SNAPSHOT_H_

#include <stdio.h>
#include "chisnes.h"

#define SNAPSHOT_MAGIC   "#!snes9x"
#define SNAPSHOT_VERSION 1

#define SUCCESS               1
#define WRONG_FORMAT          (-1)
#define WRONG_VERSION         (-2)
#define FILE_NOT_FOUND        (-3)
#define WRONG_MOVIE_SNAPSHOT  (-4)
#define NOT_A_MOVIE_SNAPSHOT  (-5)
#define SNAPSHOT_INCONSISTENT (-6)

START_EXTERN_C
bool8 S9xFreezeGame(const char* filename);
bool8 S9xUnfreezeGame(const char* filename);
bool8 Snapshot(const char* filename);
bool8 S9xLoadSnapshot(const char* filename);
bool8 S9xSPCDump(const char* filename);
void  S9xFreezeToStream(STREAM);
int   S9xUnfreezeFromStream(STREAM);
END_EXTERN_C

#endif
