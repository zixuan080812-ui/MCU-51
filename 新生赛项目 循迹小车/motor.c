#include <REGX52.H>
#include "MOTOR.H"

sbit PWMA = P1 ^ 0; // 左轮 PWM
sbit AIN1 = P1 ^ 2; // 左轮方向脚
sbit AIN2 = P1 ^ 3;

sbit PWMB = P1 ^ 1; // 右轮 PWM
sbit BIN1 = P1 ^ 4; // 右轮方向脚
sbit BIN2 = P1 ^ 5;

unsigned char pwmCount;          // PWM 计数器 0~49
unsigned char leftPWM, rightPWM; // 左右轮占空比

/**
 * @brief     电机初始化：两轮正转，给初始占空比
 * @param 		无
 * @retval  	无
 */
void Motor_Init()
{
	Motor_Drive(12, 12); // 初始：两轮正转、占空比 12
}

/**
 * @brief     电机驱动：设置左右轮方向与速度
 * @param 		left  左轮：正=正转，负=反转，绝对值=占空比(0~50)
 * @param 		right 右轮：正=正转，负=反转，绝对值=占空比(0~50)
 * @retval  	无
 */
void Motor_Drive(char left, char right)
{
	if (left >= 0) { AIN1 = 0; AIN2 = 1; leftPWM = (unsigned char)left; }
	else           { AIN1 = 1; AIN2 = 0; leftPWM = (unsigned char)(-left); }
	if (right >= 0) { BIN1 = 0; BIN2 = 1; rightPWM = (unsigned char)right; }
	else            { BIN1 = 1; BIN2 = 0; rightPWM = (unsigned char)(-right); }
}
