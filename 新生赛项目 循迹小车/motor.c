#include <REGX52.H>
#include "MOTOR.H"

sbit PWMA = P1 ^ 0;
sbit AIN1 = P1 ^ 2;
sbit AIN2 = P1 ^ 3;

sbit PWMB = P1 ^ 1;
sbit BIN1 = P1 ^ 4;
sbit BIN2 = P1 ^ 5;

unsigned char pwmCount;			// PWM 计数器 0~49
unsigned char leftPWM, rightPWM; // 左右轮占空比
/**
 * @brief      电机初始化：设方向脚为正转，给初始占空比
 * @param 		无
 * @retval  	无
 */
void Motor_Init()
{
	AIN1 = 0;
	AIN2 = 1;
	BIN1 = 0;
	BIN2 = 1;
	Motor_Drive(12, 12); // 初始两轮占空比
}

/**
 * @brief      设置直流电机左右轮的空占比 即速度
 * @param 		left  左轮占空比(0~50)
 * @param 		right 右轮占空比(0~50)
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
