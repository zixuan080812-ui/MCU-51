#include <REGX52.H>
#include "INFRARED.H"

#define LOST_MAX 20 // 连续丢线 20 次(200ms)判定彻底丢线

/**
 * @brief      64 种传感器状态 → 误差(-6~+6，单位0.5) 的查表
 * @note       下标 = (P2>>2)&0x3F；0x3F(全白丢线)在函数里提前 return，表里填 0 占位
 *            值 = 压线探头权重[3,2,1,-1,-2,-3]的平均值 ×2(四舍五入)，精度 0.5
 */
const char code err_table[64] = {
	0, -1, -1, -3, 0, -2, -2, -4, 0, -1, -1, -3, 0, -2, -1, -5,
	1, -1, 0, -2, 1, -1, -1, -4, 2, 0, 1, -2, 1, -1, 0, -6,
	1, 0, 1, -1, 1, -1, 0, -3, 2, 1, 1, -1, 2, 0, 1, -4,
	3, 1, 2, 0, 3, 1, 2, -2, 4, 3, 4, 2, 5, 4, 6, 0};

/**
 * @brief       红外传感器初始化
 * @param 		无
 * @retval  	无
 */
void Sensor_Init()
{
	P2 |= 0xFC; // 1111 1100  红外传感器 引脚 P2^7~P2^2
}

/**
 * @brief      读六路传感器并查表得到循迹误差
 * @param 	   无
 * @retval     误差(-6~+6，单位0.5)：正=线偏左(bit0在最左)，负=线偏右(bit5在最右)，0=居中；丢线时返回上次非零误差或 ERR_LOST
 */
char Sensor_GetError(void)
{
	static char last_dir = 0;		   // 记住最后一次非零误差的方向（丢线时优先用它）
	static unsigned char lost_cnt = 0; // 连续丢线计数
	unsigned char state;			   // 六路电平组合，bit0~bit5 对应最左~最右
	char error;

	state = (P2 >> 2) & 0x3F; // 明确六位 防止高位混入

	if (state == 0x3F) // 全白 即丢线时
	{
		if (lost_cnt < LOST_MAX)
			lost_cnt++;
		if (lost_cnt >= LOST_MAX)
			return ERR_LOST; // 丢线太久：返回 ERR_LOST 交给状态机处理
		return last_dir;	 // 短暂丢线：保持最后一次看到线的方向
	}

	lost_cnt = 0; // 重新看到线，计数清零

	error = err_table[state]; // 查表 获取误差
	
	if (error != 0)
		last_dir = error; // 记下最后一次非零方向
	return error;
}
