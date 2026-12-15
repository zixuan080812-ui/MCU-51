#ifndef __INFRARED_H__
#define __INFRARED_H__

#define ERR_LOST 100  // 连续丢线超：判定彻底丢线，需要停车

void Sensor_Init();
char Sensor_GetError();

#endif
