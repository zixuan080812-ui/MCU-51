#include <REGX52.H>
#include "OLED.h"
#include "TIMER0.h"
#include "MOTOR.h"
#include "INFRARED.H"
#include "CONTROL.H"

unsigned char dat;
void main()
{
	char deviation;
	Timer0Init();
	Motor_Init();
	Sensor_Init();
	//OLED_Init();
	
	while (1)
	{
		deviation = Sensor_GetDeviation();
		//OLED_ShowSignedNum(1, 1, deviation, 1);
		Motor_Control(deviation); 
	}
}

void Timer_0Routine() interrupt 1 // 中断函数 100us
{
	TL0 = 0xA4;
	TH0 = 0xFF;
	Motor_PWM();
}