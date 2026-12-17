#ifndef __CONTROL_H__
#define __CONTROL_H__

void Motor_Control(char error);   //循迹 PD 控制：按误差算转向量，限幅后写左右轮占空比
void Control_Tick(void);          // 10ms 状态机节拍：循迹 PD / 直角弯硬转找线（主循环调用

// 循迹状态编号
#define ST_LINE     0   // 正常循迹
#define ST_CORNER   1   // 直角弯 硬转找线（丢线后进入，150拍超时停车）
#define ST_CIRCLE   2   // 预留占位，暂未实现
#define ST_GAP      3   // 预留占位，暂未实现
#define ST_AVOID    4   // 预留占位，暂未实现
#define ST_STOP     5   // 预留占位，暂未实现
#define ST_RETURN   6   // 预留占位，暂未实现

#endif 
