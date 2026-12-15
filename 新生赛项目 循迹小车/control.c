#include <REGX52.H>
#include "CONTROL.H"
#include "MOTOR.H"
#include "INFRARED.H"

#define BASE 12     // 基础占空比(0~50)
#define KP 4        // 比例系数P 可调节转向灵敏性
#define KD 2        // 微分系数D 
#define TURN_MAX 12 // 转向量上限

/**
  * @brief      循迹PD差速控制：由误差算左右轮占空比，让车追着黑线走
  * @param 		error 六路加权误差(-3~+3)，负=线偏左，正=线偏右
  * @retval  	无
  */
void Motor_Control(char error)
{
	static char last_error = 0; // 上次的误差
	char turn_p, turn_d;       // P给出的转向量、D给出的转向量
	char turn, left, right; 

	turn_p = KP * error;                  // P：现在偏了多少
	turn_d = KD * (error - last_error);   // D：误差变化得多快
	last_error = error;                   // 更新"上次"

	turn = turn_p + turn_d; // 总转向量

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

/**
  * @brief      10ms：读一次传感器，跑一次PD
  * @param 		无
  * @retval  	无
  * @note       由主循环每10ms调用一次（Timer1中断只置 flag_10ms 标志）
  */
void Control_Tick()
{
	char error;

	error = Sensor_GetError(); // 读六路传感器算误差
	if (error == ERR_LOST)    // 连续丢线太久：停车等待找回
	{
		Motor_Speed(0, 0);
		return;
	}
	Motor_Control(error);      // PD算完写占空比
}
