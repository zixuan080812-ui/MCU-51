#ifndef __MOTOR_H__
#define __MOTOR_H__

void Motor_Init();
void Motor_Drive(char left, char right);

extern unsigned char pwmCount;   // PWM 计数器 0~49
extern unsigned char leftPWM; // 左轮占空比
extern unsigned char rightPWM; // 右轮占空比

#endif 
