#include<lpc21xx.h>
#include "header.h"
extern u32 hl,il,cl;
void ext0_HL_handler(void) __irq
{
hl=1;
EXTINT=1;
VICVectAddr=0;
}

void ext1_IL_handler(void) __irq
{
il=1;
EXTINT=2;
VICVectAddr=0;
}

void ext2_CL_handler(void) __irq
{
cl=1;
EXTINT=4;
VICVectAddr=0;
}


void init_ext_intr_pro(void)
{
PINSEL1 |=0x00000001;   //  p0.16 EINT0
PINSEL0 |=0xA0000000;  	//  p0.14 & p0.15 as EINT1 and EINT 2
EXTMODE = 7;            //  EINT0 to EINT2 as Edge triggered.
EXTPOLAR = 0;           // EINT0 to EINT2 as Active low;
VICIntSelect = 0;	      // ALL intr are IRQ's
VICVectCntl0 = 14|(1<<5);
VICVectCntl1 = 15|(1<<5);
VICVectCntl2 = 16|(1<<5);
VICVectAddr0 = (u32)ext0_HL_handler;
VICVectAddr1 = (u32)ext1_IL_handler;
VICVectAddr2 = (u32)ext2_CL_handler;
VICIntEnable = (1<<14)|(1<<15)|(1<<16);	   //enable interrupt for Eint 0 to Eint 2
}
