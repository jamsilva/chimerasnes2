#ifndef CHISNES_DISPLAY_H_
#define CHISNES_DISPLAY_H_

#include "utils/base.h"

enum s9x_getdirtype
{
	DEFAULT_DIR = 0,
	HOME_DIR,
	ROMFILENAME_DIR,
	ROM_DIR,
	SRAM_DIR,
	SNAPSHOT_DIR,
	SCREENSHOT_DIR,
	SPC_DIR,
	CHEAT_DIR,
	BIOS_DIR,
	LOG_DIR,
	LAST_DIR,
	BINDUMP_DIR // uosnes added
};

void  Usage();
char* ParseArgs(char**, int32_t);
void  LoadConfigFiles(char**, int32_t);

// Routines the port has to implement even if it doesn't use them

void        PutImage(int32_t, int32_t);
void        InitDisplay(int32_t, char**);
void        DeinitDisplay();
void        TextMode();
void        SetPalette();
const char* GetDirectory(enum s9x_getdirtype);
const char* GetFilename(const char*, enum s9x_getdirtype);

// Routines the port has to implement if it uses command-line

int32_t ParseArg(char**, int32_t, int32_t);

// Routines the port may implement as needed

int32_t ParseDisplayArg(char**, int32_t, int32_t);
void    InitInputDevices();
void    ProcessEvents(bool);

#endif
