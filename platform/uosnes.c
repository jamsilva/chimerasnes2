#include <stdbool.h>

#include "uosnes.h"
#include "chisnes.h"

const char version_string[] = "20100825";
const char bug_report_url[] = "";

OOptions Options;
OOptions DefaultOptions;

Scs cs = {
	"windows",                                                                                          // windows
	"graphics",                                                                                         // graphics
	"sound",                                                                                            // sound
	"cpu",                                                                                              // cpu
	"timer",                                                                                            // timer
	"FileDirectory",                                                                                    // FileDirectory
	"ControllerOption",                                                                                 // ControllerOption
	{ "joypadA1", "joypadA2", "joypadA3", "joypadA4", "joypadA5", "joypadA6", "joypadA7", "joypadA8" }, // joypadA
	{ "joypadB1", "joypadB2", "joypadB3", "joypadB4", "joypadB5", "joypadB6", "joypadB7", "joypadB8" }, // joypadB
	{ "Up",                                                                                             // button
	  "Down", "Left", "Right", "AButton", "BButton", "XButton", "YButton", "SelectButton", "StartButton", "LButton", "RButton", "Up_Turbo", "Down_Turbo", "Left_Turbo", "Right_Turbo", "AButton_Turbo", "BButton_Turbo", "XButton_Turbo", "YButton_Turbo", "SelectButton_Turbo", "StartButton_Turbo", "LButton_Turbo", "RButton_Turbo" },
	"FunctionCodeA", // functioncodeA
	"FunctionCodeB", // functioncodeB
	"gui",           // gui
	"screenshot",    // screenshot
	"debug",         // debug
	"option"         // option
};

int SoundRates[6] = { 8000, 11025, 22050, 32000, 44100, 48000 };

int    __argc;
char** __argv;

void LoadDefaultOptions()
{
	memset(&Options, 0, sizeof(Options));
	memset(&DefaultOptions, 0, sizeof(DefaultOptions));

	DefaultOptions.JPenvFlag   = 0;
	DefaultOptions.VolumeLevel = 1;
	DefaultOptions.inactive_x  = false;

	// Sound
	DefaultOptions.SoundRate = 3;
	DefaultOptions.SoundBit  = 16;
	DefaultOptions.SoundChn  = 2;

	// screenshot
	DefaultOptions.SaveImagefileFormat         = 0;
	DefaultOptions.ReduceTheColorTo256         = false;
	DefaultOptions.ReduceTheColorTo256IfWithin = true;
	DefaultOptions.ImagefileHiresStretch       = true;
	DefaultOptions.RLEcompression256bitmap     = false;

	// SNES debug settings
	DefaultOptions.DisplayScreenBufferAll = false;

	// condition
	DefaultOptions.toggle         = false;

	// clock
	DefaultOptions.ClockDiff = 0;

	// other
	DefaultOptions.LoadLastImageStartup = false;
	DefaultOptions.TurboShotEnable      = true;

	strcpy(DefaultOptions.HomeDirectory, "~/.uosnes");

	strcpy(DefaultOptions.LastHomeDirectory, DefaultOptions.HomeDirectory);
	DefaultOptions.HomeDirectoryMoved = false;

	strcpy(DefaultOptions.BinaryDumpDirectory, DefaultOptions.HomeDirectory);

	Options = DefaultOptions;
}
