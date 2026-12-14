#include <REGX52.H>
#include "CONTROL.H"
#include "MOTOR.H"

#define BASE 8      // 基础占空比(0~50)
#define KP 2        // 比例系数P 可调节转向灵敏性
#define KD 3        // 微分系数D 
#define TURN_MAX 12 // 转向量上限

/**
  * @brief      循迹PD差速控制：由偏差算左右轮占空比，让车追着黑线走
  * @param 		deviation 六路加权偏差(-3~+3)，负=线偏左，正=线偏右
  * @retval  	无
  */

  void Motor_Control(char deviation)
{
	static int last_dev = 0; // 上次的偏差
	int p_term, d_term;      // P项、D项，分开算便于单独调参和看效果
	int turn, left, right; 

	p_term = KP * deviation;              // P项：现在偏了多少
	d_term = KD * (deviation - last_dev); // D项：偏差变化得多快
	last_dev = deviation;                 // 更新"上次"

	turn = p_term + d_term; //转向量

	if (turn > TURN_MAX)  turn = TURN_MAX;  // 限幅
	if (turn < -TURN_MAX) turn = -TURN_MAX;

	left  = BASE - turn; 
	right = BASE + turn;

	if (left < 0)  left = 0;  
	if (left > 50) left = 50;
	if (right < 0)  right = 0;
	if (right > 50) right = 50;

	Motor_Speed((unsigned char)left, (unsigned char)right); // 电机驱动
}
