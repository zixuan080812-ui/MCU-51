#include <REGX52.H>
#include "DELAY.h"
#include "UART.h"
unsigned char sec=0;

void UART_Init()		//4800bps@11.0592MHz
{
	SCON=0x40;
	PCON=0x80;
	TMOD &= 0x0F;		//设置定时器模式
	TMOD |= 0x20;		//设置定时器模式
	TL1=0xF4;				//设定定时初值
	TH1=0xF4;				//设定定时器重装值
	ET1 = 0;		//禁止定时器1中断
	TR1 = 1;		//启动定时器1
}

void UART_SendByte(unsigned char byte)
	{
		SBUF=byte;
		while(TI==0);
		TI=0;
	}
void main()
{
	UART_Init();
	while(1)
	{
			UART_SendByte(sec);
			sec++;
		  Delay(1000);
	}
}