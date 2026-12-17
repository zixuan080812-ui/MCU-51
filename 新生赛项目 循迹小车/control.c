#include <REGX52.H>
#include "CONTROL.H"
#include "MOTOR.H"
#include "INFRARED.H"

#define BASE 12     // 基础占空比(0~50)
#define KP 2        // 比例系数P
#define KD 1        // 微分系数D
#define TURN_MAX 12 // 转向量上限

unsigned char g_state = ST_LINE;       // 当前元素状态；默认循迹
static char g_last_err = 0;            // 最后一次非零误差，丢线前记下转向方向
static unsigned int g_corner_ticks = 0;// 直角弯硬转找线拍数（10ms/拍）

/**
  * @brief      循迹PD控制
  * @param 		error 即六路加权误差(-6~+6，单位0.5)
  * @retval  	无
  */
void Motor_Control(char error)
{
	static char last_error = 0; // 上次的误差
	char turn_p, turn_d;       // P给出的转向量、D给出的转向量
	char turn, left, right; 

	turn_p = KP * error;                  // P：按当前偏差给转向量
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
  * @brief      10ms 状态机：循迹 PD / 直角弯硬转找线
  * @param 		  无
  * @retval  	  无
  * @note       由主循环每10ms调用一次（Timer1中断只负责采样累加并置 flag_10ms 标志）
  */
void Control_Tick()
{
	char error;

	switch (g_state)
	{
		case ST_LINE:                          // 循迹：读传感器跑 PD，丢线则切直角弯
			error = Sensor_GetError();         // 读六路传感器算误差
			if (error == ERR_LOST)             // 丢线：切到 ST_CORNER 硬转找线
			{
				g_corner_ticks = 0;
				g_state = ST_CORNER;
				break;                         // 当拍不驱动，下一拍进 CORNER 硬转
			}
			if (error != 0) g_last_err = error; // 记住最后一次有效误差方向
			Motor_Control(error);              // PD算完写占空比
			break;

		case ST_CORNER:                        // 直角弯：按丢线前方向硬转找线
			error = Sensor_GetError();         // 每拍试着读一下
			if (error != ERR_LOST)             // 重新见线：回循迹，当拍就正常 PD
			{
				g_state = ST_LINE;
				if (error != 0) g_last_err = error;
				Motor_Control(error);
				break;
			}
			if (g_last_err == 0)               // 无方向信息：不瞎转，直接停
			{
				Motor_Drive(0, 0);
				break;
			}
			if (g_corner_ticks < 150)          // 150拍≈1.5s 超时保护
			{
				if (g_last_err >= 0)           // 上次误差朝正：左轮反转、右轮正转
					Motor_Drive(-10, 20);
				else                           // 上次误差朝负：反方向硬转
					Motor_Drive(20, -10);
				g_corner_ticks++;
			}
			else                               // 超时还没找回：停车
			{
				Motor_Drive(0, 0);
			}
			break;

		default:                               // 兜底：未知状态回循迹
			g_state = ST_LINE;
			break;
	}
}
