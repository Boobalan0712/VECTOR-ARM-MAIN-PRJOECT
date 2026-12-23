#include<lpc21xx.h>
#include "header.h"

u32 pw;
u32 dist;

u32 measure_distance(void)
{
IOCLR0= TRIG;        //TRIG p0.8  //ECHO p0.9
delay_us(2);

IOSET0=TRIG;
delay_us(10);	    //HIGH pulse for 10us
IOCLR0=TRIG;

T0TCR=2;	      //reset
T0TCR=1;		//start timer

 
while(!(IOPIN0 & ECHO))      //waiting for ECHO to become HIGH
{
if(T0TC>=30000)
{
T0TCR=0;
return 0;					  // NO ECHO RECEIVED
}
}

T0TCR=2;
T0TCR=1;

while(IOPIN0 & ECHO)       // waiting for ECHO to become LOW
{
   if(T0TC>=30000)
   {
      T0TCR=0;
      return 0;					  // ECHO TIMEOUT
   }
}

pw=T0TC;		//store time that ECHO is in HIGH
			//
T0TCR=0;

dist=pw/58;				   // CALCULATE DISTANCE IN CM

return dist;

}
