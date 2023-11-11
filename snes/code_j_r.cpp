
/* Cheat Code DATA [Lock Code JAP] 2002-10-22 */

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
/*    Cheat Rock                                                                                  */
/******************************************************************************************/

void ROMCHEAT_LOCK_JAPAN()
{

//#ifdef __WIN32__
#if 1
int CheatNum;
int CheatNumRock;
int CheatFlag;

CheatNum = Xxxcode.CheatNum;
CheatNumRock = Xxxcode.CheatNumRock;
CheatFlag = Xxxcode.CheatFlag;
#endif

/* スーパーマリオコレクション start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPERMARIO COLLECTION", 21) == 0) 
 {
		if (CheatNum==8)
  {
//		GFX.InfoString=("*[R] Super Mario 1.2 / The invincibility");
      Memory.RAM [0x007ae] = 0x14;

  }

		if (CheatNum==9)
  {
//		GFX.InfoString=("*[R] Super Mario 3 / The invincibility");
      Memory.RAM [0x00552] = 0x14;

  }

		if (CheatNum==10)
  {
//		GFX.InfoString=("*[R] Super Mario USA / The invincibility");
      Memory.RAM [0x00085] = 0x15;
  }

 }
/* スーパーマリオコレクション end */

/* スーパーマリオワールド start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIOWORLD", 16) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Set Box Star");
      Memory.RAM [0x00dc2] = 3;

  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Stage Clear");
      Memory.RAM [0x00dc2] = 0xd7;
  }

		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] The invincibility");
      if(CheatFlag)
      Memory.RAM [0x01497] = 0x15;
      else
      Memory.RAM [0x01497] = 0x14;
      CheatFlag ^= 1;

  }

 }
/* スーパーマリオワールド end */

/* ドラゴンクエスト１．２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONQUEST 1･2", 15) == 0) 
 {
		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] Ikinone-wo-tomeru");
      Memory.RAM [0x01049] = 0xfe;
  }
 }
/* ドラゴンクエスト１．２　end */

/* ドラゴンクエスト３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGONQUEST3", 12) == 0)
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp Max (Battle end)");
      Memory.RAM [0x023dc] = 0xff;
      Memory.RAM [0x023dd] = 0xff;
      Memory.RAM [0x023de] = 0xff;
  }

		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] Kaishin no ichigeki");
      Memory.RAM [0x02052] = Memory.RAM [0x02077] = Memory.RAM [0x0209c] = Memory.RAM [0x020c1] = 0x1;

  }

 }
/* ドラゴンクエスト３　end */

/* ドラゴンクエスト６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGONQUEST6", 12) == 0)
 {

		if (CheatNum==5)
  {
//		GFX.InfoString=("*[R] Test City");
      Memory.RAM [0x03e65] = 0x78;
  }

		if (CheatNum==7)
  {
//		GFX.InfoString=("*[R] Kaishin no ichigeki (4Party)");
      Memory.RAM [0x0204e] = Memory.RAM [0x02082] = Memory.RAM [0x020b6] = Memory.RAM [0x020ea] = 0x86;
  }

		if (CheatNum==8)
  {
//		GFX.InfoString=("*[R] Kaishin no ichigeki (3Party)");
      Memory.RAM [0x0204e] = Memory.RAM [0x02082] = Memory.RAM [0x020b6] = 0x86;
  }

		if (CheatNum==9)
  {
//		GFX.InfoString=("*[R] Kaishin no ichigeki (2Party)");
      Memory.RAM [0x0204e] = Memory.RAM [0x02082] = 0x86;
  }

		if (CheatNum==10)
  {
//		GFX.InfoString=("*[R] Kaishin no ichigeki (Single)");
      Memory.RAM [0x0204e] = 0x86;
  }

 }
/* ドラゴンクエスト６　end */

/* ドラゴンクエスト５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONQUEST5", 12) == 0)
 {
		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] Kaishin no ichigeki");
    for (int i = 0; i < 0x8; i++)
    {
int cx;
cx=i*0xc;
      Memory.RAM [0x00767+cx] = 0x40;
    }

  }

 }
/* ドラゴンクエスト５　end */

/* 悪魔城ドラキュラＸＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRACULA XX", 10) == 0)
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Hp Max & Heart Max");
      Memory.RAM [0x000a8] = 0xff;
//      Memory.RAM [0x000a8] = 0x40;
      Memory.RAM [0x000a2] = 0x99;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x000de] = 0x14;
  }

 }
/* 悪魔城ドラキュラＸＸ　end */

/* 第４次スーパーロボット大戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER ROBOT WARS4", 17) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Many Exp (Battle End)");
      Memory.RAM [0x00eda] = 0xff;
      Memory.RAM [0x00edb] = 0xff;
  }

 }
/* 第４次スーパーロボット大戦　end */

/* ファイナルファンタジー４　＆　ファイナルファンタジー４　イージータイプ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FANTASY 4", 15) == 0) 
 {
		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Not Battle");
      Memory.RAM [0x00686] = 0;
  }

 }
/* ファイナルファンタジー４　＆　ファイナルファンタジー４　イージータイプ　end */

/* ロマンシングサガ３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROMANCING SAGA3", 15) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Hp Full (Battle Only)");

    for (int i = 0; i < 0x6; i++)
    {
int cx;
cx=i*0x80;
      Memory.RAM [0x02294+cx] = Memory.RAM [0x02296+cx] ;
      Memory.RAM [0x02295+cx] = Memory.RAM [0x02297+cx] ;
      Memory.RAM [0x02298+cx] = Memory.RAM [0x02299+cx] ;
      Memory.RAM [0x0229a+cx] = Memory.RAM [0x0229b+cx] ;
      Memory.RAM [0x0229c+cx] = Memory.RAM [0x0229d+cx] ;
    }
  }

 }
/* ロマンシングサガ３　end */

/* ロマンシングサガ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROMANCING SAGA2", 15) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Hp Full (Battle Only)");

    for (int i = 0; i < 0x5; i++)
    {
int cx;
cx=i*0x100;
      Memory.RAM [0x0aa0e +cx] = Memory.RAM [0x0aa10+cx] ;
      Memory.RAM [0x0aa0f+cx] = Memory.RAM [0x0aa11+cx] ;
//      Memory.RAM [0x0aa11+cx] = Memory.RAM [0x0aa12+cx] ;
//      Memory.RAM [0x0aa13+cx] = Memory.RAM [0x0aa14+cx] ;
//      Memory.RAM [0x0aa15+cx] = Memory.RAM [0x0aa16+cx] ;
   }

  }

 }
/* ロマンシングサガ２　end */

/* 極上パロディウス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOKUJYOU PARODIUS", 17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x0008c] = 0x01;
  }

 }
/* 極上パロディウス　end */

/* アクトレイザー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ACTRAISER", 9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full & Mp Full");
      Memory.RAM [0x0001D] = Memory.RAM [0x0001E];
      Memory.RAM [0x00021] = 0x10;
      Memory.RAM [0x0001c] = 0x02;
      Memory.RAM [0x000e6] = 0x99;
      Memory.RAM [0x000e7] = 0x09;

      Memory.RAM [0x00282] = 0xff;
  }

 }
/* アクトレイザー　end */

/* アクトレイザー２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ActRaiser-2 JPN", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full & Mp Full");
      Memory.RAM [0x0091D] = 0x20;
      Memory.RAM [0x00921] = 0x03;
  }

 }
/* アクトレイザー２　end */

/* エリア８８　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AREA88", 6) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x000f7] = 0x01;
  }

 }
/* エリア８８　end */

/* アルカエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALCAHEST", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
     Memory.RAM [0x01858] = 0x63;
  }
 }
/* アルカエスト　end */

/* ガイア幻想紀　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAIA GENSOUKI 1 JPN",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x00ace] = Memory.RAM [0x00aca];
//     Memory.RAM [0x00adc] = 0x63;
//     Memory.RAM [0x00ade] = 0x63;
  }
 }
/* ガイア幻想紀　end */

/* グラディウス３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GRADIUS 3",9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x000d5] = 0x01;
  }
 }
/* グラディウス３　end */

/* 魂斗羅スピリッツ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CONTRA SPIRITS",14) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");

      if(CheatFlag)
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2d;
      else
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2e;
      CheatFlag ^= 1;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Bomb 9");
     Memory.RAM [0x01f8c] = 9;
  }

		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] The invincibility + Bomb 9");

      if(CheatFlag)
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2d;
      else
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2e;
      CheatFlag ^= 1;

      Memory.RAM [0x01f8c] = 9;
  }

 }
/* 魂斗羅スピリッツ　end */

/* スーパーストリートファイター２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Super Street Fighter2",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life full");
     Memory.RAM [0x00530] = 0xb0;
     Memory.RAM [0x00531] = 0xb0;
  }

 }
/* スーパーストリートファイター２　end */

/* ゼルダの伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ZELDANODENSETSU",15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Status full");
     Memory.RAM [0x0f36d] = 0xa0;
     Memory.RAM [0x0f343] = 0x32;
     Memory.RAM [0x0f36e] = 0x80;
     Memory.RAM [0x0f377] = 0x46;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x0031f] = 0x0e;
  }

 }
/* ゼルダの伝説　end */

/* ソウルブレイダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SOULBLADER - 1",14) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max");
          Memory.RAM [0x01b88] = Memory.RAM [0x01b8a];
  }

 }
/* ソウルブレイダー　end */

/* デモンズブレイゾン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "demon's blazon",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
     Memory.RAM [0x01062] = 0x06;
  }

 }
/* デモンズブレイゾン　end */

/* パロディウスだ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PARODIUS",8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x00096] = 0x01;
  }

 }
/* パロディウスだ　end */

/* ブレスオブファイア２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BREATH OF FIRE 2",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold 65535 (Battle End)");
    Memory.RAM [0x00f32] = 0xff;
    Memory.RAM [0x00f33] = 0xff;
    Memory.RAM [0x00f34] = 0xff;
    Memory.RAM [0x00f35] = 0xff;

  }

 }
/* ブレスオブファイア２　end */

/* キャプテン翼４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｬﾌﾟﾃﾝ ﾂﾊﾞｻ 4",13) == 0) 
 {
		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] Guts Max");

    for (int i = 0; i < 0x24; i++)
    {
int cx;
cx=i*0x20;
      Memory.RAM [0x3402+cx] = 0xe7;
      Memory.RAM [0x3403+cx] = 0x03;
//      Memory.RAM [0x3404+cx] = 0xe7;
//      Memory.RAM [0x3405+cx] = 0x03;
   }

  }

 }
/* キャプテン翼４　end */

/* キャプテン翼５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CAPTAIN TUBASA 5",16) == 0) 
 {
		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Guts Max");

    for (int i = 0; i < 0x16; i++)
    {
int cx;
cx=i*0x30;
      Memory.RAM [0x3002+cx] = 0xe7;
      Memory.RAM [0x3003+cx] = 0x03;
      Memory.RAM [0x3004+cx] = 0xe7;
      Memory.RAM [0x3005+cx] = 0x03;
   }

  }

 }
/* キャプテン翼５　end */

/* 幽遊白書ファイナル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "YUUYUU FINAL",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
    Memory.RAM [0x00a38] = 0x50;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
    Memory.RAM [0x00f38] = 0x00;
  }

 }
/* 幽遊白書ファイナル　end */

/* Pop'n ツインビー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POPN TWINBEE",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00086] = 0x01;
  }

 }
/* Pop'n ツインビー　end */

/* 超魔界村　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CHOHMAKAIMURA",13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x00276] = 0x02;
  }

 }
/* 超魔界村　end */

/* スーパーパンチアウト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super Punch-Out!!",17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
     Memory.RAM [0x0089f] = 0x50;
  }

 }
/* スーパーパンチアウト　end */

/* 第３次スーパーロボット大戦　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾀﾞｲ3ｼﾞｽｰﾊﾟｰﾛﾎﾞｯﾄﾀｲｾﾝ",20) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Exp 65535 (It can be given if an enemy is beaten)");
  Memory.RAM [0x00ee7] = 0xff;
  Memory.RAM [0x00ee8] = 0xff;
  }

 }
/* 第３次スーパーロボット大戦　end */

/* コットン１００％　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COTTON 100%",11) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
  Memory.RAM [0x020f8] = 0x09;
  }

 }
/* コットン１００％　end */

/* ロマンシングサガ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROMANCING SAGA  ",16) == 0) 
 {
		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Not Battle (This Code Not Use Load Screen)");
      Memory.RAM [0x01270] = 0xbe;
  }

 }
/* ロマンシングサガ　end */

/* トレジャーハンターＧ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾚｼﾞｬｰﾊﾝﾀｰG",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp 100");
      Memory.RAM [0x01b8a] = 0x64;
      Memory.RAM [0x01b8b] = 0x64;
      Memory.RAM [0x01b8c] = 0x64;
      Memory.RAM [0x01b8d] = 0x64;

  }

 }
/* トレジャーハンターＧ　end */

/* ドラゴンボールＺ　超悟空伝　突撃編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DBZ TOTSUGEKIHEN",20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Hp & Fighting Point Max");
      Memory.RAM [0x00b86] = 0xe7;
      Memory.RAM [0x00b87] = 0x03;
      Memory.RAM [0x00b88] = 0xe7;
      Memory.RAM [0x00b89] = 0x03;
  }
 }
/* ドラゴンボールＺ　超悟空伝　突撃編　end */

/* ドラゴンボールＺ　超悟空伝　覚醒編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰｺﾞｸｳﾃﾞﾝ ｶｸｾｲﾍﾝ",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Hp & Fighting Point Max");
      Memory.RAM [0x00e66] = 0x0f;
      Memory.RAM [0x00e67] = 0x27;
//      Memory.RAM [0x00e68] = 0x0f;
//      Memory.RAM [0x00e69] = 0x27;
      Memory.RAM [0x00e6a] = 0x40;
      Memory.RAM [0x00e6b] = 0x4b;
      Memory.RAM [0x00e6c] = 0x4c;
  }

 }
/* ドラゴンボールＺ　超悟空伝　覚醒編　end */

/* 悪魔城ドラキュラ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AKUMAJO DRACULA",15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life & Heart Full");
      Memory.RAM [0x013f4] = 0xff;
      Memory.RAM [0x013f2] = 0x99;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x000bc] = 0x14;
  }

 }
/* 悪魔城ドラキュラ　end */

/* アクスレイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AXELAY",6) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00324] = 0x15;
  }

 }
/* アクスレイ　end */

/* ロックマン７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROCKMAN 7  ",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
     Memory.RAM [0x00c2f] = 0x03;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max");
     Memory.RAM [0x00c2e] = 0x1c;
  }

 }
/* ロックマン７　end */

/* ロックマンＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X  ",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
     Memory.RAM [0x00bd8] = 0x08;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max");
     Memory.RAM [0x00bcf] = 0x10;
  }

 }
/* ロックマンＸ　end */

/* ロックマン＆フォルテ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROCKMAN&FORTE",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
     Memory.RAM [0x00c30] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max");
     Memory.RAM [0x00c2f] = 0x1c;
  }

 }
/* ロックマン＆フォルテ　end */

/* ドラゴンボール超武闘伝２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX SUPERBUTOUDEN2",18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] All Player Use");
     Memory.RAM [0x01534] = 0x01;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x00563] = 0x02;
  }

 }
/* ドラゴンボール超武闘伝２　end */

/* ドラゴンボール超武闘伝３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX SUPERBUTOUDEN3",18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] All Player Use");
     Memory.RAM [0x01670] = 0x01;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
     Memory.RAM [0x00563] = 0x02;
  }

 }
/* ドラゴンボール超武闘伝３　end */

/* イース３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WANDERERS FROM YS",17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp & Hp & Ring & Gold Max");
     Memory.RAM [0x01293] = 0x10;

     Memory.RAM [0x01294] = 0xFF;
     Memory.RAM [0x01295] = 0xFF;

     Memory.RAM [0x01296] = 0xFF;

     Memory.RAM [0x01297] = 0xFF;
     Memory.RAM [0x01298] = 0xFF;

     Memory.RAM [0x01299] = 0xFF;
     Memory.RAM [0x0129a] = 0xFF;
  }
 }
/* イース３　end */

/* コズモギャングザビデオ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COSMO GANG THE VIDEO",20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 19");
    Memory.RAM [0x00200] = 0x13;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
    Memory.RAM [0x00d1c] = 0x01;
  }

 }
/* コズモギャングザビデオ　end */

/* ファイナルファイト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FIGHT",11) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full");
    Memory.RAM [0x00cfe] = Memory.RAM [0x00d14] = 0x50;
  }

 }
/* ファイナルファイト　end */

/* ファイナルファイト２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾌｧｲﾅﾙ ﾌｧｲﾄ 2",12) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full");
    Memory.RAM [0x0011e] = Memory.RAM [0x0106d] = Memory.RAM [0x0106f] = 0x8d;
  }

 }
/* ファイナルファイト２　end */

/* ファイナルファイトタフ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FIGHT TOUGH",17) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full");
    Memory.RAM [0x00558] = Memory.RAM [0x0058c] = 0x47;
  }

 }
/* ファイナルファイトタフ　end */

/* イース４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YS-4 MASK OF THE SUN",20) == 0) 
 {

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Hp & Mp Full");
    Memory.RAM [0x00971] = 0xff;
    Memory.RAM [0x00973] = 0xff;
    Memory.RAM [0x00977] = 0xff;
    Memory.RAM [0x00979] = 0xff;
    Memory.RAM [0x00974] = Memory.RAM [0x0097A] = 0x0;
    Memory.RAM [0x00972] = Memory.RAM [0x00978] = 0x0;
  }

 }
/* イース４　end */

/* 魔装機神　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MASOUKISHIN",10) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Many Exp");
    Memory.RAM [0x00f79] = 0xff;
    Memory.RAM [0x00f7a] = 0xff;
  }

 }
/* 魔装機神　end */

/* ニンジャウォリアーズ　アゲイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NINJAWARRIORS AGAIN",19) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
    Memory.RAM [0x0019c] = 0x09;
    Memory.RAM [0x018b2] = 0xc0;

    Memory.RAM [0x00194] = 0x04;
    Memory.RAM [0x00825] = 0x1f;


  }

 }
/* ニンジャウォリアーズ　アゲイン　end */

/* 半熟英雄　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HANJYUKU HERO",13) == 0) 
 {

		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] Battle invincibility");
      Memory.RAM [0x003f1] = 0x02;
  }

 }
/* 半熟英雄　end */

/* タクティクスオウガ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Tactics Ogre",12) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Move Max (Denimu Only)");

    for (int i = 0; i < 0x1; i++)
    {
int cx;
cx=i*0x2;
    Memory.RAM [0x01dee +cx] = 0x40; //行動
    }

  }

 }
/* タクティクスオウガ end */

/* スターフォックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STAR FOX  ",10) == 0) 
 {

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Energy Max");
    Memory.RAM [0x00396] = 0x28;
  }

		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] Energy Max & Bomb 3");
    Memory.RAM [0x00396] = 0x28;
    Memory.RAM [0x015af] = 0x03;
  }

 }
/* スターフォックス　end */

/* 実況おしゃべりパロディウス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OSHABERI PARODIUS", 17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
    Memory.RAM [0x0009c] = 0x01;

  }
 }
/* 実況おしゃべりパロディウス　end */

/* ルドラの秘宝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RUDORA NO HIHOU",15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Remainder Exp 0");
    for (int i = 0; i < 0x4; i++)
    {
int cx;
cx=i*0x80;
    Memory.RAM [0x00c06+cx] = 0x0;
    Memory.RAM [0x00c07+cx] = 0x0;
    }

  }

 }
/* ルドラの秘宝　end */

/* ＳＤ機動戦士ガンダム２ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD ｷﾄﾞｳｾﾝｼ ｶﾞﾝﾀﾞﾑ2",18) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00f11] = 0x15;
  }

 }
/* ＳＤ機動戦士ガンダム２ end */

/* ＳＤ機動戦士ガンダム Ｖ作戦始動　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD ｷﾄﾞｳｾﾝｼ ｶﾞﾝﾀﾞﾑ V",19) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00e87] = 0x19;
      Memory.RAM [0x00bbb] = 0x07;
  }

 }
/* ＳＤ機動戦士ガンダム Ｖ作戦始動　end */

/* ファランクス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PHALANX",7) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life 3");
      Memory.RAM [0x008e4] = 0x03;
  }

 }
/* ファランクス　end */

/* ヨッシーアイランド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YOSSY'S ISLAND",14) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Star Point 30 (Stage Clear Code Off)");
      Memory.RAM [0x003b6] = 0x30;
      Memory.RAM [0x003b7] = 0x01;
  }

 }
/* ヨッシーアイランド　end */

/* スーパードンキーコング　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER DONKEY KONG  ", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x016e3] = 0xff;
      Memory.RAM [0x016e5] = 0xff;
      Memory.RAM [0x016e7] = 0xff;
      Memory.RAM [0x016e9] = 0xff;
  }
 }
/* スーパードンキーコング　end */

/* スーパードンキーコング２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER DONKEY KONG 2", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x016c6] = 0xff;
      Memory.RAM [0x016c8] = 0xff;
      Memory.RAM [0x016ec] = 0xff;
      Memory.RAM [0x016ee] = 0xff;
  }
 }
/* スーパードンキーコング２　end */

/* スーパードンキーコング３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER DONKEY KONG 3", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x0149a] = 0xff;
      Memory.RAM [0x0149c] = 0xff;
      Memory.RAM [0x014ec] = 0xff;
      Memory.RAM [0x014ee] = 0xff;
  }
 }
/* スーパードンキーコング３　end */

/* 幽遊白書　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU HAKUSHO  ", 16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01027] = 0xd0;
      Memory.RAM [0x01021] = 0x60;
      Memory.RAM [0x01023] = 0x0f;
      Memory.RAM [0x01024] = 0x0f;
  }

 }
/* 幽遊白書　end */

/* 熱血大陸バーニングヒーローズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾈｯｹﾂﾀｲﾘｸﾊﾞｰﾆﾝｸﾞﾋｰﾛｰｽﾞ", 21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp & Gold 65536");
      Memory.RAM [0x01215] = 0xff;
      Memory.RAM [0x01216] = 0xff;
      Memory.RAM [0x01217] = 0xff;
      Memory.RAM [0x01218] = 0xff;
  }

 }
/* 熱血大陸バーニングヒーローズ　end */

/* キャプテンコマンドー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CAPTAIN COMMANDO", 16) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full");
     Memory.RAM [0x00895] = 0x32;
  }

 }
/* キャプテンコマンドー　end */

/* Ｘ－ＭＥＮ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "X-MEN", 5) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00c35] = 0x40;
  }

 }
/* Ｘ－ＭＥＮ　end */

/* ドナルドダックのマウイマラード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAUI MALLARD", 12) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00dd3] = 0x64;
  }

 }
/* ドナルドダックのマウイマラード　end */

/* 忍者龍剣伝 巴　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NINJA RYUKENDEN TOMOE", 21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Ninja Ryukenden 1 Life Max");
      Memory.RAM [0x00065] = 0x10;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Ninja Ryukenden 2 Life Max");
      Memory.RAM [0x00080] = 0x10;
   }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Ninja Ryukenden 3 Life Max");
      Memory.RAM [0x000a7] = 0x10;
  }

		if (CheatNum==5)
  {
//		GFX.InfoString=("*[R] Ninja Ryukenden 2 Half Transparency");
      Memory.RAM [0x00068] = 0x01;
  }

		if (CheatNum==6)
  {
//		GFX.InfoString=("*[R] Ninja Ryukenden 3 Half Transparency");
      Memory.RAM [0x000ad] = 0x01;
  }

 }
/* 忍者龍剣伝 巴　end */

/* スーパーボンバーマン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN   ", 18) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00d76] = 0x0b;
  }

 }
/* スーパーボンバーマン　end */

/* スーパーボンバーマン２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN2", 16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x080e1] = 0x09;
      Memory.RAM [0x080e2] = 0x09;
      Memory.RAM [0x080ef] = 0x02;
  }

 }
/* スーパーボンバーマン２　end */

/* スーパーボンバーマン２　キャラバンstart */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBER2 CARAVAN", 21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x080e1] = 0x09;
      Memory.RAM [0x080e2] = 0x09;
      Memory.RAM [0x080ef] = 0x02;
  }

 }
/* スーパーボンバーマン２　キャラバンend */

/* ダンクエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DUNQUEST", 8) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00c0b] = Memory.RAM [0x00c0c];
  }

 }
/* ダンクエスト　end */

/* 初代熱血硬派くにおくん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｼｮﾀﾞｲ ﾈｯｹﾂ ｺｳﾊ ｸﾆｵｸﾝ", 20) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x0010e] = Memory.RAM [0x00104];
      Memory.RAM [0x00110] = Memory.RAM [0x00106];
  }

 }
/* 初代熱血硬派くにおくん　end */

/* 新・熱血硬派 くにおたちの挽歌　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｼﾝ ﾈｯｹﾂｺｳﾊ ｸﾆｵﾀﾁﾉﾊﾞﾝｶ", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00094] = 0xff;
      Memory.RAM [0x00096] = 0xff;
      Memory.RAM [0x00098] = 0xff;
      Memory.RAM [0x0009a] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x011ca] = 0x01;
      Memory.RAM [0x01249] = 0x01;
  }

 }
/* 新・熱血硬派 くにおたちの挽歌　end */

/* Ｒ－ＴＹＰＥ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "R-TYPE 3", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01144] = 0x80;
  }
 }
/* Ｒ－ＴＹＰＥ３　end */

/* ＪＯＹ＆ＭＡＣ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JOE & MAC 2", 11) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00232] = 0x05;
  }

 }
/* ＪＯＹ＆ＭＡＣ３　end */

/* ファイターズヒストリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIGHTERS HISTORY  ", 18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00a56] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00b56] = 0x00;
  }
 }
/* ファイターズヒストリー　end */

/* ファイターズヒストリー　溝口危機一髪start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIGHTERS HISTORY 2", 18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00aa0] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00ca0] = 0x00;
  }

 }
/* ファイターズヒストリー　溝口危機一髪end */

/* リターンオブダブルドラゴン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RETURN OF DOUBLE DRAG", 21) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01f92] = Memory.RAM [0x01f94] = 0xff;
  }

 }
/* リターンオブダブルドラゴン　end */

/* コンバットライブス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COMBATRIBES", 11) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01844] = 0xff;
  }

 }
/* コンバットライブス　end */

/* らんま１／２ 超技乱舞編　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA1/2 CHOUGIRANBU", 20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x01238] = 0x60;
      Memory.RAM [0x0123c] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x0123a] = 0x00;
      Memory.RAM [0x0123e] = 0x00;
  }

 }
/* らんま１／２ 超技乱舞編　end */

/* ソニックウイングス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SONIC WINGS", 11) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Bomb 5");
      Memory.RAM [0x1b790] = 0x05;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility(Not Use Bomb)");
      Memory.RAM [0x1b790] = 0x05;
      Memory.RAM [0x153f4] = 0x10;
  }

 }
/* ソニックウイングス　end */

/* 豪血寺一族　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GOUKETUJI ICHIZOKU", 18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x01225] = 0xff;
      Memory.RAM [0x01226] = 0x00;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x01228] = 0xff;
  }
 }
/* 豪血寺一族　end */

/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER R-TYPE", 12) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility (Type1)");
      Memory.RAM [0x015bd] = 0x00;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility (Type2)");
      Memory.RAM [0x0158f] = 0x00;
  }

 }
/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　end */

/* ルパン三世　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LUPIN3 DENSETUNOHIHOU", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00af5] = 0x10;
  }
 }
/* ルパン三世　end */

/* ＳＤガンダム外伝 ナイトガンダム物語 大いなる遺産 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ﾅｲﾄｶﾞﾝﾀﾞﾑﾓﾉｶﾞﾀﾘ 1", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp & Gold 65535 (Battle End)");
      Memory.RAM [0x01ebb] = 0xff;
      Memory.RAM [0x01ebc] = 0xff;
      Memory.RAM [0x01ec8] = 0xff;
      Memory.RAM [0x01ec9] = 0xff;
  }

 }
/* ＳＤガンダム外伝 ナイトガンダム物語 大いなる遺産 end */

/* ソニックブラストマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SONIC BLAST MAN", 15) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max & Extra Punch 9");
      Memory.RAM [0x00fa3] = 0x9;
      Memory.RAM [0x00f9f] = 0x50;
  }
 }
/* ソニックブラストマン　end */

/* ソニックブラストマン２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SONIC BLASTMAN2", 15) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max & Extra Punch 99");
      Memory.RAM [0x00dad] = 0x99;
      Memory.RAM [0x00da5] = 0x48;
  }
 }
/* ソニックブラストマン２　end */

/* ＧＯ　ＧＯ　アックマン start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GO GO ACKMAN", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00493] = Memory.RAM [0x0049d];
  }
 }
/* ＧＯ　ＧＯ　アックマン end */

/* ＧＯ　ＧＯ　アックマン ２start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOGO ACKMAN2", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00120] = Memory.RAM [0x00122];
  }
 }
/* ＧＯ　ＧＯ　アックマン ２end */

/* ＧＯ　ＧＯ　アックマン ３start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOGO ACKMAN3", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00134] = Memory.RAM [0x00138];
  }
 }
/* ＧＯ　ＧＯ　アックマン ３end */

/* 餓狼伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GAROU DENSETU", 13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00613] = 0x5f;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00623] = 0x0;
  }

 }
/* 餓狼伝説　end */

/* 餓狼伝説２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAROUDENSETU2", 13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x01003] = 0x60;
      Memory.RAM [0x01005] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x01203] = 0x0;
      Memory.RAM [0x01205] = 0x0;
  }

 }
/* 餓狼伝説２　end */

/* 餓狼伝説スペシャル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAROUDENSETU SPECIAL", 20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x1f761] = 0x5f;
      Memory.RAM [0x1f763] = 0x5f;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x1f9fd] = 0x0;
      Memory.RAM [0x1f9ff] = 0x0;
  }

 }
/* 餓狼伝説スペシャル　end */

/* サムライスピリッツ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SAMURAI SPIRITS", 15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x06214] = 0x80;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x06614] = 0x0;
  }

 }
/* サムライスピリッツ　end */

/* キャメルトライ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CAMELTRY", 8) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time 99.9");
      Memory.RAM [0x00825] = 0x99;
      Memory.RAM [0x00826] = 0x9;
  }

 }
/* キャメルトライ　end */

/* マッスルボマー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MUSCLE BOMBER", 13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00879] = 0xff;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00a79] = 0x0;

  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] 1P Life Max (Tag)");
      Memory.RAM [0x00879] = 0xff;
      Memory.RAM [0x00a79] = 0xff;
  }

		if (CheatNum==4)
  {
//		GFX.InfoString=("*[R] Com Life 0 (Tag)");
      Memory.RAM [0x00c79] = 0x0;
      Memory.RAM [0x00e79] = 0x0;
  }

 }
/* マッスルボマー　end */

/* マジックソード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAGICSWORD", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00431] = 0xa0;
  }

 }
/* マジックソード　end */

/* キングオブドラゴンズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF DRAGONS", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00b9a] = Memory.RAM [0x00ba0]; // 1P
      Memory.RAM [0x00c9a] = Memory.RAM [0x00ca0]; // 2P
  }
 }
/* キングオブドラゴンズ　end */

/* ナイツオブザラウンド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KNIGHTS OF THE ROUND", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x04008] = Memory.RAM [0x0400a] = 0x50; // 1P
      Memory.RAM [0x04208] = Memory.RAM [0x0420a] = 0x50; // 2P
  }
 }
/* ナイツオブザラウンド　end */

/* ストリートファイター２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Street Fighter 2",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life full");
      Memory.RAM [0x00c2b] = Memory.RAM [0x00c35] = 0xb0; // 1P
  }
 }
/* ストリートファイター２　end */

/* ストリートファイター２　ターボ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Street Fighter2 Turbo",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life full");
      Memory.RAM [0x0052f] = Memory.RAM [0x00530] = 0xb0; // 1P
  }
 }
/* ストリートファイター２　ターボ　end */

/* バスタード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC BASTARD!!",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life full");
      Memory.RAM [0x00191] = 0xa0;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x001b1] = 0x0;
  }

 }
/* バスタード　end */

/* スーパーボンバーマン３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Hu SUPER BOMBERMAN 3", 20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x0138f] = 0xF;
  }

 }
/* スーパーボンバーマン３　end */

/* スーパーボンバーマン４　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN 4", 17) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00396] = 0x22;
  }

 }
/* スーパーボンバーマン４　end */

/* スーパーボンバーマン５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Hu SUPER BOMBERMAN 5", 20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x0170a] = 0xF;
  }

 }
/* スーパーボンバーマン５　end */

/* ウルトラマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｳﾙﾄﾗﾏﾝ 1", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max & Power Max");
      Memory.RAM [0x00393] = 0x60;
      Memory.RAM [0x00337] = 0x10;
  }
 }
/* ウルトラマン　end */

/* ウルトラマンセブン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX URUTORASEBUN", 16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max & Power Max");
      Memory.RAM [0x0147a] = 0xa0;
      Memory.RAM [0x0147c] = 0x20;
  }
 }
/* ウルトラマンセブン　end */

/* ドラゴンボール超武闘伝　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DRAGONBALLZ2",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] All Player Use");
      Memory.RAM [0x0005c] = 0x02;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00560] = 0x96;
  }

 }
/* ドラゴンボール超武闘伝　end */

/* らんま１／２ 町内激闘編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RANMA1/2 PART1", 14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x01145] = 0x68;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x011fd] = 0x00;
  }

 }
/* らんま１／２ 町内激闘編　end */

/* らんま１／２ 爆裂乱闘編　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA1/2 PART2", 14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00cc7] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00cc9] = 0x00;
  }

 }
/* らんま１／２ 爆裂乱闘編　end */

/* アンダーカバーコップ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "UNDERCOVERCOPS (JPN)",20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00c36] = 0xe8;
      Memory.RAM [0x00c37] = 0x03;
  }

 }
/* アンダーカバーコップ　end */

/* ヘラクレスの栄光３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HERAKLES 3", 10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold");
      Memory.RAM [0x01847] = 0xff;
      Memory.RAM [0x01848] = 0xff;
      Memory.RAM [0x01849] = 0xff;
      Memory.RAM [0x0184a] = 0xff;
  }

 }
/* ヘラクレスの栄光３　end */

/* バウンティーソード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾊﾞｳﾝﾃｨｿｰﾄﾞ1", 11) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Master Player Level Up");
      Memory.RAM [0x014f2] = 0xff;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Not Down Hp/Sp Point (Battle Only)");
      Memory.RAM [0x0179a] = Memory.RAM [0x01756];
      Memory.RAM [0x0179c] = Memory.RAM [0x01758];
      Memory.RAM [0x0179e] = Memory.RAM [0x0175a];
      Memory.RAM [0x017a0] = Memory.RAM [0x0175c];
      Memory.RAM [0x017a2] = Memory.RAM [0x0175e];

      Memory.RAM [0x01822] = Memory.RAM [0x017de];
      Memory.RAM [0x01824] = Memory.RAM [0x017e0];
      Memory.RAM [0x01826] = Memory.RAM [0x017e2];
      Memory.RAM [0x01828] = Memory.RAM [0x017e4];
      Memory.RAM [0x0182a] = Memory.RAM [0x017e6];
  }

 }
/* バウンティーソード　end */

/* 幽遊白書　特別篇　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU TOKUBETUHEN", 18) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00e1f] = 0x60;
      Memory.RAM [0x00e22] = 0x20;
  }

 }
/* 幽遊白書　特別篇　end */

/* アルバートオデッセイ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ALBERT ODYSSEY2",15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Full Hp & Mp Max");

     for (int i = 0x0; i < 0x7; i++)
    {
int cx;
cx=i*0x40;
      Memory.RAM [0x027a8+cx] = Memory.RAM [0x027b8+cx] ;
      Memory.RAM [0x027a9+cx] = Memory.RAM [0x027b9+cx] ;
      Memory.RAM [0x027ba+cx] = Memory.RAM [0x027bb+cx] ;
    }
  }

 }
/* アルバートオデッセイ２　end */

/* であえ殿様 あっぱれ一番 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾃﾞｱｴﾄﾉｻﾏ ｱｯﾊﾟﾚｲﾁﾊﾞﾝ", 19) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] The invincibility & Fire Makimono Max");
      Memory.RAM [0x00243] = 0x0b;
      Memory.RAM [0x0024c] = 0x04;
  }

 }
/* であえ殿様 あっぱれ一番 end */

/* ラッシングビート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RUSHING BEAT  ",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00217] = 0x3f; // 1P
      Memory.RAM [0x002e7] = 0x3f; // 2P
  }

 }
/* ラッシングビート　end */

/* ラッシングビート乱　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RUSHING BEAT RAN",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00924] = 0x4f; // 1P
      Memory.RAM [0x009f4] = 0x4f; // 2P
  }

 }
/* ラッシングビート乱　end */

/* ラッシングビート修羅　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RUSHING BEAT SYURA",18) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00694] = 0x4f; // 1P
      Memory.RAM [0x00794] = 0x4f; // 2P
  }

 }
/* ラッシングビート修羅　end */

/* 怒りの要塞 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "IKARI NO YOUSAI",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00c53] = 0x20;
  }

 }
/* 怒りの要塞 end */

/* ミッキーのマジカルアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾐｯｷｰ ﾉ ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ",21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x002b1] = 0x3;
  }


 }
/* ミッキーのマジカルアドベンチャー　end */

/* ミッキーのマジカルアドベンチャー２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ2",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00220] = 0x3;
      Memory.RAM [0x00221] = 0x3;
  }

 }
/* ミッキーのマジカルアドベンチャー２　end */

/* ミッキーのマジカルアドベンチャー３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ3",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x0046f] = 0x3;
  }

 }
/* ミッキーのマジカルアドベンチャー３　end */

/* ミッキーマニア　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MICKEY MANIA",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00608] = 0x3;
  }

 }
/* ミッキーマニア　end */

/* アラジン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALADDIN",7) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00366] = 0x3;
      Memory.RAM [0x00367] = 0x3;
  }

 }
/* アラジン　end */

/* ピノキオ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Pinocchio",9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x003d8] = 0x64;
  }

 }
/* ピノキオ　end */

/* トイストーリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TOY STORY",9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00020] = 0x4;
  }
 }
/* トイストーリー　end */

/* がんばれゴエモン ゆき姫救出絵巻 (v1.0) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GANBARE GOEMON  ",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x01aa2] = 0x8;
  }

 }
/* がんばれゴエモン ゆき姫救出絵巻 (v1.0) end */

/* がんばれゴエモン ゆき姫救出絵巻 (v1.2) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ganbare goemon",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x01ab2] = 0x8;
  }

 }
/* がんばれゴエモン ゆき姫救出絵巻 (v1.2) end */

/* がんばれゴエモン２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GANBARE GOEMON 2",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00446] = 0xa;
  }

 }
/* がんばれゴエモン２　end */

/* がんばれゴエモン３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "goemon 3",8) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x000ba] = 0x20;
  }

 }
/* がんばれゴエモン３　end */

/* がんばれゴエモン きらきら道中　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "goemon 4",8) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00436] = 0xa;
  }

 }
/* がんばれゴエモン きらきら道中　end */

/* ワンダープロジェクトJ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WONDERPROJECT J",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x01248] = 0x64;
      Memory.RAM [0x0124a] = 0x64;
  }

 }
/* ワンダープロジェクトJ  end */

/* ４６億年物語　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "46OKUNEN MONOGATARI",19) == 0) 
 {

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x000c5] = Memory.RAM [0x000c7];
      Memory.RAM [0x000c6] = Memory.RAM [0x000c8];
  }

 }
/* ４６億年物語　end */

/* ブレインロード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BRAIN LORD",10) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x008c2] = Memory.RAM [0x008c4];
      Memory.RAM [0x008c3] = Memory.RAM [0x008c5];
  }

 }
/* ブレインロード　end */

/* カブキロックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KABUKI ROCKS",12) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
      Memory.RAM [0x0c001] = 0xff;
      Memory.RAM [0x0c002] = 0xff;
      Memory.RAM [0x0c003] = 0xff;
      Memory.RAM [0x0c004] = 0xff;
  }

 }
/* カブキロックス　end */

/* ピクロスＮＰ１　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.1",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07557] = 0x3b;
      Memory.RAM [0x07555] = 0x1d;
  }

 }
/* ピクロスＮＰ１　end */

/* ピクロスＮＰ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.2",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07569] = 0x3b;
      Memory.RAM [0x07567] = 0x1d;
  }

 }
/* ピクロスＮＰ２　end */

/* ピクロスＮＰ３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.3",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07569] = 0x3b;
      Memory.RAM [0x07567] = 0x1d;
  }

 }
/* ピクロスＮＰ３　end */

/* ピクロスＮＰ４　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.4",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07565] = 0x3b;
      Memory.RAM [0x07563] = 0x1d;
  }

 }
/* ピクロスＮＰ４　end */

/* お絵かきロジック１　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "OEKAKILOGIC_01",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop & Heart 5");
      Memory.RAM [0x0001e] = 0x00;
      Memory.RAM [0x0035d] = 0x05;
  }

 }
/* お絵かきロジック１　end */

/* お絵かきロジック２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "OEKAKILOGIC_02",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop & Heart 5");
      Memory.RAM [0x0001e] = 0x00;
      Memory.RAM [0x0035d] = 0x05;
  }

 }
/* お絵かきロジック２　end */

/* マリオのピクロス　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER PICROSS",13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x00fe2] = 0x12;
      Memory.RAM [0x00fe3] = 0x0a;
      Memory.RAM [0x00fe4] = 0x12;
      Memory.RAM [0x00fe5] = 0x04;
  }

 }
/* マリオのピクロス　end */

/* カーヴィボウル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Kirby Bowl",10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Ball Max & Player 9");
      Memory.RAM [0x0d7f2] = 0x04;
      Memory.RAM [0x0d7f6] = 0x09;
  }

 }
/* カーヴィボウル　end */

/* パワー倉庫番　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POWER SOUKOBAN",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("[R] Life Full");
      Memory.RAM [0x05470] = 0x10;
      Memory.RAM [0x054b0] = 0x10;
  }

 }
/* パワー倉庫番　end */

/* 機動戦士ガンダム ＣＲＯＳＳ　ＤＩＭＥＮＳＩＯＮ　００７９　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CROSS DIMENSION 0079",20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
     for (int i = 0; i < 3; i++)
    {
int cx;
cx=i*0x2;
      Memory.RAM [0x00bba+cx] = Memory.RAM [0x01845+cx] ;
      Memory.RAM [0x00bbb+cx] = Memory.RAM [0x01846+cx] ;
    }
  }

 }
/* 機動戦士ガンダム ＣＲＯＳＳ　ＤＩＭＥＮＳＩＯＮ　００７９　end */

/* スーパーヴァリス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER VALIS",11) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00fb5] = Memory.RAM [0x00fb6];
  }

 }
/* スーパーヴァリス　end */

/* 天使の詩　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾃﾝｼﾉｳﾀ",6) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
      Memory.RAM [0x00d36] =0xfe;
      Memory.RAM [0x00d37] =0xff;
      Memory.RAM [0x00d38] = Memory.RAM [0x00d39] =0xff;
  }

 }
/* 天使の詩　end */

/* ザ・ファイヤーメン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE FIREMEN     JAPAN",21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x015c3] = Memory.RAM [0x01930] =0x30;
  }

 }
/* ザ・ファイヤーメン　end */

/* ライズオブザロボッツ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RISE OF THE ROBOTS",18) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00f4c] = 0x57;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x0109a] = 0x0;
  }

 }
/* ライズオブザロボッツ　end */

/* Ｔ．Ｍ．Ｎ．Ｔ．ミュータントウォーリアーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T.M.N.T. MW",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00ee4] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00fc4] = 0x0;
  }

 }
/* Ｔ．Ｍ．Ｎ．Ｔ．ミュータントウォーリアーズ　end */

/* ツインビー レインボーベルアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "twinbee",7) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x002ec] = 0x03;
  }

 }
/* ツインビー レインボーベルアドベンチャー　end */

/* 負けるな魔剣道　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKERUNA MAKENDOU",17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
            Memory.RAM [0x0148a] = 0x40;
  }

 }
/* 負けるな魔剣道　end */

/* 負けるな魔剣道２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKERUNA! MAKENDO 2",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("[R] 1P Life Max");
      Memory.RAM [0x00805] = 0x60;
  }

 }
/* 負けるな魔剣道２　end */

/* クリスタルビーンズ　フロム　ダンジョンエクスプローラー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CRYSTAL BEANS",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life 255");
      Memory.RAM [0x00c7b] = 0xff;
  }

 }
/* クリスタルビーンズ　フロム　ダンジョンエクスプローラー　end */

/* モータルコンバット　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MORTAL KOMBAT  ",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x004f9] = 0xa1;
      Memory.RAM [0x004fd] = 0x58;
      Memory.RAM [0x00501] = 0x58;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x004fb] = 0x0;
      Memory.RAM [0x004ff] = 0x0;
      Memory.RAM [0x00503] = 0x0;
  }

 }
/* モータルコンバット　end */

/* モータルコンバット２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MORTAL KOMBAT II",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x02efc] = 0xa1;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x030aa] = 0x0;

  }

 }
/* モータルコンバット２　end */

/* ジャスティス・リーグ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JUSTICE LEAGUE",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
       Memory.RAM [0x00537] = 0x60;
       Memory.RAM [0x00543] = 0x60;
       Memory.RAM [0x00cf7] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
       Memory.RAM [0x00539] = 0x0;
       Memory.RAM [0x00545] = 0x0;
       Memory.RAM [0x00cf9] = 0x0;
  }

 }
/* ジャスティス・リーグ　end */

/* ピクロスＮＰ５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.5",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07565] = 0x3b;
      Memory.RAM [0x07563] = 0x1d;
  }

 }
/* ピクロスＮＰ５　end */

/* ドラゴンズマジック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONS MAGIC",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x01038] = 0x8;
  }

 }
/* ドラゴンズマジック　end */

/* 超原人　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER GENJIN  ",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x0101c] = 0xf;
  }

 }
/* 超原人　end */

/* 超原人２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER GENJIN 2",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x01109] = 0xf;
  }

 }
/* 超原人２　end */

/* ＨＡＧＡＮＥ　鋼　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HAGANE  ",8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00514] = 0x5;
  }
 }
/* ＨＡＧＡＮＥ　鋼　end */

/* 鬼神童子ＺＥＮＫＩ烈闘雷伝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KISHINDOUJI ZENKI BAT",21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00214] = 0x40;
      Memory.RAM [0x00215] = 0x40;
  }

 }
/* 鬼神童子ＺＥＮＫＩ烈闘雷伝　end */

/* 鬼神童子ＺＥＮＫＩ電影雷舞　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ZENKI DENEIRAIBU",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x01e25] = 0x9c;
      Memory.RAM [0x01e39] = 0x9c;
  }

 }
/* 鬼神童子ＺＥＮＫＩ電影雷舞　end */

/* バットマンリターンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATMAN returns",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x0008a] = 0x50;
  }

 }
/* バットマンリターンズ　end */

/* リングにかけろ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾘﾝｸﾞﾆｶｹﾛ",8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x002ff] = 0xd0;
      Memory.RAM [0x00301] = 0xd0;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] 1P Life max & Com Life 0");
      Memory.RAM [0x002fb] = 0x63;
      Memory.RAM [0x002fc] = 0;
      Memory.RAM [0x002ff] = 0xd0;
      Memory.RAM [0x00301] = 0xd0;
      Memory.RAM [0x00300] = 0;
      Memory.RAM [0x00302] = 0;
  }

 }
/* リングにかけろ　end */

/* スプリガンパワード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽﾌﾟﾘｶﾞﾝ･ﾊﾟﾜｰﾄﾞ",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 5");
      Memory.RAM [0x1abbe] = 0x05;
  }

 }
/* スプリガンパワード　end */

/* アラビアンナイト　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｱﾗﾋﾞｱﾝﾅｲﾄ",9) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp & Gold 65536 (Battle End)");
      Memory.RAM [0x00114] = 0xff;
      Memory.RAM [0x00115] = 0xff;
      Memory.RAM [0x00116] = 0xff;
      Memory.RAM [0x00117] = 0xff;
  }

 }
/* アラビアンナイト　end */

/* ワイルドガンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WILD GUNS",9) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01c80] = 0x60;
  }

 }
/* ワイルドガンズ　end */

/* ヴォルテックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VORTEX",6) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x0039a] = 0x64;
  }

 }
/* ヴォルテックス　end */

/* ゆうゆのクイズでＧＯ！ＧＯ！　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUYU NO QUIZ DE GO!GO",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Quiz Point 100%");
      Memory.RAM [0x01786] = Memory.RAM [0x01a86] ;
  }

 }
/* ゆうゆのクイズでＧＯ！ＧＯ！　end */

/* タイニートゥーンアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TINYTOON adventures",19) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x008b8] = 0x14;
  }

 }
/* タイニートゥーンアドベンチャー　end */

/* 幽遊白書２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU HAKUSYO 2  ",18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00c0a] = 0x84;
  }

 }
/* 幽遊白書２　end */

/* おでかけレスターれれれのれ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ODEKAKE LESTER",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life 3");
      Memory.RAM [0x00859] = 0x3;
  }

 }
/* おでかけレスターれれれのれ end */

/* Ｓ．Ｔ．Ｇ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STRIKE GUNNER",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life 9");
      Memory.RAM [0x0023a] = 0x9;
  }

 }
/* Ｓ．Ｔ．Ｇ end */

/* バイオメタル start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BIO METAL",9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 9");
      Memory.RAM [0x0029d] = 0x9;
  }

 }
/* バイオメタル　end */

/* ドラゴンボールＺ 超サイヤ人伝説 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DRAGONBALLZ1",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Hp Full & Ki Full");
     for (int i = 0x0; i < 0x8; i++)
    {
int cx;
cx=i*0x20;
      Memory.RAM [0x00b03+cx] = Memory.RAM [0x00b0a+cx] ;
      Memory.RAM [0x00b04+cx] = Memory.RAM [0x00b0b+cx] ;
      Memory.RAM [0x00b05+cx] = Memory.RAM [0x00b0c+cx] ;
      Memory.RAM [0x00b06+cx] = Memory.RAM [0x00b0d+cx] ;
    }
  }

 }
/* ドラゴンボールＺ 超サイヤ人伝説 end */

/* スペースバズーカ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPACE BAZOOKA",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player Life Full");
      Memory.RAM [0x01671] = 0x80;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Enemy Life Zero");
      Memory.RAM [0x01651] = 0;
  }

 }
/* スペースバズーカ　end */

/* ヨッシーのロードハンティング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾖｯｼｰﾉﾛｰﾄﾞﾊﾝﾃｨﾝｸﾞ",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player Life Full & Shot Full");
      Memory.RAM [0x0031b] = 0x60;
      Memory.RAM [0x0031f] = 0x20;
  }
 }
/* ヨッシーのロードハンティング　end */

/* 美少女雀士スーチーパイ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUUCHIIPAI",10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Com Point 0");
      Memory.RAM [0x00070] = 0x0;
      Memory.RAM [0x00071] = 0x0;
  }

 }
/* 美少女雀士スーチーパイ end */

/* キッドクラウンのクレイジーチェイス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Kid Klown",9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00f34] = 0x50;
  }

 }
/* キッドクラウンのクレイジーチェイス　end */

/* Ｐ－ＭＡＮ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Pｰﾏﾝ",4) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full & Half Transparency & Player 9");
      Memory.RAM [0x00558] = 0x03;
      Memory.RAM [0x000b6] = 0x55;
      Memory.RAM [0x00556] = 0x09;
  }

 }
/* Ｐ－ＭＡＮ　end */

/* Ｇ２　ジェノサイド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GENOCIDE II",9) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x08cdd] = 0xb4;
  }

 }
/* Ｇ２　ジェノサイド　end */

/* なつきクライシスバトル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "NATSUKI CRISIS BATTLE",21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0095f] = 0;
      Memory.RAM [0x00960] = 0x1;
      Memory.RAM [0x00961] = 0;
      Memory.RAM [0x00962] = 0x2;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00a5f] = 0;
      Memory.RAM [0x00a60] = 0;
  }

 }
/* なつきクライシスバトル　end */

/* 美少女戦士セーラームーンＳ 場外乱闘！？主役争奪戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｾｰﾗｰﾑｰﾝ S ｼｭﾔｸｿｳﾀﾞﾂｾﾝ",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00800] = 0x8f;
      Memory.RAM [0x01049] = 0x8f;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00801] = 0;
      Memory.RAM [0x010c9] = 0;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] 1P Life Full & Com Life 0");
      Memory.RAM [0x00800] = 0x8f;
      Memory.RAM [0x01049] = 0x8f;
      Memory.RAM [0x00801] = 0;
      Memory.RAM [0x010c9] = 0;
  }

 }
/* 美少女戦士セーラームーンＳ 場外乱闘！？主役争奪戦　end */

/* 美少女戦士セーラームーンＳＵＰＥＲ Ｓ 全員参加！！主役争奪戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SailorMoonSuperS Vol2",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00800] = 0x8f;
      Memory.RAM [0x01049] = 0x8f;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00801] = 0;
      Memory.RAM [0x010c9] = 0;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] 1P Life Full & Com Life 0");
      Memory.RAM [0x00800] = 0x8f;
      Memory.RAM [0x01049] = 0x8f;
      Memory.RAM [0x00801] = 0;
      Memory.RAM [0x010c9] = 0;
  }

 }
/* 美少女戦士セーラームーンＳＵＰＥＲ Ｓ 全員参加！！主役争奪戦　end */

/* 新機動戦記ガンダムＷ ＥＮＤＬＥＳＳ ＤＵＥＬ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GUNDAMW ENDLESSDUEL",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x01b71] = 0x70;
      Memory.RAM [0x01b80] = 0x2c;
      Memory.RAM [0x01b81] = 0x01;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x01b75] = 0;
  }

 }
/* 新機動戦記ガンダムＷ ＥＮＤＬＥＳＳ ＤＵＥＬ　end */

/* 機動武闘伝Ｇガンダム start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFC GGUNDAM",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x007d4] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00a00] = 0x00;
  }

 }
/* 機動武闘伝Ｇガンダム end */

/* ゲゲゲの鬼太郎 復活！天魔大王 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX GEGEGENOKITARO 1",20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0004e] = 0x64;
  }
 }
/* ゲゲゲの鬼太郎 復活！天魔大王 end */

/* 機動戦士Ｖガンダム start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX VｰGUNDAM",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00522] = 0x60;
  }
 }
/* 機動戦士Ｖガンダム end */

/* ろくでなしＢＬＵＥＳ 対決！東京四天王 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROKUDENASI BLUES",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0071c] = 0xff;
  }
 }
/* ろくでなしＢＬＵＥＳ 対決！東京四天王 end */

/* 幕末降臨伝ＯＮＩstart */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "S-ONI2",6) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp 65535");
      Memory.RAM [0x0010e] = 0xff;
      Memory.RAM [0x0010f] = 0xff;
  }
 }
/* 幕末降臨伝ＯＮＩend */

/* 龍虎の拳　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RYUUKO NO KEN",13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x19307] = 0xff;
      Memory.RAM [0x1930b] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x19441] = 0x00;
      Memory.RAM [0x19442] = 0x00;
  }

 }
/* 龍虎の拳　end */

/* 龍虎の拳２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RYUUKONOKEN2",12) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x14562] = 0x80;
      Memory.RAM [0x14568] = 0x80;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x14a62] = 0x00;
  }

 }
/* 龍虎の拳２　end */

/* ワールドヒーローズ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WORLD HEROES 2",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00574] = 0x96;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00576] = 0x00;
  }

 }
/* ワールドヒーローズ２　end */

/* 超兄貴 爆烈乱闘篇 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｱﾆｷ･ﾊﾞｸﾚﾂ",9) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x066f5] = 0x70;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x066f7] = 0x00;
  }

 }
/* 超兄貴 爆烈乱闘篇 end */

/* チョップリフター３ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Choplifter III",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00d1c] = 0x80;
  }

 }
/* チョップリフター３ end */

/* スーパーファミリーゲレンデ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾌｧﾐﾘｰ ｹﾞﾚﾝﾃﾞ",18) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Goal");
      Memory.RAM [0x00439] = 0x7F;
  }

 }
/* スーパーファミリーゲレンデ　end */

/* ワールドヒーローズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WORLD HEROES   ",15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0107b] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x0117b] = 0x00;
  }

 }
/* ワールドヒーローズ　end */

/* 少年忍者サスケ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SHONEN NINJA SASUKE",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x01e86] = Memory.RAM [0x01ece];
      Memory.RAM [0x01e87] = Memory.RAM [0x01ecf];
  }

 }
/* 少年忍者サスケ　end */

/* 激突弾丸自動車決戦 バトルモービル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE MOBILE",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full & Player 9");
      Memory.RAM [0x0014f] = 0x1c;
      Memory.RAM [0x00cbe] = 0x09;
  }
 }
/* 激突弾丸自動車決戦 バトルモービル　end */

/* 魔神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "M A J I N T E N S E I",21) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Money & Mag Max (Battle End)");
      Memory.RAM [0x000a6] = 0xff;
      Memory.RAM [0x000a7] = 0xff;
      Memory.RAM [0x000a8] = 0xff;
      Memory.RAM [0x000a9] = 0xff;
  }
 }
/* 魔神転生　end */

/* 魔神転生２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾏ ｼﾞﾝ ﾃ ﾝ ｾ ｲ 2",15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp 100 (Battle End)");
      Memory.RAM [0x00684] = 0x64;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Money & Mag Max (Battle End)");
      Memory.RAM [0x00680] = 0xff;
      Memory.RAM [0x00681] = 0xff;
      Memory.RAM [0x00682] = 0xff;
      Memory.RAM [0x00683] = 0xff;
  }
 }
/* 魔神転生２　end */

/* 制服伝説プリティーファイター　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PRETTY FIGHTER", 14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x01770] = 0x00;
      Memory.RAM [0x01771] = 0x05;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x01772] = 0x00;
      Memory.RAM [0x01773] = 0x00;
  }

 }
/* 制服伝説プリティーファイター　end */

/* 妖怪バスター ルカの大冒険　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YOUKAI BUSTER RUKA",18) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0109d] = 0x03;
  }

 }
/* 妖怪バスター ルカの大冒険　end */

/* 神聖紀オデッセリア start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ODYSSELYA   ",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp");
      Memory.RAM [0x00a65] = 0xff;
      Memory.RAM [0x00a66] = 0xff;
      Memory.RAM [0x00a67] = 0xff;
      Memory.RAM [0x00a68] = 0xff;
      Memory.RAM [0x00a69] = 0xff;
      Memory.RAM [0x00a6a] = 0xff;
      Memory.RAM [0x00a6b] = 0xff;
      Memory.RAM [0x00a6c] = 0xff;
      Memory.RAM [0x00a6d] = 0xff;
      Memory.RAM [0x00a6e] = 0xff;
  }

 }
/* 神聖紀オデッセリア end */

/* 花の慶次 雲の彼方に　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾊﾅ ﾉ ｹｲｼﾞ ｸﾓ ﾉ ｶﾅﾀﾆ", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x0104c] = 0xd0;

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x0124c] = 0;
  }
 }
/* 花の慶次 雲の彼方に　end */

/* バトルタイクーン ＦＬＡＳＨ ＨＩＤＥＲＳ ＳＦＸ 　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BATTLE TYCOON", 13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x002ab] = 0x64;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x003ab] = 0;
  }
 }
/* バトルタイクーン ＦＬＡＳＨ ＨＩＤＥＲＳ ＳＦＸ 　end */

/* スーパーアレスタ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ALESTE",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x0006f] = 0x06;
      Memory.RAM [0x000fc] = 0x01;
  }
 }
/* スーパーアレスタ　end */

/* ＧＳ美神 除霊師はナイスバディ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GS MIKAMI",9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0008a] = 0x5;
  }
 }
/* ＧＳ美神 除霊師はナイスバディ　end */

/* キャラバンシューティングコレクション　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Shooting Collection",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility (Star Soldier)");
      Memory.RAM [0x00086] = 0xc;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Full (Hector 87)");
      Memory.RAM [0x000e5] = 0x10;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] The invincibility (Starforce)");
      Memory.RAM [0x0099e] = 0x01; // 連射
      Memory.RAM [0x009ca] = 0x01; // 無敵
  }

 }
/* キャラバンシューティングコレクション　end */

/* ＳＤザ・グレイトバトル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD THE GREATBATTLE", 18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0041d] = 0x1f;
  }
 }
/* ＳＤザ・グレイトバトル　end */

/* ラストファイターツイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LAST FIGHTER TWIN", 17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00454] = 0x60;
  }
 }
/* ラストファイターツイン　end */

/* ザ・グレイトバトル３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 3", 17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00464] = 0x48;
  }
 }
/* ザ・グレイトバトル３　end */

/* ザ・グレイトバトル４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 4", 17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0046c] = 0x20;
  }
 }
/* ザ・グレイトバトル４　end */

/* ザ・グレイトバトル５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 5", 17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0044e] = 0x14;
  }
 }
/* ザ・グレイトバトル５　end */

/* ザ・グレイトバトル外伝２ 祭りだワッショイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｻﾞ･ｸﾞﾚｲﾄﾊﾞﾄﾙ ｶﾞｲﾃﾞﾝ 2", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00434] = 0x14;
  }
 }
/* ザ・グレイトバトル外伝２ 祭りだワッショイ　end */

/* ＭＩＧＨＴＹ　ＭＯＲＰＨＩＮ　ＰＯＷＥＲ　ＲＡＮＧＥＲＳ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POWER RANGERS 1", 15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x004c0] = 0x70;
  }

 }
/* ＭＩＧＨＴＹ　ＭＯＲＰＨＩＮ　ＰＯＷＥＲ　ＲＡＮＧＥＲＳ　end */

/* 北斗の拳６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HOKUTO NO KEN 6", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x002ca] = 0x70;
  }
 }
/* 北斗の拳６　end */

/* 北斗の拳７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HOKUTO NO KEN 7", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00129] = 0x22;
  }
 }
/* 北斗の拳７　end */

/* スキーパラダイスＷＩＴＨスノーボード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SKI PARADISE", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time Max");
      Memory.RAM [0x0006f] = 0x63;
  }
 }
/* スキーパラダイスＷＩＴＨスノーボード　end */

/* ＵＦＯ仮面 ヤキソバン ケトラーの黒い陰謀　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "UFO KAMEN YAKISOBAN", 19) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00175] = 0x28;
  }

 }
/* ＵＦＯ仮面 ヤキソバン ケトラーの黒い陰謀　end */

/* 鉄腕アトム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Tetsuwan Atom", 13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0074e] = 0xa;
  }

 }
/* 鉄腕アトム　end */

/* マジカル ポップン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾏｼﾞｶﾙﾎﾟｯﾌﾟﾝ", 11) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0051a] = 0x6;
  }

 }
/* マジカル ポップン　end */

/* スーパータリカン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾀﾘｶﾝ", 10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x004fd] = 0xc;
  }

 }
/* スーパータリカン　end */

/* ＳＵＰＥＲ Ｅ．Ｄ．Ｆ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER E.D.F.", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00181] = 0x3;
  }

 }
/* ＳＵＰＥＲ Ｅ．Ｄ．Ｆ　end */

/* デッド・ダンス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEAD DANCE", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00f4e] = 0x58;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00fa7] = 0;
  }

 }
/* デッド・ダンス　end */

/* アルカノイド Ｄｏｈ Ｉｔ Ａｇａｉｎ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ARKANOID DOH IT AGAIN",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00316] = 0x1;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Stage Clear");
      Memory.RAM [0x00311] = 0xff;
  }

 }
/* アルカノイド Ｄｏｈ Ｉｔ Ａｇａｉｎ　end */

/* 魔獣王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAJYUUOU", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0009f] = Memory.RAM [0x000a0];
  }
 }
/* 魔獣王　end */

/* バトルブレイズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE BLAZE", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x006d8] = 0xc0;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00700] = 0x00;
  }

 }
/* バトルブレイズ　end */

/* パワーアスリート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Power ATHLETE", 13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x008eb] = 0x40;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x008ec] = 0x00;
  }

 }
/* パワーアスリート　end */

/* あしたのジョー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ASHITANO JOE", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0042c] = 0x20;
      Memory.RAM [0x0042d] = 0x01;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x0052c] = 0x00;
      Memory.RAM [0x0052d] = 0x00;
  }

 }
/* あしたのジョー　end */

/* 松村邦洋伝 最強の歴史をぬりかえろ！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MATSUMURAKUNIHIRODEN", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00123] = 0xe0;
      Memory.RAM [0x00124] = 0x6;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00399] = 0x00;
      Memory.RAM [0x0039a] = 0x00;
  }

 }
/* 松村邦洋伝 最強の歴史をぬりかえろ！　end */

/* 紫炎 ザ・ブレイドチェイサー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SHIEN THE BLADE CHASE", 21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00660] = 0x10;
  }

 }
/* 紫炎 ザ・ブレイドチェイサー　end */

/* キング・オブ・モンスターズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KING OF THE MONSTERS ", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00a50] = 0xf0;
  }

 }
/* キング・オブ・モンスターズ　end */

/* キング・オブ・モンスターズ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF THE MONSTERS2", 21) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x01a3a] = 0x18;
  }

 }
/* キング・オブ・モンスターズ２　end */

/* ＳＵＰＥＲ Ｖ．Ｇ ヴァリアブル・ジオ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super V.G.", 10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x01d36] = 0xa8;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x01e3c] = 0x00;
  }

 }
/* ＳＵＰＥＲ Ｖ．Ｇ ヴァリアブル・ジオ　end */

/* サンダースピリッツ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THUNDER SPIRITS", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00418] = 0xb;
  }
 }
/* サンダースピリッツ　end */

/* サイバリオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SYVALION", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01cc2] = 0x8;
  }
 }
/* サイバリオン　end */

/* バトルマスター 究極の戦士たち　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE MASTER", 13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00a2d] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00a2e] = 0x00;
  }

 }
/* バトルマスター 究極の戦士たち　end */

/* 大仁田厚 ＦＭＷ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FMW       ", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00923] = 0x82;
  }
 }
/* 大仁田厚 ＦＭＷ　end */

/* 魔法騎士レイアース　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RAYEARTH",8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Many Gold (Battle End)");
      Memory.RAM [0x00556] = 0xff;
      Memory.RAM [0x00557] = 0xff;
      Memory.RAM [0x00558] = 0xff;
      Memory.RAM [0x00559] = 0xff;
  }
 }
/* 魔法騎士レイアース　end */

/* ＣＡＣＯＭＡ　ＫＮＩＧＨＴ　カコマナイト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CACOMA KNIGHT", 13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 9");
      Memory.RAM [0x00e4c] = 0x09;
  }
 }
/* ＣＡＣＯＭＡ　ＫＮＩＧＨＴ　カコマナイト　end */

/* クレヨンしんちゃん 嵐を呼ぶ園児　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｸﾚﾖﾝｼﾝﾁｬﾝ ", 14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00461] = 0x03;
  }
 }
/* クレヨンしんちゃん 嵐を呼ぶ園児　end */

/* クレヨンしんちゃん２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｸﾚﾖﾝｼﾝﾁｬﾝ2", 14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0046c] = 0x06;
  }
 }
/* クレヨンしんちゃん２　end */

/* 仮面ライダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｶﾒﾝﾗｲﾀﾞｰ", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00c6a] = 0x40;
  }
 }
/* 仮面ライダー　end */

/* マジンガーＺ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ﾏｼﾞﾝｶﾞｰZ", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0072e] = 0x7f;
      Memory.RAM [0x0072f] = 0x02;
  }
 }
/* マジンガーＺ　end */

/* ピクロスＮＰ６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.6",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07583] = 0x1d;
      Memory.RAM [0x07585] = 0x3b;
  }

 }
/* ピクロスＮＰ６　end */

/* Ｆ－ＺＥＲＯ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "F-ZERO  ", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Fuel Full & Turbo Max");
      Memory.RAM [0x000c9] = 0x0;
      Memory.RAM [0x000ca] = 0x8;
      Memory.RAM [0x00cf3] = 0x3;
  }
 }
/* Ｆ－ＺＥＲＯ　end */

/* 豪槍神雷伝説 武者「ＭＵＳＹＡ」　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MUSYA   ", 8) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0101a] = 0x10;
  }

 }
/* 豪槍神雷伝説 武者「ＭＵＳＹＡ」　end */

/* エルファリア２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ELFARIA2", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp Max");
      Memory.RAM [0x00aa2] = Memory.RAM [0x00aa5] = 0xe7;
      Memory.RAM [0x00aa3] = Memory.RAM [0x00aa6] = 0x03;

      Memory.RAM [0x00ad2] = Memory.RAM [0x00ad5] = 0xe7;
      Memory.RAM [0x00ad3] = Memory.RAM [0x00ad6] = 0x03;

      Memory.RAM [0x00b02] = Memory.RAM [0x00b05] = 0xe7;
      Memory.RAM [0x00b03] = Memory.RAM [0x00b06] = 0x03;

      Memory.RAM [0x00b32] = Memory.RAM [0x00b35] = 0xe7;
      Memory.RAM [0x00b33] = Memory.RAM [0x00b36] = 0x03;
  }

 }
/* エルファリア２　end */

/* クロックタワー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CLOCK TOWER SFX", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x00bf9] = 0x64;
  }

 }
/* クロックタワー　end */

/* 機動装甲ダイオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DION    ", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life 5 & Bomb 3");
      Memory.RAM [0x00b14] = 0x3;
      Memory.RAM [0x00b48] = 0x5;
  }
 }
/* 機動装甲ダイオン　end */

/* スペースインベーダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPACE INVADERS",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 9");
      Memory.RAM [0x00395] = 0x9;
  }
 }
/* スペースインベーダー　end */

/* ピクロスＮＰ７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.7",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07583] = 0x1d;
      Memory.RAM [0x07585] = 0x3b;
  }

 }
/* ピクロスＮＰ７　end */

/* ファーランドストーリー２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FARLANDSTORY2",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp & Gold Max (Battle End)");
      Memory.RAM [0x004ae] = 0xff;
      Memory.RAM [0x004af] = 0xff;
      Memory.RAM [0x004b7] = 0xff;
      Memory.RAM [0x004b8] = 0xff;
  }

 }
/* ファーランドストーリー２　end */

/* デュアルオーブ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DUAL ORB     ",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp & Gold Max (Battle End)");
      Memory.RAM [0x00e51] = 0x7f;
      Memory.RAM [0x00e52] = 0x96;
      Memory.RAM [0x00e53] = 0x98;
      Memory.RAM [0x0111b] = 0x7f;
      Memory.RAM [0x0111c] = 0x96;
      Memory.RAM [0x0111d] = 0x98;
  }

 }
/* デュアルオーブ　end */

/* デュアルオーブ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DUAL ORB II",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Many Gold (Battle End)");
      Memory.RAM [0x040ee] = 0xff;
      Memory.RAM [0x040ef] = 0xff;
      Memory.RAM [0x040f0] = 0xff;
      Memory.RAM [0x040f1] = 0xff;
  }

 }
/* デュアルオーブ２　end */

/* デスブレイド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEATH BRADE ", 12) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00a10] = 0x50;
  }

 }
/* デスブレイド　end */

/* マグナブラバン 遍歴の勇者　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAGNA BRABAN",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp (Battle End)");
      Memory.RAM [0x01e36] = 0xff;
      Memory.RAM [0x01e37] = 0xff;
//      Memory.RAM [0x01e38] = 0xff;
//      Memory.RAM [0x01e39] = 0xff;
  }

 }
/* マグナブラバン 遍歴の勇者　end */

/* ダイナウォーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DINOSAURS (J)", 13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full & Half Transparency");
      Memory.RAM [0x016ed] = 0x05;
      Memory.RAM [0x01725] = 0x20;
  }

 }
/* ダイナウォーズ　end */

/* ニトロパンクス マイトヘッズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NITROPUNKS (JAPAN)", 18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00006] = 0x20;
  }

 }
/* ニトロパンクス マイトヘッズ　end */

/* がんばれ大工の源さん　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HAMMERIN' HARRY (JPN)", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x0ecd5] = 0x50;
  }

 }
/* がんばれ大工の源さん　end */

/* プロック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PLOK    ", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00800] = 0xa0;
      Memory.RAM [0x00806] = 0xa0;
  }

 }
/* プロック　end */

/* ダライアス・フォース　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DARIUS FORCE", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility (Stage Clear Code Off)");
      Memory.RAM [0x00113] = 0x20;
//      Memory.RAM [0x00131] = 0x2;
  }
 }
/* ダライアス・フォース　end */

/* ダライアス・ツイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DARIUS TWIN", 11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01777] = 0x20;
  }

 }
/* ダライアス・ツイン　end */

/* ブレイゾン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BLAZEON   ", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01200] = 0x10;
  }

 }
/* ブレイゾン　end */

/* 機甲警察メタルジャック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METAL JACK  ", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x00060] = 0x4f;
  }

 }
/* 機甲警察メタルジャック　end */

/* 美食戦隊 薔薇野郎　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BARAYAROU   ", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x002b4] = 0x80;
  }

 }
/* 美食戦隊 薔薇野郎　end */

/* レンダリング・レンジャーＲ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RENDERING RANGER R2", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x006bc] = 0x05;
  }

 }
/* レンダリング・レンジャーＲ２　end */

/* 迦楼羅王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｶﾙﾗｵｳ     ", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Half Transparency");
      Memory.RAM [0x00065] = 0x9d;
  }

 }
/* 迦楼羅王　end */

/* ジェリーボーイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JERRY BOY   ", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Half Transparency");
      Memory.RAM [0x00440] = 0x20;
  }

 }
/* ジェリーボーイ　end */

/* 飛龍の拳Ｓ ＧＯＬＤＥＮ ＦＩＧＨＴＥＲ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOLDEN FIGHTER", 14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x009d7] = 0xf0;
      Memory.RAM [0x01402] = 0xf0;
  }

 }
/* 飛龍の拳Ｓ ＧＯＬＤＥＮ ＦＩＧＨＴＥＲ end */

/* 飛龍の拳Ｓ ＨＹＰＥＲ ＶＥＲＳＩＯＮ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HIRYU NO KEN HYPER", 18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x009d7] = 0xf0;
      Memory.RAM [0x01402] = 0xf0;
  }

 }
/* 飛龍の拳Ｓ ＨＹＰＥＲ ＶＥＲＳＩＯＮ end */

/* ＳＤ飛龍の拳 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD HIRYU NO KEN", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x010d1] = 0x60;
  }

 }
/* ＳＤ飛龍の拳 end */

/* ゴーストチェイサー電精　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GHOST CHASER DENSEI", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x041a5] = 0x38;
  }
 }
/* ゴーストチェイサー電精　end */

/* ピクロスＮＰ８　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.8",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time stop");
      Memory.RAM [0x07583] = 0x1d;
      Memory.RAM [0x07585] = 0x3b;
  }

 }
/* ピクロスＮＰ８　end */

/* 魔陀羅２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MORYO SENKI MADARA 2",20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold 65535 (Battle End)");
      Memory.RAM [0x002a6] = 0xff;
      Memory.RAM [0x002a7] = 0xff;
      Memory.RAM [0x02a90] = 0xff;
      Memory.RAM [0x02a91] = 0xff;
  }
 }
/* 魔陀羅２　end */

/* ＳＵＰＥＲ ＰＡＮＧ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER PANG",10) == 0)
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Bubble Stop");
      Memory.RAM [0x000c9] = 0x01;
  }

 }
/* ＳＵＰＥＲ ＰＡＮＧ　end */

/* 押忍！！ 空手部　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OSSU!! KARATEBU",15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00a15] = 0xa0;
  }
 }
/* 押忍！！ 空手部　end */

/* サンサーラナーガ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Sansa 2   ",10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Exp 65535");
      Memory.RAM [0x01562] = 0xff;
      Memory.RAM [0x01563] = 0xff;
  }

 }
/* サンサーラナーガ２　end */

/* インディ・ジョーンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INDIANA JONES GREAT", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("[R] Half Transparency & Life Full");
      Memory.RAM [0x00120] = 0x06;
      Memory.RAM [0x00123] = 0x00;
  }
 }
/* インディ・ジョーンズ　end */

/* タイムコップ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Time Cop Japan", 14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Half Transparency");
      Memory.RAM [0x006f9] = 0x0a;
  }
 }
/* タイムコップ　end */

/* サイボーグ００９　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBORG 009",10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] HP & SP Max");
      Memory.RAM [0x00ae1] = 0x3c;
      Memory.RAM [0x00ae3] = 0x3c;
  }

 }
/* サイボーグ００９　end */

/* スーパービックリマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER BIKKURIMAN",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x0145c] = 0x5d;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] COM Life 0");
      Memory.RAM [0x0148c] = 0;
  }

 }
/* スーパービックリマン　end */

/* すーぱーぷよぷよ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER PUYOPUYO  ",16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x00753] = 0x10;
  }
 }
/* すーぱーぷよぷよ　end */

/* すーぱーぷよぷよ通　＆　すーぱーぷよぷよ通リミックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾌﾟﾖﾌﾟﾖﾂｳ",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x00793] = 0x10;
  }
 }
/* すーぱーぷよぷよ通　＆　すーぱーぷよぷよ通リミックス　end */

/* ファーストサムライ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FIRST SAMURAI", 13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Full");
      Memory.RAM [0x0006e] = 0x3f;
  }

 }
/* ファーストサムライ　end */

/* キン肉マン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｷﾝﾆｸﾏﾝ 1", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x004f3] = 0x8;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] COM Life 0");
      Memory.RAM [0x00553] = 0;
  }

 }
/* キン肉マン　end */

/* ハイパーゾーン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HYPER ZONE", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Power Full");
      Memory.RAM [0x018f0] = 0xff;
  }

 }
/* ハイパーゾーン　end */

/* ドラゴンナイト４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGON KNIGHT 4", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Item Full");
      Memory.RAM [0x007af] = 0xff;
      Memory.RAM [0x007b0] = 0xff;
      Memory.RAM [0x007b1] = 0xff;
  }

 }
/* ドラゴンナイト４　end */

/* サイバーナイト２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBER KNIGHT 2", 14) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] LP & EP Max (This Code Battle Only)");
      Memory.RAM [0x0062e] = Memory.RAM [0x00642] = Memory.RAM [0x00656] = 0x63;
      Memory.RAM [0x0066a] = Memory.RAM [0x0067e] = Memory.RAM [0x00692] = 0x63;
      Memory.RAM [0x007fb] = Memory.RAM [0x00861] = Memory.RAM [0x008a5] = 0x63;
      Memory.RAM [0x01042] = Memory.RAM [0x01075] = Memory.RAM [0x010a8] = 0x63;
  }

 }
/* サイバーナイト２　end */

/* サイバーナイト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBER KNIGHT  ", 14) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Master Player Nouryoku Point (Start Only)");
       Memory.RAM [0x00208] = 0x2;
  }

 }
/* サイバーナイト　end */

/* すーぱー忍者くん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER NINJA KUN", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Half Transparency");
       Memory.RAM [0x0007a] = 0x80;
  }
 }
/* すーぱー忍者くん　end */

/* 真・女神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY  ", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Mag & Gold (Battle End)");
      Memory.RAM [0x005d6] = Memory.RAM [0x005d7] = 0xff;
      Memory.RAM [0x005d8] = Memory.RAM [0x005d9] = 0xff;
      Memory.RAM [0x005da] = Memory.RAM [0x005db] = 0xff;
      Memory.RAM [0x00520] = Memory.RAM [0x00521] = 0xff;
      Memory.RAM [0x0160a] = Memory.RAM [0x0160b] = 0xff;
  }
 }
/* 真・女神転生　end */

/* 大貝獣物語２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DAIKAIJYUMONOGATARI2", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
      Memory.RAM [0x08084] = Memory.RAM [0x08085] = 0xff;
      Memory.RAM [0x08086] = Memory.RAM [0x08087] = 0xff;
  }
 }
/* 大貝獣物語２　end */

/* 南国少年パプワくん start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NANGOKUSYONEN PAPUWA", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00120] = 0xff;

  }
 }
/* 南国少年パプワくん end */

/* ハーメルンのバイオリン弾き start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HARMELUNNOBAIOLINHIKI", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00870] = 0x10;
  }
 }
/* ハーメルンのバイオリン弾き end */

/* ツヨシしっかりしなさい 対戦ぱずるだま　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "tsuyoshi pazurudama",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x01d50] = 0x08;
  }

 }
/* ツヨシしっかりしなさい 対戦ぱずるだま　end */

/* コラムス　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "COLUMNS  ",9) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x05a37] = 0x08;
      Memory.RAM [0x003d8] = 0x20;
      Memory.RAM [0x0051a] = 0;
  }

 }
/* コラムス　end */

/* マジカルドロップ２　/ マジカルドロップ２　文化放送版　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MAGICAL DROP 2",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x010e0] = 0x00;
  }

 }
/* マジカルドロップ２　/ マジカルドロップ２　文化放送版　end */

/* ロックマンＸ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X2",10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x00a08] = 0x8;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max");
     Memory.RAM [0x009ff] = 0x10;
  }

 }
/* ロックマンＸ２　end */

/* ロックマンＸ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X3",10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x00a08] = 0x8;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Life Max");
     Memory.RAM [0x009ff] = 0x1c;
  }

 }
/* ロックマンＸ３　end */

/* デザエモン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEZAEMON", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility & Bomb 5");
      Memory.RAM [0x019d3] = 0x5;
      Memory.RAM [0x019e6] = 0x1;
  }
 }
/* デザエモン　end */

/* スーパーＨＱ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER H.Q.  ", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time 90 & Turbo 3 & Life Max");
      Memory.RAM [0x0127b] = 0x90; // Time
      Memory.RAM [0x0127c] = 0xff; // Life
      Memory.RAM [0x01267] = 0x3; // Turbo
  }
 }
/* スーパーＨＱ　end */

/* 雷電伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RAIDEN DENSETSU", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 3 & Bomb 3 & Wepon Max");
      Memory.RAM [0x0101a] = 0x07;
      Memory.RAM [0x01c57] = 0x03;
      Memory.RAM [0x01c59] = 0x03;
  }
 }
/* 雷電伝説　end */

/* 拳闘王 ワールドチャンピオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KENTOUOU WORLDCHAMPIO", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Punch Point 6 & Com Punch Point 0");
      Memory.RAM [0x00057] = 0x06;
      Memory.RAM [0x00058] = 0x00;
  }

 }
/* 拳闘王 ワールドチャンピオン　end */


/* ロックンロールレーシング start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCK N  ROLL RACING", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Money Max");
      Memory.RAM [0x013bd] = 0xff;

  }

 }
/* ロックンロールレーシング end */

/* Ｒ．Ｐ．Ｍ Ｒａｃｉｎｇ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RPM RACING  ", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Money Max");
      Memory.RAM [0x00a26] = 0x99;
  }

 }
/* Ｒ．Ｐ．Ｍ Ｒａｃｉｎｇ end */

/* スーパーファイヤープロレスリングＸ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIRE PROWRESTLING X", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Edit Point Free");
      Memory.RAM [0x016bc] = 0x00;
  }

 }
/* スーパーファイヤープロレスリングＸ end */

/* スーパーファイヤープロレスリングＸプレミアム start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFPX PREMIUM version", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Edit Point Free");
      Memory.RAM [0x016be] = 0x00;
  }

 }
/* スーパーファイヤープロレスリングＸプレミアム end */

/* フライングヒーロー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FLYING HERO BUGYURU",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility & Bomb 05");
      Memory.RAM [0x0103f] = 0xb4;
      Memory.RAM [0x0005a] = 0x05;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Bomb 05");
       Memory.RAM [0x0005a] = 0x05;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x0103f] = 0xb4;
  }

 }
/* フライングヒーロー　end */

/* 真・女神転生２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY 2", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Mag & Gold (Battle End)");
      Memory.RAM [0x007b3] = Memory.RAM [0x007b4] = Memory.RAM [0x007b5] = Memory.RAM [0x007b6] = 0xff;
      Memory.RAM [0x007b7] = Memory.RAM [0x007b8] = Memory.RAM [0x007b9] = Memory.RAM [0x007ba] = 0xff;
  }

 }
/* 真・女神転生２　end */

/* 真・女神転生if　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY X", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Mag & Gold (Battle End)");
      Memory.RAM [0x007b2] = Memory.RAM [0x007b3] = Memory.RAM [0x007b4] = Memory.RAM [0x007b5] = 0xff;
      Memory.RAM [0x007b6] = Memory.RAM [0x007b7] = Memory.RAM [0x007b8] = Memory.RAM [0x007b9] = 0xff;
  }
 }
/* 真・女神転生if　end */

/* ゴジラ怪獣大決戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｺﾞｼﾞﾗ ｶｲｼﾞｭｳﾀﾞｲｹｯｾﾝ",19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life full");
      Memory.RAM [0x005e9] = Memory.RAM [0x005ed] = Memory.RAM [0x005f1] = 0x68;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x005eb] = Memory.RAM [0x005ef] = Memory.RAM [0x005f3] = 0;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] 1P Life full & Com Life 0");
      Memory.RAM [0x005e9] = Memory.RAM [0x005ed] = Memory.RAM [0x005f1] = 0x68;
      Memory.RAM [0x005eb] = Memory.RAM [0x005ef] = Memory.RAM [0x005f3] = 0;
  }

 }
/* ゴジラ怪獣大決戦　end */

/* 鬼塚 勝也 スーパーヴァーチャルボクシング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER VIRTUAL BOXING",20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life full");
      Memory.RAM [0x00390] = Memory.RAM [0x00520] = 0x7f;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00391] = Memory.RAM [0x00521] = 0;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] 1P Life full & Com Life 0");
      Memory.RAM [0x00390] = Memory.RAM [0x00520] = 0x7f;
      Memory.RAM [0x00391] = Memory.RAM [0x00521] = 0;
  }

 }
/* 鬼塚 勝也 スーパーヴァーチャルボクシング　end */

/* 遊人 雀獣学園２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JANJYU GAKUEN 2", 15) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] State Max");
      Memory.RAM [0x00a06] = Memory.RAM [0x00a08] = Memory.RAM [0x00a0c] = 0x90;
      Memory.RAM [0x00a0e] = 0;
  }

 }
/* 遊人 雀獣学園２　end */

/* レッキングクルー９８　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GK-WRECKING CREW", 16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x00472] = 0x02;
  }
 }
/* レッキングクルー９８　end */

/* テトリス バトル外伝 武闘外伝　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TETRIS BATTLE GAIDEN", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x00482] = 0xf0;
  }
 }
/* テトリス バトル外伝 武闘外伝　end */

/* どっすん！ 岩石バトル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾞｯｽﾝ ｶﾞﾝｾｷ ﾊﾞﾄﾙ", 16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x03877] = 0;
  }
 }
/* どっすん！ 岩石バトル　end */

/* レッスルマニア・ジ・アーケードゲーム　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WRESTLEMANIA  ", 14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x0b8ba] = Memory.RAM [0x0b8c4] = Memory.RAM [0x0b8bc] = Memory.RAM [0x0b8c6] = 0;

  }
 }
/* レッスルマニア・ジ・アーケードゲーム　end */

/* Ｔ２ ザ・アーケードゲーム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T2 ARCADE  ", 11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max & Gun Max");
      Memory.RAM [0x0008a] = 0x99;
      Memory.RAM [0x0008b] = 0x9;

      Memory.RAM [0x0007f] = 0x7f;
      Memory.RAM [0x006b7] = 0x7f;
  }
 }
/* Ｔ２ ザ・アーケードゲーム　end */

/* つっぱり大相撲 立身出世編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾂｯﾊﾟﾘ ｵｵｽﾞﾓｳ ﾘｯｼﾝｼｭｯｾ", 21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("[R] 1P Life Max & Com Life 0");
      Memory.RAM [0x00ab4] = 0x7f;
      Memory.RAM [0x00ab5] = 0;
  }

 }
/* つっぱり大相撲 立身出世編　end */

/* すぱぽーん　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｽﾊﾟﾎﾟｰﾝ   ", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 3 & Star Max");
      Memory.RAM [0x0019a] = 0x03;
      Memory.RAM [0x0019e] = 0x04;
  }

 }
/* すぱぽーん　end */

/* すぱぽーんＤＸ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｽﾊﾟﾎﾟｰﾝ DX", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 3 & Star Max");
      Memory.RAM [0x0019a] = 0x03;
      Memory.RAM [0x0019e] = 0x04;
  }

 }
/* すぱぽーんＤＸ　end */

/* 超時空要塞マクロス スクランブルバルキリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "shooting macross", 16) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00a28] = 0x80;
      Memory.RAM [0x00a29] = 0x02;
  }

 }
/* 超時空要塞マクロス スクランブルバルキリー　end */

/* Ｍｒ．ＤＯ！　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Mr.Do!  ", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x006b0] = 0x0d;
  }
 }
/* Ｍｒ．ＤＯ！　end */

/* サイコドリーム　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Psycho dream", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility & Flash Attack & Life Max");
      Memory.RAM [0x01e40] = 0x10;
      Memory.RAM [0x01e59] = 0x63;
      Memory.RAM [0x01e2a] = 0x03;
  }

 }
/* サイコドリーム　end */

/* ラストバイブル３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LAST BIBLE 3", 12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
      Memory.RAM [0x01600] = Memory.RAM [0x01601] = Memory.RAM [0x01604] = Memory.RAM [0x01605] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Level Up Point Lock");
      Memory.RAM [0x0072a] = 0x2;
  }

 }
/* ラストバイブル３　end */

/* クラッシュ・ダミー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INCRED. CRASH DUMMIES",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x01338] = 0x19;
  }

 }
/* クラッシュ・ダミー　end */

/* バーチャルバート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VIRTUAL BART",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x00b4c] = 0x27;
  }

 }
/* バーチャルバート　end */

/* スターゲート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STARGATE",8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The half transparency");
      Memory.RAM [0x02d82] = 0x19;
  }

 }
/* スターゲート　end */

/* 戦国伝承　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SENGOKU DENSYO",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x01300] = Memory.RAM [0x01302] = 0x14;
  }

 }
/* 戦国伝承　end */

/* サイドポケット　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SIDE POCKET",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Ball 16");
      Memory.RAM [0x01094] = 0x10;
  }

 }
/* サイドポケット　end */

/* 大相撲魂　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OZUMOU SPIRIT",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Tairyoku Max (1P)");
      Memory.RAM [0x00226] = Memory.RAM [0x00227] = Memory.RAM [0x00228] = 0xff;
      Memory.RAM [0x00266] = Memory.RAM [0x00267] = Memory.RAM [0x00268] = 0;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Tairyoku Max (2P)");
      Memory.RAM [0x00226] = Memory.RAM [0x00227] = Memory.RAM [0x00228] = 0;
      Memory.RAM [0x00266] = Memory.RAM [0x00267] = Memory.RAM [0x00268] = 0xff;
  }

 }
/* 大相撲魂　end */

/* Ｗｏｌｆｅｎｓｔｅｍ３Ｄ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WOLFENSTEIN 3D",14) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life 100%");
      Memory.RAM [0x08955] = 0x64;
  }

 }
/* Ｗｏｌｆｅｎｓｔｅｍ３Ｄ　end */

/* エメラルドトラゴン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "EMERALD DRAGON",14) == 0) 
 {
		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Many Exp (Battle End)");
      Memory.RAM [0x012a5] = 0xff;
      Memory.RAM [0x012a6] = 0xff;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] Not Battle");
      Memory.RAM [0x016bd] = 0x00;
  }

 }
/* エメラルドドラゴン　end */

/* スマッシュＴＶ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SMASH T.V.",10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x018a9] = Memory.RAM [0x018aa] = 0x01;
  }

 }
/* スマッシュＴＶ　end */

/* レボリューションＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REVOLUTION X",12) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P & 2P Recode 999 & Life Max");
      Memory.RAM [0x00088] = Memory.RAM [0x0008e] = 0x99;
      Memory.RAM [0x00089] = Memory.RAM [0x0008f] = 0x09;
      Memory.RAM [0x0022b] = Memory.RAM [0x0022d] = 0xff;
  }

 }
/* レボリューションＸ　end */

/* エイリアン３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALIEN-3",7) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max & Gun Max");
      Memory.RAM [0x0129c] = 0x63;
      Memory.RAM [0x0162c] = 0x63;
      Memory.RAM [0x01634] = 0x63;
  }

 }
/* エイリアン３　end */

/* ドラッキーの Ａりーぐさっかー （イマジニアズームブランド）start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "A LEAGUE SOCCER",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Point 99 & Time 0:00");
      Memory.RAM [0x0156a] = 0x63;
      Memory.RAM [0x013ee] = 0x00;
      Memory.RAM [0x013f2] = 0x00;
  }

 }
/* ドラッキーの Ａりーぐさっかー （イマジニアズームブランド）end */

/* ドラッキーの 動物スポ根 草やきう （イマジニアズームブランド）start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DORAKEY NO KUSAYAKIU",20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Point 99 & 2 Out");
      Memory.RAM [0x0053e] = 0x63;
      Memory.RAM [0x0118b] = 0x02;
  }

 }
/* ドラッキーの 動物スポ根 草やきう （イマジニアズームブランド）end */

/* ドラッキーのパズルツアー９４ （イマジニアズームブランド）start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DOLUCKY PUZZLE TOUR",19) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Bomb 03");
      Memory.RAM [0x06588] = 0x03;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] 1P Player Win");
      Memory.RAM [0x03a28] = 0x02;
  }

 }
/* ドラッキーのパズルツアー９４ （イマジニアズームブランド）end */

/* おとぼけ忍者コロシアム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｵﾄﾎﾞｹﾆﾝｼﾞｬｺﾛｼｱﾑ",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x0074c] = Memory.RAM [0x0074e] = 0x2b;
  }

 }
/* おとぼけ忍者コロシアム　end */

/* スーパーキックボクシング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER KICK BOXING",17) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x00221] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x00222] = 0x00;
  }

 }
/* スーパーキックボクシング　end */

/* スーパーウルトラ ベースボール　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ULTRA BASEBALL",20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Edit Point Max");
     for (int i = 0xc80; i < 0xc94; i++)
    {
      Memory.RAM [i] = 0xff;
    }
  }

 }
/* スーパーウルトラ ベースボール　end */

/* ウルトラベースボール実名版　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ULTRA BASEBALL2  ",17) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Edit Point Max");
     for (int i = 0xc80; i < 0xc94; i++)
    {
      Memory.RAM [i] = 0xff;
    }
  }

 }
/* ウルトラベースボール実名版　end */

/* アニマル武乱伝 ブルータル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BRUTAL    ",10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x0156c] = 0x60;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x015e4] = 0x00;
  }

 }
/* アニマル武乱伝 ブルータル　end */

/* ストーンプロテクターズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STONE PROTECTORS",16) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x013cc] = 0xa0;
      Memory.RAM [0x013ce] = 0xa0;
  }

 }
/* ストーンプロテクターズ　end */

/* プロ野球 熱闘パズルスタジアム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PUZZLE STADIUM",14) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Player Win");
      Memory.RAM [0x0012f] = 0x0a;
      Memory.RAM [0x0013f] = 0x00;
      Memory.RAM [0x000b5] = 0x03;
  }

 }
/* プロ野球 熱闘パズルスタジアム　end */

/* 炎の闘球児ドッジ弾平　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾞｯｼﾞﾀﾞﾝﾍﾟｲ",11) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Player Win");
      Memory.RAM [0x00702] = 0x00;
  }

 }
/* 炎の闘球児ドッジ弾平　end */

/* サーク　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "XAK 1  ",7) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Full");
      Memory.RAM [0x0050c] = Memory.RAM [0x00528];
      Memory.RAM [0x0050d] = Memory.RAM [0x00529];
  }

 }
/* サーク　end */

/* ポポイっとへべれけ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾎﾟﾎﾟｲｯﾄ ﾍﾍﾞﾚｹ",13) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Player Win");
      Memory.RAM [0x000a7] = 0x00;
      Memory.RAM [0x000a8] = 0x00;
      Memory.RAM [0x000a9] = 0x00;
  }

 }
/* ポポイっとへべれけ　end */

/* へべれけのおいしいパズルはいりませんか　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HEBEREKE NO PUZZLE",18) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Time Stop");
      Memory.RAM [0x01195] = 0x19;
      Memory.RAM [0x011d5] = 0x19;
  }

 }
/* へべれけのおいしいパズルはいりませんか　end */

/* へべれけのぽぷーん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HEBEREKE NO POPUN",17) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Player Win");
      Memory.RAM [0x0132c] = 0x03;
  }

 }
/* へべれけのぽぷーん　end */

/* Ｃｕ－Ｏｎ－Ｐａ ＳＦＣ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Cu-On-Pa SFC",12) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Stage Clear");
      Memory.RAM [0x00695] = 0x00;
  }
 }
/* Ｃｕ－Ｏｎ－Ｐａ ＳＦＣ　end */

/* ジグザグキャット　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ZIG ZAG CAT",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 5");
      Memory.RAM [0x01936] = 0x05;
  }

 }
/* ジグザグキャット　end */

/* だるま道場　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾀﾞﾙﾏﾄﾞｳｼﾞｮｳ",11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Timer Full");
      Memory.RAM [0x08004] = 0xa8;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Remainder 9 hand");
      Memory.RAM [0x004c2] = 0x09;
  }

 }
/* だるま道場　end */

/* 実況パワープロレスリング９６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JIKKYOU-PROWRESTLING",20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Waza Point Max");
      Memory.RAM [0x01228] = Memory.RAM [0x0122a] = Memory.RAM [0x0122c] = 0xe7;
      Memory.RAM [0x01229] = Memory.RAM [0x0122b] = Memory.RAM [0x0122d] = 0x03;

  }

 }
/* 実況パワープロレスリング９６　end */

/* イデアの日　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "IDEA NO HI",10) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
      Memory.RAM [0x014fa] = Memory.RAM [0x014fc] = 0xff;
      Memory.RAM [0x014fb] = Memory.RAM [0x014fd] = 0xff;
  }

 }
/* イデアの日　end */

/* アクロバットミッション　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ACROBAT MISSION",15) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 9");
      Memory.RAM [0x00412] = 0x9;
  }

 }
/* アクロバットミッション　end */

/* ソードマニアック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SWORD MANIAC",12) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max & Player 9");
      Memory.RAM [0x00a18] = 0xa0;
      Memory.RAM [0x00a3e] = 0x9;
  }

 }
/* ソードマニアック　end */

/* らんま１／２ 奥義邪暗拳　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RANMA1/2 OUGIJAANKEN",20) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player Win");
      Memory.RAM [0x00246] = 0x00;
      Memory.RAM [0x00248] = 0x63;
  }

 }
/* らんま１／２ 奥義邪暗拳　end */

/* バトルトード イン バトルマニアック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BT IN BATTLEMANIACS",19) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Life Max");
      Memory.RAM [0x00e5e] = 0x10;
      Memory.RAM [0x00e60] = 0x10;
  }

 }
/* バトルトード イン バトルマニアック　end */

/* パワー オブ ザ ハイアード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Power of the Hired",18) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Neina & dino Exp 100");
      Memory.RAM [0x0081c] = 0x64;
      Memory.RAM [0x00918] = 0x64;
  }

 }
/* パワー オブ ザ ハイアード　end */

/* 対決！！ ブラスナンバーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BRASS NUMBERS",13) == 0) 
 {

		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x002c6] = 0x40;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0");
      Memory.RAM [0x003c6] = 0x00;
  }

 }
/* 対決！！ ブラスナンバーズ　end */

/* 天外魔境ZERO start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HU TENGAI MAKYO ZERO ",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold Max (Battle End)");
      Memory.RAM [0x01950] = 0x3f;
      Memory.RAM [0x01951] = 0x42;
      Memory.RAM [0x01952] = 0x0f;

      Memory.RAM [0x0194b] = 0xff;
      Memory.RAM [0x0194c] = 0xff;
      Memory.RAM [0x0194d] = 0xff;
  }
 }
/* 天外魔境ZERO end */

/* 天外魔境ZERO 少年ジャンプの章 start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "JUMP TENGAIMAKYO ZERO",21) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many Exp & Gold Max (Battle End)");
      Memory.RAM [0x01950] = 0x3f;
      Memory.RAM [0x01951] = 0x42;
      Memory.RAM [0x01952] = 0x0f;

      Memory.RAM [0x0194b] = 0xff;
      Memory.RAM [0x0194c] = 0xff;
      Memory.RAM [0x0194d] = 0xff;
  }
 }
/* 天外魔境ZERO 少年ジャンプの章 end */

/* ガンフォース　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GUNFORCE", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x00055] = 0xff; // 1P無敵
      Memory.RAM [0x00056] = 0xff; // 2P無敵
  }

 }
/* ガンフォース　end */

/* ３次元格闘ボールズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Ballz  ", 6) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x002ae] = 0xc8;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] COM Life Zero");
      Memory.RAM [0x00eba] = 0;
  }

 }
/* ３次元格闘ボールズ　end */

/* スーファミターボ専用　激走戦隊カーレンジャー　全開！レーサー戦士start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], " CAR RANGEAR", 11) == 0))
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] The invincibility");
      Memory.RAM [0x01a00] = 0x80;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] 1P Life Max");
      Memory.RAM [0x01a40] = 0x0f;
  }

 }
/* スーファミターボ専用　激走戦隊カーレンジャー　全開！レーサー戦士end */

/* スーファミターボ専用　美少女戦士セーラームーン　セーラースターズ　ふわふわパニック２start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "ｾｰﾗｰｽﾀｰｽﾞﾌﾜﾌﾜ2", 14) == 0))
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Win");
      Memory.RAM [0x01b5f] = 0x00;
      Memory.RAM [0x01b60] = 0x63;
  }

 }
/* スーファミターボ専用　美少女戦士セーラームーン　セーラースターズ　ふわふわパニック２end */

/* マリオペイント　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MARIOPAINT", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Player 3 (Flyswatter Games)");
      Memory.RAM [0x10018] = 0x03;
  }

 }
/* マリオペイント　end */

/* ハロー! パックマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾊﾛｰ!ﾊﾟｯｸﾏﾝ", 10) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Power food 3");
      Memory.RAM [0x00506] = 0x03;
  }

 }
/* ハロー! パックマン　end */

/* スーパー大相撲 熱戦大一番　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾈｯｾﾝｵｵｲﾁﾊﾞﾝ", 11) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Win");
      Memory.RAM [0x00203] = 0x7f; // 1P 気合い
      Memory.RAM [0x00205] = 0x7f; // 1P 足腰

      Memory.RAM [0x00303] = 0; // 2P 気合い
      Memory.RAM [0x00305] = 0; // 2P 足腰

  }

 }
/* スーパー大相撲 熱戦大一番　end */

/* カービィのきらきらきっず　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KIRBY NO KIRA KIZZU", 19) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1Player 29-chains Combo");
      Memory.RAM [0x0895c] = 0x1c; 
  }

 }
/* カービィのきらきらきっず　end */

/* ミニ四駆レッツ＆ゴー！！ ＰＯＷＥＲ ＷＧＰ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MINI4KU LETS&GO WGP2", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Bakuretsu Power Max");

    for (int i = 0; i < 0xa; i++)
    {
int cx;
cx=i*0x8a;
      Memory.RAM [0x00ab0+cx] = 0;   // 爆裂パワー
      Memory.RAM [0x00ab1+cx] = 0x7;
      Memory.RAM [0x00ab4+cx] = 0;   // ダメージ
      Memory.RAM [0x00ab5+cx] = 0x7;
   }

  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Special Bakuretsu Power Max");

    for (int i = 0; i < 0xa; i++)
    {
int cx;
cx=i*0x8a;
      Memory.RAM [0x00ab0+cx] = 0;   // 爆裂パワー
      Memory.RAM [0x00ab1+cx] = 0x7;
      Memory.RAM [0x00ab4+cx] = 0;   // ダメージ
      Memory.RAM [0x00ab5+cx] = 0x7;
      Memory.RAM [0x00ac8+cx] = 0x28;   // 必殺パワー
      Memory.RAM [0x00ac9+cx] = 0; 
   }

  }

 }
/* ミニ四駆レッツ＆ゴー！！ ＰＯＷＥＲ ＷＧＰ２　end */

/* 摩訶摩訶　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKAMAKA", 8) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] Many EXP & Many Money (Battle End)");
      Memory.RAM [0x014BA] = Memory.RAM [0x014BB] = Memory.RAM [0x014BC] = Memory.RAM [0x014BD] = 0xff;
  }

 }
/* 摩訶摩訶　end */

/* ストリートファイターＺＥＲＯ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STREET FIGHTER ZERO2", 20) == 0) 
 {
		if (CheatNum==1)
  {
//		GFX.InfoString=("*[R] 1P Life Max & Power Gauge Max");
      Memory.RAM [0x0073e] = Memory.RAM [0x00740] = 0x90;
      Memory.RAM [0x007be] = 0xff;
  }

		if (CheatNum==2)
  {
//		GFX.InfoString=("*[R] Com Life 0 & Power Gauge 0");
      Memory.RAM [0x009be] = Memory.RAM [0x009c0] = 0x00;
      Memory.RAM [0x00a3e] = 0;
  }

		if (CheatNum==3)
  {
//		GFX.InfoString=("*[R] 1P Life Max & Power Gauge Max / Com Life 0 & Power Gauge 0");
      Memory.RAM [0x0073e] = Memory.RAM [0x00740] = 0x90;
      Memory.RAM [0x007be] = 0xff;
      Memory.RAM [0x009be] = Memory.RAM [0x009c0] = 0x00;
      Memory.RAM [0x00a3e] = 0;
  }

 }
/* ストリートファイターＺＥＲＯ２　end */

//#ifdef __WIN32__
#if 1
Xxxcode.CheatNum = CheatNum;
Xxxcode.CheatNumRock = CheatNumRock;
Xxxcode.CheatFlag = CheatFlag;
#endif
     
}
