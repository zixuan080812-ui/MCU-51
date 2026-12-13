#include <REGX52.H>
#include "INFRARED.H"

void Sensor_Init()
{
	P2 |= 0xFC; // 1111 1100  红外传感器 引脚 P2^2~P2^7
}

char Sensor_GetError(void)
{
	static char last_error = 0; // 记住上次的偏差（全白/全黑时用）
	unsigned char state;		// 状态
	char sum = 0, cnt = 0, err; // 号码牌之和、举牌人数、算出的偏差

	s = (P2 >> 2) & 0x3F; // 六只眼睛看脚下

	if (state == 0x3F || state == 0x00) // 全白丢线 / 全黑十字
		return last_error;				// 用上次的，别乱跳

	if ((state & 0x20) == 0)
	{
		sum -= 3;
		cnt++;
	} // 最左  加权平均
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
	if ((state & 0x01) == 0)
	{
		sum += 3;
		cnt++;
	} // 最右

	err = sum / cnt;
	last_error = err; // 记下来，备用
	return err;		  // 把偏差交回去
}