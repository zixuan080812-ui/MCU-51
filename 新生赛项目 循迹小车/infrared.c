#include <REGX52.H>
#include "INFRARED.H"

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
  * @brief      读六路传感器并加权计算循迹偏差
  * @param 		无
  * @retval  	偏差(-3~+3)：负=线偏左，正=线偏右，0=居中/丢线
  */
char Sensor_GetDeviation(void)
{
	static char last_error = 0; // 记住上次的偏差（全白 全黑时用 仅为直线出现断路适用 或 丢线时都先保持上次方向）
	unsigned char state;		// 状态
	char sum = 0, cnt = 0;      
	char err;                  

	state = (P2 >> 2) & 0x3F; //  明确六位 防止高位混入

	if (state == 0x00) 
		return 0;	   
	if (state == 0x3F) 
		return last_error;

	// 加权平均：哪一路压黑(bit=0)，就按它的位置权重累加（左负右正）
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

	err = sum / cnt;       // 加权平均，整数除法截断小数
	last_error = err; // 记录上次的偏差
	return err;
}