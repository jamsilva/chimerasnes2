
/* Cheat Code DATA [Code Select USA] 2001-12-05 */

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

void ROMCHEAT_SELECT_USA ()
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

/* Mortal Kombat                          start */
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
/* Mortal Kombat                          end */

/* Mortal Kombat II                       start */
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
/* Mortal Kombat II                       end */

/* Justice League Task Force              start */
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
/* Justice League Task Force              end */

/* Mortal Kombat 3                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MORTAL KOMBAT 3 R2.1",20) == 0) 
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
/* Mortal Kombat 3                        end */

/* Ultimate Mortal Kombat 3               start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ULTIMATE KOMBAT 3",17) == 0) 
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
/* Ultimate Mortal Kombat 3               end */

/* Killer Instinct                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KILLER INSTINCT",15) == 0) 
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
/* Killer Instinct                        end */

/* Donkey Kong Country                    　start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DONKEY KONG COUNTRY  ", 21) == 0) 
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
/* Donkey Kong Country                    end */

/* Donkey Kong Country 2: Diddy's Kong    start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DIDDY'S KONG QUEST", 18) == 0) 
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
/* Donkey Kong Country 2: Diddy's Kong    end */

/* Donkey Kong Country 3: Dixie Kong's    start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DONKEY KONG COUNTRY 3", 21) == 0) 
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
/* Donkey Kong Country 3: Dixie Kong's    end */

/* Star Fox                               start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STAR FOX",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Energy Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Star Fox                               end */

/* Tin Star                               start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TINSTAR",7) == 0) 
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
/* Tin Star                              end */

/* EarthBound                            start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "EARTH BOUND",11) == 0) 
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
/* EarthBound                            end */

/* Secret of Evermore                     start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SECRET OF EVERMORE", 18) == 0) 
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
/* Secret of Evermore                     end */

/* Super Punch-Out!!　start */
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
/* Super Punch-Out!!　end */

/* Sunset riders start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "sunset riders",13) == 0) 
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
		GFX.InfoString=("Player 10");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Sunset riders end*/

/* Super Castlevania IV start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER CASTLEVANIA 4",19) == 0) 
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
/* Super Castlevania IV end*/

/* Castlevania: Dracula X start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CASTLEVANIA DRACULA X",21) == 0) 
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
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Castlevania: Dracula X end*/

/* Gradius III start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "gradius 3",9) == 0) 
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
/* Gradius III end*/

/* Contra III: The Alien Wars start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CONTRA3 THE ALIEN WAR",21) == 0) 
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
/* Contra III: The Alien Wars end*/

/* Axelay start */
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
/* Axelay end */

/* Double Dragon V: The Shadow Falls      start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DD5 THE SHADOW FALLS",20) == 0) 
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
/* Double Dragon V: The Shadow Falls      end*/

/* Battletoads: Double Dragon             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLETOADS D.D.",16) == 0) 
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
		GFX.InfoString=("1P Life Max");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Battletoads: Double Dragon             end*/

/* MM Power Rangers: Fighting Edition     start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POWER RANGERS FIGHT",19) == 0) 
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
/* MM Power Rangers: Fighting Edition     end*/

/* Ultraman start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ULTRAMAN",8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Power Max");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Ultraman end*/

/* Final Fight start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FIGHT  ",13) == 0) 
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
/* Final Fight end */

/* Final Fight 2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FINAL FIGHT 2",13) == 0) 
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
/* Final Fight 2 end */

/* Final Fight 3 start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FINAL FIGHT 3",13) == 0) 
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
/* Final Fight 3 end */

/* Magic Sword                            start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAGICSWORD",10) == 0) 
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
/* Magic Sword                            end */

/* King of Dragons                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "KING OF DRAGONS",14) == 0) 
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
/* King of Dragons                        end */

/* Knights of the Round                   start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KNIGHTS OF THE ROUND",20) == 0) 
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
/* Knights of the Round                   end */

/* Saturday Night Slam Masters            start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "S.Night SLAM MASTERS", 20) == 0) 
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
/* Saturday Night Slam Masters            end */

/* Super Ghouls 'n Ghosts                 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER GHOULS'N GHOSTS",20) == 0) 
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
/* Super Ghouls 'n Ghosts                 end */

/* Captain Commando                       start */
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
/* Captain Commando                       end */

/* Street Fighter II                      start */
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
/* Street Fighter II                      end */

/* Street Fighter II Turbo                start */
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
/* Street Fighter II Turbo                end */

/* Super Street Fighter II                start */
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
/* Super Street Fighter II                end */

/* Mega Man 7                             start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "MEGAMAN 7  ",11) == 0) 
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
/* Mega Man 7                             end */

/* Mega Man X                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X  ",11) == 0) 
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
/* Mega Man X                                end */

/* Act Raiser                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ACTRAISER-USA", 13) == 0) 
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
/* Act Raiser                             end */

/* Act Raiser 2                           start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ActRaiser-2 USA", 15) == 0) 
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
/* Act Raiser 2                           end */

/* Soul Blazer                            start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SOULBLAZER - 1 USA",18) == 0) 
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
		GFX.InfoString=("[R] Life Max ( Level 50 )");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Soul Blazer                            end */

/* Vegas Stakes                           start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "VEGAS STAKES",12) == 0) 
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
/* Vegas Stakes                           end */

/* Super Mario World                      start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIOWORLD",16) == 0) 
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
/* Super Mario World                      end */

/* Super Mario All-Stars                  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER MARIO ALL_STARS",21) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Mario 1)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Mario 2)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Mario 3)");
  }

		if (CheatNum==4)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Super Mario All-Stars                  end */

/* Super Mario All-Stars/Mario World      start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALL_STARS + WORLD",17) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Mario 1)");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Mario 2)");
  }

		if (CheatNum==3)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Mario 3)");
  }

		if (CheatNum==4)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] The invincibility (Mario World)");
  }

		if (CheatNum==5)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Super Mario All-Stars/Mario World      end */

/* Kirby's Avalanche                      start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Kirby's Avalanche",17) == 0) 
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
/* Kirby's Avalanche                      end */

/* Wario's Woods                          start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WARIO'S WOODS",13) == 0) 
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
/* Wario's Woods                          end */

/* Fatal Fury                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FATAL FURY  ",12) == 0) 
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
/* Fatal Fury                             end */

/* Fatal Fury 2                            start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FATAL FURY2",11) == 0) 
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
/* Fatal Fury 2                            end */

/* Fatal Fury Special                     start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "FATAL FURY SPECIAL",17) == 0) 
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
/* Fatal Fury Special                     end */

/* Samurai Shodown                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SAMURAI SHODOWN",15) == 0) 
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
/* Samurai Shodown                        end */

/* World Heroes 2                         start */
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
/* World Heroes 2                         end */

/* King of the Monsters                   start */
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
/* King of the Monsters                   end */

/* King of the Monsters 2                 start */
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
/* King of the Monsters 2                 end */

/* Art of Fighting                        start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "ART OF FIGHTING",15) == 0) 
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
/* Art of Fighting                        end */

/* Hyper V-Ball                           start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HYPER V-BALL", 12) == 0) 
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
/* Hyper V-Ball                           end */

/* HyperZone  　start */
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
/* HyperZone  　end */

/* ALADDIN　start */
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
/* ALADDIN　end */
     
/* Demon's crest　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "demon's crest",13) == 0) 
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
/* Demon's crest　end */

/* Legend of Zelda:Link With the Past     start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE LEGEND OF ZELDA",19) == 0) 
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
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Legend of Zelda:Link With the Past     end */

/* Super Bomberman                        start */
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
/* Super Bomberman                        end */

/* Super Bomberman 2                      start */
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
/* Super Bomberman 2                      end */

/* MEGAMAN X2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X2",10) == 0) 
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
/* MEGAMAN X2 end */

/* MEGAMAN X3 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X3",10) == 0) 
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
/* MEGAMAN X3 end */

/* U.N. Squadron                          start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "U.N.Squadron", 12) == 0) 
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
/* U.N. Squadron                          end */

/* Rival Turf                             start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RIVAL TURF  ",12) == 0) 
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
/* Rival Turf                             end */

/* Tuff E Nuff                          　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TUFF E NUFF  ", 13) == 0) 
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
/* Tuff E Nuff                          　end */

/* Brawl Brothers                         start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BRAWL BROTHERS  ",16) == 0) 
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
/* Brawl Brothers                         end */

/* Peace Keepers, The                     start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "THE PEACE KEEPERS",17) == 0) 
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
/* Peace Keepers, The                     end */

/* Earth Defense Force                    start */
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
/* Earth Defense Force                    end */

/* Space Invaders　start */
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
/* Space Invaders　end */

/* Super Mario Kart　start */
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
/* Super Mario Kart　end */

/* Super R-Type III start */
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
/* Super R-Type III end */

/* Musya: Classic Japanese Tale of Horror start */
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
/* Musya: Classic Japanese Tale of Horror end */

/* Mr. Do! start */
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
/* Mr. Do! end */

/* Ranma 1/2: Hard Battle start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RANMA 1/2  ", 11) == 0) 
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
/* Ranma 1/2: Hard Battle end */

/* Street Fighter Alpha 2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STREET FIGHTER ALPHA2", 21) == 0) 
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
/* Street Fighter Alpha 2 end */

/* Sim City start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SIMCITY  ", 9) == 0) 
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
/* Sim City end */

/* S.W.A.T. Kats start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SWAT KATS", 9) == 0) 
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
/* S.W.A.T. Kats end */

/* F1 ROC:  Race of Champions start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "F1 ROC  ", 8) == 0) 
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
/* F1 ROC:  Race of Champions end */

/* Kendo Rage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "KENDO RAGE  ", 12) == 0) 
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
/* Kendo Rage end */

/* Aaahh!!! Real Monsters start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REAL MONSTERS", 13) == 0) 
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
/* Aaahh!!! Real Monsters end */

/* Beavis and Butthead start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BEAVIS & BUTTHEAD", 17) == 0) 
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
/* Beavis and Butthead end */

/* Phantom 2040 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PHANTOM 2040", 12) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full & Gun Full");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Phantom 2040 end */

/* Mutant Chronicles: Doom Troopers start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DOOM TROOPERS", 13) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Full & Gun Full & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Mutant Chronicles: Doom Troopers end */

/* WildC.A.T.S : Covert Action Teams start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WildCATS", 8) == 0) 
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
/* WildC.A.T.S : Covert Action Teams end */

/* Tick, The start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE TICK", 8) == 0) 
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
		GFX.InfoString=("Player 9");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Tick, The end */

/* Toy story start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "TOY STORY", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 5");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Toy story end */

/* Adventures of Dr. Franken, The start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ADV. OF DR. FRANKEN",19) == 0) 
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
/* Adventures of Dr. Franken, The end */

/* Lester the Unlikely start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "LESTER THE UNLIKELY",19) == 0) 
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
/* Lester the Unlikely end */

/* Thunder Spirits　start */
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
/* Thunder Spirits　end */

/* Super R-Type　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER R-TYPE (A)", 16) == 0) 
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
/* Super R-Type　end */

/* Dino City　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DINOSAURS (A)", 13) == 0) 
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
/* Dino City　end */

/* Rocky Rodent　start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKYRODENT (USA)", 17) == 0)  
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
/* Rocky Rodent　end */

/* Frogger start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "FROGGER  ",9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player 5");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Frogger end */

/* Street Combat start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STREET COMBAT", 13) == 0) 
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
/* Street Combat end */

/* Doomsday Warrior start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "DOOMSDAY WARRIOR", 16) == 0) 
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
/* Doomsday Warrior end */

/* Total Carnage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TOTAL CARNAGE", 13) == 0)  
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
		GFX.InfoString=("1P Player 5");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Total Carnage end */

/* Time Trax start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Time Trax", 9) == 0)  
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 4");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Player 4");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Time Trax end */

/* Hurricanes start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "The Hurricanes", 14) == 0)  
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
/* Hurricanes end */

/* Incredible Hulk, The start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE INCREDIBLE HULK", 19) == 0)  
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
/* Incredible Hulk, The end */

/* Home Improvement start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "HOME IMPROVEMENT", 16) == 0)  
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] Neji 99");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Home Improvement end */

/* Batman Forever start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "BATMAN FOREVER", 14) == 0)  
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
/* Batman Forever end */

/* Dragon: The Bruce Lee Story start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "DRAGON BRUCE LEE", 16) == 0)  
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
/* Dragon: The Bruce Lee Story end */

/* Porky Pig's Haunted Holiday (Acclaim) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PORKY PIGS HAUNTED", 18) == 0)  
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 4");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Porky Pig's Haunted Holiday (Acclaim) end */

/* Porky Pig's Haunted Holiday start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Porky Pigs Haunted H", 20) == 0)  
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 4");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Porky Pig's Haunted Holiday end */

/* Rise of the Robots start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "RISE OF THE ROBOTS", 18) == 0) 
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
/* Rise of the Robots end */

/* Spider-Man/Venom: Separation Anxiety start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SEPARATION ANXIETY", 18) == 0)  
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P / 2P Life Max & 1P / 2P Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Spider-Man/Venom: Separation Anxiety end */

/* WWF Royal Rumble start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WWF ROYAL RUMBLE", 16) == 0) 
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
/* WWF Royal Rumble end */

/* WWF Wrestlemania: The Arcade Game start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "WRESTLEMANIA", 12) == 0) 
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
/* WWF Wrestlemania: The Arcade Game end */

/* Revolution X featuring Aerosmith start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REVOLUTION X", 12) == 0) 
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
/* Revolution X featuring Aerosmith end */

/* Super Smash T.V. start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SMASH T.V.", 10) == 0)  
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
/* Super Smash T.V. end */

/* WWF Super Wrestlemania start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WWF SUPER WRESTLEMANI", 21) == 0) 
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
/* WWF Super Wrestlemania end */

/* Spider-Man/X-men: Arcade's Revenge start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "X-MEN   ", 8) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & 1P Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Spider-Man/X-men: Arcade's Revenge end */

/* Alien-3 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ALIEN-3 ", 8) == 0) 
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
/* Alien-3 end */

/* Spawn, Todd McFarlane's: The Video Game start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SPAWN   ", 8) == 0) 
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
/* Spawn, Todd McFarlane's: The Video Game end */

/* Stargate start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "STARGATE", 8) == 0) 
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
/* Stargate end */

/* Speedy Gonzolas: Los Gatos Bandidos (Acclaim) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPEEDY GONZALES", 15) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 3");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Player 99");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Speedy Gonzolas: Los Gatos Bandidos (Acclaim) end */

/* BioMetal start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BIO METAL", 9) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* BioMetal end */

/* X-Kaliber 2097 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "X-KALIBER 2097", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* X-Kaliber 2097 end */

/* Wanderers from Ys III start */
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
/* Wanderers from Ys III end */

/* Battle Blaze start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BATTLE BLAZE", 12) == 0) 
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
/* Battle Blaze end */

/* We're Back! A Dinosaur's Story start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WE'RE BACK  ",12) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 5 & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* We're Back! A Dinosaur's Story end */

/* Bobby's World start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "Bobby's World",13) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 3");
  }

		if (CheatNum==2)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("1P Player 99");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Bobby's World end */

/* Spider-Man/Venom: Maximum Carnage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MAXIMUM CARNAGE",15) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Spider-Man/Venom: Maximum Carnage end */

/* Spider-Man (TV) start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SPIDER-MAN  ",12) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Spider-Man (TV) end */

/* Incredible Crash Dummies, The start */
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
/* Incredible Crash Dummies, The end */

/* T2: The Arcade Game start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "T2 ARCADE  ",11) == 0)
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
/* T2: The Arcade Game end */

/* Cutthroat Island start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CUTTHROAT ISLAND",16) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Cutthroat Island end */

/* Terminator 2: Judgment Day start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "TERMINATOR2 THE MOVIE",21) == 0)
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
/* Terminator 2: Judgment Day end */

/* Wolverine: Adamantium Rage start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WOLVERINE RAGE",14) == 0)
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
/* Wolverine: Adamantium Rage end */

/* Captain America and The Avengers start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CAPTAIN AMERICA",15) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Captain America and The Avengers end */

/* Paperboy 2 start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PAPERBOY 2",10) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 9 & Paper 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Paperboy 2 end */

/* Super Double Dragon start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER DOUBLE DRAGON",19) == 0)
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
/* Super Double Dragon end */

/* Ms. Pacman start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MSPACMAN  ",10) == 0)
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
/* Ms. Pacman end */

/* Prehistorik Man start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PREHISTORIK MAN",15) == 0)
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
/* Prehistorik Man end */

/* Prince of Persia 2  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PRINCE OF PERSIA II",19) == 0)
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
/* Prince of Persia 2  end */

/* Incantation  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "INCANTATION  ",13) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Inaho 3");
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
/* Incantation  end */

/* Realm  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "REALM  ",7) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Realm  end */

/* Jungle Book, The  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE JUNGLE BOOK",15) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life 4 & Player 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Jungle Book, The  end */

/* Wolf Child  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WOLF CHILD",10) == 0)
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
		GFX.InfoString=("Player 99");
  }

		if (CheatNum==3)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Wolf Child　end */

/* Jurassic Park 2: The Chaos Continues  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "JURASSIC PARK 2",15) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Gun 255");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Jurassic Park 2: The Chaos Continues  end */

/* Super Turrican 2  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER TURRICAN 2",16) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Bomb 3");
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
/* Super Turrican 2　end */

/* Robocop 3  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROBOCOP 3",9) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Gun Max & Palyer 3");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Robocop 3  end */

/* Mighty Max  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MIGHTY MAX",10) == 0)
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Palyer 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Mighty Max  end */

/* Shadow, The  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "THE SHADOW (J)", 14) == 0) 
 {
CheatNum++;
		if (CheatNum==1)
  {
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("[R] 1P Life Max & Dash Max & Palyer 9");
  }

		if (CheatNum==2)
  {
CheatNum=0;
		GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		GFX.InfoString=("Not Select");
  }

 }
/* Shadow, The  end */

/* Shaq*Fu  start */
    if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "SHAQ FU  ", 9) == 0) 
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
/* Shaq*Fu  end */

/* Raiden Trad  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "RAIDEN TRAD", 11) == 0) 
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
/* Raiden Trad  end */

/* Tommy Moe's Winter Extreme  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "WINTER EXTREME SKIING", 21) == 0) 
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
/* Tommy Moe's Winter Extreme  end */

/* Best of the Best:Championship Karate  start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "BEST OF THE BEST", 16) == 0) 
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
/* Best of the Best:Championship Karate  end */

/* Metal Combat: Falcon's Revenge start */
    if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "METAL COMBAT", 12) == 0) 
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
/* Metal Combat: Falcon's Revenge end */

//#ifdef __WIN32__
#if 1
Xxxcode.CheatNum = CheatNum;
Xxxcode.CheatNumRock = CheatNumRock;
#endif

}
