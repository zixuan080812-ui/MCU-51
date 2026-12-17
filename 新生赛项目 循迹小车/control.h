#ifndef __CONTROL_H__
#define __CONTROL_H__

void Motor_Control(char error);

void Control_Tick(void);

/* ===== 元素状态编号（阶段0只用 ST_LINE，其余先占位） ===== */
#define ST_LINE     0
#define ST_CORNER   1
#define ST_CIRCLE   2
#define ST_GAP      3
#define ST_AVOID    4
#define ST_STOP     5
#define ST_RETURN   6

#endif 
