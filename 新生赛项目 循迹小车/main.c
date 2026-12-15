#include <REGX52.H>
#include "OLED.h"
#include "TIMER0.h"
#include "TIMER1.H"
#include "MOTOR.h"
#include "INFRARED.H"
#include "CONTROL.H"

volatile bit flag_10ms = 0;  // 10ms 节拍标志：Timer1 中断置 1，主循环清 0 并跑一次 PID

void main()
{
	Timer0Init();
	Timer1Init();
	Motor_Init();
	Sensor_Init();
	//OLED_Init();
	
	while (1)
	{
		if (flag_10ms)          // 每 10ms 进来一次
		{
			flag_10ms = 0;
			Control_Tick();     // 读传感器 + PD 算占空比（不再在中断里跑）
		}
	}
}

sbit PWMA=P1^0;   // 左轮 PWM
sbit PWMB=P1^1;   // 右轮 PWM

void Timer_0Routine() interrupt 1 // 100us：翻转 PWM 引脚（内联，不调用函数）
{
	cnt++;
	if (cnt >= 50) cnt = 0;   // 50 格：0~49
	if (cnt >= dutyL) PWMA = 0; else PWMA = 1;  // duty=0 全低，duty=50 全高
	if (cnt >= dutyR) PWMB = 0; else PWMB = 1;
}

void Timer_1Routine() interrupt 3 // 10ms：只置节拍标志
{
	TH1 = 0xDC;
	TL1 = 0x00;
	flag_10ms = 1;
}
