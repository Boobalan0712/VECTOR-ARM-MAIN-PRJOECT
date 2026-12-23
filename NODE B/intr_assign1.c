#include<lpc21xx.h>
#include "header.h"

u8 t_flag;
void timer1_handler(void) __irq
{

t_flag^=1;
T1IR=1;        //clear T1MR0 reg
VICVectAddr=0;
}									 

void timer1_init(void)
{
T1PC=T1TC=0;
T1PR=59999;	  //for 1 ms overflow
T1MR0=500;	  //periodic intr for every 100 ms
T1MCR=3;	  //intr on MR0 & reset on MR0                                                          

VICIntSelect=0;	//IRQ 
VICVectCntl1=5|(1<<5);    //store timer1 intr no & slot enable
VICVectAddr1=(unsigned int)timer1_handler;
VICIntEnable=1<<5;	 //enabling	intr
T1TCR=1;	   //start the timer
}
