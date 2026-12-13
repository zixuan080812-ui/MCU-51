#include <REGX52.H>
#include "CONTROL.H"
#include "MOTOR.H"

#define BASE 25 // 基础占空比(0~50)
#define KP 6	// 比例系数，跑起来再调

void Motor_Control(char deviation)
{
	int turn, left, right;

	turn = KP * deviation;  
	left = BASE + turn;	 // 线偏左(deviation<0) → 左轮慢
	right = BASE - turn; // → 右轮快 → 左转

	if (left < 0)    //划定上下限
		left = 0;
	if (left > 50)
		left = 50;
	if (right < 0)
		right = 0;
	if (right > 50)
		right = 50;

	Motor_Speed((unsigned char)left, (unsigned char)right);
}