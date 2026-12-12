#include <REGX52.H>
#include "LCD1602.h"
#include "DELAY.h"
void main()
{
	char a=0,b=0,c=0;
	LCD_Init();
	LCD_ShowString(1,3,":");
	LCD_ShowString(1,6,":");
	while(1)
	{
		LCD_ShowNum(1,7,a,2);
		a++;
		Delay(1000);
		if(a>=60)
		{
			a=0;
			b++;
		}
		LCD_ShowNum(1,4,b,2);
		if(b>=60)
		{
			b=0;
			c++;
		}
		LCD_ShowNum(1,1,c,2);//00:00:00	
		LCD_ShowNum(2,1,2026,4);
		
	}
	
}