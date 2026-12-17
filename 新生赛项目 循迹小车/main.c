#include <REGX52.H>
#include "TIMER0.h"
#include "TIMER1.H"
#include "MOTOR.h"
#include "INFRARED.H"
#include "CONTROL.H"
#include "MPU6050.h"
#include "OLED.h"

volatile bit flag_10ms = 0;  // 10ms 节拍标志：Timer1 中断置 1，主循环清 0 并跑一次控制

unsigned char dispCount = 0;   // OLED 刷新分频：每 10 拍(100ms)刷一次，减轻软件 I2C 负担
unsigned char gyroID = 0;      // MPU6050 的 WHO_AM_I，正常应为 0x68
long gyroAngle = 0;            // 当前 yaw 角，0.01° 为单位（9000 ≈ 90°）

void main()
{
	/* 启动循迹控制：PWM 定时器、10ms 节拍、电机、红外传感器 */
	Timer0Init();
	Timer1Init();
	Motor_Init();
	Sensor_Init();

	/* MPU6050 验证：初始化 → 读 ID → 上电静止校准零偏 → OLED 显示 */
	OLED_Init();
	MPU6050_Init();
	gyroID = MPU6050_ReadID();

	OLED_Clear();
	OLED_ShowString(1, 1, "Calibrating...");
	MPU6050_CalibrateBias(100);   // 约 1 秒，期间车必须静止不动

	OLED_Clear();
	OLED_ShowString(1, 1, "ID:");
	OLED_ShowHexNum(1, 4, gyroID, 2);   // 正常显示 68
	OLED_ShowString(2, 1, "ANG:");

	while (1)
	{
		if (flag_10ms)                 // 每 10ms 跑一次
		{
			flag_10ms = 0;
			Control_Tick();             // 循迹：读红外 + PD + 差速
			gyroAngle = MPU6050_GetAngleX100();

			if (++dispCount >= 10)      // 每 100ms 刷一次角度，别拖慢主循环
			{
				int dispAngle;

				dispCount = 0;
				dispAngle = (int)gyroAngle;
				if (gyroAngle > 32767)  dispAngle = 32767;
				if (gyroAngle < -32767) dispAngle = -32767;
				OLED_ShowSignedNum(2, 5, dispAngle, 6);
			}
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
	MPU6050_Tick10ms();   // 每个 10ms 采样并累加，不受主循环刷屏阻塞影响
	flag_10ms = 1;
}
