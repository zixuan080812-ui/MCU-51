#include <REGX52.H>
#include "Timer0.h"
#include "KEY.h"
#include <INTRINS.H>
unsigned char KeyNum,LEDMode;
void main()
{
	P2=0xFE;
	Timer0Init();
	while(1)
	{
		KeyNum=key();
		if(KeyNum)
		{
			if(KeyNum==1)
			{
				LEDMode++;
				if(LEDMode>=2)
					LEDMode=0;
			}
		}
	}
}

void Timer_0Routine() interrupt 1
{
	static unsigned int count=0;
	TL0 = 0x66;		
	TH0 = 0xFC;		
	count++;
	if(count>=500)
	{
			count=0;
			if(LEDMode==0)
				P2=_crol_(P2,1);
			if(LEDMode==1)
				P2=_cror_(P2,1);
	}
}