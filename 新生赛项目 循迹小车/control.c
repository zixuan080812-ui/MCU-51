#include <REGX52.H>
#include "CONTROL.H"
#include "MOTOR.H"
#include "INFRARED.H"

#define BASE 12     // 基础占空比(0~50)
#define KP 2        // 比例系数P
#define KD 1        // 微分系数D
#define TURN_MAX 12 // 转向量上限

/**
  * @brief    循迹PD控制
  * @param 		error 即六路加权误差(-6~+6，单位0.5)
  * @retval  	无
  */
void Motor_Control(char error)
{
	static char last_error = 0; // 上次的误差
	char turn_p, turn_d;       // P给出的转向量、D给出的转向量
	char turn, left, right; 

	turn_p = KP * error;                  // P：现在偏了多少
	turn_d = KD * (error - last_error);   // D：误差变化得多快
	if (turn_d > 4)  turn_d = 4;           // D项限幅
	if (turn_d < -4) turn_d = -4;
	last_error = error;                   // 更新last_error

	turn = turn_p + turn_d; // 总转向量

	if (turn > TURN_MAX)  turn = TURN_MAX;  // 限幅
	if (turn < -TURN_MAX) turn = -TURN_MAX;

	left  = BASE - turn; 
	right = BASE + turn;

	if (left < -50)  left = -50;
	if (left > 50)   left = 50;
	if (right < -50) right = -50;
	if (right > 50)  right = 50;

	Motor_Drive(left, right); 
}

/**
  * @brief      10ms：读一次传感器，跑一次PD
  * @param 		  无
  * @retval  	  无
  * @note       由主循环每10ms调用一次（Timer1中断只置 flag_10ms 标志）
  */
void Control_Tick()
{
	char error;

	error = Sensor_GetError(); // 读六路传感器算误差
	if (error == ERR_LOST)    // 连续丢线太久：停车等待找回
	{
		Motor_Drive(0, 0);
		return;
	}
	Motor_Control(error);      // PD算完写占空比
}
