#ifndef __GYROTURN_H__
#define __GYROTURN_H__

/* 陀螺仪原地转向：180° 掉头等元素共用，角度来自 MPU6050 */
void GyroTurn_Start(long target);      /* 清角度、记下目标角(0.01°单位) */
unsigned char GyroTurn_Tick(void);     /* 每10ms调一次；1=到位/已停，0=还在转 */
unsigned char GyroTurn_IsBusy(void);   /* 1=正在转 */

#endif
