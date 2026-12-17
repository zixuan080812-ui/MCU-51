#include <REGX52.H>
#include "MOTOR.H"

sbit PWMA = P1 ^ 0;
sbit AIN1 = P1 ^ 2;
sbit AIN2 = P1 ^ 3;

sbit PWMB = P1 ^ 1;
sbit BIN1 = P1 ^ 4;
sbit BIN2 = P1 ^ 5;

volatile unsigned char pwmCount;			// PWM 计数器 0~49
volatile unsigned char leftPWM, rightPWM; // 左右轮占空比
/**
 * @brief      电机初始化：方向脚全部拉低，停机
 */
void Motor_Init()
{
	AIN1 = 0;
	AIN2 = 0;
	BIN1 = 0;
	BIN2 = 0;
	Motor_Stop();
}

/**
 * @brief      立即停机：占空比清零并拉低 PWMA/PWMB
 */
void Motor_Stop(void)
{
	leftPWM = 0;
	rightPWM = 0;
	PWMA = 0;
	PWMB = 0;
}

/**
 * @brief      设置左右轮占空比与转向
 * @param 		left  左轮占空比(-50~50，负=反转)
 * @param 		right 右轮占空比(-50~50，负=反转)
 * @retval  	无
 */

void Motor_Drive(char left, char right)
{
	if (left >= 0)
	{
		AIN1 = 0;
		AIN2 = 1;
		leftPWM = (unsigned char)left;
	}
	else
	{
		AIN1 = 1;
		AIN2 = 0;
		leftPWM = (unsigned char)(-left);
	}
	if (right >= 0)
	{
		BIN1 = 0;
		BIN2 = 1;
		rightPWM = (unsigned char)right;
	}
	else
	{
		BIN1 = 1;
		BIN2 = 0;
		rightPWM = (unsigned char)(-right);
	}
}
