#include <REGX52.H>
#include "INFRARED.H"

#define LOST_MAX 20  // 连续丢线 20 次(200ms)判定彻底丢线

/**
  * @brief      64 种传感器状态 → 误差(-3~+3) 的查表
  * @note       下标 = (P2>>2)&0x3F；0x3F(全白丢线)在函数里提前 return，表里填 0 占位
  */
static const char code err_table[64] = {
	0, 0, 0, -1, 0, -1, 0, -2, 0, 0, 0, -1, 0, -1, 0, -2,
	0, 0, 0, -1, 0, 0, 0, -2, 0, 0, 0, -1, 0, 0, 0, -3,
	0, 0, 0, 0, 0, 0, 0, -1, 1, 0, 0, 0, 1, 0, 0, -2,
	1, 0, 1, 0, 1, 0, 1, -1, 2, 1, 2, 1, 2, 2, 3, 0
};

/**
  * @brief      红外传感器初始化：P2.7~P2.2 准双向口，读前先写1
  * @param 		无
  * @retval  	无
  */
void Sensor_Init()
{
	P2 |= 0xFC; // 1111 1100  红外传感器 引脚 P2^7~P2^2
}

/**
  * @brief      读六路传感器并查表得到循迹误差
  * @param 		无
  * @retval  	误差(-3~+3)：负=线偏左，正=线偏右，0=居中/丢线
  */
char Sensor_GetError(void)
{
	static char last_error = 0; // 记住上次的误差（全白丢线时保持上次方向）
	static unsigned char lost_cnt = 0; // 连续丢线计数
	unsigned char state;		// 状态
	char error;

	state = (P2 >> 2) & 0x3F; // 明确六位 防止高位混入

	if (state == 0x3F)         // 全白 = 丢线
	{
		if (lost_cnt < LOST_MAX) lost_cnt++;
		if (lost_cnt >= LOST_MAX)
			return ERR_LOST;   // 丢线太久(200ms)：交给控制停车
		return last_error;     // 短暂丢线：保持上次方向
	}

	lost_cnt = 0;              // 重新看到线，计数清零

	error = err_table[state];  // 查表：省掉六路加权和除法
	if (state != 0x00)         // 全黑(压线)返回 0，但不覆盖上次方向
		last_error = error;
	return error;
}
