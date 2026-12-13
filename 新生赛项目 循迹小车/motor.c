#include <REGX52.H>
#include "MOTOR.H"

sbit PWMA=P1^0;   //左轮
sbit AIN1=P1^2;
sbit AIN2=P1^3;

sbit PWMB=P1^1;   //右轮
sbit BIN1=P1^4;
sbit BIN2=P1^5;

unsigned char cnt; 
unsigned char dutyL , dutyR;
/**
  * @brief      设置直流电机正转
  * @param 		PWMA PWMB的占空比
  * @retval  	无
  */
void Motor_Init() 
{
	AIN1=0;
	AIN2=1;
	BIN1=0;
	BIN2=1;
	Motor_Speed(25,25);
}

/**
  * @brief      设置步进电机左右轮的空占比 即速度
  * @param 		左右轮的空占比
  * @retval  	左右轮的空占比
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