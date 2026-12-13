#include <REGX52.H>
#include "MOTOR.H"

sbit PWMA=P1^0;   //左轮 PWM
sbit AIN1=P1^2;   //左轮方向脚
sbit AIN2=P1^3;

sbit PWMB=P1^1;   //右轮 PWM
sbit BIN1=P1^4;   //右轮方向脚
sbit BIN2=P1^5;

unsigned char cnt;          // PWM 计数器 0~50
unsigned char dutyL , dutyR; // 左右轮占空比
/**
  * @brief      电机初始化：设方向脚为正转，给初始占空比
  * @param 		无
  * @retval  	无
  */
void Motor_Init() 
{
	AIN1=0;   // 左轮正转
	AIN2=1;
	BIN1=0;   // 右轮正转
	BIN2=1;
	Motor_Speed(8,8); // 初始两轮占空比
}

/**
  * @brief      设置直流电机左右轮的空占比 即速度
  * @param 		left  左轮占空比(0~50)
  * @param 		right 右轮占空比(0~50)
  * @retval  	无
  */
void Motor_Speed(unsigned char left,unsigned char right)
{
	dutyL = left;  
	dutyR = right;
}

/**
  * @brief      设置PWMA PWMB
  * @param 		无
  * @retval  	无
  */
void Motor_PWM()
{
	cnt++;
	cnt %= 51;       
	if(cnt > dutyL)  
		PWMA = 0;
	else
		PWMA = 1;
	if(cnt > dutyR)
		PWMB = 0;
	else
		PWMB = 1;

}