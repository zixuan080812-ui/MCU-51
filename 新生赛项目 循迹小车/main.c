#include <REGX52.H>
#include "TIMER0.h"
#include "TIMER1.H"
#include "MOTOR.h"
#include "INFRARED.H"
#include "CONTROL.H"
#include "MPU6050.h"

volatile bit flag_10ms = 0;  // 10ms 节拍标志：Timer1 中断置 1，主循环清 0 并跑一次控制

void main()
{
	Motor_Init();
	Sensor_Init();

	/* 陀螺仪：唤醒并设量程 → 静止校准零偏 */
	MPU6050_Init();
	MPU6050_CalibrateBias(100);   // 约 1 秒，期间车必须静止不动

	/* 校准完成后，才启动 PWM 定时器和 10ms 节拍 */
	Timer0Init();
	Timer1Init();

	while (1)
	{
		if (flag_10ms)                 // 每 10ms 跑一次
		{
			flag_10ms = 0;
			Control_Tick();             // 循迹/直角弯状态机：读红外 + PD 差速或硬转找线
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
	MPU6050_Tick10ms();   // 每个 10ms 采样并累加，不受主循环其他任务阻塞影响
	flag_10ms = 1;
}
