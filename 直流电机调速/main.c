#include <REGX52.H>
#include "Timer0.h"
#include "Key.h"

sbit LED=P2^0;

unsigned char compare;
unsigned char keynum,rate;

void main()
{
	Timer0Init();
	while(1)
	{
		keynum=key();
		if(keynum==1)
			rate++;
		rate%=4;
		if(rate==0){compare=0;}
		if(rate==1){compare=30;}
		if(rate==2){compare=60;}
		if(rate==3){compare=100;}
	}
}

unsigned char time,count;

void Timer_0Routine() interrupt 1
{
	TL0 = 0xA4;		
	TH0 = 0xFF;		
	count++;
	count%=100;
	if(count>compare)
		LED=1;
	else
		LED=0;
	
}