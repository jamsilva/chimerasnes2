#include "chisnes.h"
#include "memmap.h"
#include "cpuexec.h"
#include "ppu.h"
#include "apu.h"
#include "display.h"
#include "gfx.h"
#include "controls.h"
#include "controls2.h"
#include "soundux.h"
#include "snesapu.h"
#include "spc700.h"
#include "spc7110.h"
#include "new/config.h"

#include "x11.h"

#include <signal.h>
#include <errno.h>

#include <stdlib.h>
#include <string.h>
#include <sys/io.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#include <iconv.h>
#include <langinfo.h>

#include <sys/types.h>
#include <ctype.h>
#include <dirent.h>

#include <sys/ioctl.h>

#include <sys/soundcard.h>
#include <sys/mman.h>

#include <locale.h>

#define _MAX_DRIVE 1
#define _MAX_DIR   PATH_MAX
#define _MAX_FNAME PATH_MAX
#define _MAX_EXT   PATH_MAX
#define _MAX_PATH  PATH_MAX

#define SLASH_STR  "/"
#define SLASH_CHAR '/'

static const char* rom_filename = NULL;

static char default_dir[PATH_MAX + 1];

static const char dirNames[13][32] = {
	"",           // DEFAULT_DIR
	"",           // HOME_DIR
	"",           // ROMFILENAME_DIR
	"rom",        // ROM_DIR
	"sram",       // SRAM_DIR
	"savestate",  // SNAPSHOT_DIR
	"screenshot", // SCREENSHOT_DIR
	"spc",        // SPC_DIR
	"cheat",      // CHEAT_DIR
	"bios",       // BIOS_DIR
	"log",        // LOG_DIR
	""
};

uint32_t joypads[8] = { 0 };

int32_t NumControllers = 8;

#include <linux/joystick.h>
int32_t js_fd[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };

int32_t js_map_button[8][16] = {
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 },
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 },
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 },
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 },
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 },
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 },
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 },
	{ SNES_B_MASK, SNES_A_MASK, SNES_A_MASK, SNES_Y_MASK, SNES_X_MASK, SNES_B_MASK, SNES_TL_MASK, SNES_TR_MASK, SNES_START_MASK, SNES_SELECT_MASK, 0, 0, 0, 0, 0, 0 }
};

const char* js_device[8] = { "/dev/input/js0", "/dev/input/js1", "/dev/input/js2", "/dev/input/js3", "/dev/input/js4", "/dev/input/js5", "/dev/input/js6", "/dev/input/js7" };

void InitJoysticks();
void ReadJoysticks();

void  InitTimer();
void* ProcessSound(void*);

void _makepath(char* path, const char*, const char* dir, const char* fname, const char* ext)
{
	if (dir && *dir)
	{
		strcpy(path, dir);
		strcat(path, "/");
	}
	else
		*path = 0;

	strcat(path, fname);

	if (ext && *ext)
	{
		strcat(path, ".");
		strcat(path, ext);
	}
}

void _splitpath(const char* path, char* drive, char* dir, char* fname, char* ext)
{
	*drive = 0;
	const char* slash = strrchr(path, '/');

	if (!slash)
		slash = strrchr(path, '\\');

	const char* dot = strrchr(path, '.');

	if (dot && slash && dot < slash)
		dot = NULL;

	if (!slash)
	{
		strcpy(dir, "");
		strcpy(fname, path);

		if (dot)
		{
			*(fname + (dot - path)) = 0;
			strcpy(ext, dot + 1);
		}
		else
			strcpy(ext, "");
	}
	else
	{
		strcpy(dir, path);
		*(dir + (slash - path)) = 0;
		strcpy(fname, slash + 1);

		if (dot)
		{
			*(fname + (dot - slash) - 1) = 0;
			strcpy(ext, dot + 1);
		}
		else
			strcpy(ext, "");
	}
}

#include "cheats.h"

const char* ROMFilename;

#if defined(__has_feature)
	#if __has_feature(address_sanitizer) && !defined(__SANITIZE_ADDRESS__)
		#define __SANITIZE_ADDRESS__
	#endif
#endif

#define ASAN      "/usr/lib/libasan.so"
#define PULSE_DSP "/usr/lib/pulseaudio/libpulsedsp.so"

int main(int argc, char** argv)
{
#ifdef __SANITIZE_ADDRESS__
	char* asanPulseDSP = ASAN " " PULSE_DSP;
#else
	char* asanPulseDSP = PULSE_DSP;
#endif

	char* preloaded = getenv("LD_PRELOAD");

	if (!preloaded)
		preloaded = "";

	if (!strstr(preloaded, PULSE_DSP))
	{
		char* new_preloaded = (char*) malloc(strlen(preloaded) + 1 + strlen(asanPulseDSP) + 1);
		sprintf(new_preloaded, "%s %s", preloaded, asanPulseDSP);
		setenv("LD_PRELOAD", new_preloaded, 1);
		execv(argv[0], argv);
	}

	setlocale(LC_ALL, "");

	if (argc != 2)
		_exit(1);

	snprintf(default_dir, PATH_MAX + 1, "%s%s%s", getenv("HOME"), SLASH_STR, ".uosnes");
	LoadSettings();
	Settings.JoystickEnabled = true;
	Settings.APUEnabled      = true;
	Settings.FrameTimePAL    = 19997;
	Settings.FrameTimeNTSC   = 16639;
	Settings.ApplyCheats     = false;
	GUI.FilterMethod = 0;
	rom_filename = argv[1];
	UnmapAllControls();
	SetupDefaultKeymap();
	ChangeInputDevice();

	if (!InitMemory() || !InitAPU())
		_exit(1);

	InitDisplay(argc, argv);

	if (!GraphicsInit())
		_exit(1);

	InitSound(4, true, 0);
	InitInputDevices();
	uint32_t saved_flags = CPU.Flags;
	bool loaded = false;

	if (rom_filename)
	{
		ROMFilename = rom_filename;
		loaded = LoadROM(rom_filename);

		if (!loaded && rom_filename[0])
		{
			char s[PATH_MAX + 1];
			char drive[_MAX_DRIVE + 1], dir[_MAX_DIR + 1], fname[_MAX_FNAME + 1], ext[_MAX_EXT + 1];
			_splitpath(rom_filename, drive, dir, fname, ext);
			snprintf(s, PATH_MAX + 1, "%s%s%s", GetDirectory(ROM_DIR), SLASH_STR, fname);

			if (ext[0] && (strlen(s) <= PATH_MAX - 1 - strlen(ext)))
			{
				strcat(s, ".");
				strcat(s, ext);
			}

			loaded = LoadROM(s);
		}
	}

	if (!loaded)
		_exit(1);

	LoadSRAM(GetFilename(".srm", SRAM_DIR));
	LoadCheatFile(GetFilename(".cht", CHEAT_DIR));
	CPU.Flags = saved_flags;
	TextMode();
	size_t inbytesleft, outbytesleft;
	char * inbuf_p, *outbuf_p;
	char   romname[256];
	inbytesleft  = strlen((const char*) Memory->ROMName) + 1;
	outbytesleft = 256;
	inbuf_p      = Memory->ROMName;
	outbuf_p     = romname;
	iconv_t cd   = iconv_open(nl_langinfo(CODESET), "CP932");

	if (cd != (iconv_t) (-1))
	{
		size_t status = iconv(cd, &inbuf_p, &inbytesleft, &outbuf_p, &outbytesleft);
		iconv_close(cd);

		if (status == (size_t) (-1))
			romname[0] = 0;
	}
	else
		romname[0] = 0;

	uint32_t JoypadSkip = 0;
	InitTimer();

	while (1)
	{
		if (Settings.Paused)
		{
			ProcessEvents(false);
			usleep(100000);
		}

		if (Settings.JoystickEnabled && (JoypadSkip++ & 1) == 0)
			ReadJoysticks();

		ProcessEvents(false);
		ProcessInput();

		if (!Settings.Paused)
			CPUMainLoop();
	}

	return 0;
}

void AutoSaveSRAM()
{
	SaveSRAM(GetFilename(".srm", SRAM_DIR));
}

void Exit()
{
	GraphicsDeinit();
	DeinitDisplay();
	SaveSRAM(GetFilename(".srm", SRAM_DIR));
	SaveCheatFile(GetFilename(".cht", CHEAT_DIR));
	DeinitMemory();
	DeinitAPU();
	_exit(0);
}

void InitInputDevices()
{
	InitJoysticks();
}

void InitJoysticks()
{
#ifdef JSIOCGVERSION
	int32_t version;
	uint8_t axes, buttons;

	if ((js_fd[0] = open(js_device[0], O_RDONLY | O_NONBLOCK)) < 0)
		return;

	if (ioctl(js_fd[0], JSIOCGVERSION, &version))
	{
		close(js_fd[0]);
		return;
	}

	js_fd[1] = open(js_device[1], O_RDONLY | O_NONBLOCK);
	js_fd[2] = open(js_device[2], O_RDONLY | O_NONBLOCK);
	js_fd[3] = open(js_device[3], O_RDONLY | O_NONBLOCK);
	js_fd[4] = open(js_device[4], O_RDONLY | O_NONBLOCK);
	js_fd[5] = open(js_device[5], O_RDONLY | O_NONBLOCK);
	js_fd[6] = open(js_device[6], O_RDONLY | O_NONBLOCK);
	js_fd[7] = open(js_device[7], O_RDONLY | O_NONBLOCK);

#ifdef JSIOCGNAME
	char name[130];
	bzero(name, 128);
	if (ioctl(js_fd[0], JSIOCGNAME(128), name) > 0)
	{
		if (js_fd[1] > 0)
			ioctl(js_fd[1], JSIOCGNAME(128), name);
	}
	else
#endif
	{
		ioctl(js_fd[0], JSIOCGAXES, &axes);
		ioctl(js_fd[0], JSIOCGBUTTONS, &buttons);

		if (js_fd[1] > 0)
		{
			ioctl(js_fd[0], JSIOCGAXES, &axes);
			ioctl(js_fd[0], JSIOCGBUTTONS, &buttons);
		}
	}

	puts(".");
#endif
}

void ReadJoysticks()
{
#ifdef JSIOCGVERSION
	struct js_event js_ev;
	int32_t i;

	for (i = 0; i < 8 && js_fd[i] >= 0; i++)
	{
		while (read(js_fd[i], &js_ev, sizeof(struct js_event)) == sizeof(struct js_event))
		{
			switch (js_ev.type & ~JS_EVENT_INIT)
			{
				case JS_EVENT_AXIS:
					if (js_ev.number == 0)
					{
						if (js_ev.value < -16384)
						{
							joypads[i] |= SNES_LEFT_MASK;
							joypads[i] &= ~SNES_RIGHT_MASK;
							break;
						}

						if (js_ev.value > 16384)
						{
							joypads[i] &= ~SNES_LEFT_MASK;
							joypads[i] |= SNES_RIGHT_MASK;
							break;
						}

						joypads[i] &= ~SNES_LEFT_MASK;
						joypads[i] &= ~SNES_RIGHT_MASK;
						break;
					}

					if (js_ev.number == 1)
					{
						if (js_ev.value < -16384)
						{
							joypads[i] |= SNES_UP_MASK;
							joypads[i] &= ~SNES_DOWN_MASK;
							break;
						}

						if (js_ev.value > 16384)
						{
							joypads[i] &= ~SNES_UP_MASK;
							joypads[i] |= SNES_DOWN_MASK;
							break;
						}

						joypads[i] &= ~SNES_UP_MASK;
						joypads[i] &= ~SNES_DOWN_MASK;
						break;
					}

					break;
				case JS_EVENT_BUTTON:
					if (js_ev.number > 15)
						break;

					if (js_ev.value)
						joypads[i] |= js_map_button[i][js_ev.number];
					else
						joypads[i] &= ~js_map_button[i][js_ev.number];

					break;
			}
		}
	}
#endif
}

const char* GetDirectory(enum s9x_getdirtype dirtype)
{
	static char s[PATH_MAX + 1];

	if (dirNames[dirtype][0])
	{
		snprintf(s, PATH_MAX + 1, "%s%s%s", getenv("HOME"), SLASH_STR, dirNames[dirtype]);
		return s;
	}

	switch (dirtype)
	{
		case DEFAULT_DIR:
			strncpy(s, getenv("HOME"), PATH_MAX + 1);
			s[PATH_MAX] = 0;
			return s;
		case HOME_DIR:
			strncpy(s, getenv("HOME"), PATH_MAX + 1);
			s[PATH_MAX] = 0;
			return s;
		case ROMFILENAME_DIR:
			strncpy(s, ROMFilename, PATH_MAX + 1);
			s[PATH_MAX] = 0;

			for (int32_t i = (int32_t) strlen(s); i >= 0; i--)
			{
				if (s[i] == SLASH_CHAR)
				{
					s[i] = 0;
					break;
				}
			}

			return s;
		default:
			s[0] = 0;
			return s;
	}
}

const char* GetFilename(const char* ex, enum s9x_getdirtype dirtype)
{
	static char s[PATH_MAX + 1];
	char drive[_MAX_DRIVE + 1], dir[_MAX_DIR + 1], fname[_MAX_FNAME + 1], ext[_MAX_EXT + 1];
	_splitpath(ROMFilename, drive, dir, fname, ext);
	snprintf(s, PATH_MAX + 1, "%s%s%s%s", GetDirectory(dirtype), SLASH_STR, fname, ex);
	return s;
}

static void SoundTrigger()
{
	if (Settings.APUEnabled && !Settings.Mute)
		ProcessSound(NULL);
}

void StopTimer()
{
	struct itimerval timeout;
	timeout.it_interval.tv_sec  = 0;
	timeout.it_interval.tv_usec = 0;
	timeout.it_value.tv_sec     = 0;
	timeout.it_value.tv_usec    = 0;
	setitimer(ITIMER_REAL, &timeout, NULL);
}

void InitTimer()
{
	struct itimerval timeout;
	struct sigaction sa;
	memset(&sa, 0, sizeof(struct sigaction));
	sa.sa_handler = SoundTrigger;
	sa.sa_flags   = SA_RESTART;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGALRM, &sa, NULL);
	timeout.it_interval.tv_sec  = 0;
	timeout.it_interval.tv_usec = 10000;
	timeout.it_value.tv_sec     = 0;
	timeout.it_value.tv_usec    = 10000;
	setitimer(ITIMER_REAL, &timeout, NULL);
}

void SyncSpeed()
{
	/* Check events */
	static struct timeval next1 = { 0, 0 };
	struct timeval now;
	ProcessEvents(false);

	while (gettimeofday(&now, NULL) < 0);

	/* If there is no known "next" frame, initialize it now */
	if (next1.tv_sec == 0)
	{
		next1 = now;
		++next1.tv_usec;
	}

	/* If we're on AUTO_FRAMERATE, we'll display frames always
	 * only if there's excess time.
	 * Otherwise we'll display the defined amount of frames.
	 */
	uint32_t limit = timercmp(&next1, &now, <) ? 10 : 1;
	IPPU.RenderThisFrame = ++IPPU.SkippedFrames >= limit;

	if (IPPU.RenderThisFrame)
	{
		IPPU.SkippedFrames = 0;
	}
	else if (timercmp(&next1, &now, <)) /* If we were behind the schedule, check how much it is */
	{
		uint32_t lag = (now.tv_sec - next1.tv_sec) * 1000000 + now.tv_usec - next1.tv_usec;

		/* More than a second behind means probably
		 * pause. The next line prevents the magic
		 * fast-forward effect.
		 */
		if (lag >= 1000000)
			next1 = now;
	}

	/* Delay until we're completed this frame */

	/* Can't use setitimer because the sound code already could
	 * be using it. We don't actually need it either.
	 */

	while (timercmp(&next1, &now, >))
	{
		/* If we're ahead of time, sleep a while */
		uint32_t timeleft = (next1.tv_sec - now.tv_sec) * 1000000 + next1.tv_usec - now.tv_usec;
		usleep(timeleft);
		ProcessEvents(false);

		while (gettimeofday(&now, NULL) < 0);

		/* Continue with a while-loop because usleep()
		 * could be interrupted by a signal
		 */
	}

	/* Calculate the timestamp of the next frame. */
	next1.tv_usec += (Settings.PAL ? Settings.FrameTimePAL : Settings.FrameTimeNTSC);

	if (next1.tv_usec >= 1000000)
	{
		next1.tv_sec += next1.tv_usec / 1000000;
		next1.tv_usec %= 1000000;
	}
}

static int32_t log32s(int32_t num)
{
	int32_t n = 0;

	while (num >>= 1)
		n++;

	return n;
}

#define SOUND_BUFFER_SIZE      (1024 * 16)
#define MAX_BUFFER_SIZE        SOUND_BUFFER_SIZE
#define SOUND_BUFFER_SIZE_MASK (SOUND_BUFFER_SIZE - 1)

static int32_t sound_fd;
static int32_t buffer_size;

bool OpenSoundDevice(bool stereo, int32_t buf_size)
{
	buffer_size = buf_size;
	/* Linux version (OSS) */
	int32_t J, K, istereo = stereo;

	if ((sound_fd = open("/dev/dsp", O_WRONLY)) < 0)
		return false;

	// Test and check back to http://snes9x.com/forum/topic.asp?TOPIC_ID=8512
	J = AFMT_S16_NE;

	if (ioctl(sound_fd, SNDCTL_DSP_SETFMT, &J) < 0)
		return false;

	if (ioctl(sound_fd, SNDCTL_DSP_STEREO, &istereo) < 0)
		return false;

	int32_t rate = 32000;

	if (ioctl(sound_fd, SNDCTL_DSP_SPEED, &rate) < 0)
		return false;

	if (buffer_size == 0)
		buffer_size = 2048;

	int32_t power2 = log32s(buffer_size);
	J = K = power2 | (3 << 16);

	if (ioctl(sound_fd, SNDCTL_DSP_SETFRAGMENT, &J) < 0)
		return false;

	ioctl(sound_fd, SNDCTL_DSP_GETBLKSIZE, &buffer_size);
	return true;
}

static uint8_t Buf[MAX_BUFFER_SIZE];
static volatile bool block_signal         = false;
static volatile bool block_generate_sound = false;
static volatile bool pending_signal       = false;
static int32_t play_position = 0;

void MixSamplesO(uint8_t* buffer, int32_t sample_count, int32_t byte_offset)
{
	MixSamples(buffer + byte_offset, sample_count);
}

void* ProcessSound(void*)
{
	/* If threads in use, this is to loop indefinitely */
	/* If not, this will be called by timer */

	audio_buf_info info;

	if (ioctl(sound_fd, SNDCTL_DSP_GETOSPACE, &info) == -1 || info.bytes < buffer_size)
		return NULL;

	/* Number of samples to generate now */
	int32_t sample_count = buffer_size;

	/* to prevent running out of buffer space,
	 * create less samples
	 */
	sample_count >>= 1;
	uint32_t byte_offset = play_position;
	MixSamplesO(Buf, sample_count, byte_offset & SOUND_BUFFER_SIZE_MASK);
	uint32_t bytes_to_write = sample_count << 1;
	play_position += bytes_to_write;
	play_position &= SOUND_BUFFER_SIZE_MASK; /* wrap to beginning */

	/* Feed the samples to the soundcard until nothing is left */
	for (;;)
	{
		int32_t I = bytes_to_write;

		if (byte_offset + I > SOUND_BUFFER_SIZE)
			I = SOUND_BUFFER_SIZE - byte_offset;

		if (I == 0)
			break;

		I = write(sound_fd, (char*) Buf + byte_offset, I);

		if (I > 0)
		{
			bytes_to_write -= I;
			byte_offset += I;
			byte_offset &= SOUND_BUFFER_SIZE_MASK; /* wrap */
		}

		/* give up if an unrecoverable error happened */
		if (I < 0 && errno != EINTR)
			break;
	}

	/* All data sent. */
	return NULL;
}

uint32_t ReadJoypad(int32_t which)
{
	if (which > 7)
		return 0;

	return ((Settings.JoystickConnected & BIT_AT(which) ? 0x80000000 : 0) | joypads[which]);
}
