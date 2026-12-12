#include <REGX52.H>
#include "OLED.h"

void main()
{
	OLED_Init();
	while(1)
	{
		OLED_ShowString(1,1,"Hello World!");
		OLED_ShowChar(2,1,'a');
	}
}