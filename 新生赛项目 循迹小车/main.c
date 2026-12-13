#include <REGX52.H>
#include "OLED.h"
#include "TIMER0.h"
#include "MOTOR.h"
#include "INFRARED.H"
#include "CONTROL.H"

unsigned char dat;

/**
  * @brief      主函数：初始化各模块后进入循迹闭环
  * @param 		无
  * @retval  	无
  */
void main()
{
	char deviation; // 当前循迹偏差(-3~+3)

	Timer0Init(); // 定时器0：100us节拍，驱动软件PWM
	Motor_Init(); // 电机初始化：设方向脚、初始占空比
	Sensor_Init(); // 红外传感器初始化
	//OLED_Init(); // OLED初始化(调试时先注释，刷屏会拖慢主循环)

	while (1)
	{
		deviation = Sensor_GetDeviation(); // 读六路传感器算偏差
		//OLED_ShowSignedNum(1, 1, deviation, 1); // 显示偏差(调试用)
		Motor_Control(deviation); // 由偏差算差速，让车追线
	}
}

/**
  * @brief      定时器0中断：100us重装初值并刷新PWM
  * @param 		无
  * @retval  	无
  */
void Timer_0Routine() interrupt 1 // 中断函数 100us
{
	TL0 = 0xA4;
	TH0 = 0xFF;
	Motor_PWM(); // 按占空比翻PWMA/PWMB
}
