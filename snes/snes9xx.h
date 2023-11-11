#define ROMCHEAT_CLEAR  20001
#define ROMCHEAT_CODE  20002
#define ROMCHEAT_SELECT  20003
#define ROMCHEAT_LOCK  20004
#define ROMCHEAT_LOCK_CLEAR  20005
#define ROMCHEAT_RUN  20006

#define OPTIONS_XXX_CDDAENABLE 0
#define OPTIONS_XXX_CDDADRV 0
#define OPTIONS_XXX_NORMALSNAP 0

#define LOROM_ROMIMAGE(gamename,cartname,lan,xxx) \
if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], cartname, lan) == 0) \
\

#define HIROM_ROMIMAGE(gamename,cartname,lan,xxx) \
if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], cartname, lan) == 0) \
\

START_EXTERN_C

void ROMSETEXTRA ();
void VOICERKUN_MEMORYFIX ();

void Xxx_Lock_Cheat();

void XXX_ROMCHEAT_CODE (int codetype);

void ROMCHEAT_CODE_JAPAN (int codetype);
void ROMCHEAT_CODE_USA (int codetype);

void ROMCHEAT_SELECT_JAPAN ();
void ROMCHEAT_RUN_JAPAN ();
void ROMCHEAT_LOCK_JAPAN ();
void ROMCHEAT_SELECT_USA ();
void ROMCHEAT_RUN_USA ();
void ROMCHEAT_LOCK_USA ();

void BSX_CLEAR ();
void BSX_SRAMFIRST ();
void BSX_TIMESKIP ();
void BSX_TIMEBACK ();
void BSX_WORK ();
void BSX_WORKEXTRA ();
void BSX_TIMESET ();
void BSX_CDAUDIO ();
void ROMBSSETEXTRA ();
void ROMBSFONTEXTRA ();

void BIOS_BSXBIOS_LOAD ();
void BIOS_BSXPSRAM_LOAD ();
void BIOS_BSXFONT_SET ();
void BIOS_SFMT_LOAD ();

void XXX_REPLAY_LOAD ();
void XXX_REPLAY_SAVE ();
void XXX_REPLAY_START ();
void XXX_REPLAY_END ();

void XXX_CDPLAY ();
void XXX_CDSTOP ();
void XXX_CDOPEN ();
void XXX_CDEXIT();
void cdda_play();
void cdda_stop();
void cdda_exit();
void cdda_open();

END_EXTERN_C


struct XXxxcode {
	unsigned char CheatNum;
	unsigned char CheatNumRock;
	unsigned char CheatNumRock_Old;
	unsigned char CheatFlag;
	unsigned char CheatNumBackFlag;
};

struct XXxxcdda {
	unsigned char Enable;
	unsigned char Drv;

	unsigned char Soundlink_cd_track;
	unsigned char Max_Soundlink_cd_track;

	unsigned char Sound_ShowTimer;

	unsigned char Sound_SyncFlag1;
	unsigned char Sound_SyncFlag2;
	unsigned char Sound_SyncFlag3;

	unsigned char Sound_SyncFirstSec;
	unsigned char Sound_SyncNowSec;
	unsigned char Sound_SyncDiffSec;

	unsigned char Sound_NowTime;
	unsigned char Sound_OldTime;

	unsigned char Sound_NowSec;
	unsigned char Sound_OldSec;

	unsigned char Sound_SyncSpeed;

	unsigned char VoicerCDChange;
};

struct XXxxbsx {
	unsigned char BsxRomCheck;
	unsigned char Bszelda_Chr;
	unsigned char Bssound_Time;
};

struct XXxxsystem {
	unsigned char Speedflag;
	unsigned char SpeedEnable;
	unsigned char SpeedPercent;
	unsigned char PassWord;
	unsigned char NormalSnap;
};

struct XXxxMovie {
    uint8 *REPLAY_RAM;
    uint32 REPLAY_RAM_COUNT;
    uint32 REPLAY_RAM_COUNT_MAX;
    bool8 Replay_play;
    bool8 Replay_rec;
    uint32 Replay_count;
    uint8 replay_data [14];
    uint8 replay_data_temp [14];
    uint8 replay_data_dummy;
    uint32 replay_data_count;
    bool8 Def_NormalSnap;
};

extern struct XXxxcode Xxxcode;//old
extern struct XXxxcdda Xxxcdda;//old
extern struct XXxxbsx Xxxbsx;//old
extern struct XXxxsystem Xxxsystem;//old
extern struct XXxxMovie XxxMovie;//old

