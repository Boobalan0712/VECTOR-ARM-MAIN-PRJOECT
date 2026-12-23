/*main_nodeA.c*/

#include <LPC21XX.H>
#include "header.h"
CAN1 v1,v2;
u32 hl,il,cl;
main(){

	
     float vout=0.0,sum=0.0,avg=0.0;
	u32 i,temp;
			
 	u32 adc_value;
	u32	dist;
	hl=0,il=0,cl=0;
	can1_init();
	uart0_init(9600);
	adc_init();
	init_ext_intr_pro();
	IODIR0 |= TRIG;
	IODIR0 &= ~ECHO;
	IOCLR0 = TRIG;

	v1.id=0x100;
	v1.rtr=0;//data-frame
      v1.dlc=8;
      v1.byteA=7;
	v1.byteB=0;

  	v2.id=0x101;
	v2.rtr=0;
	v2.dlc=8;
	v2.byteA=0;
 	v2.byteB=0;
 
	while(1){
		if(hl)
		{
		uart0_tx('h');	
		v1.byteB=v1.byteB^1;
		hl=0;
		}
		if(il)
		{
		uart0_tx('i');
		v1.byteB=v1.byteB^2;
		il=0;
		}
		if(cl)
		{
		uart0_tx('c');
		v1.byteB=v1.byteB^4;
		cl=0;
		}
		
		adc_value=adc_read(2);				
		v1.byteA =(adc_value*100)/1023;	// CALCULATING SPEED
		uart0_tx_string("\r\nspeed: ");
		uart0_integer(v1.byteA);
		uart0_tx_string("\r\n");
       	//  v2 data frame
		
		dist = measure_distance();  
		v2.byteA=dist;
		uart0_tx_string("distace: ");
		uart0_integer(v2.byteA);	    
		uart0_tx_string("\r\n"); 
		 
		 avg=sum=0.0;
		 for(i=0;i<20;i++)
		 {
		 adc_value=adc_read(0);			  //   reading temp 
		 
		 sum+=adc_value;
		 }
		 avg = sum/20.0;
		 vout=(avg*3.3)/1023;
		 temp=vout*100;
//		 uart0_integer(temp);
//		 uart0_tx_string("\r\n");					   // final temp avg
		 v2.byteB=temp;
		 uart0_tx_string("Temp: ");
		uart0_integer(temp);
		uart0_tx_string("\r\n");					   // sending temp

		can1_tx(v1); 		//send data-frame	with switch info and speed data
		can1_tx(v2);		//send data-fram with fuel and temp;
		delay_ms(200);
	}	

}
 
