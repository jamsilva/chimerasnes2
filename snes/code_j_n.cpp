
/* Cheat Code DATA [Normal Code JAP] 2002-10-22 */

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
/*    F8                                                                                  */
/******************************************************************************************/

void ROMCHEAT_RUN_JAPAN ()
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
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All World Select / Super Mario 1");
      Memory.RAM [0x000b0] = Memory.RAM [0x000b4] = Memory.RAM [0x000b8] = Memory.RAM [0x000bc] = 0x9;
      Memory.RAM [0x00070] = Memory.RAM [0x00074] = Memory.RAM [0x00078] = Memory.RAM [0x0007c] = 0x1;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All World Select / Super Mario 2");
      Memory.RAM [0x000b1] = Memory.RAM [0x000b5] = Memory.RAM [0x000b9] = Memory.RAM [0x000bd] = 0xd;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All World Select / Super Mario USA");
      Memory.RAM [0x000b2] = Memory.RAM [0x000b6] = Memory.RAM [0x000ba] = Memory.RAM [0x000be] = 0x7;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All World Select / Super Mario 3");
      Memory.RAM [0x000b3] = Memory.RAM [0x000b7] = Memory.RAM [0x000bb] = Memory.RAM [0x000bf] = 0x8;
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Super Mario 1.2 / 128 Players");
      Memory.RAM [0x0075a] = 128;
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Super Mario USA / 99 Players");
      Memory.RAM [0x004ee] = 99;
  }

		if (CheatNum==7)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Super Mario 3 / 99 Players");
      Memory.RAM [0x00736] = 99;
  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Super Mario 1.2 / The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x007ae] = 0x14;

  }

		if (CheatNum==9)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Super Mario 3 / The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00552] = 0x14;

  }

		if (CheatNum==10)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Super Mario USA / The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00085] = 0x15;
  }

 }
/* スーパーマリオコレクション end */


/* スーパーマリオワールド start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIOWORLD", 16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x00dbe] = 99;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Set Box Star");
		CheatNumRock=1;
      Memory.RAM [0x00dc2] = 3;

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Stage Clear");
		CheatNumRock=1;
      Memory.RAM [0x00dc2] = 0xd7;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      if(CheatFlag)
      Memory.RAM [0x01497] = 0x15;
      else
      Memory.RAM [0x01497] = 0x14;
      CheatFlag ^= 1;
  }

 }
/* スーパーマリオワールド end */

/* マザー２ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MOTHER-2", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x09c87] = 1;
      Memory.RAM [0x09ce5] = 1;
      Memory.RAM [0x09d43] = 1;
      Memory.RAM [0x09da1] = 1;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*HP & PP 999");

      Memory.RAM [0x09c88] = 0xe7;
      Memory.RAM [0x09c89] = 0x3;
      Memory.RAM [0x09c8a] = 0xe7;
      Memory.RAM [0x09c8b] = 0x3;

      Memory.RAM [0x09ce6] = 0xe7;
      Memory.RAM [0x09ce7] = 0x3;
      Memory.RAM [0x09ce8] = 0xe7;
      Memory.RAM [0x09ce9] = 0x3;

      Memory.RAM [0x09d44] = 0xe7;
      Memory.RAM [0x09d45] = 0x3;

      Memory.RAM [0x09da2] = 0xe7;
      Memory.RAM [0x09da3] = 0x3;
      Memory.RAM [0x09da4] = 0xe7;
      Memory.RAM [0x09da5] = 0x3;

  }

 }
/* マザー２ end */

/* ドラゴンクエスト１．２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONQUEST 1･2", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Dq1 Strongest");

      Memory.RAM [0x00c2d] = 255;
      Memory.RAM [0x00c31] = 255;
      Memory.RAM [0x00c1d] = 255;
      Memory.RAM [0x00c21] = 255;
      Memory.RAM [0x00c39] = 255;
      Memory.RAM [0x00c11] = 255;
      Memory.RAM [0x00c12] = 255;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Dq2 Strongest");

      Memory.RAM [0x00c2d] = 255;
      Memory.RAM [0x00c31] = 0;
      Memory.RAM [0x00c1d] = 255;
      Memory.RAM [0x00c21] = 255;
      Memory.RAM [0x00c39] = 255;
      Memory.RAM [0x00c11] = 0x40;
      Memory.RAM [0x00c12] = 0x42;
      Memory.RAM [0x00c13] = 0xf;

      Memory.RAM [0x00c2e] = 255;
      Memory.RAM [0x00c32] = 255;
      Memory.RAM [0x00c1e] = 255;
      Memory.RAM [0x00c22] = 255;
      Memory.RAM [0x00c3a] = 255;
      Memory.RAM [0x00c14] = 0x40;
      Memory.RAM [0x00c15] = 0x42;
      Memory.RAM [0x00c16] = 0xf;

      Memory.RAM [0x00c2f] = 255;
      Memory.RAM [0x00c33] = 255;
      Memory.RAM [0x00c1f] = 255;
      Memory.RAM [0x00c23] = 255;
      Memory.RAM [0x00c3b] = 255;
      Memory.RAM [0x00c17] = 0x40;
      Memory.RAM [0x00c18] = 0x42;
      Memory.RAM [0x00c19] = 0xf;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");

      Memory.RAM [0x00c81] = 0x9f;
      Memory.RAM [0x00c82] = 0x86;
      Memory.RAM [0x00c83] = 0x1;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ikinone-wo-tomeru");
		CheatNumRock=1;
      Memory.RAM [0x01049] = 0xfe;
  }

 }
/* ドラゴンクエスト１．２　end */

/* ドラゴンクエスト３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGONQUEST3", 12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp Max (Battle end)");
		CheatNumRock=1;
      Memory.RAM [0x023dc] = 0xff;
      Memory.RAM [0x023dd] = 0xff;
      Memory.RAM [0x023de] = 0xff;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Dq3 Strongest");

    for (int i = 0; i < 0x11; i++)
    {
int cx;
cx=i*0x3c;
      Memory.RAM [0x03929+cx] = 0xe7;
      Memory.RAM [0x0392a+cx] = 0x3;
      Memory.RAM [0x0392d+cx] = 0xe7;
      Memory.RAM [0x0392e +cx] = 0x3;
      Memory.RAM [0x03931+cx] = 0xff;
      Memory.RAM [0x03932+cx] = 0xff;
      Memory.RAM [0x03933+cx] = 0xff;
      Memory.RAM [0x03934+cx] = 0xff;
      Memory.RAM [0x03935+cx] = 0xff;
   }

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x03699] = 0xff;
      Memory.RAM [0x0369a] = 0xff;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Kaishin no ichigeki");
		CheatNumRock=1;
      Memory.RAM [0x02052] = Memory.RAM [0x02077] = Memory.RAM [0x0209c] = Memory.RAM [0x020c1] = 0x1;

  }

 }
/* ドラゴンクエスト３　end */

/* ファイナルファンタジー６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FANTASY 6", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x01860] = 0xff;
      Memory.RAM [0x01861] = 0xff;
      Memory.RAM [0x01862] = 0xff;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*FF6 Strongest");

    for (int i = 0; i < 0xe; i++)
    {
int cx;
cx=i*37;
      Memory.RAM [0x01608+cx] = 0x63;
      Memory.RAM [0x0160b+cx] = 0xff;
      Memory.RAM [0x0160c+cx] = 0xff;
      Memory.RAM [0x01610+cx] = 0xff;
      Memory.RAM [0x01611+cx] = 0xff;
      Memory.RAM [0x0161a+cx] = 0xff;
      Memory.RAM [0x0161b+cx] = 0xc8;
      Memory.RAM [0x0161c+cx] = 0xff;
      Memory.RAM [0x0161d+cx] = 0xff;
   }

      Memory.RAM [0x01a69] = 0xff;
      Memory.RAM [0x01a6a] = 0xff;
      Memory.RAM [0x01a6b] = 0xff;
      Memory.RAM [0x01a6c] = 0xff;

    for (int i = 0x1a6e; i < 0x1cf6; i++)
    {
      Memory.RAM [i] = 0xff;
    }

      Memory.RAM [0x01d29] = 0xff;
      Memory.RAM [0x01d2a] = 0xff;
      Memory.RAM [0x01d2b] = 0xff;

    for (int i = 0x1d2c; i < 0x1d4c; i++)
    {
      Memory.RAM [i] = 0xff;
    }

  }

 }
/* ファイナルファンタジー６　end */

/* クロノトリガー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CHRONO TRIGGER", 14) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x02c53] = 0x7f;
      Memory.RAM [0x02c54] = 0x96;
      Memory.RAM [0x02c55] = 0x98;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Ct Strongest");
    for (int i = 0; i < 0x7; i++)
    {
int cx;
cx=i*0x50;
      Memory.RAM [0x02603+cx] = 0xe7;
      Memory.RAM [0x02604+cx] = 0x3;
      Memory.RAM [0x02605+cx] = 0xe7;
      Memory.RAM [0x02606+cx] = 0x3;
      Memory.RAM [0x02607+cx] = 0x63;
      Memory.RAM [0x02609+cx] = 0x63;
      Memory.RAM [0x0260b+cx] = 0x64;
      Memory.RAM [0x0260c+cx] = 0x64;
      Memory.RAM [0x0260d+cx] = 0x10;
      Memory.RAM [0x0260e +cx] = 0x64;
      Memory.RAM [0x0260f+cx] = 0x64;
      Memory.RAM [0x02610+cx] = 0x64;
      Memory.RAM [0x02611+cx] = 0x64;
      Memory.RAM [0x02612+cx] = 0x64;
      Memory.RAM [0x02613+cx] = 0x7f;
      Memory.RAM [0x02614+cx] = 0x96;
      Memory.RAM [0x02615+cx] = 0x98;
      Memory.RAM [0x0262b+cx] = 0x0;
      Memory.RAM [0x0262c+cx] = 0x0;
   }

  }

 }
/* クロノトリガー　end */

/* ドラゴンクエスト６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGONQUEST6", 12) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Dq6 Strongest");

    for (int i = 0; i < 0xc; i++)
    {
int cx;
cx=i*0x2a;
      Memory.RAM [0x04025+cx] = 0x22;
      Memory.RAM [0x04026+cx] = 0xd9;
      Memory.RAM [0x04027+cx] = 0xbe;
      Memory.RAM [0x04028+cx] = 0xff;
      Memory.RAM [0x0402a+cx] = 0xff;
      Memory.RAM [0x0402b+cx] = 0xff;
      Memory.RAM [0x0402c+cx] = 0xff;
      Memory.RAM [0x04030+cx] = 0xe7;
      Memory.RAM [0x04031+cx] = 0x3;
      Memory.RAM [0x04034+cx] = 0xe7;
      Memory.RAM [0x04035+cx] = 0x3;
      Memory.RAM [0x04036+cx] = 0xff;
   }

    for (int i = 0; i < 0xef; i++)
    {
      Memory.RAM [0x45dd+i] = 0xff;
    }

    for (int i = 0; i < 0xe3; i++)
    {
      Memory.RAM [0x4415+i] = 0xff;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x03ea5] = 0x10;
      Memory.RAM [0x03ea6] = 0x27;

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Coin Max");
      Memory.RAM [0x03ea7] = 0x80;
      Memory.RAM [0x03ea8] = 0x96;
      Memory.RAM [0x03ea9] = 0x98;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Item Max");

    for (int i = 0x3f0b; i < 0x400a; i++)
    {
      Memory.RAM [i] = 0x5a;
    }
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Test City");
		CheatNumRock=1;
      Memory.RAM [0x03e65] = 0x78;
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Item after a battle is taken out & Monster acquisition");
      Memory.RAM [0x0584a] = Memory.RAM [0x0584b] = Memory.RAM [0x0584c] = Memory.RAM [0x0584d] = 0;
  }

		if (CheatNum==7)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Kaishin no ichigeki (4Party)");
		CheatNumRock=1;
      Memory.RAM [0x0204e] = Memory.RAM [0x02082] = Memory.RAM [0x020b6] = Memory.RAM [0x020ea] = 0x86;
  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Kaishin no ichigeki (3Party)");
		CheatNumRock=1;
      Memory.RAM [0x0204e] = Memory.RAM [0x02082] = Memory.RAM [0x020b6] = 0x86;
  }

		if (CheatNum==9)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Kaishin no ichigeki (2Party)");
		CheatNumRock=1;
      Memory.RAM [0x0204e] = Memory.RAM [0x02082] = 0x86;
  }

		if (CheatNum==10)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Kaishin no ichigeki (Single)");
		CheatNumRock=1;
      Memory.RAM [0x0204e] = 0x86;
  }

 }
/* ドラゴンクエスト６　end */

/* ドラゴンクエスト５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGONQUEST5", 12) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Dq5 Exp Max");

    for (int i = 0; i < 0x8; i++)
    {
int cx;
cx=i*0x2a;
//      Memory.RAM [0x02052+cx] = 0x63;
//      Memory.RAM [0x02047+cx] = 0xff;
//      Memory.RAM [0x02046+cx] = 0xff;
//      Memory.RAM [0x02048+cx] = 0xff;
//      Memory.RAM [0x02049+cx] = 0xff;
//      Memory.RAM [0x0204a+cx] = 0xff;
//      Memory.RAM [0x0204e +cx] = 0xe7;
//      Memory.RAM [0x0204f+cx] = 0x3;
//      Memory.RAM [0x02050+cx] = 0xe7;
//      Memory.RAM [0x02051+cx] = 0x3;
      Memory.RAM [0x0204b+cx] = 0x80;
      Memory.RAM [0x0204c+cx] = 0x96;
      Memory.RAM [0x0204d+cx] = 0x98;
   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x02019] = 0x9f;
      Memory.RAM [0x0201a] = 0x86;
      Memory.RAM [0x0201b] = 0x01;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Coin Max");
      Memory.RAM [0x0203c] = 0x3f;
      Memory.RAM [0x0203d] = 0x42;
      Memory.RAM [0x0203e] = 0xf;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Kaishin no ichigeki");
		CheatNumRock=1;
    for (int i = 0; i < 0x8; i++)
    {
int cx;
cx=i*0xc;
      Memory.RAM [0x00767+cx] = 0x40;
   }

  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;

		if(Memory.ROM [0x138165] == 1)
		GFX.InfoString=("*Monster acquisition On");
		else
		GFX.InfoString=("*Monster acquisition Off");

      if(Memory.ROM [0x138165] == 1)
      { 
        Memory.ROM [0x138165] = 0;
        Memory.ROM [0x138166] = 0;
        Memory.ROM [0x138168] = 0;
        Memory.ROM [0x13816a] = 0;
        Memory.ROM [0x13816c] = 0;
        Memory.ROM [0x13816e] = 0;
        Memory.ROM [0x138170] = 0;
        Memory.ROM [0x138175] = 0;
        Memory.ROM [0x138176] = 0;
        Memory.ROM [0x138178] = 0;
        Memory.ROM [0x13817a] = 0;
        Memory.ROM [0x13817c] = 0;
        Memory.ROM [0x13817e] = 0;
        Memory.ROM [0x138180] = 0;
        Memory.ROM [0x138185] = 0;
        Memory.ROM [0x138187] = 0;
        Memory.ROM [0x138188] = 0;
        Memory.ROM [0x13818a] = 0;
        Memory.ROM [0x13818c] = 0;
        Memory.ROM [0x13818e] = 0;
        Memory.ROM [0x138190] = 0;
      }
      else
      {
        Memory.ROM [0x138165] = 0x1;
        Memory.ROM [0x138166] = 0x40;
        Memory.ROM [0x138168] = 0x20;
        Memory.ROM [0x13816a] = 0x10;
        Memory.ROM [0x13816c] = 0x4;
        Memory.ROM [0x13816e] = 0x2;
        Memory.ROM [0x138170] = 0x2;
        Memory.ROM [0x138175] = 0x4;
        Memory.ROM [0x138176] = 0x80;
        Memory.ROM [0x138178] = 0x40;
        Memory.ROM [0x13817a] = 0x40;
        Memory.ROM [0x13817c] = 0x40;
        Memory.ROM [0x13817e] = 0x40;
        Memory.ROM [0x138180] = 0x20;
        Memory.ROM [0x138185] = 0x4;
        Memory.ROM [0x138187] = 0x1;
        Memory.ROM [0x138188] = 0x80;
        Memory.ROM [0x13818a] = 0x40;
        Memory.ROM [0x13818c] = 0x40;
        Memory.ROM [0x13818e] = 0x40;
        Memory.ROM [0x138190] = 0x10;
      }      
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;

		if(Memory.ROM [0x138165] == 1)
		GFX.InfoString=("*Monster acquisition On [Only one monster]");
		else
		GFX.InfoString=("*Monster acquisition Off [Only one monster]");

      if(Memory.ROM [0x138165] == 1)
      { 
        Memory.ROM [0x138165] = 0;
        Memory.ROM [0x138166] = 0;
        Memory.ROM [0x138168] = 0;
        Memory.ROM [0x13816a] = 0;
        Memory.ROM [0x13816c] = 0;
        Memory.ROM [0x13816e] = 0;
        Memory.ROM [0x138170] = 0;
      }
      else
      {
        Memory.ROM [0x138165] = 0x1;
        Memory.ROM [0x138166] = 0x40;
        Memory.ROM [0x138168] = 0x20;
        Memory.ROM [0x13816a] = 0x10;
        Memory.ROM [0x13816c] = 0x4;
        Memory.ROM [0x13816e] = 0x2;
        Memory.ROM [0x138170] = 0x2;
        Memory.ROM [0x138175] = 0x4;
        Memory.ROM [0x138176] = 0x80;
        Memory.ROM [0x138178] = 0x40;
        Memory.ROM [0x13817a] = 0x40;
        Memory.ROM [0x13817c] = 0x40;
        Memory.ROM [0x13817e] = 0x40;
        Memory.ROM [0x138180] = 0x20;
        Memory.ROM [0x138185] = 0x4;
        Memory.ROM [0x138187] = 0x1;
        Memory.ROM [0x138188] = 0x80;
        Memory.ROM [0x13818a] = 0x40;
        Memory.ROM [0x13818c] = 0x40;
        Memory.ROM [0x13818e] = 0x40;
        Memory.ROM [0x138190] = 0x10;
      }      
  }

 }
/* ドラゴンクエスト５　end */

/* 悪魔城ドラキュラＸＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRACULA XX", 10) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Hp Max & Heart Max");
		CheatNumRock=1;
      Memory.RAM [0x000a8] = 0xff;
//      Memory.RAM [0x000a8] = 0x40;
      Memory.RAM [0x000a2] = 0x99;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x0009e] = 0x99;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x000de] = 0x14;
  }

 }
/* 悪魔城ドラキュラＸＸ　end */

/* ファイアーエンブレム　紋章の謎　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SHVC FIREEMBLEM", 15) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");

      Memory.RAM [0x14402] = 0x14;
      Memory.RAM [0x14403] = 0x34;
      Memory.RAM [0x14404] = 0x34;
      Memory.RAM [0x14405] = 0x00;
      Memory.RAM [0x14408] = 0x0c;
      Memory.RAM [0x14409] = 0x14;
      Memory.RAM [0x1440a] = 0x14;
      Memory.RAM [0x1440b] = 0x14;
      Memory.RAM [0x1440c] = 0x14;
      Memory.RAM [0x1440d] = 0x14;
      Memory.RAM [0x1440e] = 0x14;
      Memory.RAM [0x1440f] = 0x14;

    for (int i = 0; i < 0x1f; i++)
    {
int cx;
cx=i*0x20;
      Memory.RAM [0x14432+cx] = 0x14;
      Memory.RAM [0x14433+cx] = 0x34;
      Memory.RAM [0x14434+cx] = 0x34;
      Memory.RAM [0x14435+cx] = 0x00;
      Memory.RAM [0x14438+cx] = 0x0c;
      Memory.RAM [0x14439+cx] = 0x14;
      Memory.RAM [0x1443a+cx] = 0x14;
      Memory.RAM [0x1443b+cx] = 0x14;
      Memory.RAM [0x1443c+cx] = 0x14;
      Memory.RAM [0x1443d+cx] = 0x14;
      Memory.RAM [0x1443e +cx] = 0x14;
      Memory.RAM [0x1443f+cx] = 0x14;
   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x007f1] = 0xff;
      Memory.RAM [0x007f2] = 0xff;
  }

 }
/* ファイアーエンブレム　紋章の謎　end */

/* スーパーロボット大戦ＥＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾛﾎﾞｯﾄﾀｲｾﾝEX", 16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0100a] = 0x7f;
      Memory.RAM [0x0100b] = 0x96;
      Memory.RAM [0x0100c] = 0x98;
  }

 }
/* スーパーロボット大戦ＥＸ　end */

/* 第４次スーパーロボット大戦　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER ROBOT WARS4", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x01055] = 0x7f;
      Memory.RAM [0x01056] = 0x96;
      Memory.RAM [0x01057] = 0x98;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x00eda] = 0xff;
      Memory.RAM [0x00edb] = 0xff;
  }

 }
/* 第４次スーパーロボット大戦　end */

/* ファイナルファンタジー５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FANTASY 5", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");

    for (int i = 0; i < 0x4; i++)
    {
int cx;
cx=i*0x50;
      Memory.RAM [0x00502+cx] = 0x63;
      Memory.RAM [0x00503+cx] = 0x80;
      Memory.RAM [0x00504+cx] = 0x96;
      Memory.RAM [0x00505+cx] = 0x98;
      Memory.RAM [0x00506+cx] = 0x0f;
      Memory.RAM [0x00507+cx] = 0x27;
      Memory.RAM [0x00508+cx] = 0x0f;
      Memory.RAM [0x00509+cx] = 0x27;
      Memory.RAM [0x0050a+cx] = 0xe7;
      Memory.RAM [0x0050b+cx] = 0x03;
      Memory.RAM [0x0050c+cx] = 0xe7;
      Memory.RAM [0x0050d+cx] = 0x03;

      Memory.RAM [0x00524+cx] = 0x63;
      Memory.RAM [0x00525+cx] = 0x63;
      Memory.RAM [0x00526+cx] = 0x63;
      Memory.RAM [0x00527+cx] = 0x63;
      Memory.RAM [0x0053b+cx] = 0xff;
      Memory.RAM [0x0053c+cx] = 0xff;
   }

    for (int ii = 0x0; ii < 0x14; ii++)
    {
      Memory.RAM [0x00950+ii] = 0xff;
    }

      Memory.RAM [0x00840] = 0xff;
      Memory.RAM [0x00841] = 0xff;
      Memory.RAM [0x00842] = 0xff;

     for (int ii = 0x0; ii < 0xa; ii++)
    {
      Memory.RAM [0x008f7+ii] = 0xff;
    }

      Memory.RAM [0x008f3] = 0x01;

     for (int ii = 0x0; ii < 0xa; ii++)
    {
      Memory.RAM [0x00900+ii] = 0xff;
    }

      Memory.RAM [0x008f4] = 0x01;

     for (int ii = 0x0; ii < 0x13; ii++)
    {
      Memory.RAM [0x0090b+ii] = 0xff;
    }

      Memory.RAM [0x008f5] = 0x01;

     for (int ii = 0x0; ii < 0x13; ii++)
    {
      Memory.RAM [0x0091e +ii] = 0xff;
    }

      Memory.RAM [0x008f6] = 0x01;

     for (int ii = 0x0; ii < 0x13; ii++)
    {
      Memory.RAM [0x00933+ii] = 0xff;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00947] = 0x7f;
      Memory.RAM [0x00948] = 0x96;
      Memory.RAM [0x00949] = 0x98;
  }

 }
/* ファイナルファンタジー５　end */

/* ファイナルファンタジー４　＆　ファイナルファンタジー４　イージータイプ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FANTASY 4", 15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");

    for (int i = 0; i < 0x5; i++)
    {
int cx;
cx=i*0x40;
//      Memory.RAM [0x01000+cx] = 0x63;
//      Memory.RAM [0x01001+cx] = 0x80;
//      Memory.RAM [0x01002+cx] = 0x63;
//      Memory.RAM [0x01003+cx] = 0x98;
      Memory.RAM [0x01007+cx] = 0x0f;
      Memory.RAM [0x01008+cx] = 0x27;
      Memory.RAM [0x01009+cx] = 0x0f;
      Memory.RAM [0x0100a+cx] = 0x27;
      Memory.RAM [0x0100b+cx] = 0xe7;
      Memory.RAM [0x0100c+cx] = 0x03;
      Memory.RAM [0x0100d+cx] = 0xe7;
      Memory.RAM [0x0100e +cx] = 0x03;

      Memory.RAM [0x01037+cx] = 0x7f;
      Memory.RAM [0x01038+cx] = 0x96;
      Memory.RAM [0x01039+cx] = 0x98;

      Memory.RAM [0x0101b+cx] = 0x0f;
      Memory.RAM [0x0101c+cx] = 0x63;
      Memory.RAM [0x0101d+cx] = 0xff;
      Memory.RAM [0x01028+cx] = 0x0f;
      Memory.RAM [0x01029+cx] = 0x63;
      Memory.RAM [0x0102a+cx] = 0xff;
      Memory.RAM [0x01022+cx] = 0x0f;
      Memory.RAM [0x01023+cx] = 0x63;
      Memory.RAM [0x01024+cx] = 0xff;
   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x016a0] = 0x7f;
      Memory.RAM [0x016a1] = 0x96;
      Memory.RAM [0x016a2] = 0x98;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Not Battle");
		CheatNumRock=1;
      Memory.RAM [0x00686] = 0;
  }

 }
/* ファイナルファンタジー４　＆　ファイナルファンタジー４　イージータイプ　end */

/* ロマンシングサガ３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROMANCING SAGA3", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Hp Max");

    for (int i = 0; i < 0x6; i++)
    {
int cx;
cx=i*0x80;
//      Memory.RAM [0x0f000+cx] = 0x63;
//      Memory.RAM [0x0f001+cx] = 0x80;
//      Memory.RAM [0x0f002+cx] = 0x63;
      Memory.RAM [0x0f014+cx] = 0xe7;
      Memory.RAM [0x0f015+cx] = 0x3;
      Memory.RAM [0x0f016+cx] = 0xe7;
      Memory.RAM [0x0f017+cx] = 0x3;
      Memory.RAM [0x0f018+cx] = 0x63;
      Memory.RAM [0x0f019+cx] = 0x63;
      Memory.RAM [0x0f01a+cx] = 0xfa;
      Memory.RAM [0x0f01b+cx] = 0xfa;
      Memory.RAM [0x0f01c+cx] = 0xfa;
      Memory.RAM [0x0f01d+cx] = 0xfa;

//      Memory.RAM [0x0f01e +cx] = 0x5;
//      Memory.RAM [0x0f01f+cx] = 0x5;
//      Memory.RAM [0x0f020+cx] = 0x5;
//      Memory.RAM [0x0f021+cx] = 0x5;
//      Memory.RAM [0x0f022+cx] = 0x5;
//      Memory.RAM [0x0f023+cx] = 0x5;
//      Memory.RAM [0x0f024+cx] = 0x5;

      Memory.RAM [0x0f025+cx] = 0x32;
      Memory.RAM [0x0f026+cx] = 0x32;
      Memory.RAM [0x0f027+cx] = 0x32;
      Memory.RAM [0x0f028+cx] = 0x32;
      Memory.RAM [0x0f029+cx] = 0x32;
      Memory.RAM [0x0f02a+cx] = 0x32;
      Memory.RAM [0x0f02b+cx] = 0x32;
      Memory.RAM [0x0f02c+cx] = 0x32;
      Memory.RAM [0x0f02d+cx] = 0x32;
      Memory.RAM [0x0f02e +cx] = 0x32;
      Memory.RAM [0x0f02f+cx] = 0x32;

//     for (int ii = 0x0; ii < 0x10; ii++)
//    {
//      Memory.RAM [0x0f037+cx+ii] = 0xff;
//    }

   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Hp Full (Battle Only)");
		CheatNumRock=1;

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

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All Monster Level 0");
    for (int ii = 0x0; ii < 0x10; ii++)
    {
      Memory.RAM [0x0f533+ii] = 0;
    }

  }

		if (CheatNum==4)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*All Monster Level +1");
    for (int ii = 0x0; ii < 0x10; ii++)
    {
      if(Memory.RAM [0x0f533+ii] == 255) Memory.RAM [0x0f533+ii] = Memory.RAM [0x0f533+ii] - 1;
      Memory.RAM [0x0f533+ii] = Memory.RAM [0x0f533+ii] + 1;
    }

      int xx=0xf533;
      sprintf (String,"All Monster Level +1 [%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x]"
      ,Memory.RAM [xx],Memory.RAM [xx+1],Memory.RAM [xx+2],Memory.RAM [xx+3]
      ,Memory.RAM [xx+4],Memory.RAM [xx+5],Memory.RAM [xx+6]
      ,Memory.RAM [xx+7],Memory.RAM [xx+8],Memory.RAM [xx+9]
      ,Memory.RAM [xx+0xa],Memory.RAM [xx+0xb],Memory.RAM [xx+0xc]
      ,Memory.RAM [xx+0xd],Memory.RAM [xx+0xe],Memory.RAM [xx+0xf]);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==5)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*All Monster Level +10");
    for (int ii = 0x0; ii < 0x10; ii++)
    {
      if(Memory.RAM [0x0f533+ii] >= 246) Memory.RAM [0x0f533+ii] = 245;
      Memory.RAM [0x0f533+ii] = Memory.RAM [0x0f533+ii] + 10;
    }

      int xx=0xf533;
      sprintf (String,"All Monster Level +10 [%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x]"
      ,Memory.RAM [xx],Memory.RAM [xx+1],Memory.RAM [xx+2],Memory.RAM [xx+3]
      ,Memory.RAM [xx+4],Memory.RAM [xx+5],Memory.RAM [xx+6]
      ,Memory.RAM [xx+7],Memory.RAM [xx+8],Memory.RAM [xx+9]
      ,Memory.RAM [xx+0xa],Memory.RAM [xx+0xb],Memory.RAM [xx+0xc]
      ,Memory.RAM [xx+0xd],Memory.RAM [xx+0xe],Memory.RAM [xx+0xf]);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==6)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*All Monster Level -1");
    for (int ii = 0x0; ii < 0x10; ii++)
    {
      if(Memory.RAM [0x0f533+ii] == 0) Memory.RAM [0x0f533+ii] = 1;
      Memory.RAM [0x0f533+ii] = Memory.RAM [0x0f533+ii] - 1;
    }

      int xx=0xf533;
      sprintf (String,"All Monster Level -1 [%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x]"
      ,Memory.RAM [xx],Memory.RAM [xx+1],Memory.RAM [xx+2],Memory.RAM [xx+3]
      ,Memory.RAM [xx+4],Memory.RAM [xx+5],Memory.RAM [xx+6]
      ,Memory.RAM [xx+7],Memory.RAM [xx+8],Memory.RAM [xx+9]
      ,Memory.RAM [xx+0xa],Memory.RAM [xx+0xb],Memory.RAM [xx+0xc]
      ,Memory.RAM [xx+0xd],Memory.RAM [xx+0xe],Memory.RAM [xx+0xf]);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==7)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*All Monster Level -10");
    for (int ii = 0x0; ii < 0x10; ii++)
    {
      if(Memory.RAM [0x0f533+ii] <= 9) Memory.RAM [0x0f533+ii] = 10;
      Memory.RAM [0x0f533+ii] = Memory.RAM [0x0f533+ii] - 10;
    }

      int xx=0xf533;
      sprintf (String,"All Monster Level -10 [%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x-%2x]"
      ,Memory.RAM [xx],Memory.RAM [xx+1],Memory.RAM [xx+2],Memory.RAM [xx+3]
      ,Memory.RAM [xx+4],Memory.RAM [xx+5],Memory.RAM [xx+6]
      ,Memory.RAM [xx+7],Memory.RAM [xx+8],Memory.RAM [xx+9]
      ,Memory.RAM [xx+0xa],Memory.RAM [xx+0xb],Memory.RAM [xx+0xc]
      ,Memory.RAM [xx+0xd],Memory.RAM [xx+0xe],Memory.RAM [xx+0xf]);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0F31C] = 0x00;
      Memory.RAM [0x0F31D] = 0x5e;
      Memory.RAM [0x0F31E] = 0xd0;
      Memory.RAM [0x0F31F] = 0xb2;
  }

 }
/* ロマンシングサガ３　end */

/* ロマンシングサガ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROMANCING SAGA2", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Hp Max");

    for (int i = 0; i < 0x5; i++)
    {
int cx;
cx=i*0x100;
      Memory.RAM [0x0f010+cx] = 0xe7;
      Memory.RAM [0x0f011+cx] = 0x3;
      Memory.RAM [0x0f012+cx] = 0x63;
      Memory.RAM [0x0f013+cx] = 0x63;
      Memory.RAM [0x0f014+cx] = 0xba;
      Memory.RAM [0x0f015+cx] = 0xba;
      Memory.RAM [0x0f016+cx] = 0xb5;
      Memory.RAM [0x0f017+cx] = 0xb5;
      Memory.RAM [0x0f018+cx] = 0x63;
      Memory.RAM [0x0f019+cx] = 0x63;
      Memory.RAM [0x0f01a+cx] = 0x63;
      Memory.RAM [0x0f01b+cx] = 0x63;
      Memory.RAM [0x0f01c+cx] = 0x63;
      Memory.RAM [0x0f01d+cx] = 0x63;
      Memory.RAM [0x0f01e +cx] = 0x63;
      Memory.RAM [0x0f01f+cx] = 0x63;
      Memory.RAM [0x0f020+cx] = 0x63;
      Memory.RAM [0x0f021+cx] = 0x63;
      Memory.RAM [0x0f061+cx] = 0xff;
      Memory.RAM [0x0f062+cx] = 0xff;
      Memory.RAM [0x0f063+cx] = 0xff;
      Memory.RAM [0x0f064+cx] = 0xff;
      Memory.RAM [0x0f065+cx] = 0xff;
      Memory.RAM [0x0f066+cx] = 0xff;

   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Hp Full (Battle Only)");
		CheatNumRock=1;

    for (int i = 0; i < 0x5; i++)
    {
int cx;
cx=i*0x100;
      Memory.RAM [0x0aa0e +cx] = Memory.RAM [0x0aa10+cx] ;
      Memory.RAM [0x0aa0f+cx] = Memory.RAM [0x0aa11+cx] ;
 //     Memory.RAM [0x0aa11+cx] = Memory.RAM [0x0aa12+cx] ;
 //     Memory.RAM [0x0aa13+cx] = Memory.RAM [0x0aa14+cx] ;
 //     Memory.RAM [0x0aa15+cx] = Memory.RAM [0x0aa16+cx] ;
   }

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0f7a2] = Memory.RAM [0x0f7a3] = Memory.RAM [0x0f7a4] = 0xff;
  }

 }
/* ロマンシングサガ２　end */

/* スーパーメトロイド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super Metroid", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");
      Memory.RAM [0x009a3] = 0xc0;
      Memory.RAM [0x009a4] = 0x2f;
      Memory.RAM [0x009a5] = 0x33;

      Memory.RAM [0x009a8] = 0x0f;
      Memory.RAM [0x009a9] = 0x10;

      Memory.RAM [0x009c2] = 0xdb;
      Memory.RAM [0x009c3] = 0x05;
      Memory.RAM [0x009c4] = 0xdb;
      Memory.RAM [0x009c5] = 0x05;
      Memory.RAM [0x009c6] = 0xe7;
      Memory.RAM [0x009c7] = 0x03;
      Memory.RAM [0x009c8] = 0xe7;
      Memory.RAM [0x009c9] = 0x03;
      Memory.RAM [0x009ca] = 0x63;
      Memory.RAM [0x009cb] = 0x00;
      Memory.RAM [0x009cc] = 0x63;
      Memory.RAM [0x009cd] = 0x00;
      Memory.RAM [0x009ce] = 0x63;
      Memory.RAM [0x009cf] = 0x00;
      Memory.RAM [0x009d0] = 0x63;
      Memory.RAM [0x009d1] = 0x00;
      Memory.RAM [0x009d4] = 0x90;
      Memory.RAM [0x009d5] = 0x01;
      Memory.RAM [0x009d6] = 0x90;
      Memory.RAM [0x009d7] = 0x01;

  }

 }
/* スーパーメトロイド　end */

/* 極上パロディウス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOKUJYOU PARODIUS", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x0008c] = 0x01;
  }

 }
/* 極上パロディウス　end */

/* プリンセスメーカー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾌﾟﾘﾝｾｽﾒｰｶｰ ｱﾅｻﾞｰﾜｰﾙﾄﾞ", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Transparent dress");
      if(Memory.RAM [0x094de]==10)
      {
             Memory.RAM [0x095be] = 0x00;
             Memory.RAM [0x095bf] = 0x02;
      }

      if(Memory.RAM [0x094de]==11)
      {
             Memory.RAM [0x095be] = 0xff;
             Memory.RAM [0x095bf] = 0x00;
      }

      if(Memory.RAM [0x094de]==12)
      {
             Memory.RAM [0x095be] = 0xe7;
             Memory.RAM [0x095bf] = 0x00;
      }

      if(Memory.RAM [0x094de]==13)
      {
             Memory.RAM [0x095be] = 0xcf;
             Memory.RAM [0x095bf] = 0x00;
      }

      if(Memory.RAM [0x094de]==14)
      {
             Memory.RAM [0x095be] = 0xc0;
             Memory.RAM [0x095bf] = 0x00;
      }

      if(Memory.RAM [0x094de]==15)
      {
             Memory.RAM [0x095be] = 0x9f;
             Memory.RAM [0x095bf] = 0x00;
      }

      if(Memory.RAM [0x094de]==16)
      {
             Memory.RAM [0x095be] = 0x7e;
             Memory.RAM [0x095bf] = 0x00;
      }

      if(Memory.RAM [0x094de]==17)
      {
             Memory.RAM [0x095be] = 0x5d;
             Memory.RAM [0x095bf] = 0x00;
      }

      if(Memory.RAM [0x094de]==18)
      {
             Memory.RAM [0x095be] = 0x4f;
             Memory.RAM [0x095bf] = 0x00;
      }
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*It has dress on");
             Memory.RAM [0x095be] = 0x00;
             Memory.RAM [0x095bf] = 0x00;
  }
		if (CheatNum==3)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*One age is raised");
      Memory.RAM [0x094de] = Memory.RAM [0x094de] + 1;
      if(Memory.RAM [0x094de]==19) Memory.RAM [0x094de] = 0xa;

      Memory.RAM [0x095be] = 0x00;
      Memory.RAM [0x095bf] = 0x00;

      sprintf (String,"*One age is raised [%2d age]",Memory.RAM [0x094de]);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==4)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*It advances for one month");
      Memory.RAM [0x0740c] = Memory.RAM [0x0740c] + 1;
      if(Memory.RAM [0x0740c]==13) Memory.RAM [0x0740c] = 0x1;

      sprintf (String,"*It advances for one month [%2d month]",Memory.RAM [0x0740c]);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
             Memory.RAM [0x094ca] = 0xff;
             Memory.RAM [0x094cb] = 0xff;
  }

 }
/* プリンセスメーカー　end */

/* アクトレイザー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ACTRAISER", 9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full & Mp Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full & Mp Full");
		CheatNumRock=1;
      Memory.RAM [0x0091D] = 0x20;
      Memory.RAM [0x00921] = 0x03;
  }

 }
/* アクトレイザー２　end */

/* アルカエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALCAHEST", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
     Memory.RAM [0x01858] = 0x63;
  }
 }
/* アルカエスト　end */

/* エリア８８　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AREA88", 6) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x000f7] = 0x01;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
     Memory.RAM [0x000D7] = Memory.RAM [0x000D8] = Memory.RAM [0x000D9] = 0x99;
  }

 }
/* エリア８８　end */

/* ガイア幻想紀　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAIA GENSOUKI 1 JPN",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x000d5] = 0x01;
  }
 }
/* グラディウス３　end */

/* 魂斗羅スピリッツ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CONTRA SPIRITS",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
     Memory.RAM [0x01f8a] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;

      if(CheatFlag)
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2d;
      else
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2e;
      CheatFlag ^= 1;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Bomb 9");
		CheatNumRock=1;

     Memory.RAM [0x01f8c] = 9;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility + Bomb 9");
		CheatNumRock=1;

      if(CheatFlag)
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2d;
      else
          Memory.RAM [0x00224] = Memory.RAM [0x01508] = 0x2e;
      CheatFlag ^= 1;

      Memory.RAM [0x01f8c] = 9;
  }
 }
/* 魂斗羅スピリッツ　end */

/* シムシティー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SIMCITY",7) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
     Memory.RAM [0x00b9a] = 0x3f;
     Memory.RAM [0x00b9b] = 0x42;
     Memory.RAM [0x00b9c] = 0x0f;
  }
 }
/* シムシティー　end */

/* スーパーストリートファイター２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Super Street Fighter2",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
		CheatNumRock=1;
     Memory.RAM [0x00530] = 0xb0;
     Memory.RAM [0x00531] = 0xb0;
  }
 
		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Com Life 0");
     Memory.RAM [0x00770] = 0x0;
     Memory.RAM [0x00771] = 0x0;
  }
 
 }
/* スーパーストリートファイター２　end */

/* ゼルダの伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ZELDANODENSETSU",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Status full");
		CheatNumRock=1;
     Memory.RAM [0x0f36d] = 0xa0;
     Memory.RAM [0x0f343] = 0x32;
     Memory.RAM [0x0f36e] = 0x80;
     Memory.RAM [0x0f377] = 0x46;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
     Memory.RAM [0x0f360] = 0xe7;
     Memory.RAM [0x0f361] = 0x03;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x0031f] = 0x0e;
  }

 }
/* ゼルダの伝説　end */

/* ソウルブレイダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SOULBLADER - 1",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Level Max");
     Memory.RAM [0x01b78] = 0x99;
     Memory.RAM [0x01b79] = 0x99;
     Memory.RAM [0x01b7a] = 0x99;
     Memory.RAM [0x01b7b] = 0x99;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
     Memory.RAM [0x01b88] = Memory.RAM [0x01b8a];
  }

 }
/* ソウルブレイダー　end */

/* デモンズブレイゾン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "demon's blazon",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
     Memory.RAM [0x01062] = 0x06;
  }

 }
/* デモンズブレイゾン　end */

/* トルネコの大冒険　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TORNECONODAIBOUKEN",18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Level Max");
     Memory.RAM [0x00bf3] = 0x3f;
     Memory.RAM [0x00c07] = 0x42;
     Memory.RAM [0x00c1b] = 0x0f;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Status full");
     Memory.RAM [0x00bb7] = 0xff;
     Memory.RAM [0x00bcb] = 0xff;
     Memory.RAM [0x00e14] = 0xff;
     Memory.RAM [0x00c43] = 0xff;
     Memory.RAM [0x00de6] = 0x64;
  }
 }
/* トルネコの大冒険　end */

/* パロディウスだ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PARODIUS",8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x00096] = 0x01;
  }

 }
/* パロディウスだ　end */

/* バハムートドラグーン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Bahamut Lagoon",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x03bd3] = 0xff;
    Memory.RAM [0x03bd4] = 0xff;
    Memory.RAM [0x03bd5] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Level Max");
    for (int i = 0; i < 0x28; i++)
    {
int cx;
cx=i*0x40;
      Memory.RAM [0x02102+cx] = 0x63;
   }

  }

 }
/* バハムートドラグーン　end */

/* ファイアーエンブレム聖戦の系譜　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIREEMBLEM4",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level (All Member)");

    for (int i = 0; i < 0x18; i++)
    {
int cx;
cx=i*0x24;
      Memory.RAM [0x02d3e -cx] = 0x50;
      Memory.RAM [0x02d40-cx] = 0x50;

      Memory.RAM [0x02d41-cx] = 0x1e;
      Memory.RAM [0x02d42-cx] = 0x1e;
      Memory.RAM [0x02d43-cx] = 0x1e;
      Memory.RAM [0x02d44-cx] = 0x1e;
      Memory.RAM [0x02d45-cx] = 0x1e;
      Memory.RAM [0x02d46-cx] = 0x1e;
      Memory.RAM [0x02d47-cx] = 0x1e;

//      Memory.RAM [0x02d49-cx] = 0x1e;

   }

    for (int i = 0; i < 0x11; i++)
    {
int cx;
cx=i*0x3a;
      Memory.RAM [0x0310a-cx] = 0x50;
      Memory.RAM [0x0310c-cx] = 0x50;

      Memory.RAM [0x0310d-cx] = 0x1e;
      Memory.RAM [0x0310e -cx] = 0x1e;
      Memory.RAM [0x0310f-cx] = 0x1e;
      Memory.RAM [0x03110-cx] = 0x1e;
      Memory.RAM [0x03111-cx] = 0x1e;
      Memory.RAM [0x03112-cx] = 0x1e;
      Memory.RAM [0x03113-cx] = 0x1e;

//      Memory.RAM [0x03115-cx] = 0x1e;
   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level (Start Member)");

    for (int i = 0; i < 0x4; i++)
    {
int cx;
cx=i*0x24;
      Memory.RAM [0x02d3e -cx] = 0x50;
      Memory.RAM [0x02d40-cx] = 0x50;

      Memory.RAM [0x02d41-cx] = 0x1e;
      Memory.RAM [0x02d42-cx] = 0x1e;
      Memory.RAM [0x02d43-cx] = 0x1e;
      Memory.RAM [0x02d44-cx] = 0x1e;
      Memory.RAM [0x02d45-cx] = 0x1e;
      Memory.RAM [0x02d46-cx] = 0x1e;
      Memory.RAM [0x02d47-cx] = 0x1e;

//      Memory.RAM [0x02d49-cx] = 0x1e;

   }

    for (int i = 0; i < 0x11; i++)
    {
int cx;
cx=i*0x3a;
      Memory.RAM [0x0310a-cx] = 0x50;
      Memory.RAM [0x0310c-cx] = 0x50;

      Memory.RAM [0x0310d-cx] = 0x1e;
      Memory.RAM [0x0310e -cx] = 0x1e;
      Memory.RAM [0x0310f-cx] = 0x1e;
      Memory.RAM [0x03110-cx] = 0x1e;
      Memory.RAM [0x03111-cx] = 0x1e;
      Memory.RAM [0x03112-cx] = 0x1e;
      Memory.RAM [0x03113-cx] = 0x1e;

//      Memory.RAM [0x03115-cx] = 0x1e;
   }

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");

    for (int i = 0; i < 0x18; i++)
    {
int cx;
cx=i*0x24;
    Memory.RAM [0x02d4b-cx] = 0xff;
    Memory.RAM [0x02d4c-cx] = 0xff;
    }

    for (int i = 0; i < 0xb; i++)
    {
int cx;
cx=i*0x3a;
    Memory.RAM [0x03117-cx] = 0xff;
    Memory.RAM [0x03118-cx] = 0xff;
    }

  }

 }
/* ファイアーエンブレム聖戦の系譜　end */

/* 幽遊白書ファイナル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "YUUYUU FINAL",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
    Memory.RAM [0x00a38] = 0x50;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
    Memory.RAM [0x00f38] = 0x00;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All Player Use (Use Title Screen)");
    Memory.RAM [0x00e0e] = 0x1;
  }

 }
/* 幽遊白書ファイナル　end */

/* ブレスオブファイア　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BREATH OF FIRE",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max (Battle End)");
    Memory.RAM [0x01054] = 0x7f;
    Memory.RAM [0x01055] = 0x96;
    Memory.RAM [0x01056] = 0x98;

  }
 }
/* ブレスオブファイア　end */

/* ブレスオブファイア２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BREATH OF FIRE 2",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold 65535 (Battle End)");
		CheatNumRock=1;
    Memory.RAM [0x00f32] = 0xff;
    Memory.RAM [0x00f33] = 0xff;
    Memory.RAM [0x00f34] = 0xff;
    Memory.RAM [0x00f35] = 0xff;

  }

 }
/* ブレスオブファイア２　end */

/* 重装機兵ヴァルケン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VALKEN",6) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*The invincibility");
    Memory.RAM [0x0196a] = 0xff;
    Memory.RAM [0x0196b] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Arms Max");
    Memory.RAM [0x00066] = 0x03;
    Memory.RAM [0x0006c] = 0x03;
    Memory.RAM [0x00068] = 0x03;
    Memory.RAM [0x0006a] = 0x03;
    Memory.RAM [0x0006e] = 0x03;

    Memory.RAM [0x0005c] = 0x28;
    Memory.RAM [0x0005e] = 0x28;
    Memory.RAM [0x00060] = 0x28;
    Memory.RAM [0x00062] = 0x28;
    Memory.RAM [0x00064] = 0x28;

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Credit 9");
    Memory.RAM [0x001fa] = 0x09;
  }

 }
/* 重装機兵ヴァルケン　end */

/* キャプテン翼３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｬﾌﾟﾃﾝ ﾂﾊﾞｻ 3",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Score 99");
    Memory.RAM [0x0040d] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Time 0:00");
    Memory.RAM [0x00478] = 0x0;
    Memory.RAM [0x00479] = 0x0;

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Score 99 & Time 0:00");
    Memory.RAM [0x0040d] = 0x63;
    Memory.RAM [0x00478] = 0x0;
    Memory.RAM [0x00479] = 0x0;
  }

 }
/* キャプテン翼３　end */

/* キャプテン翼４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｬﾌﾟﾃﾝ ﾂﾊﾞｻ 4",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Score 99");
   Memory.RAM [0x0040d] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Time 0:00");
    Memory.RAM [0x00478] = 0x0;
    Memory.RAM [0x00479] = 0x0;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Score 99 & Time 0:00");
    Memory.RAM [0x0040d] = 0x63;
    Memory.RAM [0x00478] = 0x0;
    Memory.RAM [0x00479] = 0x0;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Guts Max");
		CheatNumRock=1;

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
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Score 99");
   Memory.RAM [0x0181a] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Time 0:00");
    Memory.RAM [0x0180c] = 0x00;
    Memory.RAM [0x0180d] = 0x00;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Guts Max");
		CheatNumRock=1;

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

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Score 99 & Time 0:00");
   Memory.RAM [0x0181a] = 0x63;
    Memory.RAM [0x0180c] = 0x00;
    Memory.RAM [0x0180d] = 0x00;
  }

 }
/* キャプテン翼５　end */


/* 第３次スーパーロボット大戦　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾀﾞｲ3ｼﾞｽｰﾊﾟｰﾛﾎﾞｯﾄﾀｲｾﾝ",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
  Memory.RAM [0x01008] = 0x7f;
  Memory.RAM [0x01009] = 0x96;
  Memory.RAM [0x0100a] = 0x98;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp 65535 (It can be given if an enemy is beaten)");
		CheatNumRock=1;
  Memory.RAM [0x00ee7] = 0xff;
  Memory.RAM [0x00ee8] = 0xff;
  }

 }
/* 第３次スーパーロボット大戦　end */

/* コットン１００％　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COTTON 100%",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9 / Shot & Magic Max");
  Memory.RAM [0x011b8] = 0x09;
  Memory.RAM [0x00be9] = 0x09;
  Memory.RAM [0x011de] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
  Memory.RAM [0x020f8] = 0x09;
  }

 }
/* コットン１００％　end */

/* 聖剣伝説３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SeikenDensetsu3",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

    for (int i = 0; i < 0x3; i++)
    {
int cx;
cx=i*0x300;
      Memory.RAM [0x1edfd+cx] = 0xc8;
   }
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Ruku Max");
  Memory.RAM [0x02c24] = 0x3f;
  Memory.RAM [0x02c25] = 0x42;
  Memory.RAM [0x02c26] = 0x0f;

  }

 }
/* 聖剣伝説３　end */

/* 聖剣伝説２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SeikenDensetsu 2",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");

    for (int i = 0; i < 0x3; i++)
    {
int cx;
cx=i*0x200;
      Memory.RAM [0x0e181+cx] = 0x62;
      Memory.RAM [0x0e182+cx] = 0xe7;
      Memory.RAM [0x0e183+cx] = 0x03;
      Memory.RAM [0x0e184+cx] = 0xe7;
      Memory.RAM [0x0e185+cx] = 0x03;
      Memory.RAM [0x0e188+cx] = 0x63;
      Memory.RAM [0x0e189+cx] = 0x63;
      Memory.RAM [0x0e18a+cx] = 0x63;
      Memory.RAM [0x0e18b+cx] = 0x63;
      Memory.RAM [0x0e18c+cx] = 0x63;

      Memory.RAM [0x0e198+cx] = 0xa0;
      Memory.RAM [0x0e1a4+cx] = 0x63;
      Memory.RAM [0x0e1a5+cx] = 0xff;
      Memory.RAM [0x0e1a6+cx] = 0x02;
      Memory.RAM [0x0e1a8+cx] = 0xff;
      Memory.RAM [0x0e1a9+cx] = 0x02;

//      Memory.RAM [0x0e1c0+cx] = 0xff;
//      Memory.RAM [0x0e1c1+cx] = 0xff;
//      Memory.RAM [0x0e1c2+cx] = 0xff;
//      Memory.RAM [0x0e1c3+cx] = 0xff;

   }
//      Memory.RAM [0x0e386] = 0xe7;
//      Memory.RAM [0x0e387] = 0x03;
//      Memory.RAM [0x0e586] = 0x63;
//      Memory.RAM [0x0e587] = 0x00;

//      Memory.RAM [0x0e2c4] = 0xff;
//      Memory.RAM [0x0e2c5] = 0xff;
//      Memory.RAM [0x0e2c6] = 0xff;
//      Memory.RAM [0x0e2c7] = 0xff;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Ruku Max");
      Memory.RAM [0x0cc6a] = 0x7f;
      Memory.RAM [0x0cc6b] = 0x96;
      Memory.RAM [0x0cc6c] = 0x98;
  }

 }
/* 聖剣伝説２　end */

/* ロマンシングサガ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROMANCING SAGA  ",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");

    for (int i = 0; i < 0x6; i++)
    {
int cx;
cx=i*0x80;
      Memory.RAM [0x0000e +cx] = 0xe7;
      Memory.RAM [0x0000f+cx] = 0x03;
      Memory.RAM [0x00010+cx] = 0xe7;
      Memory.RAM [0x00011+cx] = 0x03;

      Memory.RAM [0x00016+cx] = 0x63;
      Memory.RAM [0x0001e +cx] = 0x63;
      Memory.RAM [0x00017+cx] = 0x63;
      Memory.RAM [0x0001f+cx] = 0x63;
      Memory.RAM [0x00018+cx] = 0x63;
      Memory.RAM [0x00020+cx] = 0x63;
      Memory.RAM [0x00019+cx] = 0x63;
      Memory.RAM [0x00021+cx] = 0x63;
      Memory.RAM [0x0001a+cx] = 0x63;
      Memory.RAM [0x00022+cx] = 0x63;
      Memory.RAM [0x0001b+cx] = 0x63;
      Memory.RAM [0x00023+cx] = 0x63;
      Memory.RAM [0x0001c+cx] = 0x63;
      Memory.RAM [0x00024+cx] = 0x63;
      Memory.RAM [0x0001d+cx] = 0x63;
      Memory.RAM [0x00025+cx] = 0x63;

      Memory.RAM [0x00026+cx] = 0x63;
      Memory.RAM [0x00030+cx] = 0x63;
      Memory.RAM [0x00027+cx] = 0x63;
      Memory.RAM [0x00031+cx] = 0x63;
      Memory.RAM [0x00028+cx] = 0x63;
      Memory.RAM [0x00032+cx] = 0x63;
      Memory.RAM [0x00029+cx] = 0x63;
      Memory.RAM [0x00033+cx] = 0x63;
      Memory.RAM [0x0002a+cx] = 0x63;
      Memory.RAM [0x00034+cx] = 0x63;
      Memory.RAM [0x0002b+cx] = 0x63;
      Memory.RAM [0x00035+cx] = 0x63;
      Memory.RAM [0x0002c+cx] = 0x63;
      Memory.RAM [0x00036+cx] = 0x63;
      Memory.RAM [0x0002d+cx] = 0x63;
      Memory.RAM [0x00037+cx] = 0x63;
      Memory.RAM [0x0002e +cx] = 0x63;
      Memory.RAM [0x00038+cx] = 0x63;
      Memory.RAM [0x0002f+cx] = 0x63;
      Memory.RAM [0x00039+cx] = 0x63;

      Memory.RAM [0x0003a+cx] = 0xff;
      Memory.RAM [0x0003b+cx] = 0xff;
      Memory.RAM [0x0003c+cx] = 0xff;
      Memory.RAM [0x0003d+cx] = 0xff;
      Memory.RAM [0x0003e +cx] = 0xff;
      Memory.RAM [0x0003f+cx] = 0xff;
      Memory.RAM [0x00040+cx] = 0xff;
      Memory.RAM [0x00041+cx] = 0xff;
      Memory.RAM [0x00042+cx] = 0xff;
      Memory.RAM [0x00043+cx] = 0xff;
   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold 9999 & Juel 99");
      Memory.RAM [0x01006] = 0x0f;
      Memory.RAM [0x01007] = 0x27;
      Memory.RAM [0x01008] = 0x63;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Not Battle (This Code Not Use Load Screen)");
		CheatNumRock=1;
      Memory.RAM [0x01270] = 0xbe;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Monster Level Minimum");
      Memory.RAM [0x01125] = 0;
      Memory.RAM [0x01126] = 0;
  }

 }
/* ロマンシングサガ　end */

/* テイルズオブファンタジア　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TALES OF PHANTASIA",18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");
      Memory.RAM [0x06b1a] = 0x7f;
      Memory.RAM [0x06b1b] = 0x96;
      Memory.RAM [0x06b1c] = 0x98;

      Memory.RAM [0x06c1a] = 0x7f;
      Memory.RAM [0x06c1b] = 0x96;
      Memory.RAM [0x06c1c] = 0x98;

      Memory.RAM [0x06d1a] = 0x7f;
      Memory.RAM [0x06d1b] = 0x96;
      Memory.RAM [0x06d1c] = 0x98;

      Memory.RAM [0x06e1a] = 0x7f;
      Memory.RAM [0x06e1b] = 0x96;
      Memory.RAM [0x06e1c] = 0x98;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gald Max");
      Memory.RAM [0x014b3] = 0x7f;
      Memory.RAM [0x014b4] = 0x96;
      Memory.RAM [0x014b5] = 0x98;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Item Full");
    for (int i = 0; i < 0x100; i++)
    {
      Memory.RAM [0x08969+i] = i;
      Memory.RAM [0x08aa9+i] = 0x7;
   }

  }

 }
/* テイルズオブファンタジア　end */

/* 不思議のダンジョン２ 風来のシレン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FURAI NO SIREN",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level");
      Memory.RAM [0x08604] = 0xff;
      Memory.RAM [0x08618] = 0xff;
      Memory.RAM [0x0893d] = 0x63;
      Memory.RAM [0x0893e] = 0x63;
      Memory.RAM [0x08974] = 0xff;
      Memory.RAM [0x089a4] = 0x63;
      Memory.RAM [0x08945] = 0xe7;
      Memory.RAM [0x08946] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Manpuke 100%");
      Memory.RAM [0x08943] = 0xe7;
      Memory.RAM [0x08944] = 0x03;
      Memory.RAM [0x08945] = 0xe7;
      Memory.RAM [0x08946] = 0x03;
  }

 }
/* 不思議のダンジョン２ 風来のシレン　end */

/* メタルマックス２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METALMAX 2",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max & Gold Max (Battle End)");
      Memory.RAM [0x00fcd] = 0xff;
      Memory.RAM [0x00fce] = 0xff;
      Memory.RAM [0x00fcf] = 0xff;
      Memory.RAM [0x00fd0] = 0xff;
      Memory.RAM [0x00fd1] = 0xff;
      Memory.RAM [0x00fd2] = 0xff;
  }
 }
/* メタルマックス２　end */

/* メタルマックスリターンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METAL MAX RETURNS",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Level Max");

    for (int i = 0; i < 0x5; i++)
    {
int cx;
cx=i*0x100;
      Memory.RAM [0x08014+cx] = 0xff;
      Memory.RAM [0x08015+cx] = 0xff;
      Memory.RAM [0x08016+cx] = 0xff;
   }
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x09102] = 0xff;
      Memory.RAM [0x09103] = 0xff;
      Memory.RAM [0x09104] = 0xff;
      Memory.RAM [0x09105] = 0xff;
  }

 }
/* メタルマックスリターンズ　end */

/* トレジャーハンターＧ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾚｼﾞｬｰﾊﾝﾀｰG",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp 100");
		CheatNumRock=1;
      Memory.RAM [0x01b8a] = 0x64;
      Memory.RAM [0x01b8b] = 0x64;
      Memory.RAM [0x01b8c] = 0x64;
      Memory.RAM [0x01b8d] = 0x64;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x01b83] = 0x7f;
      Memory.RAM [0x01b84] = 0x96;
      Memory.RAM [0x01b85] = 0x98;
  }
 }
/* トレジャーハンターＧ　end */

/* スーパーファミコンウォーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER FAMICOM WARS",18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max Red");
      Memory.RAM [0x07179] = 0x3f;
      Memory.RAM [0x0717a] = 0x42;
      Memory.RAM [0x0717b] = 0x0f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max Blue");
      Memory.RAM [0x071d0] = 0x3f;
      Memory.RAM [0x071d1] = 0x42;
      Memory.RAM [0x071d2] = 0x0f;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max Green");
      Memory.RAM [0x07227] = 0x3f;
      Memory.RAM [0x07228] = 0x42;
      Memory.RAM [0x07229] = 0x0f;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max Yellow");
      Memory.RAM [0x0727e] = 0x3f;
      Memory.RAM [0x0727f] = 0x42;
      Memory.RAM [0x07280] = 0x0f;
  }

 }
/* スーパーファミコンウォーズ　end */

/* 幻獣旅団　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｹﾞﾝｼﾞｭｳﾘｮﾀﾞﾝ",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Mana Max");
      Memory.RAM [0x00af2] = 0x3f;
      Memory.RAM [0x00af3] = 0x42;
      Memory.RAM [0x00af4] = 0x0f;
  }

 }
/* 幻獣旅団　end */

/* ドラゴンボールＺ　超悟空伝　突撃編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DBZ TOTSUGEKIHEN",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Hp & Fighting Point Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Hp & Fighting Point Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life & Heart Full");
		CheatNumRock=1;
      Memory.RAM [0x013f4] = 0xff;
      Memory.RAM [0x013f2] = 0x99;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x000bc] = 0x14;
  }

 }
/* 悪魔城ドラキュラ　end */

/* アクスレイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AXELAY",6) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 255");
      Memory.RAM [0x0005e] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00324] = 0x15;
  }

 }
/* アクスレイ　end */

/* ガンハザード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GUN HAZARD",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x01bbb] = 0x00;
      Memory.RAM [0x01bbc] = 0xe1;
      Memory.RAM [0x01bbd] = 0xf5;
      Memory.RAM [0x01bbe] = 0x05;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Reward Max");
      Memory.RAM [0x01bbf] = 0x00;
      Memory.RAM [0x01bc0] = 0xe1;
      Memory.RAM [0x01bc1] = 0xf5;
      Memory.RAM [0x01bc2] = 0x05;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x072f1] = 0x00;
      Memory.RAM [0x072f2] = 0xe1;
      Memory.RAM [0x072f3] = 0xf5;
      Memory.RAM [0x072f4] = 0x05;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Bullet Max");
      Memory.RAM [0x01c8e] = 0xff;
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Hp Max");
      Memory.RAM [0x00e24] = 0xff;
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Item Full");
    for (int i = 0x2f5; i < 0x3c8; i++)
    {
      Memory.RAM [0x07000+i] = 0x63;
   }
  }

 }
/* ガンハザード　end */

/* フロントミッション　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾌﾛﾝﾄﾐｯｼｮﾝ",9) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Level Max");
    for (int i = 0; i < 0x12; i++)
    {
int cx;
cx=i*0x22;
      Memory.RAM [0x0d1d1+cx] = 0x0f;
      Memory.RAM [0x0d1d2+cx] = 0x27;
      Memory.RAM [0x0d1d3+cx] = 0x0f;
      Memory.RAM [0x0d1d4+cx] = 0x27;
      Memory.RAM [0x0d1d5+cx] = 0x0f;
      Memory.RAM [0x0d1d6+cx] = 0x27;
      Memory.RAM [0x0d1d7+cx] = 0x0f;
      Memory.RAM [0x0d1d8+cx] = 0x27;
//      Memory.RAM [0x0d1d9+cx] = 0x0f;
//      Memory.RAM [0x0d1da+cx] = 0x0f;
//      Memory.RAM [0x0d1db+cx] = 0x0f;
   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0129c] = 0xff;
      Memory.RAM [0x0129d] = 0xff;
      Memory.RAM [0x0129e] = 0xff;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Item Full");
    for (int i = 0xce5e; i < 0xd18d; i++)
    {
      Memory.RAM [i] = 0x63;
   }
  }

 }
/* フロントミッション　end */

/* Pop'n ツインビー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POPN TWINBEE",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00086] = 0x01;
  }

 }
/* Pop'n ツインビー　end */

/* 超魔界村　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CHOHMAKAIMURA",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x00276] = 0x02;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 36");
     Memory.RAM [0x002a4] = 0x24;
  }

 }
/* 超魔界村　end */

/* スーパーパンチアウト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super Punch-Out!!",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
     Memory.RAM [0x0089f] = 0x50;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*CPU Life 0");
     Memory.RAM [0x0099f] = 0x00;
  }

 }
/* スーパーパンチアウト　end */

/* 天地創造　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TENCHI-JPN",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Level Max");
     Memory.RAM [0x00690] = 0x99;
     Memory.RAM [0x00691] = 0x99;
     Memory.RAM [0x00692] = 0x99;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
     Memory.RAM [0x00694] = 0x99;
     Memory.RAM [0x00695] = 0x99;
     Memory.RAM [0x00696] = 0x99;
  }

 }
/* 天地創造　end */

/* ロックマン７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROCKMAN 7  ",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
     Memory.RAM [0x00c2f] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
     Memory.RAM [0x00c2e] = 0x1c;
  }

 }
/* ロックマン７　end */

/* ロックマンＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X  ",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
     Memory.RAM [0x00bd8] = 0x08;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
     Memory.RAM [0x00bcf] = 0x10;
  }

 }
/* ロックマンＸ　end */

/* ロックマン＆フォルテ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ROCKMAN&FORTE",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
     Memory.RAM [0x00c30] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
     Memory.RAM [0x00c2f] = 0x1c;
  }

 }
/* ロックマン＆フォルテ　end */

/* ドラゴンボール超武闘伝２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX SUPERBUTOUDEN2",18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] All Player Use");
		CheatNumRock=1;
     Memory.RAM [0x01534] = 0x01;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x00563] = 0x02;
  }

 }
/* ドラゴンボール超武闘伝２　end */

/* ドラゴンボール超武闘伝３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX SUPERBUTOUDEN3",18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] All Player Use");
		CheatNumRock=1;
     Memory.RAM [0x01670] = 0x01;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x00563] = 0x02;
  }

 }
/* ドラゴンボール超武闘伝３　end */

/* キャプテン翼Ｊ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｬﾌﾟﾃﾝﾂﾊﾞｻJ",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Score 99");
     Memory.RAM [0x05106] = 0x63;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Time 0:00");
     Memory.RAM [0x0510e] = 0x0;
     Memory.RAM [0x0510f] = 0x0;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Score 99 & Time 0:00");
     Memory.RAM [0x05106] = 0x63;
     Memory.RAM [0x0510e] = 0x0;
     Memory.RAM [0x0510f] = 0x0;
  }

 }
/* キャプテン翼Ｊ　end */

/* スラップスティック　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SLAP STICK 1 JPN",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
     Memory.RAM [0x006de] = 0x99;
     Memory.RAM [0x006df] = 0x99;
     Memory.RAM [0x006e0] = 0x9;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
     Memory.RAM [0x006e6] = 0x99;
     Memory.RAM [0x006e7] = 0x99;
     Memory.RAM [0x006e8] = 0x9;
  }

 }
/* スラップスティック　end */

/* イース３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WANDERERS FROM YS",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp & Hp & Ring & Gold Max");
		CheatNumRock=1;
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

/* 奇々怪界 謎の黒マントstart */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KIKIKAIKAI ",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x0006a] = 0x09;

  }
 }
/* 奇々怪界 謎の黒マントend */

/* 奇々怪界 月夜草子start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KIKIKAIKAI3",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x019f4] = 0x09;

  }

 }
/* 奇々怪界 月夜草子end */

/* コズモギャングザビデオ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COSMO GANG THE VIDEO",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 19");
		CheatNumRock=1;
    Memory.RAM [0x00200] = 0x13;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
    Memory.RAM [0x00d1c] = 0x01;
  }

 }
/* コズモギャングザビデオ　end */

/* ファイナルファイト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FIGHT",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x00d6e] = 0x9;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
    Memory.RAM [0x00cfe] = Memory.RAM [0x00d14] = 0x50;
  }

 }
/* ファイナルファイト　end */

/* ファイナルファイト２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾌｧｲﾅﾙ ﾌｧｲﾄ 2",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x010a2] = 0x9;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
    Memory.RAM [0x0011e] = Memory.RAM [0x0106d] = Memory.RAM [0x0106f] = 0x8d;
  }

 }
/* ファイナルファイト２　end */

/* ファイナルファイトタフ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FIGHT TOUGH",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x00515] = 0x9;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
    Memory.RAM [0x00558] = Memory.RAM [0x0058c] = 0x47;
  }

 }
/* ファイナルファイトタフ　end */

/* イース４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YS-4 MASK OF THE SUN",20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    Memory.RAM [0x0097b] = 0xff;
    Memory.RAM [0x0097c] = 0xff;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x00983] = 0xff;
    Memory.RAM [0x00984] = 0xff;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Hp & Mp Full");
		CheatNumRock=1;
    Memory.RAM [0x00971] = 0xff;
    Memory.RAM [0x00973] = 0xff;
    Memory.RAM [0x00977] = 0xff;
    Memory.RAM [0x00979] = 0xff;
    Memory.RAM [0x00974] = Memory.RAM [0x0097A] = 0x0;
    Memory.RAM [0x00972] = Memory.RAM [0x00978] = 0x0;
  }

 }
/* イース４　end */

/* ドラゴンスレイヤー英雄伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGON SLAYER LEGEND1",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    Memory.RAM [0x013d5] = 0x7f;
    Memory.RAM [0x013d6] = 0x96;
    Memory.RAM [0x013d7] = 0x98;
    Memory.RAM [0x013fc] = 0x7f;
    Memory.RAM [0x013fd] = 0x96;
    Memory.RAM [0x013fe] = 0x98;
    Memory.RAM [0x01423] = 0x7f;
    Memory.RAM [0x01424] = 0x96;
    Memory.RAM [0x01425] = 0x98;
    Memory.RAM [0x0144a] = 0x7f;
    Memory.RAM [0x0144b] = 0x96;
    Memory.RAM [0x0144c] = 0x98;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x011fe] = 0x7f;
    Memory.RAM [0x011ff] = 0x96;
    Memory.RAM [0x01200] = 0x98;

  }

 }
/* ドラゴンスレイヤー英雄伝説　end */

/* ドラゴンボール　ハイパーディメンションstart */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGON BALL Z HD",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Life 999");
    Memory.FillRAM [0x03160] = 0x7e;
    Memory.FillRAM [0x03161] = 0x3;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*COM Life 1");
    Memory.FillRAM [0x03260] = 1;
    Memory.FillRAM [0x03261] = 0;
  }

 }
/* ドラゴンボール　ハイパーディメンションend */

/* 魔装機神　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MASOUKISHIN",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x01009] = 0x7f;
    Memory.RAM [0x0100a] = 0x96;
    Memory.RAM [0x0100b] = 0x98;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp");
		CheatNumRock=1;
    Memory.RAM [0x00f79] = 0xff;
    Memory.RAM [0x00f7a] = 0xff;
  }

 }
/* 魔装機神　end */

/* スーパーマリオRPG　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIO RPG",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    Memory.RAM [0x0fa9a] = 0x0e;
    Memory.RAM [0x0fa9b] = 0x27;
    Memory.RAM [0x0fb1a] = 0x0e;
    Memory.RAM [0x0fb1b] = 0x27;
    Memory.RAM [0x0fb9a] = 0x0e;
    Memory.RAM [0x0fb9b] = 0x27;
    Memory.RAM [0x0fc1a] = 0x0e;
    Memory.RAM [0x0fc1b] = 0x27;
    Memory.RAM [0x0fc9a] = 0x0e;
    Memory.RAM [0x0fc9b] = 0x27;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Coin Max");
    Memory.RAM [0x1f8af] = 0xe7;
    Memory.RAM [0x1f8b0] = 0x03;
  }

 }
/* スーパーマリオRPG　end */

/* ファイアーエンブレム　トラキア７７６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FIREEMBLEM5",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level (All Member)");

    for (int i = 0; i < 0x30; i++)
    {
int cx;
cx=i*0x41;
    Memory.RAM [0x0529f+cx] = 0x1e; //レベル
//  Memory.RAM [0x052a0+cx] = 0x00;　//EXP
    Memory.RAM [0x052a1+cx] = 0x50; //最大HP
    Memory.RAM [0x052a2+cx] = 0x50; //現在HP

    Memory.RAM [0x052a3+cx] = 0x14;//力
    Memory.RAM [0x052a4+cx] = 0x14;//魔力
    Memory.RAM [0x052a5+cx] = 0x14;//技
    Memory.RAM [0x052a6+cx] = 0x14;//早さ
    Memory.RAM [0x052a7+cx] = 0x14;//幸運
    Memory.RAM [0x052a8+cx] = 0x14;//守備

    Memory.RAM [0x052a9+cx] = 0x14;//体格
//  Memory.RAM [0x052aa+cx] = 0x1e;//同行
    Memory.RAM [0x052ab+cx] = 0x14;//移動
    Memory.RAM [0x052ac+cx] = 0x0;//疲労
//  Memory.RAM [0x052ad+cx] = 0x1e;//状態
//  Memory.RAM [0x052ae +cx] = 0x1e;//特殊効果

    Memory.RAM [0x052b0+cx] = 0x32;//行動
    Memory.RAM [0x052b1+cx] = 0x0a;//指揮
//  Memory.RAM [0x052b0+cx] = 0x63;//命中回避

/*武器レベル*/
    Memory.RAM [0x052c5+cx] = 0xff;
    Memory.RAM [0x052c6+cx] = 0xff;
    Memory.RAM [0x052c7+cx] = 0xff;
    Memory.RAM [0x052c8+cx] = 0xff;
    Memory.RAM [0x052c9+cx] = 0xff;
    Memory.RAM [0x052ca+cx] = 0xff;
    Memory.RAM [0x052cb+cx] = 0xff;
    Memory.RAM [0x052cc+cx] = 0xff;
    Memory.RAM [0x052cd+cx] = 0xff;
    Memory.RAM [0x052ce +cx] = 0xff;

    }

  }


		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");

    Memory.RAM [0x04f93] = 0x3f;
    Memory.RAM [0x04f94] = 0x42;
    Memory.RAM [0x04f95] = 0x0f;

  }


 }
/* ファイアーエンブレム　トラキア７７６　end */

/* ヘラクレスの栄光４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾍﾗｸﾚｽ4 ｶﾐｶﾞﾐｶﾗﾉｵｸﾘﾓﾉ",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

    for (int i = 0; i < 0x4; i++)
    {
int cx;
cx=i*0x20;
    Memory.RAM [0x01d35+cx] = 0x7f;
    Memory.RAM [0x01d36+cx] = 0x96;
    Memory.RAM [0x01d37+cx] = 0x98;

    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x01fb0] = 0x7f;
    Memory.RAM [0x01fb1] = 0x96;
    Memory.RAM [0x01fb2] = 0x98;
  }

 }
/* ヘラクレスの栄光４　end */

/* タクティクスオウガ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Tactics Ogre",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Max Level (Denimu Only)");

    for (int i = 0; i < 0x1; i++)
    {
int cx;
cx=i*0x2;
    Memory.RAM [0x01826+cx] = 0xe7; //現HP
    Memory.RAM [0x01827+cx] = 0x03; //現HP

    Memory.RAM [0x0184e +cx] = 0xe7; //最HP
    Memory.RAM [0x0184f+cx] = 0x03; //最HP

    Memory.RAM [0x01876+cx] = 0xe7; //現MP
    Memory.RAM [0x01877+cx] = 0x03; //現MP

    Memory.RAM [0x0189e +cx] = 0xe7; //最MP
    Memory.RAM [0x0189f+cx] = 0x03; //最MP

    Memory.RAM [0x018c6+cx] = 0x00;
    Memory.RAM [0x018c7+cx] = 0x02;
    Memory.RAM [0x018ee +cx] = 0x00;
    Memory.RAM [0x018ef+cx] = 0x02; 
    Memory.RAM [0x01916+cx] = 0x00; 
    Memory.RAM [0x01917+cx] = 0x02;
    Memory.RAM [0x0193e +cx] = 0x00;
    Memory.RAM [0x0193f+cx] = 0x02; 
    Memory.RAM [0x01966+cx] = 0x00;
    Memory.RAM [0x01967+cx] = 0x02;
    Memory.RAM [0x0198e +cx] = 0x00;
    Memory.RAM [0x0198f+cx] = 0x02; 

    Memory.RAM [0x019b6+cx] = 0x64;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Move Max (Denimu Only)");
		CheatNumRock=1;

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

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Bomb 16");
    Memory.RAM [0x015af] = 0x10;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 10");
    Memory.RAM [0x016ee] = 0x0a;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Energy Max");
		CheatNumRock=1;
    Memory.RAM [0x00396] = 0x28;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Energy Max & Bomb 3");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
    Memory.RAM [0x0009c] = 0x01;

  }
 }
/* 実況おしゃべりパロディウス　end */

/* リーサルエンフォーサーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LETHAL ENFORCERS", 16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Life 99");
    Memory.RAM [0x000b2] = 0x63;
  }

 }
/* リーサルエンフォーサーズ　end */

/* スパークスター　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPARKSTER", 9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Life Max");
    Memory.RAM [0x00077] = 0x0f;
    Memory.RAM [0x00078] = 0x0f;
  }
 }
/* スパークスター　end */

/* ＴＭＮＴ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T.M.N.T.    ",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
    Memory.RAM [0x01aa0] = 0x99;
  }

 }
/* ＴＭＮＴ　end */

/* エストポリス伝記　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ESTPOLIS BIOGRAPHY I",20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max & Many Gold (Battle End)");
    Memory.RAM [0x0142c] = 0xff;
    Memory.RAM [0x0142d] = 0xff;
    Memory.RAM [0x0142e] = 0xff;
    Memory.RAM [0x0142f] = 0x64;

  }

 }
/* エストポリス伝記　end */

/* エストポリス伝記２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Estpolis Biography II",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Exp & Many Gold (Battle End)");
    Memory.RAM [0x015e8] = 0x00;
    Memory.RAM [0x015e9] = 0x00;
    Memory.RAM [0x015ea] = 0xff;
    Memory.RAM [0x015eb] = 0x00;
    Memory.RAM [0x015ec] = 0x00;
    Memory.RAM [0x015ed] = 0xff;
  }

 }
/* エストポリス伝記２　end */

/* ファーランドストーリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FARLAND STORY",13) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

    for (int i = 0; i < 0x10; i++)
    {
int cx;
cx=i*0x10;
    Memory.RAM [0x103fa+cx] = 0xe0; 
    Memory.RAM [0x103fb+cx] = 0x2e;
    }

  }

 }
/* ファーランドストーリー　end */

/* 大貝獣物語　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KAIJU MONOGATARI1 SFC",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Exp & Many Pearl (Battle End)");
    Memory.RAM [0x005bc] = 0x0;
    Memory.RAM [0x005bd] = 0x0;
    Memory.RAM [0x005be] = 0xe0;

    Memory.RAM [0x005b9] = 0xff;
    Memory.RAM [0x005ba] = 0xff;
//    Memory.RAM [0x005bb] = 0x0;

  }

 }
/* 大貝獣物語　end */

/* ミランドラ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾐﾗﾝﾄﾞﾗ",6) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    for (int i = 0; i < 0x6; i++)
    {
int cx;
cx=i*0x40;
    Memory.RAM [0x05ba1+cx] = 0xc2; 
    Memory.RAM [0x05ba2+cx] = 0x06;
    Memory.RAM [0x05ba3+cx] = 0x05;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Heart Max");
    Memory.RAM [0x002db] = 0xe7; 
    Memory.RAM [0x002dc] = 0x03;
    Memory.RAM [0x05fa9] = 0xe7;
    Memory.RAM [0x05faa] = 0x03;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x05fa5] = 0x3f; 
    Memory.RAM [0x05fa6] = 0x42;
    Memory.RAM [0x05fa7] = 0x0f;
  }

 }
/* ミランドラ　end */

/* ニンジャウォリアーズ　アゲイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NINJAWARRIORS AGAIN",19) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
    Memory.RAM [0x0019c] = 0x09;
    Memory.RAM [0x018b2] = 0xc0;

    Memory.RAM [0x00194] = 0x04;
    Memory.RAM [0x00825] = 0x1f;


  }

 }
/* ニンジャウォリアーズ　アゲイン　end */

/* 新桃太郎伝説　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "NEW MOMOTARO DENSETSU",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

    Memory.RAM [0x01638] = Memory.RAM [0x0164d] = Memory.RAM [0x01662] = 0xff;
    Memory.RAM [0x01639] = Memory.RAM [0x0164e] = Memory.RAM [0x01663] = 0xff;
    Memory.RAM [0x0163a] = Memory.RAM [0x0164f] = Memory.RAM [0x01664] = 0xff;
    Memory.RAM [0x0163b] = Memory.RAM [0x01650] = Memory.RAM [0x01665] = 0xff;
    Memory.RAM [0x0163c] = Memory.RAM [0x01651] = Memory.RAM [0x01666] = 0xff;
    Memory.RAM [0x0163d] = Memory.RAM [0x01652] = Memory.RAM [0x01667] = 0xff;
    Memory.RAM [0x0163e] = Memory.RAM [0x01653] = Memory.RAM [0x01668] = 0xff;
    Memory.RAM [0x01640] = Memory.RAM [0x01655] = Memory.RAM [0x0166a] = 0xff;
    Memory.RAM [0x01641] = Memory.RAM [0x01656] = Memory.RAM [0x0166b] = 0xff;
    Memory.RAM [0x01642] = Memory.RAM [0x01657] = Memory.RAM [0x0166c] = 0xff;
    Memory.RAM [0x01643] = Memory.RAM [0x01658] = Memory.RAM [0x0166d] = 0xff;
    Memory.RAM [0x01645] = Memory.RAM [0x0165a] = Memory.RAM [0x0166f] = 0xff;
    Memory.RAM [0x01646] = Memory.RAM [0x0165b] = Memory.RAM [0x01670] = 0xff;
    Memory.RAM [0x01647] = Memory.RAM [0x0165c] = Memory.RAM [0x01671] = 0xff;

  }

 }
/* 新桃太郎伝説　end */

/* ミスティックアーク　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MYSTIC ARK",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

    Memory.RAM [0x0b078] = 0xff;
    Memory.RAM [0x0b079] = 0xe0;
    Memory.RAM [0x0b07a] = 0xf5;
    Memory.RAM [0x0b07b] = 0x05;

    Memory.RAM [0x0b1b8] = 0xff;
    Memory.RAM [0x0b1b9] = 0xe0;
    Memory.RAM [0x0b1ba] = 0xf5;
    Memory.RAM [0x0b1bb] = 0x05;

    Memory.RAM [0x0b288] = 0xff;
    Memory.RAM [0x0b289] = 0xe0;
    Memory.RAM [0x0b28a] = 0xf5;
    Memory.RAM [0x0b28b] = 0x05;

    Memory.RAM [0x0b358] = 0xff;
    Memory.RAM [0x0b359] = 0xe0;
    Memory.RAM [0x0b35a] = 0xf5;
    Memory.RAM [0x0b35b] = 0x05;

    Memory.RAM [0x0b428] = 0xff;
    Memory.RAM [0x0b429] = 0xe0;
    Memory.RAM [0x0b42a] = 0xf5;
    Memory.RAM [0x0b42b] = 0x05;

    Memory.RAM [0x0b4f8] = 0xff;
    Memory.RAM [0x0b4f9] = 0xe0;
    Memory.RAM [0x0b4fa] = 0xf5;
    Memory.RAM [0x0b4fb] = 0x05;

    Memory.RAM [0x0b5c8] = 0xff;
    Memory.RAM [0x0b5c9] = 0xe0;
    Memory.RAM [0x0b5ca] = 0xf5;
    Memory.RAM [0x0b5cb] = 0x05;

  }

 }
/* ミスティックアーク　end */

/* ロードス島戦記　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾛｰﾄﾞｽﾄｳｾﾝｷ",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Exp & Many Gold (Battle End)");
    Memory.RAM [0x01258] = 0xff;
    Memory.RAM [0x01259] = 0xff;
    Memory.RAM [0x01252] = 0xff;
    Memory.RAM [0x01253] = 0xff;

  }

 }
/* ロードス島戦記　end */

/* ルドラの秘宝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RUDORA NO HIHOU",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Remainder Exp 0");
		CheatNumRock=1;

    for (int i = 0; i < 0x4; i++)
    {
int cx;
cx=i*0x80;
    Memory.RAM [0x00c06+cx] = 0x0;
    Memory.RAM [0x00c07+cx] = 0x0;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x0091b] = 0x3f;
    Memory.RAM [0x0091c] = 0x42;
    Memory.RAM [0x0091d] = 0x0f;

  }

 }
/* ルドラの秘宝　end */

/* ときめきメモリアル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TOKIMEKI MEMORIAL",17) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Status Max");
    Memory.RAM [0x00b00] = 0x3e;
    Memory.RAM [0x00b01] = 0x07;
    Memory.RAM [0x00b02] = 0x3e;
    Memory.RAM [0x00b03] = 0x07;
    Memory.RAM [0x00b04] = 0x3e;
    Memory.RAM [0x00b05] = 0x07;
    Memory.RAM [0x00b06] = 0x3e;
    Memory.RAM [0x00b07] = 0x07;
    Memory.RAM [0x00b08] = 0x3e;
    Memory.RAM [0x00b09] = 0x07;
    Memory.RAM [0x00b0a] = 0x3e;
    Memory.RAM [0x00b0b] = 0x07;
    Memory.RAM [0x00b0c] = 0x3e;
    Memory.RAM [0x00b0d] = 0x07;
    Memory.RAM [0x00b0e] = 0x3e;
    Memory.RAM [0x00b0f] = 0x07;
    Memory.RAM [0x00b10] = 0x0;
    Memory.RAM [0x00b11] = 0x0;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All Member Syoushindo Zero");
    Memory.RAM [0x00c2c] = Memory.RAM [0x00c2e] = Memory.RAM [0x00c30] = 0x0;
    Memory.RAM [0x00c32] = Memory.RAM [0x00c34] = Memory.RAM [0x00c36] = 0x0;
    Memory.RAM [0x00c38] = Memory.RAM [0x00c3a] = Memory.RAM [0x00c3c] = 0x0;
    Memory.RAM [0x00c3e] = Memory.RAM [0x00c40] = 0x0;

  }

		if (CheatNum==3)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*It advances for one month");

    Memory.RAM [0x00b38] = Memory.RAM [0x00b38] + 1; //月
    Memory.RAM [0x00b3a] = 0x00; //日にち

    if(Memory.RAM [0x00b36]==0x03 && Memory.RAM [0x00b38] == 0x02)
    {
        Memory.RAM [0x00b36] = Memory.RAM [0x00b40] = 0x03; //年 00=96年
        Memory.RAM [0x00b38] = 0x01; //月
        Memory.RAM [0x00b3a] = 0x12; //日にち
    }

    if(Memory.RAM [0x00b38] == 0x0c)
    {
        Memory.RAM [0x00b36] = Memory.RAM [0x00b40] = Memory.RAM [0x00b36] + 1;
        Memory.RAM [0x00b38] = 0x00; //月 03=4月
        Memory.RAM [0x00b3a] = 0x00; //日にち 03=4日
    }

    if(Memory.RAM [0x00b36] == 0x03)
    Memory.RAM [0x00b40] = 0x02; //よけいなキャラを出さないコード

      sprintf (String,"*It advances for one month [%2d-%2d-%2d]",Memory.RAM [0x00b36]+96,Memory.RAM [0x00b38]+1,Memory.RAM [0x00b3a]+1);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==4)
  {
//		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
//		GFX.InfoString=("*It returns for one month");

    if(Memory.RAM [0x00b38] == 0x00)
    {
        Memory.RAM [0x00b36] = Memory.RAM [0x00b40] = Memory.RAM [0x00b36] - 1;
        Memory.RAM [0x00b38] = 0x0c; //月 03=4月
    }

    Memory.RAM [0x00b38] = Memory.RAM [0x00b38] - 1; //月 03=4月
    Memory.RAM [0x00b3a] = 0x00; //日にち 03=4日

    if(Memory.RAM [0x00b36]==0x00 && (Memory.RAM [0x00b38] == 0x03 || Memory.RAM [0x00b38] == 0x02))
    {
        Memory.RAM [0x00b36] = Memory.RAM [0x00b40] = 0x00; //年 00=96年
        Memory.RAM [0x00b38] = 0x03; //月 03=4月
        Memory.RAM [0x00b3a] = 0x03; //日にち 03=4日
    }

    if(Memory.RAM [0x00b36] == 0x03)
    Memory.RAM [0x00b40] = 0x02; //よけいなキャラを出さないコード

      sprintf (String,"*It returns for one month [%2d-%2d-%2d]",Memory.RAM [0x00b36]+96,Memory.RAM [0x00b38]+1,Memory.RAM [0x00b3a]+1);
      S9xSetInfoString (String);
      GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Shiori Fujisaki Love Max");

    Memory.RAM [0x00c42] = 0x1; // キャラクター表示

    Memory.RAM [0x00c00] = 0x99;
    Memory.RAM [0x00c16] = 0x99;

    Memory.RAM [0x00c2c] = 0x0;
    Memory.RAM [0x00c59] = 0x99;

  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Mio Kisaragi Love Max");

    Memory.RAM [0x00c44] = 0x1; // キャラクター表示

    Memory.RAM [0x00c02] = 0x99;
    Memory.RAM [0x00c18] = 0x99;

    Memory.RAM [0x00c2e] = 0x0;
    Memory.RAM [0x00c5b] = 0x99;

  }

		if (CheatNum==7)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Yuina Himoo Love Max");

    Memory.RAM [0x00c46] = 0x1; // キャラクター表示

    Memory.RAM [0x00c04] = 0x99;
    Memory.RAM [0x00c1a] = 0x99;

    Memory.RAM [0x00c30] = 0x0;
    Memory.RAM [0x00c5d] = 0x99;

  }

		if (CheatNum==8)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Ayako Katagiri Love Max");

    Memory.RAM [0x00c48] = 0x1; // キャラクター表示

    Memory.RAM [0x00c06] = 0x99;
    Memory.RAM [0x00c1c] = 0x99;

    Memory.RAM [0x00c32] = 0x0;
    Memory.RAM [0x00c5f] = 0x99;

  }

		if (CheatNum==9)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Saki Nijino Love Max");

    Memory.RAM [0x00c4a] = 0x1; // キャラクター表示

    Memory.RAM [0x00c08] = 0x99;
    Memory.RAM [0x00c1e] = 0x99;

    Memory.RAM [0x00c34] = 0x0;
    Memory.RAM [0x00c61] = 0x99;

  }

		if (CheatNum==10)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Yukari Koshiki Love Max");

    Memory.RAM [0x00c4c] = 0x1; // キャラクター表示

    Memory.RAM [0x00c0a] = 0x99;
    Memory.RAM [0x00c20] = 0x99;

    Memory.RAM [0x00c36] = 0x0;
    Memory.RAM [0x00c63] = 0x99;

  }

		if (CheatNum==11)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Nozomi Kiyokawa Love Max");

    Memory.RAM [0x00c4e] = 0x1; // キャラクター表示

    Memory.RAM [0x00c0c] = 0x99;
    Memory.RAM [0x00c22] = 0x99;

    Memory.RAM [0x00c38] = 0x0;
    Memory.RAM [0x00c65] = 0x99;

  }

		if (CheatNum==12)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Mira Kagami Love Max");

    Memory.RAM [0x00c50] = 0x1; // キャラクター表示

    Memory.RAM [0x00c0e] = 0x99;
    Memory.RAM [0x00c24] = 0x99;

    Memory.RAM [0x00c3a] = 0x0;
    Memory.RAM [0x00c67] = 0x99;

  }

		if (CheatNum==13)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Yuko Asahina Love Max");

    Memory.RAM [0x00c52] = 0x1; // キャラクター表示

    Memory.RAM [0x00c10] = 0x99;
    Memory.RAM [0x00c26] = 0x99;

    Memory.RAM [0x00c3c] = 0x0;
    Memory.RAM [0x00c69] = 0x99;

  }

		if (CheatNum==14)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Ai Mikihara Love Max");

    Memory.RAM [0x00c54] = 0x1; // キャラクター表示

    Memory.RAM [0x00c12] = 0x99;
    Memory.RAM [0x00c28] = 0x99;

    Memory.RAM [0x00c3e] = 0x0;
    Memory.RAM [0x00c6b] = 0x99;

  }

		if (CheatNum==15)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Yumi Saotome Love Max");

    Memory.RAM [0x00c56] = 0x1; // キャラクター表示

    Memory.RAM [0x00c14] = 0x99;
    Memory.RAM [0x00c2a] = 0x99;

    Memory.RAM [0x00c40] = 0x0;
    Memory.RAM [0x00c6d] = 0x99;
  }

		if (CheatNum==16)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Bungei Exp Max");

    Memory.RAM [0x00b62] = 0x0;
    Memory.RAM [0x00b96] = 0xe7;
    Memory.RAM [0x00b97] = 0x03;
  }

		if (CheatNum==17)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Engeki Exp Max");

    Memory.RAM [0x00b62] = 0x1;
    Memory.RAM [0x00b98] = 0xe7;
    Memory.RAM [0x00b99] = 0x03;
  }

		if (CheatNum==18)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Kagaku Exp Max");

    Memory.RAM [0x00b62] = 0x2;
    Memory.RAM [0x00b9a] = 0xe7;
    Memory.RAM [0x00b9b] = 0x03;
  }

		if (CheatNum==19)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Bijyutsu Exp Max");

    Memory.RAM [0x00b62] = 0x3;
    Memory.RAM [0x00b9c] = 0xe7;
    Memory.RAM [0x00b9d] = 0x03;
  }

		if (CheatNum==20)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Music Exp Max");

    Memory.RAM [0x00b62] = 0x4;
    Memory.RAM [0x00b9e] = 0xe7;
    Memory.RAM [0x00b9f] = 0x03;
  }

		if (CheatNum==21)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Baseball Exp Max");

    Memory.RAM [0x00b62] = 0x5;
    Memory.RAM [0x00ba0] = 0xe7;
    Memory.RAM [0x00ba1] = 0x03;
  }

		if (CheatNum==22)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Soccer Exp Max");

    Memory.RAM [0x00b62] = 0x6;
    Memory.RAM [0x00ba2] = 0xe7;
    Memory.RAM [0x00ba3] = 0x03;
  }

		if (CheatNum==23)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Tennis Exp Max");

    Memory.RAM [0x00b62] = 0x7;
    Memory.RAM [0x00ba4] = 0xe7;
    Memory.RAM [0x00ba5] = 0x03;
  }

		if (CheatNum==24)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Swimming Exp Max");

    Memory.RAM [0x00b62] = 0x8;
    Memory.RAM [0x00ba6] = 0xe7;
    Memory.RAM [0x00ba7] = 0x03;
  }

		if (CheatNum==25)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Club Basketball Exp Max");

    Memory.RAM [0x00b62] = 0x9;
    Memory.RAM [0x00ba8] = 0xe7;
    Memory.RAM [0x00ba9] = 0x03;
  }

 }
/* ときめきメモリアル　end */

/* 半熟英雄　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HANJYUKU HERO",13) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Soldier Max");
    Memory.RAM [0x0160a] = 0x0F;
    Memory.RAM [0x0160b] = 0x27;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x01608] = 0x0F;
    Memory.RAM [0x01609] = 0x27;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Kirifuda Max");
    for (int i = 0x1650; i < 0x1670; i++)
    {
    Memory.RAM [i] = 0x63;
    }
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Battle invincibility");
		CheatNumRock=1;
      Memory.RAM [0x003f1] = 0x02;
  }

 }
/* 半熟英雄　end */

/* ダービースタリオン９８　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DERBY STALLION 98",17) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
    Memory.RAM [0x01ee4] = 0xff;
    Memory.RAM [0x01ee5] = 0xff;
    Memory.RAM [0x01ee6] = 0xff;
    Memory.RAM [0x01ee7] = 0xff;

  }

 }
/* ダービースタリオン９８　end */

/* ダービースタリオン９６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DERBY STALLION 96",17) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
    Memory.RAM [0x01f16] = 0xff;
    Memory.RAM [0x01f17] = 0xff;
    Memory.RAM [0x01f18] = 0xff;
    Memory.RAM [0x01f19] = 0xff;
  }

 }
/* ダービースタリオン９６　end */

/* ダービースタリオン３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DERBY STALLION 3",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
    Memory.RAM [0x01f68] = 0xff;
    Memory.RAM [0x01f69] = 0xff;
    Memory.RAM [0x01f6a] = 0xff;
    Memory.RAM [0x01f6b] = 0xff;
  }
 }
/* ダービースタリオン３　end */

/* ダウンザワールド　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DOWN THE WORLD",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    Memory.RAM [0x1bccb] = 0xff;
    Memory.RAM [0x1bccc] = 0xff;
    Memory.RAM [0x1bccd] = 0xff;
    Memory.RAM [0x1bcce] = 0xff;
    Memory.RAM [0x1bccf] = 0xff;
    Memory.RAM [0x1bcd0] = 0xff;
    Memory.RAM [0x1bcd1] = 0xff;
    Memory.RAM [0x1bcd2] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
    Memory.RAM [0x1bd6b] = 0xff;
    Memory.RAM [0x1bd6c] = 0xff;
  }
 }
/* ダウンザワールド　end */

/* 旧約　女神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｷｭｳﾔｸ･ﾒｶﾞﾐﾃﾝｾｲ",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    Memory.RAM [0x00c7c] = 0x3f;
    Memory.RAM [0x00c7d] = 0x42;
    Memory.RAM [0x00c7e] = 0x0f;
    Memory.RAM [0x00c7f] = 0x3f;
    Memory.RAM [0x00c80] = 0x42;
    Memory.RAM [0x00c81] = 0x0f;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money & Mag Max");
    Memory.RAM [0x00c72] = 0x3f;
    Memory.RAM [0x00c73] = 0x42;
    Memory.RAM [0x00c74] = 0x0f;

    Memory.RAM [0x00c75] = 0x0f;
    Memory.RAM [0x00c76] = 0x27;
  }
 }
/* 旧約　女神転生　end */

/* フェーダ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Feda",4) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp 99 (Main member only)");

    for (int i = 0; i < 0x3; i++)
    {
int cx;
cx=i*0x32;
    Memory.RAM [0x099bb+cx] = 0x63;
    }


  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
    Memory.RAM [0x09990] = 0xff;
    Memory.RAM [0x09991] = 0xff;
  }

 }
/* フェーダ　end */

/* ガンプル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GUNPLE",6) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Life Max");
    Memory.RAM [0x00ca0] = 0x40;
//    Memory.RAM [0x00ca1] = 0x40;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
    Memory.RAM [0x00c98] = 0x99;
    Memory.RAM [0x00c99] = 0x99;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x00cb5] = 0x9;
  }

 }
/* ガンプル　end */

/* Ｇ．Ｏ．Ｄ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "G.O.D",5) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Exp & Many Gold (Battle End)");
    Memory.RAM [0x01a45] = 0xff;
    Memory.RAM [0x01a46] = 0xff;
    Memory.RAM [0x01a47] = 0xff;
    Memory.RAM [0x01a49] = 0x3f;
    Memory.RAM [0x01a4a] = 0x42;
    Memory.RAM [0x01a4b] = 0x0f;
  }

 }
/* Ｇ．Ｏ．Ｄ　end */

/* ジ・アトラス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE ATLAS S_FAMICOM",19) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Funds Max");
    Memory.RAM [0x0108b] = 0xff;
    Memory.RAM [0x0108c] = 0xe0;
    Memory.RAM [0x0108d] = 0xf5;
    Memory.RAM [0x0108e] = 0x5;
  }

 }
/* ジ・アトラス　end */

/* ミリティア　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MILITIA",7) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*War Funds & Energy Max");
    Memory.RAM [0x01da0] = 0x10;
    Memory.RAM [0x01da1] = 0x27;
    Memory.RAM [0x01da2] = 0x10;
    Memory.RAM [0x01da3] = 0x27;
  }

 }
/* ミリティア　end */

/* 超魔法大陸ＷＯＺＺ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾁｮｳﾏﾎｳﾀｲﾘｸWOZZ",14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

    for (int i = 0; i < 0x4; i++)
    {
int cx;
cx=i*0x2f;
    Memory.RAM [0x0252c+cx] = 0x7f;
    Memory.RAM [0x0252d+cx] = 0x96;
    Memory.RAM [0x0252e +cx] = 0x98;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x024f9] = 0x3f;
    Memory.RAM [0x024fa] = 0x42;
    Memory.RAM [0x024fb] = 0x0f;
  }

 }
/* 超魔法大陸ＷＯＺＺ　end */

/* ドラゴンスレイヤー英雄伝説２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGON SLAYER LEGEND2",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    for (int i = 0; i < 0x4; i++)
    {
int cx;
cx=i*0x40;
    Memory.RAM [0x00517+cx] = 0x7f;
    Memory.RAM [0x00518+cx] = 0x96;
    Memory.RAM [0x00519+cx] = 0x98;
    }
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
    Memory.RAM [0x00159] = 0x7f;
    Memory.RAM [0x0015a] = 0x96;
    Memory.RAM [0x0015b] = 0x98;
  }


 }
/* ドラゴンスレイヤー英雄伝説２　end */

/* ＳＤ機動戦士ガンダム２ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD ｷﾄﾞｳｾﾝｼ ｶﾞﾝﾀﾞﾑ2",18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x01aac] = 0x0a;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00f11] = 0x15;
  }

 }
/* ＳＤ機動戦士ガンダム２ end */

/* ＳＤ機動戦士ガンダム Ｖ作戦始動　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SD ｷﾄﾞｳｾﾝｼ ｶﾞﾝﾀﾞﾑ V",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
    Memory.RAM [0x00e86] = 0x09;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00e87] = 0x19;
      Memory.RAM [0x00bbb] = 0x07;
  }

 }
/* ＳＤ機動戦士ガンダム Ｖ作戦始動　end */

/* ラグーン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LAGOON",6) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    Memory.RAM [0x0052a] = 0xff;
    Memory.RAM [0x0052b] = 0xff;
  }

 }
/* ラグーン　end */

/* ファランクス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PHALANX",7) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life 3");
		CheatNumRock=1;
      Memory.RAM [0x008e4] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
    Memory.RAM [0x008e0] = 0x99;
  }

 }
/* ファランクス　end */

/* ヨッシーアイランド　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YOSSY'S ISLAND",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*All Stage 100 Point (This code uses world 1-1)");

     for (int i = 0x0; i < 0x48; i++)
    {
      Memory.RAM [0x00222+i] = 0x1;
    }

     for (int i = 0x0; i < 0x6; i++)
    {
int cx;
cx=i*0xc;
      Memory.RAM [0x002b8+cx] = 0x64;
      Memory.RAM [0x002b9+cx] = 0x64;
      Memory.RAM [0x002ba+cx] = 0x64;
      Memory.RAM [0x002bb+cx] = 0x64;
      Memory.RAM [0x002bc+cx] = 0x64;
      Memory.RAM [0x002bd+cx] = 0x64;
      Memory.RAM [0x002be +cx] = 0x64;
      Memory.RAM [0x002bf+cx] = 0x64;
      Memory.RAM [0x002c0+cx] = 0x64;
//      Memory.RAM [0x002c1+cx] = 0x64;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Star Point 30 (Stage Clear Code Off)");
		CheatNumRock=1;
      Memory.RAM [0x003b6] = 0x30;
      Memory.RAM [0x003b7] = 0x01;
  }

 }
/* ヨッシーアイランド　end */

/* スーパーファミリーテニス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾌｧﾐﾘｰ ﾃﾆｽ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Point 5-0 / 40-00");
      Memory.RAM [0x0012e] = 0x03;
      Memory.RAM [0x00130] = 0x00;

      Memory.RAM [0x00132] = 0x05;
      Memory.RAM [0x00134] = 0x00;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Point 40-00");
      Memory.RAM [0x0012e] = 0x03;
      Memory.RAM [0x00130] = 0x00;
  }

 }
/* スーパーファミリーテニス　end */

/* スーパードンキーコング　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER DONKEY KONG  ", 19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp & Gold 65536");
		CheatNumRock=1;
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

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x00b15] = 0x9;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
     Memory.RAM [0x00895] = 0x32;
  }

 }
/* キャプテンコマンドー　end */

/* Ｘ－ＭＥＮ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "X-MEN", 5) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00c35] = 0x40;
  }

 }
/* Ｘ－ＭＥＮ　end */

/* ドナルドダックのマウイマラード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAUI MALLARD", 12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00dd3] = 0x64;
  }

 }
/* ドナルドダックのマウイマラード　end */

/* 忍者龍剣伝 巴　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NINJA RYUKENDEN TOMOE", 21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ninja Ryukenden 1 Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00065] = 0x10;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ninja Ryukenden 2 Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00080] = 0x10;
   }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ninja Ryukenden 3 Life Max");
		CheatNumRock=1;
      Memory.RAM [0x000a7] = 0x10;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Ninja Ryukenden 1 Half Transparency");
      Memory.RAM [0x00084] = 0x12;
  }

		if (CheatNum==5)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ninja Ryukenden 2 Half Transparency");
		CheatNumRock=1;
      Memory.RAM [0x00068] = 0x01;
  }

		if (CheatNum==6)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ninja Ryukenden 3 Half Transparency");
		CheatNumRock=1;
      Memory.RAM [0x000ad] = 0x01;
  }

 }
/* 忍者龍剣伝 巴　end */

/* スーパーボンバーマン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN   ", 18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00d76] = 0x0b;
  }

 }
/* スーパーボンバーマン　end */

/* スーパーボンバーマン２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN2", 16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x080e1] = 0x09;
      Memory.RAM [0x080e2] = 0x09;
      Memory.RAM [0x080ef] = 0x02;
  }

 }
/* スーパーボンバーマン２　キャラバンend */

/* エルナード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ELNARD", 6) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x01dd5] = 0x7f;
      Memory.RAM [0x01dd6] = 0x96;
      Memory.RAM [0x01dd7] = 0x98;

      Memory.RAM [0x01e35] = 0x7f;
      Memory.RAM [0x01e36] = 0x96;
      Memory.RAM [0x01e37] = 0x98;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x01dd8] = 0x7f;
      Memory.RAM [0x01dd9] = 0x96;
      Memory.RAM [0x01dda] = 0x98;

      Memory.RAM [0x01e38] = 0x7f;
      Memory.RAM [0x01e39] = 0x96;
      Memory.RAM [0x01e3a] = 0x98;
  }
 }
/* エルナード　end */

/* 伝説のオウガバトル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾃﾞﾝｾﾂﾉｵｳｶﾞﾊﾞﾄﾙ", 14) == 0) 
 {

    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fb0], "D2BOBJ", 14) == 0) 
 {
// ＮＰ版　伝説のオウガバトル　コード
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Master Player Status Max");
      Memory.RAM [0x0f24c] = 0xff;
      Memory.RAM [0x0f2ec] = 0xff;
      Memory.RAM [0x0f38c] = 0xff;
      Memory.RAM [0x0f42c] = 0xff;
      Memory.RAM [0x00c1a] = 0xff;
      Memory.RAM [0x0f490] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x01579] = 0xff;
      Memory.RAM [0x0157a] = 0xe0;
      Memory.RAM [0x0157b] = 0xf5;
      Memory.RAM [0x0157c] = 0x05;
  }

 }
else
 {
// 旧バージョン　伝説のオウガバトル　コード

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Master Player Status Max");
      Memory.RAM [0x0f24c] = 0xff;
      Memory.RAM [0x0f2ec] = 0xff;
      Memory.RAM [0x0f38c] = 0xff;
      Memory.RAM [0x0f42c] = 0xff;
      Memory.RAM [0x00c1a] = 0xff;
      Memory.RAM [0x0f490] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x01578] = 0xff;
      Memory.RAM [0x01579] = 0xe0;
      Memory.RAM [0x0157a] = 0xf5;
      Memory.RAM [0x0157b] = 0x05;
  }

 }

 }
/* 伝説のオウガバトル　end */

/* デアラングリッサー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾃﾞｱ･ﾗﾝｸﾞﾘｯｻｰ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold max");
      Memory.RAM [0x01cdd] = 0xff;
      Memory.RAM [0x01cde] = 0xff;
  }
 }
/* デアラングリッサー　end */

/* ダンクエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DUNQUEST", 8) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold max");
      Memory.RAM [0x00830] = 0xff;
      Memory.RAM [0x00831] = 0xff;
      Memory.RAM [0x00832] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00c0b] = Memory.RAM [0x00c0c];
  }

 }
/* ダンクエスト　end */

/* 初代熱血硬派くにおくん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｼｮﾀﾞｲ ﾈｯｹﾂ ｺｳﾊ ｸﾆｵｸﾝ", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp max");
      Memory.RAM [0x00108] = 0x7f;
      Memory.RAM [0x00109] = 0x96;
      Memory.RAM [0x0010a] = 0x98;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00094] = 0xff;
      Memory.RAM [0x00096] = 0xff;
      Memory.RAM [0x00098] = 0xff;
      Memory.RAM [0x0009a] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01144] = 0x80;
  }
 }
/* Ｒ－ＴＹＰＥ３　end */

/* ＪＯＹ＆ＭＡＣ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JOE AND MAC", 11) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x00822] = 0x99;
  }

 }
/* ＪＯＹ＆ＭＡＣ　end */

/* ＪＯＹ＆ＭＡＣ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JOE & MAC 2", 11) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00232] = 0x05;
  }

 }
/* ＪＯＹ＆ＭＡＣ３　end */

/* ファイターズヒストリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIGHTERS HISTORY  ", 18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00a56] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00b56] = 0x00;
  }
 }
/* ファイターズヒストリー　end */

/* ファイターズヒストリー　溝口危機一髪start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIGHTERS HISTORY 2", 18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00aa0] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00ca0] = 0x00;
  }

 }
/* ファイターズヒストリー　溝口危機一髪end */

/* リターンオブダブルドラゴン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RETURN OF DOUBLE DRAG", 21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x000d8] = 0x09;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01f92] = Memory.RAM [0x01f94] = 0xff;
  }

 }
/* リターンオブダブルドラゴン　end */

/* コンバットライブス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "COMBATRIBES", 11) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Credit 99");
      Memory.RAM [0x01464] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01844] = 0xff;
  }

 }
/* コンバットライブス　end */

/* らんま１／２ 超技乱舞編　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA1/2 CHOUGIRANBU", 20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01238] = 0x60;
      Memory.RAM [0x0123c] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Bomb 5");
		CheatNumRock=1;
      Memory.RAM [0x1b790] = 0x05;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility(Not Use Bomb)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01225] = 0xff;
      Memory.RAM [0x01226] = 0x00;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x01228] = 0xff;
  }
 }
/* 豪血寺一族　end */

/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER R-TYPE", 12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Type1)");
		CheatNumRock=1;
      Memory.RAM [0x015bd] = 0x00;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Type2)");
		CheatNumRock=1;
      Memory.RAM [0x0158f] = 0x00;
  }

 }
/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　end */

/* ルパン三世　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LUPIN3 DENSETUNOHIHOU", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00af5] = 0x10;
  }
 }
/* ルパン三世　end */

/* ＳＤガンダム外伝 ナイトガンダム物語 大いなる遺産 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ﾅｲﾄｶﾞﾝﾀﾞﾑﾓﾉｶﾞﾀﾘ 1", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp & Gold 65535 (Battle End)");
		CheatNumRock=1;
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
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x00fa1] = 0x99;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max & Extra Punch 9");
		CheatNumRock=1;
      Memory.RAM [0x00fa3] = 0x9;
      Memory.RAM [0x00f9f] = 0x50;
  }
 }
/* ソニックブラストマン　end */

/* ソニックブラストマン２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SONIC BLASTMAN2", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x00da9] = 0x99;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max & Extra Punch 99");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00493] = Memory.RAM [0x0049d];
  }
 }
/* ＧＯ　ＧＯ　アックマン end */

/* ＧＯ　ＧＯ　アックマン ２start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOGO ACKMAN2", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00120] = Memory.RAM [0x00122];
  }
 }
/* ＧＯ　ＧＯ　アックマン ２end */

/* ＧＯ　ＧＯ　アックマン ３start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOGO ACKMAN3", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00134] = Memory.RAM [0x00138];
  }
 }
/* ＧＯ　ＧＯ　アックマン ３end */

/* 餓狼伝説　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GAROU DENSETU", 13) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00613] = 0x5f;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00623] = 0x0;
  }

 }
/* 餓狼伝説　end */

/* 餓狼伝説２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GAROUDENSETU2", 13) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01003] = 0x60;
      Memory.RAM [0x01005] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x1f761] = 0x5f;
      Memory.RAM [0x1f763] = 0x5f;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x06214] = 0x80;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x06614] = 0x0;
  }

 }
/* サムライスピリッツ　end */

/* キャメルトライ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CAMELTRY", 8) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time 99.9");
		CheatNumRock=1;
      Memory.RAM [0x00825] = 0x99;
      Memory.RAM [0x00826] = 0x9;
  }

 }
/* キャメルトライ　end */

/* カオスシード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CHAOS SEED ﾌｳｽｲｶｲﾛｳｷ", 20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
     for (int i = 0; i < 4; i++)
    {
int cx;
cx=i*0x26;
      Memory.RAM [0x0483a+cx] = 0xff;
      Memory.RAM [0x0483b+cx] = 0xff;
    }

  }

 }
/* カオスシード　end */

/* マッスルボマー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MUSCLE BOMBER", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00879] = 0xff;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00a79] = 0x0;

  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max (Tag)");
		CheatNumRock=1;
      Memory.RAM [0x00879] = 0xff;
      Memory.RAM [0x00a79] = 0xff;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0 (Tag)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00431] = 0xa0;
  }

 }
/* マジックソード　end */

/* キングオブドラゴンズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF DRAGONS", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
		CheatNumRock=1;
      Memory.RAM [0x00c2b] = Memory.RAM [0x00c35] = 0xb0; // 1P
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Com Life 0");
      Memory.RAM [0x00e2b] = Memory.RAM [0x00e35] = 0x0; // 1P
  }

 }
/* ストリートファイター２　end */

/* ストリートファイター２　ターボ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Street Fighter2 Turbo",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
		CheatNumRock=1;
      Memory.RAM [0x0052f] = Memory.RAM [0x00530] = 0xb0; // 1P
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Com Life 0");
      Memory.RAM [0x0072f] = Memory.RAM [0x00730] = 0x0; // 1P
  }
 }
/* ストリートファイター２　ターボ　end */

/* バスタード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC BASTARD!!",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
		CheatNumRock=1;
      Memory.RAM [0x00191] = 0xa0;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x001b1] = 0x0;
  }

 }
/* バスタード　end */

/* スーパーボンバーマン３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Hu SUPER BOMBERMAN 3", 20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x0138f] = 0xF;
  }

 }
/* スーパーボンバーマン３　end */

/* スーパーボンバーマン４　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER BOMBERMAN 4", 17) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00396] = 0x22;
  }

 }
/* スーパーボンバーマン４　end */

/* スーパーボンバーマン５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Hu SUPER BOMBERMAN 5", 20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x0170a] = 0xF;
  }

 }
/* スーパーボンバーマン５　end */

/* ウルトラマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｳﾙﾄﾗﾏﾝ 1", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max & Power Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max & Power Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] All Player Use");
		CheatNumRock=1;
      Memory.RAM [0x0005c] = 0x02;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00560] = 0x96;
  }

 }
/* ドラゴンボール超武闘伝　end */

/* らんま１／２ 町内激闘編　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RANMA1/2 PART1", 14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01145] = 0x68;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x011fd] = 0x00;
  }

 }
/* らんま１／２ 町内激闘編　end */

/* らんま１／２ 爆裂乱闘編　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA1/2 PART2", 14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00cc7] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00cc9] = 0x00;
  }

 }
/* らんま１／２ 爆裂乱闘編　end */

/* アンダーカバーコップ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "UNDERCOVERCOPS (JPN)",20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00c36] = 0xe8;
      Memory.RAM [0x00c37] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x00110] = 0x09;
  }

 }
/* アンダーカバーコップ　end */

/* ヘラクレスの栄光３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HERAKLES 3", 10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Master Player Level Up");
		CheatNumRock=1;
      Memory.RAM [0x014f2] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x1fcb0] = 0xff;
      Memory.RAM [0x1fcb1] = 0xff;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Not Down Hp/Sp Point (Battle Only)");
		CheatNumRock=1;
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

/* ファイナルファンタジー　ミスティッククエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FF MYSTIC QUEST",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x01011] = 0x7f;
      Memory.RAM [0x01012] = 0x96;
      Memory.RAM [0x01013] = 0x98;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00e84] = 0x7f;
      Memory.RAM [0x00e85] = 0x96;
      Memory.RAM [0x00e86] = 0x98;
  }
 }
/* ファイナルファンタジー　ミスティッククエスト　end */

/* 幽遊白書　特別篇　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU TOKUBETUHEN", 18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00e1f] = 0x60;
      Memory.RAM [0x00e22] = 0x20;
  }

 }
/* 幽遊白書　特別篇　end */

/* アルバートオデッセイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALBERT ODYSSEY",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

     for (int i = 0x0; i < 0x4; i++)
    {
int cx;
cx=i*0x40;
      Memory.RAM [0x0020a+cx] = 0x0;
      Memory.RAM [0x0020b+cx] = 0x80;
    }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x000c7] = 0xff;
      Memory.RAM [0x000c8] = 0xff;
  }

 }
/* アルバートオデッセイ　end */

/* アルバートオデッセイ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ALBERT ODYSSEY2",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Full Hp & Mp Max");
		CheatNumRock=1;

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

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x0024d] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility & Fire Makimono Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00c53] = 0x20;
  }

 }
/* 怒りの要塞 end */

/* ミッキーのマジカルアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾐｯｷｰ ﾉ ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x002b1] = 0x3;
  }


 }
/* ミッキーのマジカルアドベンチャー　end */

/* ミッキーのマジカルアドベンチャー２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾏｼﾞｶﾙｱﾄﾞﾍﾞﾝﾁｬｰ2",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0046f] = 0x3;
  }

 }
/* ミッキーのマジカルアドベンチャー３　end */

/* ミッキーマニア　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MICKEY MANIA",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00608] = 0x3;
  }

 }
/* ミッキーマニア　end */

/* アラジン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALADDIN",7) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x003d8] = 0x64;
  }

 }
/* ピノキオ　end */

/* トイストーリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TOY STORY",9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00020] = 0x4;
  }
 }
/* トイストーリー　end */

/* がんばれゴエモン ゆき姫救出絵巻 (v1.0) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GANBARE GOEMON  ",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x01aa2] = 0x8;
  }

 }
/* がんばれゴエモン ゆき姫救出絵巻 (v1.0) end */

/* がんばれゴエモン ゆき姫救出絵巻 (v1.2) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ganbare goemon",14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x01ab2] = 0x8;
  }

 }
/* がんばれゴエモン ゆき姫救出絵巻 (v1.2) end */

/* がんばれゴエモン２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GANBARE GOEMON 2",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00446] = 0xa;
  }

 }
/* がんばれゴエモン２　end */

/* がんばれゴエモン３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "goemon 3",8) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x000ba] = 0x20;
  }

 }
/* がんばれゴエモン３　end */

/* がんばれゴエモン きらきら道中　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "goemon 4",8) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00436] = 0xa;
  }

 }
/* がんばれゴエモン きらきら道中　end */

/* ワンダープロジェクトJ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WONDERPROJECT J",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x01248] = 0x64;
      Memory.RAM [0x0124a] = 0x64;
  }

 }
/* ワンダープロジェクトJ  end */

/* ４６億年物語　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "46OKUNEN MONOGATARI",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Evo Point Max");
      Memory.RAM [0x000d2] = 0x3f;
      Memory.RAM [0x000d3] = 0x42;
      Memory.RAM [0x000d4] = 0x0f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x000c5] = Memory.RAM [0x000c7];
      Memory.RAM [0x000c6] = Memory.RAM [0x000c8];
  }

 }
/* ４６億年物語　end */

/* ブレインロード　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BRAIN LORD",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00374] = 0x7f;
      Memory.RAM [0x00375] = 0x96;
      Memory.RAM [0x00376] = 0x98;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x0c001] = 0xff;
      Memory.RAM [0x0c002] = 0xff;
      Memory.RAM [0x0c003] = 0xff;
      Memory.RAM [0x0c004] = 0xff;
  }

 }
/* カブキロックス　end */

/* レディストーカー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LADY STALKER",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x02001] = 0x7f;
      Memory.RAM [0x02002] = 0x96;
      Memory.RAM [0x02003] = 0x98;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x02c24] = 0xff;
      Memory.RAM [0x02c25] = 0xff;
  }

 }
/* レディストーカー　end */

/* ピクロスＮＰ１　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.1",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop & Heart 5");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop & Heart 5");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ball Max & Player 9");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;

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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00fb5] = Memory.RAM [0x00fb6];
  }

 }
/* スーパーヴァリス　end */

/* 天使の詩　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾃﾝｼﾉｳﾀ",6) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x015c3] = Memory.RAM [0x01930] =0x30;
  }

 }
/* ザ・ファイヤーメン　end */

/* ライズオブザロボッツ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RISE OF THE ROBOTS",18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00f4c] = 0x57;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x0109a] = 0x0;
  }

 }
/* ライズオブザロボッツ　end */

/* Ｔ．Ｍ．Ｎ．Ｔ．ミュータントウォーリアーズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T.M.N.T. MW",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00ee4] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00fc4] = 0x0;
  }

 }
/* Ｔ．Ｍ．Ｎ．Ｔ．ミュータントウォーリアーズ　end */

/* ツインビー レインボーベルアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "twinbee",7) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x002ec] = 0x03;
  }

 }
/* ツインビー レインボーベルアドベンチャー　end */

/* 負けるな魔剣道　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKERUNA MAKENDOU",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0148a] = 0x40;
  }

 }
/* 負けるな魔剣道　end */

/* 負けるな魔剣道２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKERUNA! MAKENDO 2",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00805] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Com Life 0");
      Memory.RAM [0x00865] = 0x00;
  }

 }
/* 負けるな魔剣道２　end */

/* クリスタルビーンズ　フロム　ダンジョンエクスプローラー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CRYSTAL BEANS",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life 255");
		CheatNumRock=1;
      Memory.RAM [0x00c7b] = 0xff;
  }

 }
/* クリスタルビーンズ　フロム　ダンジョンエクスプローラー　end */

/* モータルコンバット　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MORTAL KOMBAT  ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x004f9] = 0xa1;
      Memory.RAM [0x004fd] = 0x58;
      Memory.RAM [0x00501] = 0x58;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x02efc] = 0xa1;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x030aa] = 0x0;

  }

 }
/* モータルコンバット２　end */

/* ジャスティス・リーグ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JUSTICE LEAGUE",14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
       Memory.RAM [0x00537] = 0x60;
       Memory.RAM [0x00543] = 0x60;
       Memory.RAM [0x00cf7] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01038] = 0x8;
  }

 }
/* ドラゴンズマジック　end */

/* 超原人　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER GENJIN  ",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0101c] = 0xf;
  }

 }
/* 超原人　end */

/* 超原人２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER GENJIN 2",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01109] = 0xf;
  }

 }
/* 超原人２　end */

/* ＨＡＧＡＮＥ　鋼　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HAGANE  ",8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00514] = 0x5;
  }
 }
/* ＨＡＧＡＮＥ　鋼　end */

/* 鬼神童子ＺＥＮＫＩ烈闘雷伝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KISHINDOUJI ZENKI BAT",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01e25] = 0x80;
      Memory.RAM [0x01e39] = 0x80;
  }

 }
/* 鬼神童子ＺＥＮＫＩ電影雷舞　end */

/* バットマンリターンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATMAN returns",14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0008a] = 0x50;
  }

 }
/* バットマンリターンズ　end */

/* リングにかけろ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾘﾝｸﾞﾆｶｹﾛ",8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x002ff] = 0xd0;
      Memory.RAM [0x00301] = 0xd0;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life max & Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 5");
		CheatNumRock=1;
      Memory.RAM [0x1abbe] = 0x05;
  }

 }
/* スプリガンパワード　end */

/* アラビアンナイト　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｱﾗﾋﾞｱﾝﾅｲﾄ",9) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp & Gold 65536 (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01c80] = 0x60;
  }

 }
/* ワイルドガンズ　end */

/* ヴォルテックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VORTEX",6) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0039a] = 0x64;
  }

 }
/* ヴォルテックス　end */

/* ゆうゆのクイズでＧＯ！ＧＯ！　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUYU NO QUIZ DE GO!GO",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Quiz Point 100%");
		CheatNumRock=1;
      Memory.RAM [0x01786] = Memory.RAM [0x01a86] ;
  }

 }
/* ゆうゆのクイズでＧＯ！ＧＯ！　end */

/* タイニートゥーンアドベンチャー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TINYTOON adventures",19) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x008b8] = 0x14;
  }

 }
/* タイニートゥーンアドベンチャー　end */

/* 幽遊白書２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YUUYUU HAKUSYO 2  ",18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00c0a] = 0x84;
  }

 }
/* 幽遊白書２　end */

/* 同級生２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ﾄﾞｳｷｭｳｾｲ2",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00e43] = 0xf;
      Memory.RAM [0x00e44] = 0x27;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Girls Rooms Complete");
      Memory.SRAM [0x00008] = 0x1;
      Memory.SRAM [0x00009] = 0xff;
      Memory.SRAM [0x0000a] = 0xf;
      Memory.SRAM [0x0000b] = 0x1;
      Memory.SRAM [0x0000c] = 0x1;
  }

 }
/* 同級生２　end */

/* スーパーリアル麻雀４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾘｱﾙ ﾏｰｼﾞｬﾝ P4",19) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*My Point 99900");
      Memory.RAM [0x01445] = 0x99;
      Memory.RAM [0x01446] = 0x9;
  }

 }
/* スーパーリアル麻雀４　end */

/* スーパーリアル麻雀５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾘｱﾙﾏｰｼﾞｬﾝP5",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*My Point 999900");
      Memory.RAM [0x005c5] = 0xf;
      Memory.RAM [0x005c6] = 0x27;
  }

 }
/* スーパーリアル麻雀５　end */

/* おでかけレスターれれれのれ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ODEKAKE LESTER",14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 3");
		CheatNumRock=1;
      Memory.RAM [0x00859] = 0x3;
  }

 }
/* おでかけレスターれれれのれ end */

/* Ｓ．Ｔ．Ｇ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STRIKE GUNNER",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 9");
		CheatNumRock=1;
      Memory.RAM [0x0023a] = 0x9;
  }

 }
/* Ｓ．Ｔ．Ｇ end */

/* バイオメタル start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BIO METAL",9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 9");
		CheatNumRock=1;
      Memory.RAM [0x0029d] = 0x9;
  }

 }
/* バイオメタル　end */

/* ドラゴンボールＺ 超サイヤ人伝説 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX DRAGONBALLZ1",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Hp Full & Ki Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player Life Full");
		CheatNumRock=1;
      Memory.RAM [0x01671] = 0x80;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Enemy Life Zero");
		CheatNumRock=1;
      Memory.RAM [0x01651] = 0;
  }

 }
/* スペースバズーカ　end */

/* ヨッシーのロードハンティング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾖｯｼｰﾉﾛｰﾄﾞﾊﾝﾃｨﾝｸﾞ",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player Life Full & Shot Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Point 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00f34] = 0x50;
  }
 }
/* キッドクラウンのクレイジーチェイス　end */

/* Ｐ－ＭＡＮ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Pｰﾏﾝ",4) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full & Half Transparency & Player 9");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x08cdd] = 0xb4;
  }

 }
/* Ｇ２　ジェノサイド　end */

/* なつきクライシスバトル　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "NATSUKI CRISIS BATTLE",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0095f] = 0;
      Memory.RAM [0x00960] = 0x1;
      Memory.RAM [0x00961] = 0;
      Memory.RAM [0x00962] = 0x2;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00800] = 0x8f;
      Memory.RAM [0x01049] = 0x8f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00801] = 0;
      Memory.RAM [0x010c9] = 0;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full & Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00800] = 0x8f;
      Memory.RAM [0x01049] = 0x8f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00801] = 0;
      Memory.RAM [0x010c9] = 0;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full & Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x01b71] = 0x70;
      Memory.RAM [0x01b80] = 0x2c;
      Memory.RAM [0x01b81] = 0x01;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x01b75] = 0;
  }

 }
/* 新機動戦記ガンダムＷ ＥＮＤＬＥＳＳ ＤＵＥＬ　end */

/* 機動武闘伝Ｇガンダム start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFC GGUNDAM",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x007d4] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00a00] = 0x00;
  }

 }
/* 機動武闘伝Ｇガンダム end */

/* ゲゲゲの鬼太郎 復活！天魔大王 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX GEGEGENOKITARO 1",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0004e] = 0x64;
  }
 }
/* ゲゲゲの鬼太郎 復活！天魔大王 end */

/* 機動戦士Ｖガンダム start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX VｰGUNDAM",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00522] = 0x60;
  }
 }
/* 機動戦士Ｖガンダム end */

/* ろくでなしＢＬＵＥＳ 対決！東京四天王 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROKUDENASI BLUES",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0071c] = 0xff;
  }
 }
/* ろくでなしＢＬＵＥＳ 対決！東京四天王 end */

/* 幕末降臨伝ＯＮＩstart */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "S-ONI2",6) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp 65535");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x19307] = 0xff;
      Memory.RAM [0x1930b] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x14562] = 0x80;
      Memory.RAM [0x14568] = 0x80;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x14a62] = 0x00;
  }

 }
/* 龍虎の拳２　end */

/* ワールドヒーローズ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WORLD HEROES 2",14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00574] = 0x96;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00576] = 0x00;
  }

 }
/* ワールドヒーローズ２　end */

/* 美少女戦士セーラームーン start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFC ﾋﾞｼｮｳｼﾞｮｾﾝｼ ｾ_ﾗ_ﾑ",21) == 0)
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00740] = 0x50;
  }

 }
/* 美少女戦士セーラームーン end */

/* 美少女戦士セーラームーンＲ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFC SAILORMOON R",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00740] = 0x50;
  }

 }
/* 美少女戦士セーラームーンＲ end */

/* 超兄貴 爆烈乱闘篇 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｱﾆｷ･ﾊﾞｸﾚﾂ",9) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x066f5] = 0x70;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x066f7] = 0x00;
  }

 }
/* 超兄貴 爆烈乱闘篇 end */

/* チョップリフター３ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Choplifter III",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00d1c] = 0x80;
  }

 }
/* チョップリフター３ end */

/* スーパーファミリーゲレンデ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾌｧﾐﾘｰ ｹﾞﾚﾝﾃﾞ",18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Goal");
		CheatNumRock=1;
      Memory.RAM [0x00439] = 0x7F;
  }

 }
/* スーパーファミリーゲレンデ　end */

/* ワールドヒーローズ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WORLD HEROES   ",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0107b] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x0117b] = 0x00;
  }

 }
/* ワールドヒーローズ　end */

/* 少年忍者サスケ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SHONEN NINJA SASUKE",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full & Player 9");
		CheatNumRock=1;
      Memory.RAM [0x0014f] = 0x1c;
      Memory.RAM [0x00cbe] = 0x09;
  }

 }
/* 激突弾丸自動車決戦 バトルモービル　end */

/* 魔神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "M A J I N T E N S E I",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Leader Exp 65534");
      Memory.RAM [0x00a18] = 0xfe;
      Memory.RAM [0x00a19] = 0xff;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Money & Mag Max (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp 100 (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x00684] = 0x64;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Money & Mag Max (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01770] = 0x00;
      Memory.RAM [0x01771] = 0x05;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0109d] = 0x03;
  }

 }
/* 妖怪バスター ルカの大冒険　end */

/* 神聖紀オデッセリア２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ODYSSELYA2",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");

    for (int i = 0; i < 0x5; i++)
    {
int cx;
cx=i*0xe0;
      Memory.RAM [0x0087d+cx] = 0x3f;
      Memory.RAM [0x0087e +cx] = 0x42;
      Memory.RAM [0x0087f+cx] = 0x0f;
   }

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00e64] = 0x7f;
      Memory.RAM [0x00e65] = 0x96;
      Memory.RAM [0x00e66] = 0x98;
  }


 }
/* 神聖紀オデッセリア２　end */

/* 神聖紀オデッセリア start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ODYSSELYA   ",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp");
		CheatNumRock=1;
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

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x01225] = 0xff;
      Memory.RAM [0x01226] = 0xe0;
      Memory.RAM [0x01227] = 0xf5;
      Memory.RAM [0x01228] = 0x05;
  }

 }
/* 神聖紀オデッセリア end */

/* 花の慶次 雲の彼方に　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾊﾅ ﾉ ｹｲｼﾞ ｸﾓ ﾉ ｶﾅﾀﾆ", 19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0104c] = 0xd0;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x0124c] = 0;
  }
 }
/* 花の慶次 雲の彼方に　end */

/* バトルタイクーン ＦＬＡＳＨ ＨＩＤＥＲＳ ＳＦＸ 　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BATTLE TYCOON", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x002ab] = 0x64;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x003ab] = 0;
  }
 }
/* バトルタイクーン ＦＬＡＳＨ ＨＩＤＥＲＳ ＳＦＸ 　end */

/* スーパーアレスタ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ALESTE",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0008a] = 0x5;
  }
 }
/* ＧＳ美神 除霊師はナイスバディ　end */

/* キャラバンシューティングコレクション　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Shooting Collection",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Star Soldier)");
		CheatNumRock=1;
      Memory.RAM [0x00086] = 0xc;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full (Hector 87)");
		CheatNumRock=1;
      Memory.RAM [0x000e5] = 0x10;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Starforce)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0041d] = 0x1f;
  }
 }
/* ＳＤザ・グレイトバトル　end */

/* ラストファイターツイン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LAST FIGHTER TWIN", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00454] = 0x60;
  }
 }
/* ラストファイターツイン　end */

/* ザ・グレイトバトル３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 3", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00464] = 0x48;
  }
 }
/* ザ・グレイトバトル３　end */

/* ザ・グレイトバトル４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 4", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0046c] = 0x20;
  }
 }
/* ザ・グレイトバトル４　end */

/* ザ・グレイトバトル５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE GREATBATTLE 5", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0044e] = 0x14;
  }
 }
/* ザ・グレイトバトル５　end */

/* ザ・グレイトバトル外伝２ 祭りだワッショイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｻﾞ･ｸﾞﾚｲﾄﾊﾞﾄﾙ ｶﾞｲﾃﾞﾝ 2", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00434] = 0x14;
  }
 }
/* ザ・グレイトバトル外伝２ 祭りだワッショイ　end */

/* ＭＩＧＨＴＹ　ＭＯＲＰＨＩＮ　ＰＯＷＥＲ　ＲＡＮＧＥＲＳ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POWER RANGERS 1", 15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x004c0] = 0x70;
  }

 }
/* ＭＩＧＨＴＹ　ＭＯＲＰＨＩＮ　ＰＯＷＥＲ　ＲＡＮＧＥＲＳ　end */

/* 北斗の拳６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HOKUTO NO KEN 6", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x002ca] = 0x70;
  }
 }
/* 北斗の拳６　end */

/* 北斗の拳７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HOKUTO NO KEN 7", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00129] = 0x22;
  }
 }
/* 北斗の拳７　end */

/* スキーパラダイスＷＩＴＨスノーボード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SKI PARADISE", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time Max");
		CheatNumRock=1;
      Memory.RAM [0x0006f] = 0x63;
  }
 }
/* スキーパラダイスＷＩＴＨスノーボード　end */

/* ＵＦＯ仮面 ヤキソバン ケトラーの黒い陰謀　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "UFO KAMEN YAKISOBAN", 19) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00175] = 0x28;
  }

 }
/* ＵＦＯ仮面 ヤキソバン ケトラーの黒い陰謀　end */

/* 鉄腕アトム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Tetsuwan Atom", 13) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0074e] = 0xa;
  }

 }
/* 鉄腕アトム　end */

/* マジカル ポップン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾏｼﾞｶﾙﾎﾟｯﾌﾟﾝ", 11) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0051a] = 0x6;
  }

 }
/* マジカル ポップン　end */

/* スーパータリカン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰ ﾀﾘｶﾝ", 10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x004fd] = 0xc;
  }

 }
/* スーパータリカン　end */

/* ＳＵＰＥＲ Ｅ．Ｄ．Ｆ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER E.D.F.", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00181] = 0x3;
  }

 }
/* ＳＵＰＥＲ Ｅ．Ｄ．Ｆ　end */

/* デッド・ダンス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEAD DANCE", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00f4e] = 0x58;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00fa7] = 0;
  }

 }
/* デッド・ダンス　end */

/* アルカノイド Ｄｏｈ Ｉｔ Ａｇａｉｎ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ARKANOID DOH IT AGAIN",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00316] = 0x1;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Stage Clear");
		CheatNumRock=1;
      Memory.RAM [0x00311] = 0xff;
  }

 }
/* アルカノイド Ｄｏｈ Ｉｔ Ａｇａｉｎ　end */

/* 弁慶外伝 沙の章　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BENKEI -SUNA-",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max & Sen Max (Battle End)");
      Memory.RAM [0x01844] = 0x7f;
      Memory.RAM [0x01845] = 0x96;
      Memory.RAM [0x01846] = 0x98;
      Memory.RAM [0x01848] = 0x7f;
      Memory.RAM [0x01849] = 0x96;
      Memory.RAM [0x0184a] = 0x98;
  }

 }
/* 弁慶外伝 沙の章　end */

/* 魔獣王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAJYUUOU", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0009f] = Memory.RAM [0x000a0];
  }
 }
/* 魔獣王　end */

/* バトルブレイズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE BLAZE", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x006d8] = 0xc0;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00700] = 0x00;
  }

 }
/* バトルブレイズ　end */

/* パワーアスリート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Power ATHLETE", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x008eb] = 0x40;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x008ec] = 0x00;
  }

 }
/* パワーアスリート　end */

/* あしたのジョー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ASHITANO JOE", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0042c] = 0x20;
      Memory.RAM [0x0042d] = 0x01;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00123] = 0xe0;
      Memory.RAM [0x00124] = 0x6;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00660] = 0x10;
  }

 }
/* 紫炎 ザ・ブレイドチェイサー　end */

/* キング・オブ・モンスターズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KING OF THE MONSTERS ", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00a50] = 0xf0;
  }

 }
/* キング・オブ・モンスターズ　end */

/* キング・オブ・モンスターズ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF THE MONSTERS2", 21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x01a3a] = 0x18;
  }

 }
/* キング・オブ・モンスターズ２　end */

/* ＳＵＰＥＲ Ｖ．Ｇ ヴァリアブル・ジオ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Super V.G.", 10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x01d36] = 0xa8;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x01e3c] = 0x00;
  }

 }
/* ＳＵＰＥＲ Ｖ．Ｇ ヴァリアブル・ジオ　end */

/* サンダースピリッツ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THUNDER SPIRITS", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00418] = 0xb;
  }
 }
/* サンダースピリッツ　end */

/* サイバリオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SYVALION", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01cc2] = 0x8;
  }
 }
/* サイバリオン　end */

/* バトルマスター 究極の戦士たち　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE MASTER", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00a2d] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00a2e] = 0x00;
  }

 }
/* バトルマスター 究極の戦士たち　end */

/* 大仁田厚 ＦＭＷ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FMW       ", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00923] = 0x82;
  }
 }
/* 大仁田厚 ＦＭＷ　end */

/* 魔法騎士レイアース　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RAYEARTH",8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Many Gold (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 9");
		CheatNumRock=1;
      Memory.RAM [0x00e4c] = 0x09;
  }
 }
/* ＣＡＣＯＭＡ　ＫＮＩＧＨＴ　カコマナイト　end */

/* クレヨンしんちゃん 嵐を呼ぶ園児　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｸﾚﾖﾝｼﾝﾁｬﾝ ", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00461] = 0x03;
  }
 }
/* クレヨンしんちゃん 嵐を呼ぶ園児　end */

/* クレヨンしんちゃん２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｸﾚﾖﾝｼﾝﾁｬﾝ2", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0046c] = 0x06;
  }
 }
/* クレヨンしんちゃん２　end */

/* 仮面ライダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ｶﾒﾝﾗｲﾀﾞｰ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00c6a] = 0x40;
  }
 }
/* 仮面ライダー　end */

/* マジンガーＺ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFC ﾏｼﾞﾝｶﾞｰZ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0072e] = 0x7f;
      Memory.RAM [0x0072f] = 0x02;
  }
 }
/* マジンガーＺ　end */

/* 甲竜伝説ヴィルガスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｳﾞｨﾙｶﾞｽﾄ 1",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x0070a] = 0x3f;
      Memory.RAM [0x0070b] = 0x42;
      Memory.RAM [0x0070c] = 0x0f;
      Memory.RAM [0x0074a] = 0x3f;
      Memory.RAM [0x0074b] = 0x42;
      Memory.RAM [0x0074c] = 0x0f;
      Memory.RAM [0x0078a] = 0x3f;
      Memory.RAM [0x0078b] = 0x42;
      Memory.RAM [0x0078c] = 0x0f;
      Memory.RAM [0x007ca] = 0x3f;
      Memory.RAM [0x007cb] = 0x42;
      Memory.RAM [0x007cc] = 0x0f;
      Memory.RAM [0x0080a] = 0x3f;
      Memory.RAM [0x0080b] = 0x42;
      Memory.RAM [0x0080c] = 0x0f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00940] = 0x3f;
      Memory.RAM [0x00941] = 0x42;
      Memory.RAM [0x00942] = 0x0f;
  }

 }
/* 甲竜伝説ヴィルガスト　end */

/* ピクロスＮＰ６　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.6",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
      Memory.RAM [0x07583] = 0x1d;
      Memory.RAM [0x07585] = 0x3b;
  }

 }
/* ピクロスＮＰ６　end */

/* トラバース　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TRAVERSE",8) == 0) 
 {


		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x0edc5] = 0xff;
      Memory.RAM [0x0edc6] = 0xff;
      Memory.RAM [0x0edc7] = 0xff;
  }

 }
/* トラバース　end */

/* Ｆ－ＺＥＲＯ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "F-ZERO  ", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Fuel Full & Turbo Max");
		CheatNumRock=1;
      Memory.RAM [0x000c9] = 0x0;
      Memory.RAM [0x000ca] = 0x8;
      Memory.RAM [0x00cf3] = 0x3;
  }
 }
/* Ｆ－ＺＥＲＯ　end */

/* レナス１　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LENNUS  ",8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x015fb] = 0x3f;
      Memory.RAM [0x015fc] = 0x42;
      Memory.RAM [0x015fd] = 0x0f;

      Memory.RAM [0x01621] = 0x3f;
      Memory.RAM [0x01622] = 0x42;
      Memory.RAM [0x01623] = 0x0f;

      Memory.RAM [0x01647] = 0x3f;
      Memory.RAM [0x01648] = 0x42;
      Memory.RAM [0x01649] = 0x0f;

      Memory.RAM [0x0166d] = 0x3f;
      Memory.RAM [0x0166e] = 0x42;
      Memory.RAM [0x0166f] = 0x0f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x017c1] = 0x3f;
      Memory.RAM [0x017c2] = 0x42;
      Memory.RAM [0x017c3] = 0x0f;
  }
 }
/* レナス１　end */

/* レナス２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Lennus 2",8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x02043] = 0;
      Memory.RAM [0x02044] = 0;
      Memory.RAM [0x02045] = 0;
      Memory.RAM [0x02046] = 0x80;

     for (int i = 0x0; i < 0x5; i++)
    {
int cx;
cx=i*0x1d;
      Memory.RAM [0x02065+cx] = 0;
      Memory.RAM [0x02066+cx] = 0;
      Memory.RAM [0x02067+cx] = 0;
      Memory.RAM [0x02068+cx] = 0x80;
    }
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x023e2] = 0x3f;
      Memory.RAM [0x023e3] = 0x42;
      Memory.RAM [0x023e4] = 0x0f;
  }
 }
/* レナス２　end */

/* 豪槍神雷伝説 武者「ＭＵＳＹＡ」　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MUSYA   ", 8) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0101a] = 0x10;
  }

 }
/* 豪槍神雷伝説 武者「ＭＵＳＹＡ」　end */

/* エルファリア２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ELFARIA2", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00bf9] = 0x64;
  }

 }
/* クロックタワー　end */

/* イース５　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Ys5   ",6) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x00469] = 0x3f;
      Memory.RAM [0x0046a] = 0x42;
      Memory.RAM [0x0046b] = 0x0f;

      Memory.RAM [0x0046d] = 0x3f;
      Memory.RAM [0x0046e] = 0x42;
      Memory.RAM [0x0046f] = 0x0f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x0047c] = 0x7f;
      Memory.RAM [0x0047d] = 0x96;
      Memory.RAM [0x0047e] = 0x98;
  }
 }
/* イース５　end */

/* イース５ エキスパート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Ys5EXPERT",9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x00469] = 0x3f;
      Memory.RAM [0x0046a] = 0x42;
      Memory.RAM [0x0046b] = 0x0f;

      Memory.RAM [0x0046d] = 0x3f;
      Memory.RAM [0x0046e] = 0x42;
      Memory.RAM [0x0046f] = 0x0f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x0047c] = 0x7f;
      Memory.RAM [0x0047d] = 0x96;
      Memory.RAM [0x0047e] = 0x98;
  }
 }
/* イース５エキスパート　end */

/* 機動装甲ダイオン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DION    ", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 5 & Bomb 3");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 9");
		CheatNumRock=1;
      Memory.RAM [0x00395] = 0x9;
  }

 }
/* スペースインベーダー　end */

/* ピクロスＮＰ７　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.7",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp & Gold Max (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x004ae] = 0xff;
      Memory.RAM [0x004af] = 0xff;
      Memory.RAM [0x004b7] = 0xff;
      Memory.RAM [0x004b8] = 0xff;
  }

 }
/* ファーランドストーリー２　end */

/* バトルロボット烈伝　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾊﾞﾄﾙﾛﾎﾞｯﾄ ﾚﾂﾃﾞﾝ",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Apple & Energy Point Max");
      Memory.RAM [0x01391] = Memory.RAM [0x01390];

      Memory.RAM [0x01392] = 0x0f;
      Memory.RAM [0x01393] = 0x27;
  }
 }
/* バトルロボット烈伝　end */

/* デュアルオーブ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DUAL ORB     ",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp & Gold Max (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Many Gold (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00a10] = 0x50;
  }

 }
/* デスブレイド　end */

/* マグナブラバン 遍歴の勇者　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAGNA BRABAN",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full & Half Transparency");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00006] = 0x20;
  }

 }
/* ニトロパンクス マイトヘッズ　end */

/* がんばれ大工の源さん　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HAMMERIN' HARRY (JPN)", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0ecd5] = 0x50;
  }

 }
/* がんばれ大工の源さん　end */

/* プロック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PLOK    ", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Stage Clear Code Off)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01777] = 0x20;
  }

 }
/* ダライアス・ツイン　end */

/* ブレイゾン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BLAZEON   ", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01200] = 0x10;
  }

 }
/* ブレイゾン　end */

/* 機甲警察メタルジャック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METAL JACK  ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00060] = 0x4f;
  }

 }
/* 機甲警察メタルジャック　end */

/* 美食戦隊 薔薇野郎　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BARAYAROU   ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x002b4] = 0x80;
  }

 }
/* 美食戦隊 薔薇野郎　end */

/* レンダリング・レンジャーＲ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RENDERING RANGER R2", 19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x006bc] = 0x05;
  }

 }
/* レンダリング・レンジャーＲ２　end */

/* 迦楼羅王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｶﾙﾗｵｳ     ", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Half Transparency");
		CheatNumRock=1;
      Memory.RAM [0x00065] = 0x9d;
  }

 }
/* 迦楼羅王　end */

/* ジェリーボーイ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JERRY BOY   ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Half Transparency");
		CheatNumRock=1;
      Memory.RAM [0x00440] = 0x20;
  }

 }
/* ジェリーボーイ　end */

/* 飛龍の拳Ｓ ＧＯＬＤＥＮ ＦＩＧＨＴＥＲ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOLDEN FIGHTER", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x010d1] = 0x60;
  }

 }
/* ＳＤ飛龍の拳 end */

/* ゴーストチェイサー電精　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GHOST CHASER DENSEI", 19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x041a5] = 0x38;
  }
 }
/* ゴーストチェイサー電精　end */

/* ピクロスＮＰ８　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "PICROSS NP VOL.8",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold 65535 (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x002a6] = 0xff;
      Memory.RAM [0x002a7] = 0xff;
      Memory.RAM [0x02a90] = 0xff;
      Memory.RAM [0x02a91] = 0xff;
  }
 }
/* 魔陀羅２　end */

/* ダークロウ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ASCII DARK LAW",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00987] = 0x3f;
      Memory.RAM [0x00988] = 0x42;
      Memory.RAM [0x00989] = 0x0f;
  }

 }
/* ダークロウ　end */

/* ソリッドランナー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｿﾘｯﾄﾞﾗﾝﾅｰ",9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x01ad6] = 0x3f;
      Memory.RAM [0x01ad7] = 0x42;
      Memory.RAM [0x01ad8] = 0x0f;
  }
 }
/* ソリッドランナー　end */

/* ＳＵＰＥＲ ＰＡＮＧ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER PANG",10) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Bubble Stop");
		CheatNumRock=1;
      Memory.RAM [0x000c9] = 0x01;
  }

 }
/* ＳＵＰＥＲ ＰＡＮＧ　end */

/* 押忍！！ 空手部　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OSSU!! KARATEBU",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00a15] = 0xa0;
  }
 }
/* 押忍！！ 空手部　end */

/* サンサーラナーガ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Sansa 2   ",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Exp 65535");
		CheatNumRock=1;
      Memory.RAM [0x01562] = 0xff;
      Memory.RAM [0x01563] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00aa0] = 0x9f;
      Memory.RAM [0x00aa1] = 0x86;
      Memory.RAM [0x00aa2] = 0x01;
  }

 }
/* サンサーラナーガ２　end */

/* インディ・ジョーンズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INDIANA JONES GREAT", 19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Half Transparency & Life Full");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Half Transparency");
		CheatNumRock=1;
      Memory.RAM [0x006f9] = 0x0a;
  }
 }
/* タイムコップ　end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　一年戦争記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-A", 14) == 0))
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0141e] = 0x7f;
      Memory.RAM [0x0141f] = 0x96;
      Memory.RAM [0x01420] = 0x98;
  }

 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　一年戦争記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　グリプス戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-B", 14) == 0))
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0141e] = 0x7f;
      Memory.RAM [0x0141f] = 0x96;
      Memory.RAM [0x01420] = 0x98;
  }

 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　グリプス戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　アクシズ戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-C", 14) == 0))
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0141e] = 0x7f;
      Memory.RAM [0x0141f] = 0x96;
      Memory.RAM [0x01420] = 0x98;
  }

 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　アクシズ戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　バビロニア建国戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-D", 14) == 0))
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0141e] = 0x7f;
      Memory.RAM [0x0141f] = 0x96;
      Memory.RAM [0x01420] = 0x98;
  }

 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　バビロニア建国戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　ザンスカール戦記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-E", 14) == 0))
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x01422] = 0x7f;
      Memory.RAM [0x01423] = 0x96;
      Memory.RAM [0x01424] = 0x98;
  }

 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　ザンスカール戦記end */

/* スーファミターボ専用　ＳＤガンダムジェネレーション　コロニー格闘記start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "SD ｶﾞﾝﾀﾞﾑ GN-F", 14) == 0))
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x01422] = 0x7f;
      Memory.RAM [0x01423] = 0x96;
      Memory.RAM [0x01424] = 0x98;
  }

 }
/* スーファミターボ専用　ＳＤガンダムジェネレーション　コロニー格闘記end */

/* ラスベガスドリーム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LAS VEGAS DREAM",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max ($9999998)");
     Memory.RAM [0x01145] = 0x7e;
     Memory.RAM [0x01146] = 0x96;
     Memory.RAM [0x01147] = 0x98;
  }

 }
/* ラスベガスドリーム　end */

/* サイボーグ００９　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBORG 009",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] HP & SP Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0145c] = 0x5d;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] COM Life 0");
		CheatNumRock=1;
      Memory.RAM [0x0148c] = 0;
  }

 }
/* スーパービックリマン　end */

/* すーぱーぷよぷよ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER PUYOPUYO  ",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x00753] = 0x10;
  }
 }
/* すーぱーぷよぷよ　end */

/* すーぱーぷよぷよ通　＆　すーぱーぷよぷよ通リミックス　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾌﾟﾖﾌﾟﾖﾂｳ",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x00793] = 0x10;
  }
 }
/* すーぱーぷよぷよ通　＆　すーぱーぷよぷよ通リミックス　end */

/* ファーストサムライ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FIRST SAMURAI", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0006e] = 0x3f;
  }

 }
/* ファーストサムライ　end */

/* キン肉マン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SFX ｷﾝﾆｸﾏﾝ 1", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x004f3] = 0x8;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] COM Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00553] = 0;
  }

 }
/* キン肉マン　end */

/* スーパーバレー２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｽｰﾊﾟｰﾊﾞﾚｰ2", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Point 14-0");
//      Memory.RAM [0x01201] = 0x2;
//      Memory.RAM [0x01202] = 0;
      Memory.RAM [0x01203] = 0xe;
      Memory.RAM [0x01204] = 0;
  }

 }
/* スーパーバレー２　end */

/* ハイパーゾーン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HYPER ZONE", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Power Full");
		CheatNumRock=1;
      Memory.RAM [0x018f0] = 0xff;
  }

 }
/* ハイパーゾーン　end */

/* ドラゴンナイト４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DRAGON KNIGHT 4", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Item Full");
		CheatNumRock=1;
      Memory.RAM [0x007af] = 0xff;
      Memory.RAM [0x007b0] = 0xff;
      Memory.RAM [0x007b1] = 0xff;
  }

 }
/* ドラゴンナイト４　end */

/* サイバーナイト２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CYBER KNIGHT 2", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max & LP Max");
      Memory.RAM [0x00638] = Memory.RAM [0x00639] = 0xff;
      Memory.RAM [0x0064c] = Memory.RAM [0x0064d] = 0xff;
      Memory.RAM [0x00660] = Memory.RAM [0x00661] = 0xff;
      Memory.RAM [0x00674] = Memory.RAM [0x00675] = 0xff;
      Memory.RAM [0x00688] = Memory.RAM [0x00689] = 0xff;
      Memory.RAM [0x0069c] = Memory.RAM [0x0069d] = 0xff;

      Memory.RAM [0x0062e] = Memory.RAM [0x00642] = Memory.RAM [0x00656] = 0x63;
      Memory.RAM [0x0066a] = Memory.RAM [0x0067e] = Memory.RAM [0x00692] = 0x63;
      Memory.RAM [0x0062f] = Memory.RAM [0x00643] = Memory.RAM [0x00657] = 0x63;
      Memory.RAM [0x0066b] = Memory.RAM [0x0067f] = Memory.RAM [0x00693] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] LP & EP Max (This Code Battle Only)");
		CheatNumRock=1;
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
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
    for (int i = 0; i < 0x6; i++)
    {
int cx;
cx=i*0x400;
      Memory.RAM [0x0200e +cx] = Memory.RAM [0x0200f+cx] = 0xff;
    }
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Master Player Nouryoku Point (Start Only)");
		CheatNumRock=1;
       Memory.RAM [0x00208] = 0x2;
  }

 }
/* サイバーナイト　end */

/* すーぱー忍者くん　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER NINJA KUN", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Half Transparency");
		CheatNumRock=1;
       Memory.RAM [0x0007a] = 0x80;
  }
 }
/* すーぱー忍者くん　end */

/* エキゾーストヒート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "EXHAUST HEAT  ", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
       Memory.RAM [0x01362] = Memory.RAM [0x01363] = 0xff;
  }

 }
/* エキゾーストヒート　end */

/* スーパーマリオカート　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SUPER MARIO KART", 16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Item Box Thunder");
      Memory.RAM [0x00d71] = 0xa0;
      Memory.RAM [0x00d7c] = 0x8;
  }
 }
/* スーパーマリオカート　end */

/* 真・女神転生　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY  ", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Mag & Gold (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x08084] = Memory.RAM [0x08085] = 0xff;
      Memory.RAM [0x08086] = Memory.RAM [0x08087] = 0xff;
  }
 }
/* 大貝獣物語２　end */

/* エアーマネージメント　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｴｱｰﾏﾈｼﾞﾒﾝﾄ･ｵｵｿﾞﾗﾆｶｹﾙ", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x06cde] = Memory.RAM [0x06cdf] = Memory.RAM [0x06ce0] = 0xff;
  }
 }
/* エアーマネージメント　end */

/* エアーマネージメント２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｴｱｰﾏﾈｼﾒﾝﾄ2･ｴｳｸｳｵｳｦﾒｻｾ", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x02547] = Memory.RAM [0x02548] = Memory.RAM [0x02549] = 0xff;
  }

 }
/* エアーマネージメント２　end */

/* 南国少年パプワくん start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "NANGOKUSYONEN PAPUWA", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00120] = 0xff;

  }
 }
/* 南国少年パプワくん end */

/* ハーメルンのバイオリン弾き start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HARMELUNNOBAIOLINHIKI", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00870] = 0x10;
  }
 }
/* ハーメルンのバイオリン弾き end */

/* ツヨシしっかりしなさい 対戦ぱずるだま　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "tsuyoshi pazurudama",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x01d50] = 0x08;
  }

 }
/* ツヨシしっかりしなさい 対戦ぱずるだま　end */

/* コラムス　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "COLUMNS  ",9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x010e0] = 0x00;
  }

 }
/* マジカルドロップ２　/ マジカルドロップ２　文化放送版　end */

/* ロックマンＸ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X2",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x00a08] = 0x8;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
     Memory.RAM [0x009ff] = 0x10;
  }

 }
/* ロックマンＸ２　end */

/* ロックマンＸ３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X3",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x00a08] = 0x8;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
     Memory.RAM [0x009ff] = 0x1c;
  }

 }
/* ロックマンＸ３　end */

/* デザエモン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DEZAEMON", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility & Bomb 5");
		CheatNumRock=1;
      Memory.RAM [0x019d3] = 0x5;
      Memory.RAM [0x019e6] = 0x1;
  }
 }
/* デザエモン　end */

/* 提督の決断２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TEITOKU NO KETSUDAN 2",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Status Up (Japan)");
      Memory.RAM [0x0a1b6] = Memory.RAM [0x0a1b8] = 0x60;
      Memory.RAM [0x0a1b7] = Memory.RAM [0x0a1b9] = 0xea;
      Memory.RAM [0x0a216] = Memory.RAM [0x0a218] = 0x60;
      Memory.RAM [0x0a217] = Memory.RAM [0x0a219] = 0xea;

      Memory.RAM [0x068fa] = Memory.RAM [0x068ff] = Memory.RAM [0x06900] = 0x63;
      Memory.RAM [0x06901] = Memory.RAM [0x06902] = Memory.RAM [0x06903] = 0x63;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Status Up (Usa)");
      Memory.RAM [0x0a1e6] = Memory.RAM [0x0a1e8] = 0x60;
      Memory.RAM [0x0a1e7] = Memory.RAM [0x0a1e9] = 0xea;
      Memory.RAM [0x0a235] = Memory.RAM [0x0a237] = 0x60;
      Memory.RAM [0x0a236] = Memory.RAM [0x0a238] = 0xea;

      Memory.RAM [0x06936] = Memory.RAM [0x0693b] = Memory.RAM [0x0693c] = 0x63;
      Memory.RAM [0x0693d] = Memory.RAM [0x0693e] = Memory.RAM [0x0693f] = 0x63;
  }
 }
/* 提督の決断２　end */

/* スーパーＨＱ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER H.Q.  ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time 90 & Turbo 3 & Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 3 & Bomb 3 & Wepon Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Punch Point 6 & Com Punch Point 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Money Max");
		CheatNumRock=1;
      Memory.RAM [0x013bd] = 0xff;

  }

 }
/* ロックンロールレーシング end */

/* Ｒ．Ｐ．Ｍ Ｒａｃｉｎｇ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RPM RACING  ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Money Max");
		CheatNumRock=1;
      Memory.RAM [0x00a26] = 0x99;
  }

 }
/* Ｒ．Ｐ．Ｍ Ｒａｃｉｎｇ end */

/* スーパーファイヤープロレスリングＸ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FIRE PROWRESTLING X", 19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Edit Point Free");
		CheatNumRock=1;
      Memory.RAM [0x016bc] = 0x00;
  }

 }
/* スーパーファイヤープロレスリングＸ end */

/* スーパーファイヤープロレスリングＸプレミアム start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SFPX PREMIUM version", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Edit Point Free");
		CheatNumRock=1;
      Memory.RAM [0x016be] = 0x00;
  }

 }
/* スーパーファイヤープロレスリングＸプレミアム end */

/* フライングヒーロー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FLYING HERO BUGYURU",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility & Bomb 05");
		CheatNumRock=1;
      Memory.RAM [0x0103f] = 0xb4;
      Memory.RAM [0x0005a] = 0x05;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Bomb 05");
		CheatNumRock=1;
       Memory.RAM [0x0005a] = 0x05;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x0103f] = 0xb4;
  }

 }
/* フライングヒーロー　end */

/* 真・女神転生２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DIGITAL DEVIL STORY 2", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Mag & Gold (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Mag & Gold (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
		CheatNumRock=1;
      Memory.RAM [0x005e9] = Memory.RAM [0x005ed] = Memory.RAM [0x005f1] = 0x68;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x005eb] = Memory.RAM [0x005ef] = Memory.RAM [0x005f3] = 0;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full & Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
		CheatNumRock=1;
      Memory.RAM [0x00390] = Memory.RAM [0x00520] = 0x7f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00391] = Memory.RAM [0x00521] = 0;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full & Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] State Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x00472] = 0x02;
  }
 }
/* レッキングクルー９８　end */

/* テトリス バトル外伝 武闘外伝　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TETRIS BATTLE GAIDEN", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x00482] = 0xf0;
  }
 }
/* テトリス バトル外伝 武闘外伝　end */

/* どっすん！ 岩石バトル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾄﾞｯｽﾝ ｶﾞﾝｾｷ ﾊﾞﾄﾙ", 16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x03877] = 0;
  }
 }
/* どっすん！ 岩石バトル　end */

/* レッスルマニア・ジ・アーケードゲーム　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WRESTLEMANIA  ", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x0b8ba] = Memory.RAM [0x0b8c4] = Memory.RAM [0x0b8bc] = Memory.RAM [0x0b8c6] = 0;

  }
 }
/* レッスルマニア・ジ・アーケードゲーム　end */

/* Ｔ２ ザ・アーケードゲーム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T2 ARCADE  ", 11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max & Gun Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Com Life 0");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 3 & Star Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 3 & Star Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x006b0] = 0x0d;
  }
 }
/* Ｍｒ．ＤＯ！　end */

/* サイコドリーム　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Psycho dream", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility & Flash Attack & Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x01600] = Memory.RAM [0x01601] = Memory.RAM [0x01604] = Memory.RAM [0x01605] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Level Up Point Lock");
		CheatNumRock=1;
      Memory.RAM [0x0072a] = 0x2;
  }

 }
/* ラストバイブル３　end */

/* スーパー競輪　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ｹｲﾘﾝ", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x00279] = Memory.RAM [0x0027a] = Memory.RAM [0x0027b] = 0x99;
      Memory.RAM [0x0027c] = Memory.RAM [0x0027d] = 0x99;
  }

 }
/* スーパー競輪　end */

/* クラッシュ・ダミー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INCRED. CRASH DUMMIES",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x01338] = 0x19;
  }

 }
/* クラッシュ・ダミー　end */

/* バーチャルバート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VIRTUAL BART",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x00b4c] = 0x27;
  }

 }
/* バーチャルバート　end */

/* スターゲート　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STARGATE",8) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x02d82] = 0x19;
  }

 }
/* スターゲート　end */

/* 戦国伝承　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SENGOKU DENSYO",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01300] = Memory.RAM [0x01302] = 0x14;
  }

 }
/* 戦国伝承　end */

/* サイドポケット　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SIDE POCKET",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Ball 16");
		CheatNumRock=1;
      Memory.RAM [0x01094] = 0x10;
  }

 }
/* サイドポケット　end */

/* 大相撲魂　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OZUMOU SPIRIT",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Tairyoku Max (1P)");
		CheatNumRock=1;
      Memory.RAM [0x00226] = Memory.RAM [0x00227] = Memory.RAM [0x00228] = 0xff;
      Memory.RAM [0x00266] = Memory.RAM [0x00267] = Memory.RAM [0x00268] = 0;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Tairyoku Max (2P)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life 100%");
		CheatNumRock=1;
      Memory.RAM [0x08955] = 0x64;
  }

 }
/* Ｗｏｌｆｅｎｓｔｅｍ３Ｄ　end */

/* くにおくんのドッジボールだよ全員集合　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｸﾆｵｸﾝﾉ ﾄﾞｯｼﾞﾎﾞ-ﾙ",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x0044b] = 0xff;
  }

 }
/* くにおくんのドッジボールだよ全員集合　end */

/* ゼロヨンチャンプＲＲ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｾﾞﾛﾖﾝﾁｬﾝﾌﾟ ﾀﾞﾌﾞﾙｱｰﾙ",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x01785] = 0x99;
      Memory.RAM [0x01786] = 0x99;
      Memory.RAM [0x01787] = 0x99;
  }

 }
/* ゼロヨンチャンプＲＲ　end */

/* ゼロヨンチャンプＲＲ－Ｚ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ｾﾞﾛﾖﾝﾁｬﾝﾌﾟRRZ",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.SRAM [0x00454] = 0x3f;
      Memory.SRAM [0x00455] = 0x42;
      Memory.SRAM [0x00456] = 0x0f;
  }

 }
/* ゼロヨンチャンプＲＲ－Ｚ　end */

/* ウイニングポスト　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Winning Post  ",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x082d8] = 0xff;
      Memory.RAM [0x082d9] = 0xe0;
      Memory.RAM [0x082da] = 0xf5;
      Memory.RAM [0x082db] = 0x05;
  }
 }
/* ウイニングポスト　end */

/* ウイニングポスト２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Winning Post 2",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x085ec] = 0x7f;
      Memory.RAM [0x085ed] = 0x96;
      Memory.RAM [0x085ee] = 0x98;
  }
 }
/* ウイニングポスト２　end */

/* ウィニングポスト2 プログラム９６ start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WinningPost2ﾌﾟﾛｸﾞﾗﾑ96",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x085ef] = 0x7f;
      Memory.RAM [0x085f0] = 0x96;
      Memory.RAM [0x085f1] = 0x98;
  }
 }
/* ウィニングポスト2 プログラム９６ end */

/* クラシックロード start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CLASSIC ROAD  ",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x06010] = 0x7f;
      Memory.RAM [0x06011] = 0x96;
      Memory.RAM [0x06012] = 0x98;
  }

 }
/* クラシックロード end */

/* クラシックロード２ start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CLASSIC ROAD 2",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x025a0] = 0x00;
      Memory.RAM [0x025a1] = 0x12;
      Memory.RAM [0x025a2] = 0x7a;
  }
 }
/* クラシックロード２ end */

/* ジョジョの奇妙な冒険　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER FAMICOM JOJO",18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x00bc0] = 0x7f;
      Memory.RAM [0x00bc1] = 0x96;
      Memory.RAM [0x00bc2] = 0x98;
  }

 }
/* ジョジョの奇妙な冒険　end */

/* エメラルドトラゴン　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "EMERALD DRAGON",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x00e3f] = 0xff;
      Memory.RAM [0x00e40] = 0xff;
      Memory.RAM [0x00e41] = 0xff;
      Memory.RAM [0x00e42] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x012a5] = 0xff;
      Memory.RAM [0x012a6] = 0xff;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Not Battle");
		CheatNumRock=1;
      Memory.RAM [0x016bd] = 0x00;
  }

 }
/* エメラルドドラゴン　end */

/* スターオーシャン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Star Ocean",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x0748b] = Memory.RAM [0x0758b] = Memory.RAM [0x0768b] = Memory.RAM [0x0778b] = 0xff;
      Memory.RAM [0x0748c] = Memory.RAM [0x0758c] = Memory.RAM [0x0768c] = Memory.RAM [0x0778c] = 0xe0;
      Memory.RAM [0x0748d] = Memory.RAM [0x0758d] = Memory.RAM [0x0768d] = Memory.RAM [0x0778d] = 0xf5;
      Memory.RAM [0x0748e] = Memory.RAM [0x0758e] = Memory.RAM [0x0768e] = Memory.RAM [0x0778e] = 0x05;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00273] = 0x7f;
      Memory.RAM [0x00274] = 0x96;
      Memory.RAM [0x00275] = 0x98;
  }

 }
/* スターオーシャン　end */

/* スマッシュＴＶ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SMASH T.V.",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x018a9] = Memory.RAM [0x018aa] = 0x01;
  }

 }
/* スマッシュＴＶ　end */

/* レボリューションＸ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REVOLUTION X",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P & 2P Recode 999 & Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Gun Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Point 99 & Time 0:00");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Point 99 & 2 Out");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Bomb 03");
		CheatNumRock=1;
      Memory.RAM [0x06588] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player Win");
		CheatNumRock=1;
      Memory.RAM [0x03a28] = 0x02;
  }

 }
/* ドラッキーのパズルツアー９４ （イマジニアズームブランド）end */

/* 放課後 ｉｎ Ｂｅｐｐｉｎ 女学院　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "AFTER SCHOOL",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00234] = 0xff;
      Memory.RAM [0x00235] = 0xff;
  }

 }
/* 放課後 ｉｎ Ｂｅｐｐｉｎ 女学院　end */

/* おとぼけ忍者コロシアム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｵﾄﾎﾞｹﾆﾝｼﾞｬｺﾛｼｱﾑ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x0074c] = Memory.RAM [0x0074e] = 0x2b;
  }

 }
/* おとぼけ忍者コロシアム　end */

/* スーパーキックボクシング　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER KICK BOXING",17) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00221] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00222] = 0x00;
  }

 }
/* スーパーキックボクシング　end */

/* スーパーウルトラ ベースボール　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER ULTRA BASEBALL",20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Edit Point Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Edit Point Max");
		CheatNumRock=1;
     for (int i = 0xc80; i < 0xc94; i++)
    {
      Memory.RAM [i] = 0xff;
    }
  }

 }
/* ウルトラベースボール実名版　end */

/* 風のシルフィード　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KAZENOSYLPHID",13) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0f300] = 0xff;
      Memory.RAM [0x0f301] = 0xe0;
      Memory.RAM [0x0f302] = 0xf5;
      Memory.RAM [0x0f303] = 0x05;
  }

 }
/* 風のシルフィード　end */

/* 横綱物語　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "YOKOZUNAMONOGATARI",18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00692] = 0xff;
      Memory.RAM [0x00693] = 0xff;
  }

 }
/* 横綱物語　end */

/* アニマル武乱伝 ブルータル　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BRUTAL    ",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0156c] = 0x60;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x015e4] = 0x00;
  }

 }
/* アニマル武乱伝 ブルータル　end */

/* ストーンプロテクターズ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STONE PROTECTORS",16) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
      Memory.RAM [0x013cc] = 0xa0;
      Memory.RAM [0x013ce] = 0xa0;
  }

 }
/* ストーンプロテクターズ　end */

/* 中野浩一監修 競輪王　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KEIRINOH    ",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00664] = 0x3f;
      Memory.RAM [0x00665] = 0x42;
      Memory.RAM [0x00666] = 0x0f;
  }

 }
/* 中野浩一監修 競輪王　end */

/* プロ野球 熱闘パズルスタジアム　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PUZZLE STADIUM",14) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player Win");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player Win");
		CheatNumRock=1;
      Memory.RAM [0x00702] = 0x00;
  }

 }
/* 炎の闘球児ドッジ弾平　end */

/* サーク　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "XAK 1  ",7) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0050c] = Memory.RAM [0x00528];
      Memory.RAM [0x0050d] = Memory.RAM [0x00529];
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x00526] = 0xff;
      Memory.RAM [0x00527] = 0xff;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00524] = 0xff;
      Memory.RAM [0x00525] = 0xff;
  }

 }
/* サーク　end */

/* 必殺パチンココレクション　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ 1 ﾌｼﾞ",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*CR - 999900");
      Memory.RAM [0x008ab] = 0x99;
      Memory.RAM [0x008ac] = 0x99;
  }

 }
/* 必殺パチンココレクション　end */

/* 必殺パチンココレクション２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ 2 ﾌｼﾞ",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*CR - 99999900");
      Memory.RAM [0x084c2] = 0x3f;
      Memory.RAM [0x084c3] = 0x42;
      Memory.RAM [0x084c4] = 0x0f;
  }

 }
/* 必殺パチンココレクション２　end */

/* 必殺パチンココレクション３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ3ﾀﾞｲｲﾁ",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*CR - 500000000");
      Memory.RAM [0x0867e] = 0x40;
      Memory.RAM [0x0867f] = 0x4b;
      Memory.RAM [0x08680] = 0x4c;
  }

 }
/* 必殺パチンココレクション３　end */

/* 必殺パチンココレクション４　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾋｯｻﾂﾊﾟﾁﾝｺｺﾚｸｼｮﾝ4ｷｮｳﾗｸ",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*CR - 999999900");
      Memory.RAM [0x054a5] = 0x7f;
      Memory.RAM [0x054a6] = 0x96;
      Memory.RAM [0x054a7] = 0x98;
  }

 }
/* 必殺パチンココレクション４　end */

/* ポポイっとへべれけ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾎﾟﾎﾟｲｯﾄ ﾍﾍﾞﾚｹ",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player Win");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time Stop");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player Win");
		CheatNumRock=1;
      Memory.RAM [0x0132c] = 0x03;
  }

 }
/* へべれけのぽぷーん　end */

/* Ｃｕ－Ｏｎ－Ｐａ ＳＦＣ　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Cu-On-Pa SFC",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Stage Clear");
		CheatNumRock=1;
      Memory.RAM [0x00695] = 0x00;
  }
 }
/* Ｃｕ－Ｏｎ－Ｐａ ＳＦＣ　end */

/* ジグザグキャット　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ZIG ZAG CAT",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 5");
		CheatNumRock=1;
      Memory.RAM [0x01936] = 0x05;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0193c] = 0x0f;
      Memory.RAM [0x0193d] = 0x27;
  }

 }
/* ジグザグキャット　end */

/* だるま道場　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾀﾞﾙﾏﾄﾞｳｼﾞｮｳ",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Timer Full");
		CheatNumRock=1;
      Memory.RAM [0x08004] = 0xa8;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Remainder 9 hand");
		CheatNumRock=1;
      Memory.RAM [0x004c2] = 0x09;
  }

 }
/* だるま道場　end */

/* 実況パワープロレスリング９６　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JIKKYOU-PROWRESTLING",20) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Waza Point Max");
		CheatNumRock=1;
      Memory.RAM [0x01228] = Memory.RAM [0x0122a] = Memory.RAM [0x0122c] = 0xe7;
      Memory.RAM [0x01229] = Memory.RAM [0x0122b] = Memory.RAM [0x0122d] = 0x03;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Jump 1996-3 (First Month)");
      Memory.RAM [0x01fe2] = 0x00;
      Memory.RAM [0x01fe3] = 0x03;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Jump 2001-3 (Lats Month)");
      Memory.RAM [0x01fe2] = 0x05;
      Memory.RAM [0x01fe3] = 0x03;
  }

 }
/* 実況パワープロレスリング９６　end */

/* イデアの日　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "IDEA NO HI",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 9");
		CheatNumRock=1;
      Memory.RAM [0x00412] = 0x9;
  }

 }
/* アクロバットミッション　end */

/* ターフヒーロー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TURF HERO",9) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x012c5] = 0x00;
      Memory.RAM [0x012c6] = 0xff;
      Memory.RAM [0x012c7] = 0xff;
  }

 }
/* ターフヒーロー　end */

/* ソードマニアック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SWORD MANIAC",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max & Player 9");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x00246] = 0x00;
      Memory.RAM [0x00248] = 0x63;
  }

 }
/* らんま１／２ 奥義邪暗拳　end */

/* ラブクエスト　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "LOVE QUEST",10) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x00641] = 0x7f;
      Memory.RAM [0x00642] = 0x96;
      Memory.RAM [0x00643] = 0x98;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00644] = 0x3f;
      Memory.RAM [0x00645] = 0x42;
      Memory.RAM [0x00646] = 0x0f;
  }

 }
/* ラブクエスト　end */

/* 武豊Ｇ１メモリー　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ﾀｹﾕﾀｶ G1ﾒﾓﾘｰ",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money 9000000000");
      Memory.RAM [0x0f01c] = 0xa0;
      Memory.RAM [0x0f01d] = 0xbb;
      Memory.RAM [0x0f01e] = 0x0d;
  }

 }
/* 武豊Ｇ１メモリー　end */

/* バトルトード イン バトルマニアック　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BT IN BATTLEMANIACS",19) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Max");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Neina & dino Exp 100");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x002c6] = 0x40;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x003c6] = 0x00;
  }

 }
/* 対決！！ ブラスナンバーズ　end */

/* ＳＡＮＫＹＯ Ｆｅｖｅｒ！ フィーバー！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SANKYO Fever! ﾌｨｰﾊﾞｰ!",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold 999900");
      Memory.RAM [0x000bc] = 0x0f;
      Memory.RAM [0x000bd] = 0x27;
  }

 }
/* ＳＡＮＫＹＯ Ｆｅｖｅｒ！ フィーバー！　end */

/* 京楽・三洋・豊丸　Ｐａｒｌｏｒ！　パーラー！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!  ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold 2000000");
      Memory.RAM [0x000bb] = 0x20;
      Memory.RAM [0x000bc] = 0x4e;
  }

 }
/* 京楽・三洋・豊丸　Ｐａｒｌｏｒ！　パーラー！　end */

/* 京楽・三洋・豊丸・大一・マルホン　Ｐａｒｌｏｒ！　パーラー！２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!2 ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold 2000000");
      Memory.RAM [0x00218] = 0x20;
      Memory.RAM [0x00219] = 0x4e;
  }

 }
/* 京楽・三洋・豊丸・大一・マルホン　Ｐａｒｌｏｒ！　パーラー！２　end */

/* 京楽・三洋・豊丸・奥村・大一・マルホン　Ｐａｒｌｏｒ！パーラー！４ＣＲ　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!IV CR",18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold 2000000");
      Memory.RAM [0x00218] = 0x20;
      Memory.RAM [0x00219] = 0x4e;
  }

 }
/* 京楽・三洋・豊丸・奥村・大一・マルホン　Ｐａｒｌｏｒ！パーラー！４ＣＲ　end */

/* 京楽・三洋・豊丸・奥村・太陽　Ｐａｒｌｏｒ！パーラー！３　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!3 ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold 2000000");
      Memory.RAM [0x00218] = 0x20;
      Memory.RAM [0x00219] = 0x4e;
  }

 }
/* 京楽・三洋・豊丸・奥村・太陽　Ｐａｒｌｏｒ！パーラー！３　end */

/* 京楽・三洋・マルホン　Ｐａｒｌｏｒ！パーラー！５　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Parlor!ﾊﾟ-ﾗ-!5 ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold 2000000");
      Memory.RAM [0x00218] = 0x20;
      Memory.RAM [0x00219] = 0x4e;
  }

 }
/* 京楽・三洋・マルホン　Ｐａｒｌｏｒ！パーラー！５　end */

/* サラブレッドブリーダー　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｻﾗﾌﾞﾚｯﾄﾞ ﾌﾞﾘｰﾀﾞｰ  ",18) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x0106c] = 0x9f;
      Memory.RAM [0x0106d] = 0x86;
      Memory.RAM [0x0106e] = 0x01;
  }

 }
/* サラブレッドブリーダー　end */

/* サラブレッドブリーダー２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ｻﾗﾌﾞﾚｯﾄﾞ ﾌﾞﾘｰﾀﾞｰ2",17) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x01704] = 0x9f;
      Memory.RAM [0x01705] = 0x86;
      Memory.RAM [0x01706] = 0x01;
  }

 }
/* サラブレッドブリーダー２　end */

/* サラブレッドブリーダー３　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THOROUGHBRED BREEDER3",21) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00c08] = 0x7f;
      Memory.RAM [0x00c09] = 0x96;
      Memory.RAM [0x00c0a] = 0x98;
  }

 }
/* サラブレッドブリーダー３　end */

/* シヴィライゼーション 世界七大文明　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "CIVILIZATION",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Many Money");
      Memory.RAM [0x07630] = 0x50;
      Memory.RAM [0x07631] = 0xc3;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Science point 9999");
      Memory.RAM [0x0764f] = 0x0f;
      Memory.RAM [0x07650] = 0x27;
  }

 }
/* シヴィライゼーション 世界七大文明　end */

/* 天外魔境ZERO start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "HU TENGAI MAKYO ZERO ",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold Max (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many Exp & Gold Max (Battle End)");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x002ae] = 0xc8;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] COM Life Zero");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x01a00] = 0x80;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01a40] = 0x0f;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Parts Point Max");
      Memory.RAM [0x01c10] = 0x99;
      Memory.RAM [0x01c11] = 0x09;
  }
 }
/* スーファミターボ専用　激走戦隊カーレンジャー　全開！レーサー戦士end */

/* スーファミターボ専用　美少女戦士セーラームーン　セーラースターズ　ふわふわパニック２start */
    if ((Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADD-ON BASE CASSETE", 19) == 0)
      &&(Memory.LoROM && strncmp ((char *) &Memory.ROM [0x100010], "ｾｰﾗｰｽﾀｰｽﾞﾌﾜﾌﾜ2", 14) == 0))
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Win");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Player 3 (Flyswatter Games)");
		CheatNumRock=1;
      Memory.RAM [0x10018] = 0x03;
  }

 }
/* マリオペイント　end */

/* ハロー! パックマン　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾊﾛｰ!ﾊﾟｯｸﾏﾝ", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Power food 3");
		CheatNumRock=1;
      Memory.RAM [0x00506] = 0x03;
  }

 }
/* ハロー! パックマン　end */

/* スーパー大相撲 熱戦大一番　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ﾈｯｾﾝｵｵｲﾁﾊﾞﾝ", 11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Win");
		CheatNumRock=1;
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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player 29-chains Combo");
		CheatNumRock=1;
      Memory.RAM [0x0895c] = 0x1c; 
  }

 }
/* カービィのきらきらきっず　end */

/* ＺＯＯっと 麻雀！　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ZOO TTO MAHJONG!", 16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Point 999900");
      Memory.RAM [0x19ac4] = 0x0f; 
      Memory.RAM [0x19ac5] = 0x27; 
      Memory.RAM [0x19ac6] = Memory.RAM [0x19ac8] = Memory.RAM [0x19aca] = 0; 
      Memory.RAM [0x19ac7] = Memory.RAM [0x19ac9] = Memory.RAM [0x19acb] = 0; 

  }

 }
/* ＺＯＯっと 麻雀！　end */

/* ミニ四駆レッツ＆ゴー！！ ＰＯＷＥＲ ＷＧＰ２　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MINI4KU LETS&GO WGP2", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Bakuretsu Power Max");
		CheatNumRock=1;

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
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Special Bakuretsu Power Max");
		CheatNumRock=1;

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

/* シムシティー ２０００　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SIM CITY 2000", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max ($99999999)");
      Memory.RAM [0x138FA] = 0xFF;
      Memory.RAM [0x138FB] = 0xE0;
      Memory.RAM [0x138FC] = 0xF5;
      Memory.RAM [0x138FD] = 0x05;
  }

 }
/* シムシティー ２０００　end */

/* 摩訶摩訶　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAKAMAKA", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Many EXP & Many Money (Battle End)");
		CheatNumRock=1;
      Memory.RAM [0x014BA] = Memory.RAM [0x014BB] = Memory.RAM [0x014BC] = Memory.RAM [0x014BD] = 0xff;
  }

 }
/* 摩訶摩訶　end */

/* ストリートファイターＺＥＲＯ２　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STREET FIGHTER ZERO2", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Power Gauge Max");
		CheatNumRock=1;
      Memory.RAM [0x0073e] = Memory.RAM [0x00740] = 0x90;
      Memory.RAM [0x007be] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0 & Power Gauge 0");
		CheatNumRock=1;
      Memory.RAM [0x009be] = Memory.RAM [0x009c0] = 0x00;
      Memory.RAM [0x00a3e] = 0;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Power Gauge Max / Com Life 0 & Power Gauge 0");
		CheatNumRock=1;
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
