#include <REGX52.H>
#include "TIMER1.H"

/**
  * @brief    定时器1初始化 10ms@11.0592MHz
  * @param 		无
  * @retval  	无
  * @note     定时器0的100us中断专管PWM（高优先级）；定时器1的10ms中断只置节拍标志（低优先级）
  *           主循环看到 flag_10ms 才跑一次 Control_Tick，中断里不再做 PID 计算
  */
void Timer1Init(void)
{
	TMOD &= 0x0F;		// 清掉定时器1的4位，不动定时器0
	TMOD |= 0x10;		// 定时器1设为模式1（16位定时）
	TH1 = 0xDC;			// 10ms初值高字节
	TL1 = 0x00;			// 10ms初值低字节
	TF1 = 0;			// 清除TF1标志
	TR1 = 1;			// 定时器1开始计时
	ET1 = 1;			// 开定时器1中断
	EA = 1;				// 开总中断
	PT1 = 0;			// 定时器1低优先级，让PWM可以打断它
}
