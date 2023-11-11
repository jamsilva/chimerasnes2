
/* CHEAT CODE COUNTRY SELECT 2000-06-11 */

#include "snes9x.h"
#include "memmap.h"
#include "ppu.h"
#include "display.h"
#include "apu_orig.h"
#include "soundux.h"

void S9xSetInfoString (const char *string);

/*********************************************************************************************/
/* CHEAT CODE COUNTRY SELECT                                                                 */
/*********************************************************************************************/

void XXX_ROMCHEAT_CODE (int codetype)
{

  if (codetype == ROMCHEAT_CODE)
  {
		if (Xxxcode.CheatNumRock == 1)
		{
		    Xxxcode.CheatNumRock = 0;
		    GFX.InfoStringTimeout = 100 * Memory.ROMFramesPerSecond;
		    GFX.InfoString=("Rock Code Off");
		}
		else
		codetype = ROMCHEAT_RUN;
  }

  if (codetype == ROMCHEAT_SELECT || codetype == ROMCHEAT_RUN || codetype == ROMCHEAT_LOCK || codetype == ROMCHEAT_LOCK_CLEAR)
  {

    if (codetype == ROMCHEAT_LOCK)
    {
       Xxxcode.CheatNumRock_Old=1;
    }

    if (codetype == ROMCHEAT_LOCK_CLEAR)
    {
       Xxxcode.CheatNumRock_Old=0;
    }

     if ((Memory.HiROM && Memory.ROM [0xffd9] == 0)||(Memory.LoROM && Memory.ROM [0x7fd9] == 0))
           ROMCHEAT_CODE_JAPAN (codetype);
      else if ((Memory.HiROM && Memory.ROM [0xffd9] == 1)||(Memory.LoROM && Memory.ROM [0x7fd9] == 1))
           ROMCHEAT_CODE_USA (codetype);
  }

  if (codetype == ROMCHEAT_CLEAR)
  {
      Xxxcode.CheatNum=0;
      Xxxcode.CheatNumRock=0;
      Xxxcode.CheatNumRock_Old=0;
      Xxxcode.CheatFlag=0;
      Xxxcode.CheatNumBackFlag=0;
  }
}

void ROMCHEAT_CODE_JAPAN (int codetype)
{

    if (codetype == ROMCHEAT_SELECT)
    {
       ROMCHEAT_SELECT_JAPAN ();
    }

    if (codetype == ROMCHEAT_RUN)
    {
       ROMCHEAT_RUN_JAPAN ();
    }

    if (codetype == ROMCHEAT_LOCK)
    {
       ROMCHEAT_LOCK_JAPAN ();
    }

    if (codetype == ROMCHEAT_LOCK_CLEAR)
    {

       if ((Memory.HiROM && Memory.ROM [0xffd9] == 0)||(Memory.LoROM && Memory.ROM [0x7fd9] == 0))
       {

/* 超魔界村　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "CHOHMAKAIMURA",13) == 0) 
         Memory.RAM [0x00276] = 0x00;
/* 超魔界村　end */

/* ロックマンＸ　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X  ",11) == 0) 
         Memory.RAM [0x00bd8] = 0x0;
/* ロックマンＸ　end */

/* ロックマンＸ２　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X2",10) == 0) 
         Memory.RAM [0x00a08] = 0x0;
/* ロックマンＸ２　end */

/* ロックマンＸ３　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "ROCKMAN X3",10) == 0) 
         Memory.RAM [0x00a08] = 0x0;
/* ロックマンＸ３　end */

/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER R-TYPE", 12) == 0) 
         Memory.RAM [0x015bd] = 0xff;
/* ＳＵＰＥＲ　Ｒ－ＴＹＰＥ　end */

/* ＳＵＰＥＲ ＰＡＮＧ　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER PANG",10) == 0) 
         Memory.RAM [0x000c9] = 0x00; 
/* ＳＵＰＥＲ ＰＡＮＧ　end */

/* Pop'n ツインビー　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "POPN TWINBEE",12) == 0) 
         Memory.RAM [0x00086] = 0x00;
/* Pop'n ツインビー　end */

/* パロディウスだ　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "PARODIUS",8) == 0) 
         Memory.RAM [0x00096] = 0x00;
/* パロディウスだ　end */

/* 極上パロディウス　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GOKUJYOU PARODIUS", 17) == 0) 
         Memory.RAM [0x0008c] = 0x00;
/* 極上パロディウス　end */

/* 実況おしゃべりパロディウス　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "OSHABERI PARODIUS", 17) == 0) 
         Memory.RAM [0x0009c] = 0x00;
/* 実況おしゃべりパロディウス　end */

/* グラディウス３　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "GRADIUS 3",9) == 0) 
         Memory.RAM [0x000d5] = 0x00;
/* グラディウス３　end */

/* すーぱー忍者くん　start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER NINJA KUN", 15) == 0) 
         Memory.RAM [0x0007a] = 0;
/* すーぱー忍者くん　end */

/* レッキングクルー９８　start */
         if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "GK-WRECKING CREW", 16) == 0) 
         Memory.RAM [0x00472] = 0;
/* レッキングクルー９８　end */

/* キャラバンシューティングコレクション　start */
         if (Memory.HiROM && strncmp ((char *) &Memory.ROM [0xffc0], "Shooting Collection",19) == 0)
         {
                if(Memory.RAM [0x009ca]==0x01) Memory.RAM [0x009ca] = 0x00; // 連射
         }
/* キャラバンシューティングコレクション　end */

     }

    }

}

void ROMCHEAT_CODE_USA (int codetype)
{
    if (codetype == ROMCHEAT_SELECT)
    {
       ROMCHEAT_SELECT_USA ();
    }

    if (codetype == ROMCHEAT_RUN)
    {
       ROMCHEAT_RUN_USA ();
    }

    if (codetype == ROMCHEAT_LOCK)
    {
       ROMCHEAT_LOCK_USA ();
    }

    if (codetype == ROMCHEAT_LOCK_CLEAR)
    {
         if ((Memory.HiROM && Memory.ROM [0xffd9] == 1)||(Memory.LoROM && Memory.ROM [0x7fd9] == 1))
         {

/* Gradius III start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "gradius 3",9) == 0) 
         Memory.RAM [0x000d5] = 0x00;
/* Gradius III end*/

/* Super Ghouls 'n Ghosts                 start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER GHOULS'N GHOSTS",21) == 0) 
         Memory.RAM [0x00276] = 0x00;
/* Super Ghouls 'n Ghosts                 end */

/* Mega Man X start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X  ",11) == 0) 
         Memory.RAM [0x00bd8] = 0x0;
/* Mega Man X end */

/* Mega Man X2 start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X2",10) == 0) 
         Memory.RAM [0x00a08] = 0x0;
/* Mega Man X2 end */

/* Mega Man X3 start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "MEGAMAN X3",10) == 0) 
         Memory.RAM [0x00a08] = 0x0;
/* Mega Man X3 end */

/* Super R-Type start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SUPER R-TYPE (A)", 16) == 0) 
         Memory.RAM [0x015bd] = 0xff;
/* Super R-Type  end */

/* Super Smash T.V. start */
         if (Memory.LoROM && strncmp ((char *) &Memory.ROM [0x7fc0], "SMASH T.V.", 10) == 0)  
         Memory.RAM [0x018a9] = Memory.RAM [0x018aa] = 0x00;
/* Super Smash T.V.  end */

         }
    }
}

void Xxx_Lock_Cheat()
{
  if(Xxxcode.CheatNumRock || Xxxcode.CheatNumRock_Old)
  {
    if(Xxxcode.CheatNumRock)
    XXX_ROMCHEAT_CODE (ROMCHEAT_LOCK);
    else if(Xxxcode.CheatNumRock_Old)
    XXX_ROMCHEAT_CODE (ROMCHEAT_LOCK_CLEAR);
  }
}
