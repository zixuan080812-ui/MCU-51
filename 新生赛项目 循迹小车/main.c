#include <REGX52.H>
#include "OLED.h"
#include "TIMER0.h"
#include "TIMER1.H"
#include "MOTOR.h"
#include "INFRARED.H"
#include "CONTROL.H"

unsigned char dat;
void main()
{
	Timer0Init();
	Timer1Init();
	Motor_Init();
	Sensor_Init();
	//OLED_Init();
	
	while (1)
	{
		// 循迹已在定时器1中断里跑，主循环空出来放OLED、按键、状态机
	}
}

void Timer_0Routine() interrupt 1 // 中断函数 100us
{
	TL0 = 0xA4;
	TH0 = 0xFF;
	Motor_PWM();
}

void Timer_1Routine() interrupt 3 // 中断函数 10ms
{
	TH1 = 0xDC;
	TL1 = 0x00;
	Control_Tick();
}
