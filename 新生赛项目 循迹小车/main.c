#include <REGX52.H>
#include "TIMER0.h"
#include "TIMER1.H"
#include "MOTOR.h"
#include "INFRARED.H"
#include "CONTROL.H"

volatile bit flag_10ms = 0;  // 10ms 节拍标志：Timer1 中断置 1，主循环清 0 并跑一次控制

void main()
{
	Timer0Init();
	Timer1Init();
	Motor_Init();
	Sensor_Init();

	while (1)
	{
		if (flag_10ms)          
		{
			flag_10ms = 0;
			Control_Tick();     // 读传感器 + PD 算占空比
		}
	}
}

sbit PWMA=P1^0;   
sbit PWMB=P1^1;  

void Timer_0Routine() interrupt 1 // 100us
{
	pwmCount++;
	if (pwmCount >= 50) pwmCount = 0;   
	if (pwmCount >= leftPWM) PWMA = 0; else PWMA = 1;
	if (pwmCount >= rightPWM) PWMB = 0; else PWMB = 1;
}

void Timer_1Routine() interrupt 3 // 10ms
{
	TH1 = 0xDC;
	TL1 = 0x00;
	flag_10ms = 1;
}
