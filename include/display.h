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
char* ParseArgs(char**, int);
void  LoadConfigFiles(char**, int);

// Routines the port has to implement even if it doesn't use them

void        PutImage(int, int);
void        InitDisplay(int, char**);
void        DeinitDisplay();
void        TextMode();
void        GraphicsMode();
void        SetPalette();
const char* GetDirectory(enum s9x_getdirtype);
const char* GetFilename(const char*, enum s9x_getdirtype);

// Routines the port has to implement if it uses command-line

int ParseArg(char**, int, int);

// Routines the port may implement as needed

int         ParseDisplayArg(char**, int, int);
void        InitInputDevices();
void        ProcessEvents(bool);

#endif
