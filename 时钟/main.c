#include <REGX52.H>
#include "Timer0.h"
#include "LCD1602.h"
#include "DELAY.h"

unsigned char sec,min,hour;

void main()
{
	Timer0Init();
	LCD_Init();
	LCD_ShowString(1,1,"time");//00:00:00

	while(1)
	{
		LCD_ShowString(2,3,":  :");
		LCD_ShowNum(2,1,hour,2);
		LCD_ShowNum(2,4,min,2);
		LCD_ShowNum(2,7,sec,2);
	}
}

void Timer_0Routine() interrupt 1
{
	static unsigned int count=0;
	TL0 = 0x66;		
	TH0 = 0xFC;		
	count++;
	if(count>=1000)
	{
			count=0;
			sec++;
			if(sec>=60)
			{
				sec=0;
				min++;
				if(min>=60)
				{
					min=0;
					hour++;
					if(hour>=24)
						hour=0;
				}
			}
	}
}