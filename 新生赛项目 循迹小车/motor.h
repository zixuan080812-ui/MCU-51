#ifndef __MOTOR_H__
#define __MOTOR_H__

void Motor_Init();						 // 初始化
void Motor_Stop();						 // 立即停机：占空比清零并拉低 PWMA/PWMB
void Motor_Drive(char left, char right); // 设置左右轮占空比与转向，-50~50，负=反转

extern volatile unsigned char pwmCount; // PWM 计数器 0~49（Timer0 中断与主循环共享）
extern volatile unsigned char leftPWM;	// 左轮占空比（主循环写、Timer0 中断读）
extern volatile unsigned char rightPWM; // 右轮占空比（主循环写、Timer0 中断读）

#endif
