#include <REGX52.H>
#include "DELAY.h"

/*/**
  * @brief    矩阵键盘读取按键键码
  * @param 		无
	* @retval 	KeyNumber 按下按键的键码值 
  */
unsigned char Matrixkey()
{
	unsigned char KeyNumber=0;
	P1=0xFF;
	P1_7=0;
	while(P1_3==0){Delay(20);while(P1_3==0)Delay(20);KeyNumber=1;}
	while(P1_2==0){Delay(20);while(P1_2==0)Delay(20);KeyNumber=2;}
	while(P1_1==0){Delay(20);while(P1_1==0)Delay(20);KeyNumber=3;}
	while(P1_0==0){Delay(20);while(P1_0==0)Delay(20);KeyNumber=4;}
	P1=0xFF;
	P1_6=0;
	while(P1_3==0){Delay(20);while(P1_3==0)Delay(20);KeyNumber=5;}
	while(P1_2==0){Delay(20);while(P1_2==0)Delay(20);KeyNumber=6;}
	while(P1_1==0){Delay(20);while(P1_1==0)Delay(20);KeyNumber=7;}
	while(P1_0==0){Delay(20);while(P1_0==0)Delay(20);KeyNumber=8;}
	P1=0xFF;
	P1_5=0;
	while(P1_3==0){Delay(20);while(P1_3==0)Delay(20);KeyNumber=9;}
	while(P1_2==0){Delay(20);while(P1_2==0)Delay(20);KeyNumber=10;}
	while(P1_1==0){Delay(20);while(P1_1==0)Delay(20);KeyNumber=11;}
	while(P1_0==0){Delay(20);while(P1_0==0)Delay(20);KeyNumber=12;}
	P1=0xFF;
	P1_4=0;
	while(P1_3==0){Delay(20);while(P1_3==0)Delay(20);KeyNumber=13;}
	while(P1_2==0){Delay(20);while(P1_2==0)Delay(20);KeyNumber=14;}
	while(P1_1==0){Delay(20);while(P1_1==0)Delay(20);KeyNumber=15;}
	while(P1_0==0){Delay(20);while(P1_0==0)Delay(20);KeyNumber=16;}
	
	return KeyNumber;
}
	
