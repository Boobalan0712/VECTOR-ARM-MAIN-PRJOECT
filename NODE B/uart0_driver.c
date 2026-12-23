#include<lpc21xx.h>
#include<stdio.h>
#include"header.h"
void uart0_init(unsigned int baud)
{
int pclk,result=0;
if(VPBDIV==0X0)
pclk=15000000;
else if(VPBDIV==0X1)
pclk=60000000;
else if(VPBDIV==0X2)
pclk=30000000;

result=pclk/(16*baud);
PINSEL0|=0X5;
U0LCR=0X83;		 //unlock the Baudrate
U0DLL=result&0xff;
U0DLM=(result>>8)&0xff;
U0LCR=0X03;		 //lock the Baudrate
}

#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
U0THR=data;
while(THRE==0);
}

#define RDR (U0LSR&1)
unsigned char uart0_rx(void)
{
while(RDR==0);
return U0RBR;
}

/*
char * uart0_rx_string(void)
{
static char str[100];
u32 i=0;
char ch;
while(i<sizeof(str)-1)
{
ch=uart0_rx();
//uart0_tx(ch);
if(ch=='\r'||ch=='\n')
break;
str[i++]=ch;
}
str[i]='\0';
return (char *)str;
}  */


void uart0_tx_string(unsigned char*p)
{
while(*p)
{
uart0_tx(*p);
p++;
}
}

void uart0_integer(int num)
{
int a[10],i;
if(num==0)
{
uart0_tx('0');
return;
}
if(num<0)
{
uart0_tx('-');
num=-num;
}
i=0;
while(num>0)
{
a[i]=num%10+48;
num/=10;
i++;
}
for(i=i-1;i>=0;i--)
{
uart0_tx(a[i]);
}
}


void uart0_float(float f)
{
int num;
if(f<0)
{
uart0_tx('-');
f=-f;
}
if(f==0)
{
uart0_tx_string("0.0");
return;
}
num=f;
uart0_integer(num);
uart0_tx('.');
num=(f-num)*1000000;
uart0_integer(num);
}

