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
void        ToggleSoundChannel(int);
bool8       OpenSnapshotFile(const char*, bool8, STREAM*);
void        CloseSnapshotFile(STREAM);
const char* StringInput(const char*);
const char* GetDirectory(enum s9x_getdirtype);
const char* GetFilename(const char*, enum s9x_getdirtype);
const char* GetFilenameInc(const char*, enum s9x_getdirtype);
const char* ChooseFilename(bool8);
const char* Basename(const char*);

// Routines the port has to implement if it uses command-line

void ExtraUsage();
int ParseArg(char**, int, int);

// Routines the port may implement as needed

void        ExtraDisplayUsage();
int         ParseDisplayArg(char**, int, int);
void        SetTitle(const char*);
void        InitInputDevices();
void        ProcessEvents(bool);
const char* SelectFilename(const char*, const char*, const char*, const char*);

#endif
