#include <REGX52.H>
#include "LCD1602.h"
#include "Matrixkey.h"
void main()
{
	unsigned char KeyNumber;
	unsigned int password,count=0，key=1234,cnt;
	
	LCD_Init();	
	LCD_ShowString(1,1,"PassWord:");	
	while(1)
	{
		KeyNumber=Matrixkey();
		if(KeyNumber)
		{
			if(KeyNumber<=10)
			{	
				if(count<4)
				{
					password*=10;
					password+=KeyNumber%10;
					count++;
				}
				LCD_ShowNum(2,1,password,4);
			}
		}
		if(KeyNumber==11)
		{
			if(password==key)			
			{
				LCD_ShowString(1,12,"OK ");			
				password=0;
				count=0;
				LCD_ShowNum(2,1,password,4);
			}
			else
				LCD_ShowString(1,12,"ERR");
		}
		if(KeyNumber==12)
		{
			password=0;
			count=0;
			LCD_ShowNum(2,1,password,4);
			LCD_ShowString(1,12,"   ");
		}
	}
}