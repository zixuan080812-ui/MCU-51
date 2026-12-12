#include <REGX52.H>
#include "DELAY.h"

/**
  * @brief    获取独立按键的键码
  * @param 		无
  * @retval  	按下按键的键码 范围 ：0~4
  */
unsigned char key()
{
	unsigned char keynumber=0;
	if(P3_1==0){Delay(20);while(P3_1==0)Delay(20);keynumber=1;}
	if(P3_0==0){Delay(20);while(P3_0==0)Delay(20);keynumber=2;}
	if(P3_2==0){Delay(20);while(P3_2==0)Delay(20);keynumber=3;}
	if(P3_3==0){Delay(20);while(P3_3==0)Delay(20);keynumber=4;}
	
	return keynumber;
}