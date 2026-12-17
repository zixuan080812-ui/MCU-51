#ifndef __MPU6050_H__
#define __MPU6050_H__

#define MPU6050_ADDR 0x68 // AD0 接地时的 7 位地址

unsigned char MPU6050_Init(void);                   // 初始化 
unsigned char MPU6050_ReadID(void);                 // 读 WHO_AM_I，正常返回 0x68 
void MPU6050_ReadGyro(int *gx, int *gy, int *gz);   // 读三轴角速度原始值 

/* 应用层：零偏校准 + yaw 积分（角度单位 0.01°） */
void MPU6050_CalibrateBias(unsigned char n);   /* 上电静止校准零偏：采 n 次取平均 */
void MPU6050_Tick10ms();                   /* 每 10ms 采样一次：减零偏后累加角度 */
long  MPU6050_GetAngleX100();              /* 读当前 yaw 角，单位 0.01°（4500=45°） */
long  MPU6050_GetBiasRaw();                /* 读 yaw 轴零偏原始 LSB，仅供调试观察 */
void  MPU6050_ResetAngle(void);                /* 角度清零，元素动作前调用 */

#endif
