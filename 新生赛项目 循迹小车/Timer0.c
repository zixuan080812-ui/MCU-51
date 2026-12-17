#include <REGX52.H>
#include "TIMER0.H"

/**
  * @brief    定时器0初始化 100us@11.0592MHz
  * @param 		无
  * @retval  	无
  * @note     设为高优先级，保证 PWM 节拍不被 Timer1 中断或主循环任务拖延
  */
void Timer0Init(void)		
{
	TMOD &= 0xF0;
	TMOD |= 0x02;		//设置定时器模式2：8位自动重装，周期不漂
	TL0 = 0xA4;		//设置定时初值（256-0xA4=92 周期=100us）
	TH0 = 0xA4;		//自动重装值（和 TL0 相同）
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	ET0=1;          //开定时器0中断
	EA=1;           //开总中断
	PT0=1;          //定时器0为高优先级，可以打断定时器1的10ms中断
}
