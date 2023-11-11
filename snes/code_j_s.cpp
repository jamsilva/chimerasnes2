
/* Cheat Code DATA [Code Select JAP] 2002-10-22 */

//#ifdef __WIN32__
#if 1

#include "snes9x.h"
#include "memmap.h"
#include "ppu.h"
#include "display.h"
#include "apu_orig.h"
#include "soundux.h"

#else

#include "snes9x.h"
#include "memmap.h"
#include "ppu.h"
#include "display.h"
#include "apu_orig.h"
#include "soundux.h"

#include "snes9xx.h"

#endif

void S9xSetInfoString (const char *string);

/******************************************************************************************/
/*    F7                                                                                  */
/******************************************************************************************/

void ROMCHEAT_SELECT_JAPAN ()
{

//#ifdef __WIN32__
#if 1
int CheatNum;
int CheatNumRock;

Xxxcode.CheatNumRock = CheatNumRock= 0; //ロックコード解除
CheatNum = Xxxcode.CheatNum;
CheatNumRock = Xxxcode.CheatNumRock;

    if(Xxxcode.CheatNumBackFlag)
    {
     if(CheatNum!=0)
     CheatNum=CheatNum-2;
    }
#else
CheatNumRock=0; //ロックコード解除

    if(CheatNumBackFlag)
    {
     if(CheatNum!=0)
     CheatNum=CheatNum-2;
    }
#endif

/* スーパーマリオコレクション start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPERMARIO COLLECTION", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All World Select / Super Mario 1");
  }
		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All World Select / Super Mario 2");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All World Select / Super Mario USA");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All World Select / Super Mario 3");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Super Mario 1.2 / 128 Players");
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Super Mario USA / 99 Players");
  }

		if (CheatNum==7)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Super Mario 3 / 99 Players");
  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Super Mario 1.2 / The invincibility");
  }

		if (CheatNum==9)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Super Mario 3 / The invincibility");
  }

		if (CheatNum==10)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Super Mario USA / The invincibility");
  }

		if (CheatNum==11)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーマリオコレクション end */

/* スーパーマリオワールド start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIOWORLD", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Set Box Star");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Stage Clear");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーマリオワールド end */

/* マザー２ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MOTHER-2", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("HP & PP 999");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マザー２ end */

/* ドラゴンクエスト１．２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONQUEST 1･2", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Dq1 Strongest");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Dq2 Strongest");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ikinone-wo-tomeru");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンクエスト１．２　end */

/* ドラゴンクエスト３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGONQUEST3", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp Max (Battle end)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Dq3 Strongest");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Kaishin no ichigeki");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンクエスト３　end */

/* ファイナルファンタジー６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FANTASY 6", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("FF6 Strongest");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイナルファンタジー６　end */

/* クロノトリガー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CHRONO TRIGGER", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Ct Strongest");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クロノトリガー　end */

/* ドラゴンクエスト６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGONQUEST6", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Dq6 Strongest");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Coin Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Item Max");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Test City");
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Item after a battle is taken out & Monster acquisition");
  }

		if (CheatNum==7)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Kaishin no ichigeki (4Party)");
  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Kaishin no ichigeki (3Party)");
  }

		if (CheatNum==9)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Kaishin no ichigeki (2Party)");
  }

		if (CheatNum==10)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Kaishin no ichigeki (Single)");
  }

		if (CheatNum==11)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンクエスト６　end */

/* ドラゴンクエスト５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONQUEST5", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Dq5 Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Coin Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Kaishin no ichigeki");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;

		if(Memory.ROM [0x138165] == 1)
		GFX.InfoString=("Monster acquisition On");
		else
		GFX.InfoString=("Monster acquisition Off");
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;

		if(Memory.ROM [0x138165] == 1)
		GFX.InfoString=("Monster acquisition On [Only one monster]");
		else
		GFX.InfoString=("Monster acquisition Off [Only one monster]");
  }

		if (CheatNum==7)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンクエスト５　end */

/* 悪魔城ドラキュラＸＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRACULA XX", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Hp Max & Heart Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 悪魔城ドラキュラＸＸ　end */

/* ファイアーエンブレム　紋章の謎　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SHVC FIREEMBLEM", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイアーエンブレム　紋章の謎　end */

/* スーパーロボット大戦ＥＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾛﾎﾞｯﾄﾀｲｾﾝEX", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーロボット大戦ＥＸ　end */

/* 第４次スーパーロボット大戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER ROBOT WARS4", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp (Battle End)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 第４次スーパーロボット大戦　end */

/* ファイナルファンタジー５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FANTASY 5", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイナルファンタジー５　end */

/* ファイナルファンタジー４　＆　ファイナルファンタジー４　イージータイプ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FANTASY 4", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Not Battle");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイナルファンタジー４　＆　ファイナルファンタジー４　イージータイプ　end */

/* ロマンシングサガ３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROMANCING SAGA3", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Hp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Hp Full (Battle Only)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Monster Level 0");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Monster Level +1");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Monster Level +10");
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Monster Level -1");
  }

		if (CheatNum==7)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Monster Level -10");
  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==9)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロマンシングサガ３　end */

/* ロマンシングサガ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROMANCING SAGA2", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Hp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Hp Full (Battle Only)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロマンシングサガ２　end */

/* スーパーメトロイド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super Metroid", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーメトロイド　end */

/* 極上パロディウス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOKUJYOU PARODIUS", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 極上パロディウス　end */

/* プリンセスメーカー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾌﾟﾘﾝｾｽﾒｰｶｰ ｱﾅｻﾞｰﾜｰﾙﾄﾞ", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Transparent dress");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("It has dress on");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("One age is raised");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("It advances for one month");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==6)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* プリンセスメーカー　end */

/* アクトレイザー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ACTRAISER", 9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full & Mp Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アクトレイザー　end */

/* アクトレイザー２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ActRaiser-2 JPN", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full & Mp Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アクトレイザー２　end */

/* アルカエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALCAHEST", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アルカエスト　end */

/* エリア８８　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AREA88", 6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エリア８８　end */

/* ガイア幻想紀　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAIA GENSOUKI 1 JPN",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ガイア幻想紀　end */

/* グラディウス３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GRADIUS 3",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* グラディウス３　end */

/* 魂斗羅スピリッツ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CONTRA SPIRITS",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Bomb 9");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility + Bomb 9");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 魂斗羅スピリッツ　end */

/* シムシティー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SIMCITY",7) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* シムシティー　end */

/* スーパーストリートファイター２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Super Street Fighter2",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーストリートファイター２　end */

/* ゼルダの伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ZELDANODENSETSU",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Status full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ゼルダの伝説　end */

/* ソウルブレイダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SOULBLADER - 1",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Level Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ソウルブレイダー　end */

/* デモンズブレイゾン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "demon's blazon",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* デモンズブレイゾン　end */

/* トルネコの大冒険　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TORNECONODAIBOUKEN",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Level Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Status full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* トルネコの大冒険　end */

/* パロディウスだ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PARODIUS",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* パロディウスだ　end */

/* バハムートラグーン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Bahamut Lagoon",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Level Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バハムートラグーン　end */

/* ファイアーエンブレム聖戦の系譜　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIREEMBLEM4",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level (All Member)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level (Start Member)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイアーエンブレム聖戦の系譜　end */

/* 幽遊白書ファイナル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "YUUYUU FINAL",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Player Use (Use Title Screen)");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 幽遊白書ファイナル　end */

/* ブレスオブファイア　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BREATH OF FIRE",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ブレスオブファイア　end */

/* ブレスオブファイア２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BREATH OF FIRE 2",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold 65535 (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ブレスオブファイア２　end */

/* 重装機兵ヴァルケン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VALKEN",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("The invincibility");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Arms Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Credit 9");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 重装機兵ヴァルケン　end */

/* キャプテン翼３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｬﾌﾟﾃﾝ ﾂﾊﾞｻ 3",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Score 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Time 0:00");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Score 99 & Time 0:00");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キャプテン翼３　end */

/* キャプテン翼４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｬﾌﾟﾃﾝ ﾂﾊﾞｻ 4",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Score 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Time 0:00");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Score 99 & Time 0:00");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Guts Max");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キャプテン翼４　end */

/* キャプテン翼５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CAPTAIN TUBASA 5",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Score 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Time 0:00");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Guts Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Score 99 & Time 0:00");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キャプテン翼５　end */


/* 第３次スーパーロボット大戦　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾀﾞｲ3ｼﾞｽｰﾊﾟｰﾛﾎﾞｯﾄﾀｲｾﾝ",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp 65535 (It can be given if an enemy is beaten)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 第３次スーパーロボット大戦　end */

/* コットン１００％　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COTTON 100%",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9 / Shot & Magic Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* コットン１００％　end */

/* 聖剣伝説３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SeikenDensetsu3 ",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Ruku Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 聖剣伝説３　end */

/* 聖剣伝説２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SeikenDensetsu 2",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Ruku Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 聖剣伝説２　end */

/* ロマンシングサガ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROMANCING SAGA  ",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold 9999 & Juel 99");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Not Battle (This Code Not Use Load Screen)");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Monster Level Minimum");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロマンシングサガ　end */

/* テイルズオブファンタジア　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TALES OF PHANTASIA",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gald Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Item Full");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* テイルズオブファンタジア　end */

/* 不思議のダンジョン２ 風来のシレン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FURAI NO SIREN",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Manpuke 100%");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 不思議のダンジョン２ 風来のシレン　end */

/* メタルマックス２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METALMAX 2",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max & Gold Max (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* メタルマックス２　end */

/* メタルマックスリターンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METAL MAX RETURNS",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Level Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* メタルマックスリターンズ　end */

/* トレジャーハンターＧ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾚｼﾞｬｰﾊﾝﾀｰG",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp 100");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* トレジャーハンターＧ　end */

/* スーパーファミコンウォーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER FAMICOM WARS",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max Red");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max Blue");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max Green");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max Yellow");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーファミコンウォーズ　end */

/* 幻獣旅団　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｹﾞﾝｼﾞｭｳﾘｮﾀﾞﾝ",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Mana Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 幻獣旅団　end */

/* ドラゴンボールＺ　超悟空伝　突撃編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DBZ TOTSUGEKIHEN",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Hp & Fighting Point Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンボールＺ　超悟空伝　突撃編　end */

/* ドラゴンボールＺ　超悟空伝　覚醒編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰｺﾞｸｳﾃﾞﾝ ｶｸｾｲﾍﾝ",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Hp & Fighting Point Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンボールＺ　超悟空伝　覚醒編　end */

/* 悪魔城ドラキュラ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AKUMAJO DRACULA",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life & Heart Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 悪魔城ドラキュラ　end */

/* アクスレイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AXELAY",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 255");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アクスレイ　end */

/* ガンハザード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GUN HAZARD",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Reward Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Bullet Max");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Hp Max");
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Item Full");
  }

		if (CheatNum==7)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ガンハザード　end */

/* フロントミッション　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾌﾛﾝﾄﾐｯｼｮﾝ",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Level Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Item Full");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* フロントミッション　end */

/* Pop'n ツインビー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POPN TWINBEE",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Pop'n ツインビー　end */

/* 超魔界村　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CHOHMAKAIMURA",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 36");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 超魔界村　end */

/* スーパーパンチアウト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super Punch-Out!!",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("CPU Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーパンチアウト　end */

/* 天地創造　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TENCHI-JPN",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Level Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 天地創造　end */

/* ロックマン７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROCKMAN 7  ",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロックマン７　end */

/* ロックマンＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X  ",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロックマンＸ　end */

/* ロックマン＆フォルテ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROCKMAN&FORTE",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロックマン＆フォルテ　end */

/* ドラゴンボール超武闘伝２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX SUPERBUTOUDEN2",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] All Player Use");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンボール超武闘伝２　end */

/* ドラゴンボール超武闘伝３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX SUPERBUTOUDEN3",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] All Player Use");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンボール超武闘伝３　end */

/* キャプテン翼Ｊ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｬﾌﾟﾃﾝﾂﾊﾞｻJ",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Score 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Time 0:00");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Score 99 & Time 0:00");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キャプテン翼Ｊ　end */

/* スラップスティック　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SLAP STICK 1 JPN",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スラップスティック　end */

/* イース３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WANDERERS FROM YS",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp & Hp & Ring & Gold Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* イース３　end */

/* 奇々怪界 謎の黒マントstart */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KIKIKAIKAI ",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 奇々怪界 謎の黒マントend */

/* 奇々怪界 月夜草子start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KIKIKAIKAI3",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 奇々怪界 月夜草子end */

/* コズモギャングザビデオ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COSMO GANG THE VIDEO",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 19");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* コズモギャングザビデオ　end */

/* ファイナルファイト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FIGHT",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイナルファイト　end */

/* ファイナルファイト２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾌｧｲﾅﾙ ﾌｧｲﾄ 2",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイナルファイト２　end */

/* ファイナルファイトタフ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FIGHT TOUGH",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイナルファイトタフ　end */

/* イース４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YS-4 MASK OF THE SUN",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Hp & Mp Full");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* イース４　end */

/* ドラゴンスレイヤー英雄伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGON SLAYER LEGEND1",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }
		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンスレイヤー英雄伝説　end */

/* ドラゴンボール　ハイパーディメンションstart */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGON BALL Z HD",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Life 999");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("COM Life 1");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンボール　ハイパーディメンションend */

/* 魔装機神　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MASOUKISHIN",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 魔装機神　end */

/* スーパーマリオRPG　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIO RPG",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Coin Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーマリオRPG　end */

/* ファイアーエンブレム　トラキア７７６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FIREEMBLEM5",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level (All Member)");
  }


		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }


		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイアーエンブレム　トラキア７７６　end */

/* ヘラクレスの栄光４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾍﾗｸﾚｽ4 ｶﾐｶﾞﾐｶﾗﾉｵｸﾘﾓﾉ",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }


		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }


		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ヘラクレスの栄光４　end */

/* タクティクスオウガ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Tactics Ogre",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Max Level (Denimu Only)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Move Max (Denimu Only)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* タクティクスオウガ end */

/* スターフォックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STAR FOX  ",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Bomb 16");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 10");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Energy Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Energy Max & Bomb 3");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スターフォックス　end */

/* 実況おしゃべりパロディウス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OSHABERI PARODIUS", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 実況おしゃべりパロディウス　end */

/* リーサルエンフォーサーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LETHAL ENFORCERS", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Life 99");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* リーサルエンフォーサーズ　end */

/* スパークスター　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPARKSTER", 9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スパークスター　end */

/* ＴＭＮＴ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T.M.N.T.    ",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＴＭＮＴ　end */

/* エストポリス伝記　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ESTPOLIS BIOGRAPHY I",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max & Many Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エストポリス伝記　end */

/* エストポリス伝記２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Estpolis Biography II",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Exp & Many Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エストポリス伝記２　end */

/* ファーランドストーリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FARLAND STORY",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファーランドストーリー　end */

/* 大貝獣物語　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KAIJU MONOGATARI1 SFC",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Exp & Many Pearl (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 大貝獣物語　end */

/* ミランドラ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾐﾗﾝﾄﾞﾗ",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Heart Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミランドラ　end */

/* ニンジャウォリアーズ　アゲイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NINJAWARRIORS AGAIN",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ニンジャウォリアーズ　アゲイン　end */

/* 新桃太郎伝説　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "NEW MOMOTARO DENSETSU",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 新桃太郎伝説　end */

/* ミスティックアーク　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MYSTIC ARK",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミスティックアーク　end */

/* ロードス島戦記　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾛｰﾄﾞｽﾄｳｾﾝｷ",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Exp & Many Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロードス島戦記　end */

/* ルドラの秘宝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RUDORA NO HIHOU",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Remainder Exp 0");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ルドラの秘宝　end */

/* ときめきメモリアル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TOKIMEKI MEMORIAL",17) == 0) 
 {
CheatNum++;

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Status Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Member Syoushindo Zero");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("It advances for one month");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("It returns for one month");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Shiori Fujisaki Love Max");
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Mio Kisaragi Love Max");
  }

		if (CheatNum==7)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Yuina Himoo Love Max");
  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Ayako Katagiri Love Max");
  }

		if (CheatNum==9)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Saki Nijino Love Max");
  }

		if (CheatNum==10)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Yukari Koshiki Love Max");
  }

		if (CheatNum==11)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Nozomi Kiyokawa Love Max");
  }

		if (CheatNum==12)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Mira Kagami Love Max");
  }

		if (CheatNum==13)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Yuko Asahina Love Max");
  }

		if (CheatNum==14)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Ai Mikihara Love Max");
  }

		if (CheatNum==15)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Yumi Saotome Love Max");
  }

		if (CheatNum==16)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Bungei Exp Max");
  }

		if (CheatNum==17)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Engeki Exp Max");
  }

		if (CheatNum==18)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Kagaku Exp Max");
  }

		if (CheatNum==19)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Bijyutsu Exp Max");
  }

		if (CheatNum==20)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Music Exp Max");
  }

		if (CheatNum==21)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Baseball Exp Max");
  }

		if (CheatNum==22)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Soccer Exp Max");
  }

		if (CheatNum==23)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Tennis Exp Max");
  }

		if (CheatNum==24)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Swimming Exp Max");
  }

		if (CheatNum==25)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Club Basketball Exp Max");
  }

		if (CheatNum==26)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ときめきメモリアル　end */

/* 半熟英雄　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HANJYUKU HERO",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Soldier Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Kirifuda Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Battle invincibility");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 半熟英雄　end */

/* ダービースタリオン９８　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DERBY STALLION 98",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダービースタリオン９８　end */

/* ダービースタリオン９６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DERBY STALLION 96",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダービースタリオン９６　end */

/* ダービースタリオン３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DERBY STALLION 3",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダービースタリオン３　end */

/* ダウンザワールド　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DOWN THE WORLD",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダウンザワールド　end */

/* 旧約　女神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｭｳﾔｸ･ﾒｶﾞﾐﾃﾝｾｲ",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money & Mag Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 旧約　女神転生　end */

/* フェーダ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Feda",4) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp 99 (Main member only)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* フェーダ　end */

/* ガンプル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GUNPLE",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ガンプル　end */

/* Ｇ．Ｏ．Ｄ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "G.O.D",5) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Exp & Many Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｇ．Ｏ．Ｄ　end */

/* ジ・アトラス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE ATLAS S_FAMICOM",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Funds Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ジ・アトラス　end */

/* ミリティア　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MILITIA",7) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("War Funds & Energy Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミリティア　end */

/* 超魔法大陸ＷＯＺＺ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾁｮｳﾏﾎｳﾀｲﾘｸWOZZ",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 超魔法大陸ＷＯＺＺ　end */

/* ドラゴンスレイヤー英雄伝説２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGON SLAYER LEGEND2",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンスレイヤー英雄伝説２　end */

/* ＳＤ機動戦士ガンダム２ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD ｷﾄﾞｳｾﾝｼ ｶﾞﾝﾀﾞﾑ2",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＤ機動戦士ガンダム２ end */

/* ＳＤ機動戦士ガンダム Ｖ作戦始動　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD ｷﾄﾞｳｾﾝｼ ｶﾞﾝﾀﾞﾑ V",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＤ機動戦士ガンダム Ｖ作戦始動　end */

/* ラグーン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LAGOON",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラグーン　end */

/* ファランクス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PHALANX",7) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life 3");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファランクス　end */

/* ヨッシーアイランド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YOSSY'S ISLAND",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("All Stage 100 Point (This code uses world 1-1)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Star Point 30 (Stage Clear Code Off)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ヨッシーアイランド　end */

/* スーパーファミリーテニス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾌｧﾐﾘｰ ﾃﾆｽ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Point 5-0 / 40-00");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Point 40-00");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーファミリーテニス　end */

/* スーパードンキーコング　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER DONKEY KONG  ", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパードンキーコング　end */

/* スーパードンキーコング２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER DONKEY KONG 2", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパードンキーコング２　end */

/* スーパードンキーコング３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER DONKEY KONG 3", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパードンキーコング３　end */

/* 幽遊白書　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU HAKUSHO  ", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 幽遊白書　end */

/* 熱血大陸バーニングヒーローズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾈｯｹﾂﾀｲﾘｸﾊﾞｰﾆﾝｸﾞﾋｰﾛｰｽﾞ", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp & Gold 65536");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 熱血大陸バーニングヒーローズ　end */

/* キャプテンコマンドー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CAPTAIN COMMANDO", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キャプテンコマンドー　end */

/* Ｘ－ＭＥＮ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "X-MEN", 5) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｘ－ＭＥＮ　end */

/* ドナルドダックのマウイマラード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAUI MALLARD", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドナルドダックのマウイマラード　end */

/* 忍者龍剣伝 巴　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NINJA RYUKENDEN TOMOE", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ninja Ryukenden 1 Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ninja Ryukenden 2 Life Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ninja Ryukenden 3 Life Max");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Ninja Ryukenden 1 Half Transparency");
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ninja Ryukenden 2 Half Transparency");
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ninja Ryukenden 3 Half Transparency");
  }

		if (CheatNum==7)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 忍者龍剣伝 巴　end */

/* スーパーボンバーマン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN   ", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーボンバーマン　end */

/* スーパーボンバーマン２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN2", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーボンバーマン２　end */

/* スーパーボンバーマン２　キャラバンstart */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBER2 CARAVAN", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーボンバーマン２　キャラバンend */

/* エルナード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ELNARD", 6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エルナード　end */

/* 伝説のオウガバトル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾃﾞﾝｾﾂﾉｵｳｶﾞﾊﾞﾄﾙ", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Master Player Status Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 伝説のオウガバトル　end */

/* デアラングリッサー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾃﾞｱ･ﾗﾝｸﾞﾘｯｻｰ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* デアラングリッサー　end */

/* ダンクエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DUNQUEST", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダンクエスト　end */

/* 初代熱血硬派くにおくん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｼｮﾀﾞｲ ﾈｯｹﾂ ｺｳﾊ ｸﾆｵｸﾝ", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 初代熱血硬派くにおくん　end */

/* 新・熱血硬派 くにおたちの挽歌　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｼﾝ ﾈｯｹﾂｺｳﾊ ｸﾆｵﾀﾁﾉﾊﾞﾝｶ", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 新・熱血硬派 くにおたちの挽歌　end */

/* Ｒ－ＴＹＰＥ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "R-TYPE 3", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｒ－ＴＹＰＥ３　end */

/* ＪＯＹ＆ＭＡＣ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JOE AND MAC", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＪＯＹ＆ＭＡＣ　end */

/* ＪＯＹ＆ＭＡＣ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JOE & MAC 2", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＪＯＹ＆ＭＡＣ３　end */

/* ファイターズヒストリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIGHTERS HISTORY  ", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイターズヒストリー　end */

/* ファイターズヒストリー　溝口危機一髪start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIGHTERS HISTORY 2", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイターズヒストリー　溝口危機一髪end */

/* リターンオブダブルドラゴン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RETURN OF DOUBLE DRAG", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* リターンオブダブルドラゴン　end */

/* コンバットライブス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COMBATRIBES", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Credit 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* コンバットライブス　end */

/* らんま１／２ 超技乱舞編　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA1/2 CHOUGIRANBU", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* らんま１／２ 超技乱舞編　end */

/* ソニックウイングス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SONIC WINGS", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Bomb 5");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility(Not Use Bomb)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ソニックウイングス　end */

/* 豪血寺一族　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GOUKETUJI ICHIZOKU", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 豪血寺一族　end */

/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER R-TYPE", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Type1)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Type2)");
  }
		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　end */

/* ルパン三世　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LUPIN3 DENSETUNOHIHOU", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ルパン三世　end */

/* ＳＤガンダム外伝 ナイトガンダム物語 大いなる遺産 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ﾅｲﾄｶﾞﾝﾀﾞﾑﾓﾉｶﾞﾀﾘ 1", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp & Gold 65535 (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＤガンダム外伝 ナイトガンダム物語 大いなる遺産 end */

/* ソニックブラストマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SONIC BLAST MAN", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max & Extra Punch 9");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ソニックブラストマン　end */

/* ソニックブラストマン２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SONIC BLASTMAN2", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max & Extra Punch 99");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ソニックブラストマン２　end */

/* ＧＯ　ＧＯ　アックマン start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GO GO ACKMAN", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＧＯ　ＧＯ　アックマン end */

/* ＧＯ　ＧＯ　アックマン ２start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOGO ACKMAN2", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＧＯ　ＧＯ　アックマン ２end */

/* ＧＯ　ＧＯ　アックマン ３start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOGO ACKMAN3", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＧＯ　ＧＯ　アックマン ３end */

/* 餓狼伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GAROU DENSETU", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 餓狼伝説　end */

/* 餓狼伝説２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAROUDENSETU2", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 餓狼伝説２　end */

/* 餓狼伝説スペシャル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAROUDENSETU SPECIAL", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 餓狼伝説スペシャル　end */

/* サムライスピリッツ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SAMURAI SPIRITS", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サムライスピリッツ　end */

/* キャメルトライ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CAMELTRY", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time 99.9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キャメルトライ　end */

/* カオスシード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CHAOS SEED ﾌｳｽｲｶｲﾛｳｷ", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* カオスシード　end */

/* マッスルボマー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MUSCLE BOMBER", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max (Single)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0 (Single)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max (Tag)");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0 (Tag)");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マッスルボマー　end */

/* マジックソード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAGICSWORD", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マジックソード　end */

/* キングオブドラゴンズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF DRAGONS", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キングオブドラゴンズ　end */

/* ナイツオブザラウンド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KNIGHTS OF THE ROUND", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ナイツオブザラウンド　end */

/* ストリートファイター２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Street Fighter 2",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ストリートファイター２　end */

/* ストリートファイター２　ターボ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Street Fighter2 Turbo",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ストリートファイター２　ターボ　end */

/* バスタード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC BASTARD!!",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バスタード　end */

/* スーパーボンバーマン３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Hu SUPER BOMBERMAN 3", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーボンバーマン３　end */

/* スーパーボンバーマン４　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN 4", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーボンバーマン４　end */

/* スーパーボンバーマン５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Hu SUPER BOMBERMAN 5", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーボンバーマン５　end */

/* ウルトラマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｳﾙﾄﾗﾏﾝ 1", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max & Power Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ウルトラマン　end */

/* ウルトラマンセブン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX URUTORASEBUN", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max & Power Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ウルトラマンセブン　end */

/* ドラゴンボール超武闘伝　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DRAGONBALLZ2",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] All Player Use");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンボール超武闘伝　end */

/* らんま１／２ 町内激闘編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RANMA1/2 PART1", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* らんま１／２ 町内激闘編　end */

/* らんま１／２ 爆裂乱闘編　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA1/2 PART2", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* らんま１／２ 爆裂乱闘編　end */

/* アンダーカバーコップ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "UNDERCOVERCOPS (JPN)",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アンダーカバーコップ　end */

/* ヘラクレスの栄光３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HERAKLES 3", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ヘラクレスの栄光　end */

/* バウンティーソード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾊﾞｳﾝﾃｨｿｰﾄﾞ1", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Master Player Level Up");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Not Down Hp/Sp Point (Battle Only)");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バウンティーソード　end */

/* ファイナルファンタジー　ミスティッククエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FF MYSTIC QUEST",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }
		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファイナルファンタジー　ミスティッククエスト　end */

/* 幽遊白書　特別篇　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU TOKUBETUHEN", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 幽遊白書　特別篇　end */

/* アルバートオデッセイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALBERT ODYSSEY",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }
		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アルバートオデッセイ　end */

/* アルバートオデッセイ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ALBERT ODYSSEY2",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Full Hp & Mp Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アルバートオデッセイ２　end */

/* であえ殿様 あっぱれ一番 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾃﾞｱｴﾄﾉｻﾏ ｱｯﾊﾟﾚｲﾁﾊﾞﾝ", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility & Fire Makimono Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* であえ殿様 あっぱれ一番 end */

/* ラッシングビート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RUSHING BEAT  ",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラッシングビート　end */

/* ラッシングビート乱　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RUSHING BEAT RAN",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラッシングビート乱　end */

/* ラッシングビート修羅　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RUSHING BEAT SYURA",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラッシングビート修羅　end */

/* 怒りの要塞 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "IKARI NO YOUSAI",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 怒りの要塞 end */

/* ミッキーのマジカルアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾐｯｷｰ ﾉ ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミッキーのマジカルアドベンチャー　end */

/* ミッキーのマジカルアドベンチャー２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ2",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミッキーのマジカルアドベンチャー２　end */

/* ミッキーのマジカルアドベンチャー３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ3",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミッキーのマジカルアドベンチャー３　end */

/* ミッキーマニア　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MICKEY MANIA",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミッキーマニア　end */

/* アラジン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALADDIN",7) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アラジン　end */

/* ピノキオ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Pinocchio",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピノキオ　end */

/* トイストーリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TOY STORY",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* トイストーリー　end */

/* がんばれゴエモン ゆき姫救出絵巻 (v1.0) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GANBARE GOEMON  ",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* がんばれゴエモン ゆき姫救出絵巻 (v1.0) end */

/* がんばれゴエモン ゆき姫救出絵巻 (v1.2) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ganbare goemon",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* がんばれゴエモン ゆき姫救出絵巻 (v1.2) end */

/* がんばれゴエモン２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GANBARE GOEMON 2",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* がんばれゴエモン２　end */

/* がんばれゴエモン３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "goemon 3",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* がんばれゴエモン３　end */

/* がんばれゴエモン きらきら道中　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "goemon 4",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* がんばれゴエモン きらきら道中　end */

/* ワンダープロジェクトJ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WONDERPROJECT J",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ワンダープロジェクトJ  end */

/* ４６億年物語　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "46OKUNEN MONOGATARI",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Evo Point Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ４６億年物語　end */

/* ブレインロード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BRAIN LORD",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ブレインロード　end */

/* カブキロックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KABUKI ROCKS",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* カブキロックス　end */

/* レディストーカー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LADY STALKER",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* レディストーカー　end */

/* ピクロスＮＰ１　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.1",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ１　end */

/* ピクロスＮＰ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.2",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ２　end */

/* ピクロスＮＰ３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.3",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ３　end */

/* ピクロスＮＰ４　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.4",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ４　end */

/* お絵かきロジック１　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "OEKAKILOGIC_01",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop & Heart 5");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* お絵かきロジック１　end */

/* お絵かきロジック２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "OEKAKILOGIC_02",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop & Heart 5");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* お絵かきロジック２　end */

/* マリオのピクロス　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER PICROSS",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マリオのピクロス　end */

/* カーヴィボウル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Kirby Bowl",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ball Max & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* カーヴィボウル　end */

/* パワー倉庫番　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POWER SOUKOBAN",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* パワー倉庫番　end */

/* 機動戦士ガンダム ＣＲＯＳＳ　ＤＩＭＥＮＳＩＯＮ　００７９　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CROSS DIMENSION 0079",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 機動戦士ガンダム ＣＲＯＳＳ　ＤＩＭＥＮＳＩＯＮ　００７９　end */

/* スーパーヴァリス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER VALIS",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーヴァリス　end */

/* 天使の詩　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾃﾝｼﾉｳﾀ",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 天使の詩　end */

/* ザ・ファイヤーメン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE FIREMEN     JAPAN",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ザ・ファイヤーメン　end */

/* ライズオブザロボッツ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RISE OF THE ROBOTS",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ライズオブザロボッツ　end */

/* Ｔ．Ｍ．Ｎ．Ｔ．ミュータントウォーリアーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T.M.N.T. MW",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｔ．Ｍ．Ｎ．Ｔ．ミュータントウォーリアーズ　end */

/* ツインビー レインボーベルアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "twinbee",7) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ツインビー レインボーベルアドベンチャー　end */

/* 負けるな魔剣道　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKERUNA MAKENDOU",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 負けるな魔剣道　end */

/* 負けるな魔剣道２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKERUNA! MAKENDO 2",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 負けるな魔剣道２　end */

/* クリスタルビーンズ　フロム　ダンジョンエクスプローラー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CRYSTAL BEANS",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life 255");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クリスタルビーンズ　フロム　ダンジョンエクスプローラー　end */

/* モータルコンバット　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MORTAL KOMBAT  ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* モータルコンバット　end */

/* モータルコンバット２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MORTAL KOMBAT II",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* モータルコンバット２　end */

/* ジャスティス・リーグ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JUSTICE LEAGUE",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ジャスティス・リーグ　end */

/* ピクロスＮＰ５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.5",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ５　end */

/* ドラゴンズマジック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONS MAGIC",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンズマジック　end */

/* 超原人　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER GENJIN  ",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 超原人　end */

/* 超原人２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER GENJIN 2",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 超原人２　end */

/* ＨＡＧＡＮＥ　鋼　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HAGANE  ",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＨＡＧＡＮＥ　鋼　end */

/* 鬼神童子ＺＥＮＫＩ烈闘雷伝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KISHINDOUJI ZENKI BAT",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 鬼神童子ＺＥＮＫＩ烈闘雷伝　end */

/* 鬼神童子ＺＥＮＫＩ電影雷舞　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ZENKI DENEIRAIBU",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 鬼神童子ＺＥＮＫＩ電影雷舞　end */

/* バットマンリターンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATMAN returns",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バットマンリターンズ　end */

/* リングにかけろ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾘﾝｸﾞﾆｶｹﾛ",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life max & Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* リングにかけろ　end */

/* スプリガンパワード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽﾌﾟﾘｶﾞﾝ･ﾊﾟﾜｰﾄﾞ",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 5");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スプリガンパワード　end */

/* アラビアンナイト　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｱﾗﾋﾞｱﾝﾅｲﾄ",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp & Gold 65536 (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アラビアンナイト　end */

/* ワイルドガンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WILD GUNS",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ワイルドガンズ　end */

/* ヴォルテックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VORTEX",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ヴォルテックス　end */

/* ゆうゆのクイズでＧＯ！ＧＯ！　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUYU NO QUIZ DE GO!GO",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Quiz Point 100%");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ゆうゆのクイズでＧＯ！ＧＯ！　end */

/* タイニートゥーンアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TINYTOON adventures",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* タイニートゥーンアドベンチャー　end */

/* 幽遊白書２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU HAKUSYO 2  ",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 幽遊白書２　end */

/* 同級生２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ﾄﾞｳｷｭｳｾｲ2",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Girls Rooms Complete");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 同級生２　end */

/* スーパーリアル麻雀４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾘｱﾙ ﾏｰｼﾞｬﾝ P4",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("My Point 99900");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーリアル麻雀４　end */

/* スーパーリアル麻雀５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾘｱﾙﾏｰｼﾞｬﾝP5",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("My Point 999900");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーリアル麻雀５　end */

/* おでかけレスターれれれのれ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ODEKAKE LESTER",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 3");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* おでかけレスターれれれのれ end */

/* Ｓ．Ｔ．Ｇ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STRIKE GUNNER",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｓ．Ｔ．Ｇ end */

/* バイオメタル start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BIO METAL",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バイオメタル　end */

/* ドラゴンボールＺ 超サイヤ人伝説  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DRAGONBALLZ1",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Hp Full & Ki Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンボールＺ 超サイヤ人伝説 end */

/* スペースバズーカ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPACE BAZOOKA",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Enemy Life Zero");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スペースバズーカ　end */

/* ヨッシーのロードハンティング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾖｯｼｰﾉﾛｰﾄﾞﾊﾝﾃｨﾝｸﾞ",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player Life Full & Shot Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ヨッシーのロードハンティング　end */

/* 美少女雀士スーチーパイ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUUCHIIPAI",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Point 0");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 美少女雀士スーチーパイ end */

/* キッドクラウンのクレイジーチェイス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Kid Klown",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キッドクラウンのクレイジーチェイス　end */

/* Ｐ－ＭＡＮ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Pｰﾏﾝ",4) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full & Half Transparency & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｐ－ＭＡＮ　end */

/* Ｇ２　ジェノサイド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GENOCIDE II",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｇ２　ジェノサイド　end */

/* なつきクライシスバトル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "NATSUKI CRISIS BATTLE",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* なつきクライシスバトル　end */

/* 美少女戦士セーラームーンＳ 場外乱闘！？主役争奪戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｾｰﾗｰﾑｰﾝ S ｼｭﾔｸｿｳﾀﾞﾂｾﾝ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full & Com Life 0");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 美少女戦士セーラームーンＳ 場外乱闘！？主役争奪戦　end */

/* 美少女戦士セーラームーンＳＵＰＥＲ Ｓ 全員参加！！主役争奪戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SailorMoonSuperS Vol2",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full & Com Life 0");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 美少女戦士セーラームーンＳＵＰＥＲ Ｓ 全員参加！！主役争奪戦　end */

/* 新機動戦記ガンダムＷ ＥＮＤＬＥＳＳ ＤＵＥＬ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GUNDAMW ENDLESSDUEL",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 新機動戦記ガンダムＷ ＥＮＤＬＥＳＳ ＤＵＥＬ　end */

/* 機動武闘伝Ｇガンダム start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFC GGUNDAM",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 機動武闘伝Ｇガンダム end */

/* ゲゲゲの鬼太郎 復活！天魔大王 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX GEGEGENOKITARO 1",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ゲゲゲの鬼太郎 復活！天魔大王 end */

/* 機動戦士Ｖガンダム start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX VｰGUNDAM",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 機動戦士Ｖガンダム end */

/* ろくでなしＢＬＵＥＳ 対決！東京四天王 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROKUDENASI BLUES",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ろくでなしＢＬＵＥＳ 対決！東京四天王 end */

/* 幕末降臨伝ＯＮＩstart */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "S-ONI2",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp 65535");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 幕末降臨伝ＯＮＩend */

/* 龍虎の拳　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RYUUKO NO KEN",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 龍虎の拳　end */

/* 龍虎の拳２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RYUUKONOKEN2",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 龍虎の拳２　end */

/* ワールドヒーローズ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WORLD HEROES 2",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ワールドヒーローズ２　end */

/* 美少女戦士セーラームーン start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFC ﾋﾞｼｮｳｼﾞｮｾﾝｼ ｾ_ﾗ_ﾑ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 美少女戦士セーラームーン end */

/* 美少女戦士セーラームーンＲ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFC SAILORMOON R",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 美少女戦士セーラームーンＲ end */

/* 超兄貴 爆烈乱闘篇 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｱﾆｷ･ﾊﾞｸﾚﾂ",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 超兄貴 爆烈乱闘篇 end */

/* チョップリフター３ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Choplifter III",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* チョップリフター３ end */

/* スーパーファミリーゲレンデ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾌｧﾐﾘｰ ｹﾞﾚﾝﾃﾞ",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Goal");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーファミリーゲレンデ　end */

/* ワールドヒーローズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WORLD HEROES   ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ワールドヒーローズ　end */

/* 少年忍者サスケ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SHONEN NINJA SASUKE",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 少年忍者サスケ　end */

/* 激突弾丸自動車決戦 バトルモービル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE MOBILE",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 激突弾丸自動車決戦 バトルモービル　end */

/* 魔神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "M A J I N T E N S E I",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Leader Exp 65534");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Money & Mag Max (Battle End)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 魔神転生　end */

/* 魔神転生２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾏ ｼﾞﾝ ﾃ ﾝ ｾ ｲ 2",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp 100 (Battle End)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Money & Mag Max (Battle End)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 魔神転生２　end */

/* 制服伝説プリティーファイター　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PRETTY FIGHTER", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 制服伝説プリティーファイター　end */

/* 妖怪バスター ルカの大冒険　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YOUKAI BUSTER RUKA",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 妖怪バスター ルカの大冒険　end */

/* 神聖紀オデッセリア２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ODYSSELYA2",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 神聖紀オデッセリア２　end */

/* 神聖紀オデッセリア start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ODYSSELYA   ",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 神聖紀オデッセリア end */

/* 花の慶次 雲の彼方に　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾊﾅ ﾉ ｹｲｼﾞ ｸﾓ ﾉ ｶﾅﾀﾆ", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 花の慶次 雲の彼方に　end */

/* バトルタイクーン ＦＬＡＳＨ ＨＩＤＥＲＳ ＳＦＸ 　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BATTLE TYCOON", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バトルタイクーン ＦＬＡＳＨ ＨＩＤＥＲＳ ＳＦＸ 　end */

/* スーパーアレスタ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ALESTE",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーアレスタ　end */

/* ＧＳ美神 除霊師はナイスバディ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GS MIKAMI",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＧＳ美神 除霊師はナイスバディ　end */

/* キャラバンシューティングコレクション　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Shooting Collection",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Star Soldier)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full (Hector 87)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Starforce)");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キャラバンシューティングコレクション　end */

/* ＳＤザ・グレイトバトル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD THE GREATBATTLE", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＤザ・グレイトバトル　end */

/* ラストファイターツイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LAST FIGHTER TWIN", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラストファイターツイン　end */

/* ザ・グレイトバトル３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 3", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ザ・グレイトバトル３　end */

/* ザ・グレイトバトル４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 4", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ザ・グレイトバトル４　end */

/* ザ・グレイトバトル５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 5", 17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ザ・グレイトバトル５　end */

/* ザ・グレイトバトル外伝２ 祭りだワッショイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｻﾞ･ｸﾞﾚｲﾄﾊﾞﾄﾙ ｶﾞｲﾃﾞﾝ 2", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ザ・グレイトバトル外伝２ 祭りだワッショイ　end */

/* ＭＩＧＨＴＹ　ＭＯＲＰＨＩＮ　ＰＯＷＥＲ　ＲＡＮＧＥＲＳ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POWER RANGERS 1", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＭＩＧＨＴＹ　ＭＯＲＰＨＩＮ　ＰＯＷＥＲ　ＲＡＮＧＥＲＳ　end */

/* 北斗の拳６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HOKUTO NO KEN 6", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 北斗の拳６　end */

/* 北斗の拳７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HOKUTO NO KEN 7", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 北斗の拳７　end */

/* スキーパラダイスＷＩＴＨスノーボード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SKI PARADISE", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スキーパラダイスＷＩＴＨスノーボード　end */

/* ＵＦＯ仮面 ヤキソバン ケトラーの黒い陰謀　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "UFO KAMEN YAKISOBAN", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＵＦＯ仮面 ヤキソバン ケトラーの黒い陰謀　end */

/* 鉄腕アトム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Tetsuwan Atom", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 鉄腕アトム　end */

/* マジカル ポップン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾏｼﾞｶﾙﾎﾟｯﾌﾟﾝ", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マジカル ポップン　end */

/* スーパータリカン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾀﾘｶﾝ", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパータリカン　end */

/* ＳＵＰＥＲ Ｅ．Ｄ．Ｆ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER E.D.F.", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＵＰＥＲ Ｅ．Ｄ．Ｆ　end */

/* デッド・ダンス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEAD DANCE", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* デッド・ダンス　end */

/* アルカノイド Ｄｏｈ Ｉｔ Ａｇａｉｎ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ARKANOID DOH IT AGAIN",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Stage Clear");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アルカノイド Ｄｏｈ Ｉｔ Ａｇａｉｎ　end */

/* 弁慶外伝 沙の章　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BENKEI -SUNA-",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max & Sen Max (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 弁慶外伝 沙の章　end */

/* 魔獣王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAJYUUOU", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 魔獣王　end */

/* バトルブレイズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE BLAZE", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バトルブレイズ　end */

/* パワーアスリート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Power ATHLETE", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* パワーアスリート　end */

/* あしたのジョー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ASHITANO JOE", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* あしたのジョー　end */

/* 松村邦洋伝 最強の歴史をぬりかえろ！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MATSUMURAKUNIHIRODEN", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 松村邦洋伝 最強の歴史をぬりかえろ！　end */

/* 紫炎 ザ・ブレイドチェイサー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SHIEN THE BLADE CHASE", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 紫炎 ザ・ブレイドチェイサー　end */

/* キング・オブ・モンスターズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KING OF THE MONSTERS ", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キング・オブ・モンスターズ　end */

/* キング・オブ・モンスターズ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF THE MONSTERS2", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キング・オブ・モンスターズ２　end */

/* ＳＵＰＥＲ Ｖ．Ｇ ヴァリアブル・ジオ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super V.G.", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＵＰＥＲ Ｖ．Ｇ ヴァリアブル・ジオ　end */

/* サンダースピリッツ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THUNDER SPIRITS", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サンダースピリッツ　end */

/* サイバリオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SYVALION", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サイバリオン　end */

/* バトルマスター 究極の戦士たち　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE MASTER", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バトルマスター 究極の戦士たち　end */

/* 大仁田厚 ＦＭＷ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FMW       ", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 大仁田厚 ＦＭＷ　end */

/* 魔法騎士レイアース　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RAYEARTH",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Many Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 魔法騎士レイアース　end */

/* ＣＡＣＯＭＡ　ＫＮＩＧＨＴ　カコマナイト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CACOMA KNIGHT", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＣＡＣＯＭＡ　ＫＮＩＧＨＴ　カコマナイト　end */

/* クレヨンしんちゃん 嵐を呼ぶ園児　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｸﾚﾖﾝｼﾝﾁｬﾝ ", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クレヨンしんちゃん 嵐を呼ぶ園児　end */

/* クレヨンしんちゃん２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｸﾚﾖﾝｼﾝﾁｬﾝ2", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クレヨンしんちゃん２　end */

/* 仮面ライダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｶﾒﾝﾗｲﾀﾞｰ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 仮面ライダー　end */

/* マジンガーＺ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ﾏｼﾞﾝｶﾞｰZ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マジンガーＺ　end */

/* 甲竜伝説ヴィルガスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｳﾞｨﾙｶﾞｽﾄ 1",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 甲竜伝説ヴィルガスト　end */

/* ピクロスＮＰ６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.6",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ６　end */

/* トラバース　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TRAVERSE",8) == 0) 
 {
CheatNum++;

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* トラバース　end */

/* Ｆ－ＺＥＲＯ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "F-ZERO  ", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Fuel Full & Turbo Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｆ－ＺＥＲＯ　end */

/* レナス１　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LENNUS  ",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* レナス１　end */

/* レナス２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Lennus 2",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* レナス２　end */

/* 豪槍神雷伝説 武者「ＭＵＳＹＡ」　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MUSYA   ", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 豪槍神雷伝説 武者「ＭＵＳＹＡ」　end */

/* エルファリア２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ELFARIA2", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エルファリア２　end */

/* クロックタワー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CLOCK TOWER SFX", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クロックタワー　end */

/* イース５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Ys5   ",6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* イース５　end */

/* イース５ エキスパート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Ys5EXPERT",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* イース５エキスパート　end */

/* 機動装甲ダイオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DION    ", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 5 & Bomb 3");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 機動装甲ダイオン　end */

/* スペースインベーダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPACE INVADERS",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スペースインベーダー　end */

/* ピクロスＮＰ７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.7",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ７　end */

/* ファーランドストーリー２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FARLANDSTORY2",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp & Gold Max (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファーランドストーリー２　end */

/* バトルロボット烈伝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾊﾞﾄﾙﾛﾎﾞｯﾄ ﾚﾂﾃﾞﾝ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Apple & Energy Point Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バトルロボット烈伝　end */

/* デュアルオーブ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DUAL ORB     ",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp & Gold Max (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* デュアルオーブ　end */

/* デュアルオーブ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DUAL ORB II",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Many Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* デュアルオーブ２　end */

/* デスブレイド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEATH BRADE ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* デスブレイド　end */

/* マグナブラバン 遍歴の勇者　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAGNA BRABAN",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マグナブラバン 遍歴の勇者　end */

/* ダイナウォーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DINOSAURS (J)", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full & Half Transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダイナウォーズ　end */

/* ニトロパンクス マイトヘッズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NITROPUNKS (JAPAN)", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ニトロパンクス マイトヘッズ　end */

/* がんばれ大工の源さん　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HAMMERIN' HARRY (JPN)", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* がんばれ大工の源さん　end */

/* プロック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PLOK    ", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* プロック　end */

/* ダライアス・フォース　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DARIUS FORCE", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Stage Clear Code Off)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダライアス・フォース　end */

/* ダライアス・ツイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DARIUS TWIN", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダライアス・ツイン　end */

/* ブレイゾン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BLAZEON   ", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ブレイゾン　end */

/* 機甲警察メタルジャック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METAL JACK  ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 機甲警察メタルジャック　end */

/* 美食戦隊 薔薇野郎　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BARAYAROU   ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 美食戦隊 薔薇野郎　end */

/* レンダリング・レンジャーＲ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RENDERING RANGER R2", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* レンダリング・レンジャーＲ２　end */

/* 迦楼羅王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｶﾙﾗｵｳ     ", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Half Transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 迦楼羅王　end */

/* ジェリーボーイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JERRY BOY   ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Half Transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ジェリーボーイ　end */

/* 飛龍の拳Ｓ ＧＯＬＤＥＮ ＦＩＧＨＴＥＲ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOLDEN FIGHTER", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 飛龍の拳Ｓ ＧＯＬＤＥＮ ＦＩＧＨＴＥＲ end */

/* 飛龍の拳Ｓ ＨＹＰＥＲ ＶＥＲＳＩＯＮ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HIRYU NO KEN HYPER", 18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 飛龍の拳Ｓ ＨＹＰＥＲ ＶＥＲＳＩＯＮ end */

/* ＳＤ飛龍の拳 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD HIRYU NO KEN", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＤ飛龍の拳 end */

/* ゴーストチェイサー電精　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GHOST CHASER DENSEI", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ゴーストチェイサー電精　end */

/* ピクロスＮＰ８　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.8",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ピクロスＮＰ８　end */

/* 魔陀羅２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MORYO SENKI MADARA 2",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold 65535 (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 魔陀羅２　end */

/* ダークロウ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ASCII DARK LAW",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ダークロウ　end */

/* ソリッドランナー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｿﾘｯﾄﾞﾗﾝﾅｰ",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ソリッドランナー　end */

/* ＳＵＰＥＲ ＰＡＮＧ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER PANG",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Bubble Stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＵＰＥＲ ＰＡＮＧ　end */

/* 押忍！！ 空手部　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OSSU!! KARATEBU",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 押忍！！ 空手部　end */

/* サンサーラナーガ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Sansa 2   ",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Exp 65535");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サンサーラナーガ２　end */

/* インディ・ジョーンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INDIANA JONES GREAT", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Half Transparency & Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* インディ・ジョーンズ　end */

/* タイムコップ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Time Cop Japan", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Half Transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* タイムコップ　end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　一年戦争記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-A", 14) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　一年戦争記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　グリプス戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-B", 14) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　グリプス戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　アクシズ戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-C", 14) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　アクシズ戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　バビロニア建国戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-D", 14) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　バビロニア建国戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　ザンスカール戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-E", 14) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　ザンスカール戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　コロニー格闘記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-F", 14) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　コロニー格闘記end */

/* ラスベガスドリーム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LAS VEGAS DREAM",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max ($9999998)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラスベガスドリーム　end */

/* サイボーグ００９　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBORG 009",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] HP & SP Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サイボーグ００９　end */

/* スーパービックリマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER BIKKURIMAN",16)== 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] COM Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパービックリマン　end */

/* すーぱーぷよぷよ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER PUYOPUYO  ",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* すーぱーぷよぷよ　end */

/* すーぱーぷよぷよ通　＆　すーぱーぷよぷよ通リミックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾌﾟﾖﾌﾟﾖﾂｳ",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* すーぱーぷよぷよ通　＆　すーぱーぷよぷよ通リミックス　end */

/* ファーストサムライ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FIRST SAMURAI", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ファーストサムライ　end */

/* キン肉マン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｷﾝﾆｸﾏﾝ 1", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] COM Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* キン肉マン　end */

/* スーパーバレー２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾊﾞﾚｰ2", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Point 14-0");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーバレー２　end */

/* ハイパーゾーン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HYPER ZONE", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Power Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ハイパーゾーン　end */

/* ドラゴンナイト４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGON KNIGHT 4", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Item Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラゴンナイト４　end */

/* サイバーナイト２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBER KNIGHT 2", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max & LP Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] LP & EP Max (This Code Battle Only)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サイバーナイト２　end */

/* サイバーナイト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBER KNIGHT  ", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Master Player Nouryoku Point (Start Only)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サイバーナイト　end */

/* すーぱー忍者くん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER NINJA KUN", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Half Transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* すーぱー忍者くん　end */

/* エキゾーストヒート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "EXHAUST HEAT  ", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エキゾーストヒート　end */

/* スーパーマリオカート　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER MARIO KART", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Item Box Thunder");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーマリオカート　end */

/* 真・女神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY  ", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Mag & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 真・女神転生　end */

/* 大貝獣物語２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DAIKAIJYUMONOGATARI2", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 大貝獣物語２　end */

/* エアーマネージメント　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｴｱｰﾏﾈｼﾞﾒﾝﾄ･ｵｵｿﾞﾗﾆｶｹﾙ", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エアーマネージメント　end */

/* エアーマネージメント２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｴｱｰﾏﾈｼﾒﾝﾄ2･ｴｳｸｳｵｳｦﾒｻｾ", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エアーマネージメント２　end */

/* 南国少年パプワくん start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NANGOKUSYONEN PAPUWA", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 南国少年パプワくん end */

/* ハーメルンのバイオリン弾き start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HARMELUNNOBAIOLINHIKI", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ハーメルンのバイオリン弾き end */

/* ツヨシしっかりしなさい 対戦ぱずるだま　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "tsuyoshi pazurudama",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ツヨシしっかりしなさい 対戦ぱずるだま　end */

/* コラムス　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "COLUMNS  ",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* コラムス　end */

/* マジカルドロップ２　/ マジカルドロップ２　文化放送版　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MAGICAL DROP 2",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マジカルドロップ２　/ マジカルドロップ２　文化放送版　end */

/* ロックマンＸ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X2",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロックマンＸ２　end */

/* ロックマンＸ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X3",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロックマンＸ３　end */

/* デザエモン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEZAEMON", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility & Bomb 5");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* デザエモン　end */

/* 提督の決断２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TEITOKU NO KETSUDAN 2",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Status Up (Japan)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Status Up (Usa)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 提督の決断２　end */

/* スーパーＨＱ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER H.Q.  ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time 90 & Turbo 3 & Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーＨＱ　end */

/* 雷電伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RAIDEN DENSETSU", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 3 & Bomb 3 & Wepon Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 雷電伝説　end */

/* 拳闘王 ワールドチャンピオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KENTOUOU WORLDCHAMPIO", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Punch Point 6 & Com Punch Point 0");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 拳闘王 ワールドチャンピオン　end */

/* ロックンロールレーシング start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCK N  ROLL RACING", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ロックンロールレーシング end */

/* Ｒ．Ｐ．Ｍ Ｒａｃｉｎｇ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RPM RACING  ", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｒ．Ｐ．Ｍ Ｒａｃｉｎｇ end */

/* スーパーファイヤープロレスリングＸ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIRE PROWRESTLING X", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Edit Point Free");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーファイヤープロレスリングＸ end */

/* スーパーファイヤープロレスリングＸプレミアム start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFPX PREMIUM version", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Edit Point Free");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーファイヤープロレスリングＸプレミアム end */

/* フライングヒーロー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FLYING HERO BUGYURU",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility & Bomb 05");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Bomb 05");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* フライングヒーロー　end */

/* 真・女神転生２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY 2", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Mag & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 真・女神転生２　end */

/* 真・女神転生if　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY X", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Mag & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 真・女神転生if　end */

/* ゴジラ怪獣大決戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｺﾞｼﾞﾗ ｶｲｼﾞｭｳﾀﾞｲｹｯｾﾝ",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full & Com Life 0");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ゴジラ怪獣大決戦　end */

/* 鬼塚 勝也 スーパーヴァーチャルボクシング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER VIRTUAL BOXING",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life full & Com Life 0");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 鬼塚 勝也 スーパーヴァーチャルボクシング　end */

/* 遊人 雀獣学園２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JANJYU GAKUEN 2", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] State Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 遊人 雀獣学園２　end */

/* レッキングクルー９８　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GK-WRECKING CREW", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* レッキングクルー９８　end */

/* テトリス バトル外伝 武闘外伝　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TETRIS BATTLE GAIDEN", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* テトリス バトル外伝 武闘外伝　end */

/* どっすん！ 岩石バトル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾞｯｽﾝ ｶﾞﾝｾｷ ﾊﾞﾄﾙ", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* どっすん！ 岩石バトル　end */

/* レッスルマニア・ジ・アーケードゲーム　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WRESTLEMANIA  ", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* レッスルマニア・ジ・アーケードゲーム　end */

/* Ｔ２ ザ・アーケードゲーム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T2 ARCADE  ", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max & Gun Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｔ２ ザ・アーケードゲーム　end */

/* つっぱり大相撲 立身出世編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾂｯﾊﾟﾘ ｵｵｽﾞﾓｳ ﾘｯｼﾝｼｭｯｾ", 21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Com Life 0");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* つっぱり大相撲 立身出世編　end */

/* すぱぽーん　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｽﾊﾟﾎﾟｰﾝ   ", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 3 & Star Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* すぱぽーん　end */

/* すぱぽーんＤＸ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｽﾊﾟﾎﾟｰﾝ DX", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 3 & Star Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* すぱぽーんＤＸ　end */

/* 超時空要塞マクロス スクランブルバルキリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "shooting macross", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 超時空要塞マクロス スクランブルバルキリー　end */

/* Ｍｒ．ＤＯ！　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Mr.Do!  ", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｍｒ．ＤＯ！　end */

/* サイコドリーム　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Psycho dream", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility & Flash Attack & Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サイコドリーム　end */

/* ラストバイブル３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LAST BIBLE 3", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Level Up Point Lock");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラストバイブル３　end */

/* スーパー競輪　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ｹｲﾘﾝ", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパー競輪　end */

/* クラッシュ・ダミー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INCRED. CRASH DUMMIES",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クラッシュ・ダミー　end */

/* バーチャルバート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VIRTUAL BART",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バーチャルバート　end */

/* スターゲート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STARGATE",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The half transparency");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スターゲート　end */

/* 戦国伝承　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SENGOKU DENSYO",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 戦国伝承　end */

/* サイドポケット　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SIDE POCKET",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Ball 16");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サイドポケット　end */

/* 大相撲魂　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OZUMOU SPIRIT",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Tairyoku Max (1P)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Tairyoku Max (2P)");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 大相撲魂　end */

/* Ｗｏｌｆｅｎｓｔｅｍ３Ｄ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WOLFENSTEIN 3D",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life 100%");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｗｏｌｆｅｎｓｔｅｍ３Ｄ　end */

/* くにおくんのドッジボールだよ全員集合　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｸﾆｵｸﾝﾉ ﾄﾞｯｼﾞﾎﾞ-ﾙ",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* くにおくんのドッジボールだよ全員集合　end */

/* ゼロヨンチャンプＲＲ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｾﾞﾛﾖﾝﾁｬﾝﾌﾟ ﾀﾞﾌﾞﾙｱｰﾙ",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ゼロヨンチャンプＲＲ　end */

/* ゼロヨンチャンプＲＲ－Ｚ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｾﾞﾛﾖﾝﾁｬﾝﾌﾟRRZ",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ゼロヨンチャンプＲＲ－Ｚ　end */

/* ウイニングポスト　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Winning Post  ",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ウイニングポスト　end */

/* ウイニングポスト２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Winning Post 2",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ウイニングポスト２　end */

/* ウィニングポスト2 プログラム９６ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WinningPost2ﾌﾟﾛｸﾞﾗﾑ96",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ウィニングポスト2 プログラム９６ end */

/* クラシックロード start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CLASSIC ROAD  ",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クラシックロード end */

/* クラシックロード２ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CLASSIC ROAD 2",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* クラシックロード２ end */

/* ジョジョの奇妙な冒険　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER FAMICOM JOJO",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ジョジョの奇妙な冒険　end */

/* エメラルドトラゴン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "EMERALD DRAGON",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp (Battle End)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Not Battle");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エメラルドドラゴン　end */

/* スターオーシャン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Star Ocean",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スターオーシャン　end */

/* スマッシュＴＶ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SMASH T.V.",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スマッシュＴＶ　end */

/* レボリューションＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REVOLUTION X",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P & 2P Recode 999 & Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* レボリューションＸ　end */

/* エイリアン３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALIEN-3",7) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Gun Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* エイリアン３　end */

/* ドラッキーの Ａりーぐさっかー （イマジニアズームブランド）start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "A LEAGUE SOCCER",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Point 99 & Time 0:00");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラッキーの Ａりーぐさっかー （イマジニアズームブランド）end */

/* ドラッキーの 動物スポ根 草やきう （イマジニアズームブランド）start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DORAKEY NO KUSAYAKIU",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Point 99 & 2 Out");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラッキーの 動物スポ根 草やきう （イマジニアズームブランド）end */

/* ドラッキーのパズルツアー９４ （イマジニアズームブランド）start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DOLUCKY PUZZLE TOUR",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Bomb 03");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player Win");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ドラッキーのパズルツアー９４ （イマジニアズームブランド）end */

/* 放課後 ｉｎ Ｂｅｐｐｉｎ 女学院　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AFTER SCHOOL",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 放課後 ｉｎ Ｂｅｐｐｉｎ 女学院　end */

/* おとぼけ忍者コロシアム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｵﾄﾎﾞｹﾆﾝｼﾞｬｺﾛｼｱﾑ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* おとぼけ忍者コロシアム　end */

/* スーパーキックボクシング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER KICK BOXING",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーキックボクシング　end */

/* スーパーウルトラ ベースボール　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ULTRA BASEBALL",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Edit Point Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパーウルトラ ベースボール　end */

/* ウルトラベースボール実名版　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ULTRA BASEBALL2  ",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Edit Point Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ウルトラベースボール実名版　end */

/* 風のシルフィード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KAZENOSYLPHID",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 風のシルフィード　end */

/* 横綱物語　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YOKOZUNAMONOGATARI",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 横綱物語　end */

/* アニマル武乱伝 ブルータル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BRUTAL    ",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アニマル武乱伝 ブルータル　end */

/* ストーンプロテクターズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STONE PROTECTORS",16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ストーンプロテクターズ　end */

/* 中野浩一監修 競輪王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KEIRINOH    ",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 中野浩一監修 競輪王　end */

/* プロ野球 熱闘パズルスタジアム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PUZZLE STADIUM",14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* プロ野球 熱闘パズルスタジアム　end */

/* 炎の闘球児ドッジ弾平　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾞｯｼﾞﾀﾞﾝﾍﾟｲ",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 炎の闘球児ドッジ弾平　end */

/* サーク　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "XAK 1  ",7) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold Max");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サーク　end */

/* 必殺パチンココレクション　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ 1 ﾌｼﾞ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("CR - 999900");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 必殺パチンココレクション　end */

/* 必殺パチンココレクション２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ 2 ﾌｼﾞ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("CR - 99999900");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 必殺パチンココレクション２　end */

/* 必殺パチンココレクション３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ3ﾀﾞｲｲﾁ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("CR - 500000000");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 必殺パチンココレクション３　end */

/* 必殺パチンココレクション４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ4ｷｮｳﾗｸ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("CR - 999999900");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 必殺パチンココレクション４　end */

/* ポポイっとへべれけ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾎﾟﾎﾟｲｯﾄ ﾍﾍﾞﾚｹ",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ポポイっとへべれけ　end */

/* へべれけのおいしいパズルはいりませんか　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HEBEREKE NO PUZZLE",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Time Stop");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* へべれけのおいしいパズルはいりませんか　end */

/* へべれけのぽぷーん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HEBEREKE NO POPUN",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* へべれけのぽぷーん　end */

/* Ｃｕ－Ｏｎ－Ｐａ ＳＦＣ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Cu-On-Pa SFC",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Stage Clear");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ｃｕ－Ｏｎ－Ｐａ ＳＦＣ　end */

/* ジグザグキャット　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ZIG ZAG CAT",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 5");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ジグザグキャット　end */

/* だるま道場　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾀﾞﾙﾏﾄﾞｳｼﾞｮｳ",11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Timer Full");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Remainder 9 hand");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* だるま道場　end */

/* 実況パワープロレスリング９６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JIKKYOU-PROWRESTLING",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Waza Point Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Jump 1996-3 (First Month)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Jump 2001-3 (Lats Month)");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 実況パワープロレスリング９６　end */

/* イデアの日　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "IDEA NO HI",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* イデアの日　end */

/* アクロバットミッション　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ACROBAT MISSION",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* アクロバットミッション　end */

/* ターフヒーロー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TURF HERO",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ターフヒーロー　end */

/* ソードマニアック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SWORD MANIAC",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ソードマニアック　end */

/* らんま１／２ 奥義邪暗拳　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RANMA1/2 OUGIJAANKEN",20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* らんま１／２ 奥義邪暗拳　end */

/* ラブクエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LOVE QUEST",10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Exp Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ラブクエスト　end */

/* 武豊Ｇ１メモリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾀｹﾕﾀｶ G1ﾒﾓﾘｰ",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money 9000000000");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 武豊Ｇ１メモリー　end */

/* バトルトード イン バトルマニアック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BT IN BATTLEMANIACS",19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Life Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* バトルトード イン バトルマニアック　end */

/* パワー オブ ザ ハイアード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Power of the Hired",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Neina & dino Exp 100");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* パワー オブ ザ ハイアード　end */

/* 対決！！ ブラスナンバーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BRASS NUMBERS",13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 対決！！ ブラスナンバーズ　end */

/* ＳＡＮＫＹＯ Ｆｅｖｅｒ！ フィーバー！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SANKYO Fever! ﾌｨｰﾊﾞｰ!",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold 999900");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＳＡＮＫＹＯ Ｆｅｖｅｒ！ フィーバー！　end */

/* 京楽・三洋・豊丸　Ｐａｒｌｏｒ！　パーラー！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!  ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold 2000000");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 京楽・三洋・豊丸　Ｐａｒｌｏｒ！　パーラー！　end */

/* 京楽・三洋・豊丸・大一・マルホン　Ｐａｒｌｏｒ！　パーラー！２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!2 ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold 2000000");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 京楽・三洋・豊丸・大一・マルホン　Ｐａｒｌｏｒ！　パーラー！２　end */

/* 京楽・三洋・豊丸・奥村・大一・マルホン　Ｐａｒｌｏｒ！パーラー！４ＣＲ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!IV CR",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold 2000000");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 京楽・三洋・豊丸・奥村・大一・マルホン　Ｐａｒｌｏｒ！パーラー！４ＣＲ　end */

/* 京楽・三洋・豊丸・奥村・太陽　Ｐａｒｌｏｒ！パーラー！３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!3 ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold 2000000");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 京楽・三洋・豊丸・奥村・太陽　Ｐａｒｌｏｒ！パーラー！３　end */

/* 京楽・三洋・マルホン　Ｐａｒｌｏｒ！パーラー！５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!5 ",15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Gold 2000000");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 京楽・三洋・マルホン　Ｐａｒｌｏｒ！パーラー！５　end */

/* サラブレッドブリーダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｻﾗﾌﾞﾚｯﾄﾞ ﾌﾞﾘｰﾀﾞｰ  ",18) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サラブレッドブリーダー　end */

/* サラブレッドブリーダー２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｻﾗﾌﾞﾚｯﾄﾞ ﾌﾞﾘｰﾀﾞｰ2",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サラブレッドブリーダー２　end */

/* サラブレッドブリーダー３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THOROUGHBRED BREEDER3",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* サラブレッドブリーダー３　end */

/* シヴィライゼーション 世界七大文明　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CIVILIZATION",12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Many Money");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Science point 9999");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* シヴィライゼーション 世界七大文明　end */

/* 天外魔境ZERO start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HU TENGAI MAKYO ZERO ",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold Max (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 天外魔境ZERO end */

/* 天外魔境ZERO 少年ジャンプの章 start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "JUMP TENGAIMAKYO ZERO",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many Exp & Gold Max (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 天外魔境ZERO 少年ジャンプの章 end */

/* ガンフォース　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GUNFORCE", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ガンフォース　end */

/* ３次元格闘ボールズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Ballz  ", 6) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] COM Life Zero");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ３次元格闘ボールズ　end */

/* スーファミターボ専用　激走戦隊カーレンジャー　全開！レーサー戦士start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], " CAR RANGEAR", 11) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Parts Point Max");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　激走戦隊カーレンジャー　全開！レーサー戦士end */

/* スーファミターボ専用　美少女戦士セーラームーン　セーラースターズ　ふわふわパニック２start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "ｾｰﾗｰｽﾀｰｽﾞﾌﾜﾌﾜ2", 14) == 0))
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }
 }
/* スーファミターボ専用　美少女戦士セーラームーン　セーラースターズ　ふわふわパニック２end */

/* マリオペイント　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MARIOPAINT", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Player 3 (Flyswatter Games)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* マリオペイント　end */

/* ハロー! パックマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾊﾛｰ!ﾊﾟｯｸﾏﾝ", 10) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Power food 3");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ハロー! パックマン　end */

/* スーパー大相撲 熱戦大一番　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾈｯｾﾝｵｵｲﾁﾊﾞﾝ", 11) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Win");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* スーパー大相撲 熱戦大一番　end */

/* カービィのきらきらきっず　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KIRBY NO KIRA KIZZU", 19) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1Player 29-chains Combo");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* カービィのきらきらきっず　end */

/* ＺＯＯっと 麻雀！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ZOO TTO MAHJONG!", 16) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Point 999900");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ＺＯＯっと 麻雀！　end */

/* ミニ四駆レッツ＆ゴー！！ ＰＯＷＥＲ ＷＧＰ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MINI4KU LETS&GO WGP2", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Bakuretsu Power Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Special Bakuretsu Power Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ミニ四駆レッツ＆ゴー！！ ＰＯＷＥＲ ＷＧＰ２　end */

/* シムシティー ２０００　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SIM CITY 2000", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Money Max ($99999999)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* シムシティー ２０００　end */

/* 摩訶摩訶　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKAMAKA", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Many EXP & Many Money (Battle End)");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* 摩訶摩訶　end */

/* ストリートファイターＺＥＲＯ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STREET FIGHTER ZERO2", 20) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Power Gauge Max");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Com Life 0 & Power Gauge 0");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Power Gauge Max / Com Life 0 & Power Gauge 0");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* ストリートファイターＺＥＲＯ２　end */


//#ifdef __WIN32__
#if 1
Xxxcode.CheatNum = CheatNum;
Xxxcode.CheatNumRock = CheatNumRock;
#endif
     
}
