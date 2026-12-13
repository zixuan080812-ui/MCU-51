#include <REGX52.H>
#include "OLED.h"
#include "TIMER0.h"
#include "MOTOR.h"
#include "INFRARED.H"

unsigned char dat;
void main()
{
	 Timer0Init();
	 Motor_Init();
	 Sensor_Init();
	 while(1)
	{
		Sensor_GetDeviation();
	}
}

void Timer_0Routine() interrupt 1  //中断函数 100us
{
	TL0 = 0xA4;		
	TH0 = 0xFF;
	Motor_PWM();
}