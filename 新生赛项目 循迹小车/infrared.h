#ifndef __INFRARED_H__
#define __INFRARED_H__

#define ERR_LOST 100  // 连续丢线超过 LOST_MAX(200ms) 时返回的误差码，交给状态机处理

void Sensor_Init();        /* 初始化 */
char Sensor_GetError();    /* 读六路传感器并查表得误差：-6~+6（单位0.5），正=线偏左，负=线偏右，0=居中；丢线返回上次非零误差或 ERR_LOST */

#endif
