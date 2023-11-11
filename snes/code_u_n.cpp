
/* Cheat Code DATA [Normal Code USA] 2001-12-05 */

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

void ROMCHEAT_RUN_USA ()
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

/* Mortal Kombat                          start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MORTAL KOMBAT  ",15) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x004b9] = 0xa1;
      Memory.RAM [0x004bd] = 0x58;
      Memory.RAM [0x004c1] = 0x58;

  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x004bb] = 0x0;
      Memory.RAM [0x004bf] = 0x0;
      Memory.RAM [0x004c3] = 0x0;
  }

 }
/* Mortal Kombat                          end */

/* Mortal Kombat II                       start */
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
/* Mortal Kombat II                       end */

/* Justice League Task Force              start */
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
/* Justice League Task Force              end */

/* Mortal Kombat 3                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MORTAL KOMBAT 3 R2.1",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
       Memory.RAM [0x03634] = 0xa6;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
       Memory.RAM [0x037f6] = 0x0;
  }

 }
/* Mortal Kombat 3                        end */

/* Ultimate Mortal Kombat 3               start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ULTIMATE KOMBAT 3",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
       Memory.RAM [0x036d4] = 0xa6;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
       Memory.RAM [0x03898] = 0x0;
  }

 }
/* Ultimate Mortal Kombat 3               end */

/* Killer Instinct                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KILLER INSTINCT",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
       Memory.RAM [0x00d24] = 0x78;
       Memory.RAM [0x00d26] = 0x78;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
       Memory.RAM [0x00d28] = 0x0;
       Memory.RAM [0x00d2a] = 0x0;
  }

 }
/* Killer Instinct                        end */

/* Donkey Kong Country                    　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DONKEY KONG COUNTRY  ", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x016d3] = 0xff;
      Memory.RAM [0x016d5] = 0xff;
      Memory.RAM [0x016d7] = 0xff;
      Memory.RAM [0x016d9] = 0xff;
  }

 }
/* Donkey Kong Country                    end */

/* Donkey Kong Country 2: Diddy's Kong    start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DIDDY'S KONG QUEST", 18) == 0) 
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
/* Donkey Kong Country 2: Diddy's Kong    end */

/* Donkey Kong Country 3: Dixie Kong's    start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DONKEY KONG COUNTRY 3", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x01494] = 0xff;
      Memory.RAM [0x01496] = 0xff;
      Memory.RAM [0x014e6] = 0xff;
      Memory.RAM [0x014e8] = 0xff;
  }

 }
/* Donkey Kong Country 3: Dixie Kong's    end */

/* Star Fox                               start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STAR FOX",8) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Energy Max");
		CheatNumRock=1;
    Memory.RAM [0x00396] = 0x28;
  }

 }
/* Star Fox                               end */

/* Tin Star                               start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TINSTAR",7) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
    Memory.RAM [0x009c8] = 0xa0;
  }

 }
/* Tin Star                              end */

/* EarthBound                            start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "EARTH BOUND",11) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x099d7] = 1;
      Memory.RAM [0x09a36] = 1;
      Memory.RAM [0x09a95] = 1;
      Memory.RAM [0x09af4] = 1;
  }

 }
/* EarthBound                            end */

/* Secret of Evermore                     start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SECRET OF EVERMORE", 18) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Exp Max");
      Memory.RAM [0x00a49] = 0xff;
      Memory.RAM [0x00a4a] = 0xff;
      Memory.RAM [0x00a4b] = 0xff;
      Memory.RAM [0x00a93] = 0xff;
      Memory.RAM [0x00a94] = 0xff;
      Memory.RAM [0x00a95] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Gold Max");
      Memory.RAM [0x00ac6] = 0x7f;
      Memory.RAM [0x00ac7] = 0x96;
      Memory.RAM [0x00ac8] = 0x98;

      Memory.RAM [0x00ac9] = 0x7f;
      Memory.RAM [0x00aca] = 0x96;
      Memory.RAM [0x00acb] = 0x98;

      Memory.RAM [0x00acc] = 0x7f;
      Memory.RAM [0x00acd] = 0x96;
      Memory.RAM [0x00ace] = 0x98;

      Memory.RAM [0x00acf] = 0x7f;
      Memory.RAM [0x00ad0] = 0x96;
      Memory.RAM [0x00ad1] = 0x98;

  }

 }
/* Secret of Evermore                     end */

/* Super Punch-Out!!　start */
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
/* Super Punch-Out!!　end */

/* Sunset riders start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "sunset riders",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
     Memory.RAM [0x00140] = 0x3c;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 10");
     Memory.RAM [0x01fba] = 0x9;
  }

 }
/* Sunset riders end*/

/* Super Castlevania IV start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER CASTLEVANIA 4",19) == 0) 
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
/* Super Castlevania IV end*/

/* Castlevania: Dracula X start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CASTLEVANIA DRACULA X",21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x000de] = 0x14;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
     Memory.RAM [0x0009e] = 0x99;
  }

 }
/* Castlevania: Dracula X end */

/* Gradius III start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "gradius 3",9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x000d5] = 0x01;
  }

 }
/* Gradius III end*/

/* Contra III: The Alien Wars start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CONTRA3 THE ALIEN WAR",21) == 0) 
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
/* Contra III: The Alien Wars end*/

/* Axelay start */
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
/* Axelay end */

/* Double Dragon V: The Shadow Falls      start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DD5 THE SHADOW FALLS",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01b8d] = 0x50;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x01c8a] = 0;
  }

 }
/* Double Dragon V: The Shadow Falls      end*/

/* Battletoads: Double Dragon             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLETOADS D.D.",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x01112] = 0x20;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("* 1P Life Max");
      Memory.RAM [0x0003a] = 0x2f;
  }

 }
/* Battletoads: Double Dragon             end*/

/* MM Power Rangers: Fighting Edition     start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POWER RANGERS FIGHT",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01a22] = 0x70;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x01a26] = 0;
  }

 }
/* MM Power Rangers: Fighting Edition     end*/

/* Ultraman start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ULTRAMAN",8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Power Max");
		CheatNumRock=1;
      Memory.RAM [0x007ee] = 0x51;
      Memory.RAM [0x007ef] = 0x10;
  }

 }
/* Ultraman end*/

/* Final Fight start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FIGHT",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
    Memory.RAM [0x00cfe] = Memory.RAM [0x00d14] = 0x50;
  }

 }
/* Final Fight end */

/* Final Fight 2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FIGHT 2",13) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
    Memory.RAM [0x0011e] = Memory.RAM [0x0106d] = Memory.RAM [0x0106f] = 0x8d;
  }

 }
/* Final Fight 2 end */

/* Final Fight 3 start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FIGHT 3",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
    Memory.RAM [0x00558] = Memory.RAM [0x0058c] = 0x47;
  }

 }
/* Final Fight 3 end */

/* Magic Sword                            start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAGICSWORD",10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00431] = 0xa0;
  }
 }
/* Magic Sword                            end */

/* King of Dragons                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF DRAGONS",14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00b9a] = Memory.RAM [0x00ba0]; // 1P
      Memory.RAM [0x00c9a] = Memory.RAM [0x00ca0]; // 2P
  }
 }
/* King of Dragons                        end */

/* Knights of the Round                   start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KNIGHTS OF THE ROUND",20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x04008] = Memory.RAM [0x0400a] = 0x50; // 1P
      Memory.RAM [0x04208] = Memory.RAM [0x0420a] = 0x50; // 2P
  }

 }
/* Knights of the Round                   end */

/* Saturday Night Slam Masters            start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "S.Night SLAM MASTERS", 20) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max (Single)");
		CheatNumRock=1;
      Memory.RAM [0x00879] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0 (Single)");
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
/* Saturday Night Slam Masters            end */

/* Super Ghouls 'n Ghosts                 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER GHOULS'N GHOSTS",20) == 0) 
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
/* Super Ghouls 'n Ghosts                 end */

/* Captain Commando                       start */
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
/* Captain Commando                       end */

/* Street Fighter II                      start */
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
/* Street Fighter II                      end */

/* Street Fighter II Turbo                start */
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
/* Street Fighter II Turbo                end */

/* Super Street Fighter II                start*/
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
/* Super Street Fighter II                end */

/* Mega Man 7                             start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MEGAMAN 7  ",11) == 0) 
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
/* Mega Man 7                             end */

/* Mega Man X                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X  ",11) == 0) 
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
/* Mega Man X                                end */

/* Act Raiser                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ACTRAISER-USA", 13) == 0) 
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
/* Act Raiser                             end */

/* Act Raiser 2                           start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ActRaiser-2 USA", 15) == 0) 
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
/* Act Raiser 2                           end */

/* Soul Blazer                            start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SOULBLAZER - 1 USA",18) == 0) 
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
		GFX.InfoString=("*[R] Life Max ( Level 50 )");
		CheatNumRock=1;
     Memory.RAM [0x01b88] = 0x64;
  }
 }
/* Soul Blazer                            end */

/* Vegas Stakes                           start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VEGAS STAKES",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max ($9999998)");
     Memory.RAM [0x0112f] = 0x7e;
     Memory.RAM [0x01130] = 0x96;
     Memory.RAM [0x01131] = 0x98;
  }

 }
/* Vegas Stakes                           end */

/* Super Mario World                      start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIOWORLD",16) == 0) 
 {
		if (CheatNum==1)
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
/* Super Mario World                      end */

/* Super Mario All-Stars                  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIO ALL_STARS",21) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Mario 1)");
		CheatNumRock=1;
      Memory.RAM [0x007ae] = 0x14;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Mario 2)");
		CheatNumRock=1;
      Memory.RAM [0x00085] = 0x15;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Mario 3)");
		CheatNumRock=1;
      Memory.RAM [0x00552] = 0x14;
  }

 }
/* Super Mario All-Stars                  end */

/* Super Mario All-Stars/Mario World      start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALL_STARS + WORLD",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Mario 1)");
		CheatNumRock=1;
      Memory.RAM [0x007ae] = 0x14;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Mario 2)");
		CheatNumRock=1;
      Memory.RAM [0x00085] = 0x15;
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Mario 3)");
		CheatNumRock=1;
      Memory.RAM [0x00552] = 0x14;
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility (Mario World)");
		CheatNumRock=1;
      if(CheatFlag)
      Memory.RAM [0x01497] = 0x15;
      else
      Memory.RAM [0x01497] = 0x14;
      CheatFlag ^= 1;
  }

 }
/* Super Mario All-Stars/Mario World      end */

/* Kirby's Avalanche                      start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Kirby's Avalanche",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x00753] = 0x10;
  }
 }
/* Kirby's Avalanche                      end */

/* Wario's Woods                          start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WARIO'S WOODS",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1Player Win");
		CheatNumRock=1;
      Memory.RAM [0x01b87] = 0x3;
  }
 }
/* Wario's Woods                          end */

/* Fatal Fury                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FATAL FURY  ",12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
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
/* Fatal Fury                             end */

/* Fatal Fury 2                            start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FATAL FURY2",11) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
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
/* Fatal Fury 2                            end */

/* Fatal Fury Special                     start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FATAL FURY SPECIAL",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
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
/* Fatal Fury Special                     end */

/* Samurai Shodown                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SAMURAI SHODOWN",15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life full");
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
/* Samurai Shodown                        end */

/* World Heroes 2                         start */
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
/* World Heroes 2                         end */

/* King of the Monsters                 start */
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
/* King of the Monsters                 end */

/* King of the Monsters 2                 start */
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
/* King of the Monsters 2                 end */

/* Art of Fighting                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ART OF FIGHTING",15) == 0) 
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
/* Art of Fighting                        end */

/* Hyper V-Ball                           start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HYPER V-BALL", 12) == 0) 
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
/* Hyper V-Ball                           end */

/* HyperZone  　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HYPER ZONE", 10) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Power Full");
		CheatNumRock=1;
      Memory.RAM [0x018ee] = 0xff;
  }
 }
/* HyperZone  　end */

/* ALADDIN　start */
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
/* ALADDIN　end */

/* Demon's crest　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "demon's crest",13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
     Memory.RAM [0x01062] = 0x06;
  }

 }
/* Demon's crest　end */

/* Legend of Zelda:Link With the Past     start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE LEGEND OF ZELDA",19) == 0) 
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

 }
/* Legend of Zelda:Link With the Past     end */

/* Super Bomberman                        start */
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
/* Super Bomberman                        end */

/* Super Bomberman 2                      start */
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
/* Super Bomberman 2                      end */

/* MEGAMAN X2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X2",10) == 0) 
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
/* MEGAMAN X2 end */

/* MEGAMAN X3 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X3",10) == 0) 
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
/* MEGAMAN X3 end */

/* U.N. Squadron                          start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "U.N.Squadron", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
     Memory.RAM [0x000f7] = 0x01;
  }

 }
/* U.N. Squadron                          end */

/* Rival Turf                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RIVAL TURF  ",12) == 0) 
 {

		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00217] = 0x3f;
  }

 }
/* Rival Turf                             end */

/* Tuff E Nuff　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TUFF E NUFF  ", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00fd3] = 0x58;
  }
 }
/* Tuff E Nuff　end */

/* Brawl Brothers                         start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BRAWL BROTHERS  ",16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00924] = 0x4f;
  }
 }
/* Brawl Brothers                         end */

/* Peace Keepers, The                     start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "THE PEACE KEEPERS",17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00694] = 0x4f;
  }
 }
/* Peace Keepers, The                     end */

/* Earth Defense Force                    start */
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
/* Earth Defense Force                    end */

/* Space Invaders　start */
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
/* Space Invaders　end */

/* Super Mario Kart　start */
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
/* Super Mario Kart　end */

/* Super R-Type III start */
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
/* Super R-Type III end */

/* Musya: Classic Japanese Tale of Horror　start */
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
/* Musya: Classic Japanese Tale of Horror end */

/* Mr. Do! start */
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
/* Mr. Do! end */

/* Ranma 1/2: Hard Battle start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA 1/2  ", 11) == 0) 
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
/* Ranma 1/2: Hard Battle end */

/* Street Fighter Alpha 2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STREET FIGHTER ALPHA2", 21) == 0) 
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
/* Street Fighter Alpha 2 end */

/* Sim City start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SIMCITY  ", 9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x00b9d] = 0x3f;
      Memory.RAM [0x00b9e] = 0x42;
      Memory.RAM [0x00b9f] = 0x0f;
  }

 }
/* Sim City end */

/* S.W.A.T. Kats start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SWAT KATS", 9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01a36] = Memory.RAM [0x01a38] = 0x40;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x019f0] = 0x9;
  }

 }
/* S.W.A.T. Kats end */

/* F1 ROC:  Race of Champions start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "F1 ROC  ", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Money Max");
      Memory.RAM [0x013e2] = Memory.RAM [0x013e3] = 0xff;
  }

 }
/* F1 ROC:  Race of Champions end */

/* Kendo Rage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KENDO RAGE  ", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x0148e] = 0x40;
  }

 }
/* Kendo Rage end */

/* Aaahh!!! Real Monsters start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REAL MONSTERS", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00b7a] = 0x0c;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x013c8] = 0x9;
  }

 }
/* Aaahh!!! Real Monsters end */

/* Beavis and Butthead start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BEAVIS & BUTTHEAD", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00222] = 0xb;
  }

 }
/* Beavis and Butthead end */

/* Phantom 2040 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PHANTOM 2040", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full & Gun Full");
		CheatNumRock=1;
      Memory.RAM [0x044a] = Memory.RAM [0x044c] = 0x40;
  }

 }
/* Phantom 2040 end */

/* Mutant Chronicles: Doom Troopers start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DOOM TROOPERS", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full & Gun Full & Player 9");
		CheatNumRock=1;
      Memory.RAM [0x00c31] = 0x64;
      Memory.RAM [0x00102] = Memory.RAM [0x00cb3] = 0x9;
      Memory.RAM [0x000e6] = 0x64;
      Memory.RAM [0x000ea] = 0x0a;
  }

 }
/* Mutant Chronicles: Doom Troopers end */

/* WildC.A.T.S : Covert Action Teams start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WildCATS", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00d79] = Memory.RAM [0x0401e] = 0x48;
  }

 }
/* WildC.A.T.S : Covert Action Teams end */

/* Tick, The start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE TICK", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x014e7] = Memory.RAM [0x01b87] = 0x3d;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x01b77] = 0x9;
  }

 }
/* Tick, The end */

/* Toy story start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TOY STORY", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 5");
		CheatNumRock=1;
      Memory.RAM [0x0001c] = 0x4;
  }

 }
/* Toy story end */

/* Adventures of Dr. Franken, The start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADV. OF DR. FRANKEN",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Full");
		CheatNumRock=1;
      Memory.RAM [0x00c02] = 0xf;
  }

 }
/* Adventures of Dr. Franken, The end */

/* Lester the Unlikely start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LESTER THE UNLIKELY",19) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 3");
		CheatNumRock=1;
      Memory.RAM [0x0859b] = 0x3;
  }

 }
/* Lester the Unlikely end */

/* Thunder Spirits　start */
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
/* Thunder Spirits　end */

/* Super R-Type  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER R-TYPE (A)", 16) == 0) 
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
/* Super R-Type  end */

/* Dino City　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DINOSAURS (A)", 13) == 0) 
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
/* Dino City　end */

/* Rocky Rodent  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKYRODENT (USA)", 17) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00006] = 0x20;
  }

 }
/* Rocky Rodent  end */

/* Frogger start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FROGGER  ",9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player 5");
		CheatNumRock=1;
      Memory.RAM [0x0183d] = 0x5;
  }

 }
/* Frogger end */

/* Street Combat start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STREET COMBAT", 13) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0114d] = 0x68;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x01205] = 0x0;
  }

 }
/* Street Combat end */

/* Doomsday Warrior start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DOOMSDAY WARRIOR", 16) == 0) 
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
      Memory.RAM [0x003c6] = 0x0;
  }

 }
/* Doomsday Warrior end */

/* Total Carnage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TOTAL CARNAGE", 13) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x00463] = 0x01;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Player 5");
      Memory.RAM [0x00480] = 0x05;
  }

 }
/* Total Carnage end */

/* Time Trax start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Time Trax", 9) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 4");
		CheatNumRock=1;
      Memory.RAM [0x014b5] = 0x04;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 4");
      Memory.RAM [0x014c3] = 0x04;
  }

 }
/* Time Trax end */

/* Hurricanes start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "The Hurricanes", 14) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00d0e] = 0x2c;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x00d16] = 0x09;
  }

 }
/* Hurricanes end */

/* Incredible Hulk, The start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE INCREDIBLE HULK", 19) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00718] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 9");
      Memory.RAM [0x000c0] = 0x9;
  }

 }
/* Incredible Hulk, The end */

/* Home Improvement start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HOME IMPROVEMENT", 16) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Neji 99");
		CheatNumRock=1;
      Memory.RAM [0x0039d] = 0x63;
  }

 }
/* Home Improvement end */

/* Batman Forever start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BATMAN FOREVER", 14) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x0132c] = 0x57;
  }

 }
/* Batman Forever end */

/* Dragon: The Bruce Lee Story start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGON BRUCE LEE", 16) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x000d9] = 0xff;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x001d9] = Memory.RAM [0x002d9] = 0x00;
  }

 }
/* Dragon: The Bruce Lee Story end */

/* Porky Pig's Haunted Holiday (Acclaim) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PORKY PIGS HAUNTED", 18) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 4");
		CheatNumRock=1;
      Memory.RAM [0x00eaa] = 0x04;
  }

 }
/* Porky Pig's Haunted Holiday (Acclaim) end */

/* Porky Pig's Haunted Holiday start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Porky Pigs Haunted H", 20) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 4");
		CheatNumRock=1;
      Memory.RAM [0x00ea6] = 0x04;
  }
 }
/* Porky Pig's Haunted Holiday end */

/* Rise of the Robots start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RISE OF THE ROBOTS", 18) == 0) 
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
      Memory.RAM [0x0109a] = 0x00;
  }

 }
/* Rise of the Robots end */

/* Spider-Man/Venom: Separation Anxiety start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SEPARATION ANXIETY", 18) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P / 2P Life Max & 1P / 2P Player 9");
		CheatNumRock=1;
      Memory.RAM [0x009e1] = Memory.RAM [0x00a5a] = 0x30;
      Memory.RAM [0x01a89] = Memory.RAM [0x01a8b] = 0x09;
  }

 }
/* Spider-Man/Venom: Separation Anxiety end */

/* WWF Royal Rumble start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WWF ROYAL RUMBLE", 16) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00642] = 0x3a;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x00644] = 0x00;
  }
 }
/* WWF Royal Rumble end */

/* WWF Wrestlemania: The Arcade Game start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WRESTLEMANIA", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x0b8ba] = Memory.RAM [0x0b8c4] = Memory.RAM [0x0b8bc] = Memory.RAM [0x0b8c6] = 0;
  }

 }
/* WWF Wrestlemania: The Arcade Game end */

/* Revolution X featuring Aerosmith start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REVOLUTION X", 12) == 0) 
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
/* Revolution X featuring Aerosmith end */

/* Super Smash T.V. start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SMASH T.V.", 10) == 0)  
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x018a9] = Memory.RAM [0x018aa] = 0x01;
  }

 }
/* Super Smash T.V. end */

/* WWF Super Wrestlemania start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WWF SUPER WRESTLEMANI", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x006ec] = 0x30;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
      Memory.RAM [0x006ee] = 0x00;
  }

 }
/* WWF Super Wrestlemania end */

/* Spider-Man/X-men: Arcade's Revenge start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "X-MEN   ", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & 1P Player 9");
		CheatNumRock=1;
      Memory.RAM [0x010f8] = 0x80;
      Memory.RAM [0x00100] = 0x09;
  }
 }
/* Spider-Man/X-men: Arcade's Revenge end */

/* Alien-3 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALIEN-3 ", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Gun Max");
		CheatNumRock=1;
      Memory.RAM [0x01242] = 0x63;
      Memory.RAM [0x015dc] = 0x63;
      Memory.RAM [0x015d4] = 0x63;
  }

 }
/* Alien-3 end */

/* Spawn, Todd McFarlane's: The Video Game start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SPAWN   ", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01f00] = 0x50;
  }

 }
/* Spawn, Todd McFarlane's: The Video Game end */

/* Stargate start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STARGATE", 8) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The half transparency");
		CheatNumRock=1;
      Memory.RAM [0x02d82] = 0x19;
  }

 }
/* Stargate end */

/* Speedy Gonzolas: Los Gatos Bandidos (Acclaim) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPEEDY GONZALES", 15) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 3");
		CheatNumRock=1;
      Memory.RAM [0x008cc] = 0x3;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Player 99");
      Memory.RAM [0x00935] = 0x63;
  }

 }
/* Speedy Gonzolas: Los Gatos Bandidos (Acclaim) end */

/* BioMetal start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BIO METAL", 9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player 9");
		CheatNumRock=1;
      Memory.RAM [0x0029d] = 0x09;
  }

 }
/* BioMetal end */

/* X-Kaliber 2097 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "X-KALIBER 2097", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Player 9");
		CheatNumRock=1;
      Memory.RAM [0x00a18] = 0xa0;
      Memory.RAM [0x00a3e] = 0x09;
  }

 }
/* X-Kaliber 2097 end */

/* Wanderers from Ys III start */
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
/* Wanderers from Ys III end */

/* Battle Blaze start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE BLAZE", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
     Memory.RAM [0x006dc] = 0xc0;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Com Life 0");
		CheatNumRock=1;
     Memory.RAM [0x00704] = 0x00;
  }

 }
/* Battle Blaze end */

/* We're Back! A Dinosaur's Story start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WE'RE BACK  ",12) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 5 & Player 9");
		CheatNumRock=1;
     Memory.RAM [0x0d6f1] = 0x05;
     Memory.RAM [0x0d6ef] = 0x09;
  }

 }
/* We're Back! A Dinosaur's Story end */

/* Bobby's World start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Bobby's World",13) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 3");
		CheatNumRock=1;
     Memory.RAM [0x0139b] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*1P Player 99");
		CheatNumRock=1;
     Memory.RAM [0x01395] = 0x63;
  }

 }
/* Bobby's World end */

/* Spider-Man/Venom: Maximum Carnage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAXIMUM CARNAGE",15) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Player 9");
		CheatNumRock=1;
     Memory.RAM [0x00b7c] = 0x30;
     Memory.RAM [0x00990] = 0x09;
  }

 }
/* Spider-Man/Venom: Maximum Carnage end */

/* Spider-Man (TV) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPIDER-MAN  ",12) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Player 9");
		CheatNumRock=1;
     Memory.RAM [0x00e3d] = 0x14;
     Memory.RAM [0x00132] = 0x09;
  }

 }
/* Spider-Man (TV) end */

/* Incredible Crash Dummies, The start */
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
/* Incredible Crash Dummies, The end */

/* T2: The Arcade Game start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T2 ARCADE  ",11) == 0)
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
/* T2: The Arcade Game end */

/* Cutthroat Island start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CUTTHROAT ISLAND",16) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Player 9");
		CheatNumRock=1;
      Memory.RAM [0x009f4] = 0x28;
      Memory.RAM [0x01ef7] = 0x9;
  }

 }
/* Cutthroat Island end */

/* Terminator 2: Judgment Day start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TERMINATOR2 THE MOVIE",21) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01407] = 0xc8;
  }

 }
/* Terminator 2: Judgment Day end */

/* Wolverine: Adamantium Rage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WOLVERINE RAGE",14) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01027] = 0x64;
  }

 }
/* Wolverine: Adamantium Rage end */

/* Captain America and The Avengers start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CAPTAIN AMERICA",15) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Player 9");
		CheatNumRock=1;
      Memory.RAM [0x00229] = 0x9;
  }

 }
/* Captain America and The Avengers end */

/* Paperboy 2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PAPERBOY 2",10) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 9 & Paper 9");
		CheatNumRock=1;
      Memory.RAM [0x00da0] = 0x9;
      Memory.RAM [0x00db0] = 0x9;
  }

 }
/* Paperboy 2 end */

/* Super Double Dragon start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER DOUBLE DRAGON",19) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x011d6] = 0x58;
      Memory.RAM [0x01227] = 0x58;
  }

 }
/* Super Double Dragon end */

/* Ms. Pacman start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MSPACMAN  ",10) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] The invincibility");
		CheatNumRock=1;
      Memory.RAM [0x0029f] = 0x1;
      Memory.RAM [0x003c2] = 0x1;
      Memory.RAM [0x003d2] = 0x1;
      Memory.RAM [0x003e2] = 0x1;
      Memory.RAM [0x003f2] = 0x1;
  }

 }
/* Ms. Pacman end */

/* Prehistorik Man start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PREHISTORIK MAN",15) == 0)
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
/* Prehistorik Man end */

/* Prince of Persia 2  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PRINCE OF PERSIA II",19) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 3");
		CheatNumRock=1;
      Memory.RAM [0x00957] = 0x03;
  }

 }
/* Prince of Persia 2  end */

/* Incantation  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INCANTATION  ",13) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Inaho 3");
		CheatNumRock=1;
      Memory.RAM [0x01115] = 0x30;
      Memory.RAM [0x00e69] = 0x03;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x00846] = 0x63;
  }

 }
/* Incantation  end */

/* Realm  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REALM  ",7) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Player 9");
		CheatNumRock=1;
      Memory.RAM [0x0132b] = 0x06;
      Memory.RAM [0x01334] = 0x09;
  }

 }
/* Realm  end */

/* Jungle Book, The  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE JUNGLE BOOK",15) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life 4 & Player 9");
		CheatNumRock=1;
      Memory.RAM [0x0010b] = 0x04;
      Memory.RAM [0x00104] = 0x09;
  }

 }
/* Jungle Book, The  end */

/* Wolf Child  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WOLF CHILD",10) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x00636] = 0x14;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
		CheatNumRock=1;
      Memory.RAM [0x0029a] = 0x99;
  }

 }
/* Wolf Child　end */

/* Jurassic Park 2: The Chaos Continues  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JURASSIC PARK 2",15) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Gun 255");
		CheatNumRock=1;
      Memory.RAM [0x0b032] = 0x28;
      Memory.RAM [0x0a9b0] = 0xff;
      Memory.RAM [0x0a9b2] = 0xff;
//      Memory.RAM [0x0a9b4] = 0xff;
      Memory.RAM [0x0a9b6] = 0xff;
      Memory.RAM [0x0a9b8] = 0xff;
  }

 }
/* Jurassic Park 2: The Chaos Continues  end */

/* Super Turrican 2  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER TURRICAN 2",16) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Bomb 3");
		CheatNumRock=1;
      Memory.RAM [0x00af4] = 0x03;
      Memory.RAM [0x00aee] = 0x0c;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Player 99");
      Memory.RAM [0x00af2] = 0x63;
  }

 }
/* Super Turrican 2　end */

/* Robocop 3  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROBOCOP 3",9) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Gun Max & Palyer 3");
		CheatNumRock=1;
      Memory.RAM [0x00477] = 0x38;
      Memory.RAM [0x01848] = 0x99;
      Memory.RAM [0x01849] = 0x09;
      Memory.RAM [0x01854] = 0x03;
  }

 }
/* Robocop 3  end */

/* Mighty Max  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MIGHTY MAX",10) == 0)
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Palyer 9");
		CheatNumRock=1;
      Memory.RAM [0x00294] = 0x03;
      Memory.RAM [0x0028c] = 0x09;
  }

 }
/* Mighty Max  end */

/* Shadow, The  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE SHADOW (J)", 14) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max & Dash Max & Palyer 9");
		CheatNumRock=1;
      Memory.RAM [0x01e31] = 0xff;
      Memory.RAM [0x01876] = 0xff;
      Memory.RAM [0x01e30] = 0x09;
  }

 }
/* Shadow, The  end */

/* Shaq*Fu  start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SHAQ FU  ", 9) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x020b2] = 0x80;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Com Life 0");
      Memory.RAM [0x021c6] = 0x00;
  }

 }
/* Shaq*Fu  end */

/* Raiden Trad  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RAIDEN TRAD", 11) == 0) 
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
/* Raiden Trad  end */

/* Tommy Moe's Winter Extreme  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WINTER EXTREME SKIING", 21) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] Time Stop");
		CheatNumRock=1;
      Memory.RAM [0x0006f] = 0x63;
  }

 }
/* Tommy Moe's Winter Extreme  end */

/* Best of the Best:Championship Karate  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BEST OF THE BEST", 16) == 0) 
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
/* Best of the Best:Championship Karate  end */

/* Metal Combat: Falcon's Revenge start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METAL COMBAT", 12) == 0) 
 {
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*[R] 1P Life Max");
		CheatNumRock=1;
      Memory.RAM [0x01968] = 0x7f;
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("*Com Life 0");
      Memory.RAM [0x01866] = 0;
  }

 }
/* Metal Combat: Falcon's Revenge end */


//#ifdef __WIN32__
#if 1
Xxxcode.CheatNum = CheatNum;
Xxxcode.CheatNumRock = CheatNumRock;
Xxxcode.CheatFlag = CheatFlag;
#endif

}
