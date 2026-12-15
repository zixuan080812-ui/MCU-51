#ifndef __MOTOR_H__
#define __MOTOR_H__

void Motor_Init();
void Motor_Speed(unsigned char left,unsigned char right);

extern unsigned char cnt;    // PWM 计数器 0~50
extern unsigned char dutyL;  // 左轮占空比
extern unsigned char dutyR;  // 右轮占空比

#endif 