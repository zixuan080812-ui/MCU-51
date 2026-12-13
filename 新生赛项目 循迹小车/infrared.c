#include <REGX52.H>
#include "INFRARED.H"

void Sensor_Init()
{
	P2 |= 0xFC; // 1111 1100  红外传感器 引脚 P2^7~P2^2
}

char Sensor_GetDeviation(void)
{
	static char last_error = 0; // 记住上次的偏差（全白 全黑时用 仅为直线出现断路适用 或 丢线时都先保持上次方向）
	unsigned char state;		// 状态
	char sum = 0, cnt = 0;
	char err;

	state = (P2 >> 2) & 0x3F; //  明确六位 防止高位混入

	if (state == 0x00) // 全白 = 丢线了
		return 0;	   // 回正直行找线，不再猛冲加速
	if (state == 0x3F) // 全黑 = 横向线/T型停车
		return last_error;
		
	if ((state & 0x20) == 0) // 最左 加权平均 通过按位与 进行逐位计算
	{
		sum -= 3;
		cnt++;
	}
	if ((state & 0x10) == 0)
	{
		sum -= 2;
		cnt++;
	}
	if ((state & 0x08) == 0)
	{
		sum -= 1;
		cnt++;
	}
	if ((state & 0x04) == 0)
	{
		sum += 1;
		cnt++;
	}
	if ((state & 0x02) == 0)
	{
		sum += 2;
		cnt++;
	}
	if ((state & 0x01) == 0) // 最右
	{
		sum += 3;
		cnt++;
	}

	err = sum / cnt;
	last_error = err; // 记录上次的偏差
	return err;
}