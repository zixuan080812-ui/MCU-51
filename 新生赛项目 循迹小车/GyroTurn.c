#include "MPU6050.h"
#include "MOTOR.h"

/* ==================== 陀螺仪原地转向（180° 掉头等元素共用） ==================== */
#define TURN_SPEED    15     // 原地转时两轮占空比(0~50)，先保守，实测再调
#define TURN_TOL      150    // 到位容差 1.5°（0.01°单位），留点余量防在目标附近抖
#define TURN_TIMEOUT  300    // 超时拍数：300×10ms=3s，转不动或陀螺仪没读数就停车保护
#define TURN_POS_L    (-TURN_SPEED)  // 朝 yaw 正方向转时左轮占空比(负=反转)
#define TURN_POS_R    (TURN_SPEED)   // 朝 yaw 正方向转时右轮占空比(正=正转)
/* 若实测两轮转向与 yaw 读数方向相反，把上面 TURN_POS_L / TURN_POS_R 的符号对调即可 */

static char g_turn_on = 0;         // 1=正在转向
static long g_turn_target = 0;     // 目标角，0.01°单位
static unsigned int g_turn_ticks = 0;

/**
  * @brief  开始原地转向：先清 yaw 角度，再记下目标
  * @param  target 目标角，0.01°单位；+18000=正向180°，-18000=反向180°
  */
void GyroTurn_Start(long target)
{
	MPU6050_ResetAngle();
	g_turn_target = target;
	g_turn_ticks = 0;
	g_turn_on = 1;
}

/**
  * @brief  转向节拍：主循环每10ms调一次（转的时候不跑循迹PD）
  * @retval 1=已到位或超时停车；0=还在转
  */
unsigned char GyroTurn_Tick(void)
{
	long err;

	if (!g_turn_on) return 1;

	err = g_turn_target - MPU6050_GetAngleX100();   // 还差多少度（0.01°单位）

	if (err <= TURN_TOL && err >= -TURN_TOL)       // 到位：停车
	{
		g_turn_on = 0;
		Motor_Drive(0, 0);
		return 1;
	}
	if (++g_turn_ticks >= TURN_TIMEOUT)            // 超时：停车保护，别一直打转
	{
		g_turn_on = 0;
		Motor_Drive(0, 0);
		return 1;
	}

	if (err > 0)   // 角度不够，朝 yaw 正方向转
	{
		Motor_Drive(TURN_POS_L, TURN_POS_R);
	}
	else           // 转过了，朝反方向修正
	{
		Motor_Drive(-TURN_POS_L, -TURN_POS_R);
	}
	return 0;
}

/**
  * @brief  查询是否正在转向
  */
unsigned char GyroTurn_IsBusy(void)
{
	return (unsigned char)g_turn_on;
}
