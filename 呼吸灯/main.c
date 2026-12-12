#include <REGX52.H>
#include "Timer0.h"
#include "DELAY.h"

sbit LED=P2^0;
unsigned char cnt,compare;

void main()
{
	Timer0Init();
	while(1)
	{
		for(compare=0;compare<100;compare++)
		{
			Delay(10);
		}
		for(compare=100;compare>0;compare--)
		{
			Delay(10);		
		}
	}
}
unsigned char count;

void Timer_0Routine() interrupt 1
{
	TL0 = 0xA4;		
	TH0 = 0xFF;		
	count++;
	count%=100;
	if(count>compare)
		LED=0;
	else
		LED=1;
}// save test
