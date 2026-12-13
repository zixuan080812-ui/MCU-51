#include <REGX52.H>
#include "CONTROL.H"
#include "MOTOR.H"

#define BASE 8 // 基础占空比(0~50)
#define KP 2   // 比例系数P 可调节转向灵敏性

/**
  * @brief      循迹差速控制：由偏差算左右轮占空比，让车追着黑线走
  * @param 		deviation 六路加权偏差(-3~+3)，负=线偏左，正=线偏右，0=居中
  * @retval  	无
  */

  void Motor_Control(char deviation)
{
	int turn, left, right; 

	turn = KP * deviation; // 偏差放大成转向力度

	left  = BASE + turn; // 线偏左(turn<0)→左轮慢、右轮快→左转追线
	right = BASE - turn;

	if (left < 0)  left = 0;  
	if (left > 50) left = 50;
	if (right < 0)  right = 0;
	if (right > 50) right = 50;

	Motor_Speed((unsigned char)left, (unsigned char)right); // 交给电机驱动层
}
