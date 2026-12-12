#include <REGX52.H>
#include "INFRARED.H"

void Sensor_Init()
{
	P2 |= 0xFC;        //1111 1100  红外传感器 引脚 P2^2~P2^7
}

char Sensor_GetError();
{
	return P2>>2 ;                
}