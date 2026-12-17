#ifndef __MPU6050_H__
#define __MPU6050_H__

#define MPU6050_ADDR 0x68 // AD0 接地时的 7 位地址

unsigned char MPU6050_Init(void);
unsigned char MPU6050_ReadID(void);
void MPU6050_ReadGyro(int *gx, int *gy, int *gz);

/* 应用层：零偏校准 + yaw 积分（角度单位 0.01°） */
void MPU6050_CalibrateBias(unsigned char n);
void MPU6050_Tick10ms(void);
long  MPU6050_GetAngleX100(void);
long  MPU6050_GetBiasRaw(void);
void  MPU6050_ResetAngle(void);

#endif
