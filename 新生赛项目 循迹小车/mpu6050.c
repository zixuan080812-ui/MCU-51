#include <REGX52.H>
#include <INTRINS.H>
#include "MPU6050.H"

sbit SCL = P3 ^ 6;
sbit SDA = P3 ^ 7;

/**
 * @brief  I2C 位延时：让 SCL/SDA 电平保持一小段时间，时序留余量
 */
static void I2C_Delay(void)
{
	_nop_();
}

/**
 * @brief  软件 I2C 起始信号：SCL 高时 SDA 由高变低
 */
static void I2C_Start(void)
{
	SDA = 1;
	I2C_Delay();
	SCL = 1;
	I2C_Delay();
	SDA = 0;
	I2C_Delay();
	SCL = 0;
	I2C_Delay();
}

/**
 * @brief  软件 I2C 停止信号：SCL 高时 SDA 由低变高
 */
static void I2C_Stop(void)
{
	SDA = 0;
	I2C_Delay();
	SCL = 1;
	I2C_Delay();
	SDA = 1;
	I2C_Delay();
}

/**
 * @brief  软件 I2C 写一个字节（高位先发），并读第 9 拍的应答
 * @param  dat 要发送的字节
 * @retval 1=从机应答(ACK)，0=无应答
 */
static unsigned char I2C_WriteByte(unsigned char dat)
{
	unsigned char i;
	unsigned char ack;

	for (i = 0; i < 8; i++)
	{
		SDA = (dat & 0x80) ? 1 : 0; // 先发最高位
		dat <<= 1;
		I2C_Delay();
		SCL = 1; // 时钟高电平期间数据被采样
		I2C_Delay();
		SCL = 0;
		I2C_Delay();
	}
	SDA = 1; // 释放 SDA，让从机拉低应答
	I2C_Delay();
	SCL = 1; // 第 9 拍：主机给时钟，读从机有没有拉低 SDA
	I2C_Delay();
	ack = (SDA == 0) ? 1 : 0; // 拉低=应答
	SCL = 0;
	I2C_Delay();
	return ack;
}

/**
 * @brief  软件 I2C 读一个字节（高位先到）
 * @param  ack 1=读完发应答(ACK，继续读下一个)，0=发非应答(NACK，读完最后一字节)
 * @retval 读到的字节
 */
static unsigned char I2C_ReadByte(unsigned char ack)
{
	unsigned char i, dat = 0;

	SDA = 1; // 释放 SDA 交给从机驱动
	I2C_Delay();
	for (i = 0; i < 8; i++)
	{
		SCL = 1;
		I2C_Delay();
		dat <<= 1;
		if (SDA) dat |= 0x01;
		SCL = 0;
		I2C_Delay();
	}
	// 第 9 个时钟：告诉从机还要不要继续发下一个字节
	if (ack) SDA = 0; // 应答：拉低 SDA
	else     SDA = 1; // 非应答：保持高
	I2C_Delay();
	SCL = 1;
	I2C_Delay();
	SCL = 0;
	I2C_Delay();
	SDA = 1;          // 释放 SDA，避免影响停止信号
	I2C_Delay();
	return dat;
}

/**
 * @brief  向 MPU6050 指定寄存器写一个字节
 * @retval 1=地址、寄存器、数据都收到应答；0=中途无应答
 */
static unsigned char MPU6050_WriteReg(unsigned char reg, unsigned char dat)
{
	unsigned char ok;

	I2C_Start();
	ok  = I2C_WriteByte((MPU6050_ADDR << 1) | 0); // 写
	ok &= I2C_WriteByte(reg);
	ok &= I2C_WriteByte(dat);
	I2C_Stop();
	return ok;
}

/**
 * @brief  从 MPU6050 指定寄存器连续读 len 个字节
 */
static void MPU6050_ReadRegs(unsigned char reg, unsigned char *buf, unsigned char len)
{
	unsigned char i;

	I2C_Start();
	I2C_WriteByte((MPU6050_ADDR << 1) | 0); // 写寄存器地址
	I2C_WriteByte(reg);
	I2C_Start(); // 重复起始
	I2C_WriteByte((MPU6050_ADDR << 1) | 1); // 读
	for (i = 0; i < len; i++)
		buf[i] = I2C_ReadByte(i < len - 1); // 前面字节发 ACK，最后一个发 NACK
	I2C_Stop();
}

/**
 * @brief  粗略毫秒延时：只给上电稳定和零偏采样间隔用，不要求精确
 */
static void MPU6050_DelayMs(unsigned char ms)
{
	unsigned char i;

	while (ms--)
	{
		for (i = 0; i < 100; i++)
		{
			_nop_(); _nop_(); _nop_(); _nop_(); _nop_(); _nop_(); _nop_(); _nop_();
		}
	}
}

/**
 * @brief  初始化：唤醒芯片并设置量程
 * @retval 1=两次配置都收到应答；0=有写入无应答
 */
unsigned char MPU6050_Init(void)
{
	unsigned char ok;

	ok  = MPU6050_WriteReg(0x6B, 0x00); // 退出休眠
	ok &= MPU6050_WriteReg(0x1B, 0x00); // 陀螺仪 ±250°/s
	MPU6050_DelayMs(100);               // 等陀螺仪起振稳定后再采样，留足余量
	return ok;
}

/**
 * @brief  读 WHO_AM_I(0x75)，正常应返回 0x68
 */
unsigned char MPU6050_ReadID(void)
{
	unsigned char id;

	MPU6050_ReadRegs(0x75, &id, 1);
	return id;
}

/**
 * @brief  读三轴角速度原始值
 * @param  gx,gy,gz 输出：X/Y/Z 轴角速度（16 位有符号）
 */
void MPU6050_ReadGyro(int *gx, int *gy, int *gz)
{
	unsigned char buf[6];

	MPU6050_ReadRegs(0x43, buf, 6); // GYRO_XOUT_H 起连续 6 字节
	*gx = (int)((buf[0] << 8) | buf[1]);
	*gy = (int)((buf[2] << 8) | buf[3]);
	*gz = (int)((buf[4] << 8) | buf[5]);
}

/* ==================== 应用层：零偏校准 + yaw 角度积分 ==================== */
/*
 * 给 45° 断路、避障定向、返航掉头共用：
 *  - 角速度 raw 减去上电静止采到的零偏 bias，才是真实转动量；
 *  - yaw 角 = 角速度对时间积分；51 无硬件浮点，角度用 long 存，单位 0.01°；
 *  - 哪个轴当 yaw 由安装姿态决定：平贴绕 Z、竖贴换 X/Y。这里默认 Z，
 *    装车后实测「原地转 90° 读数是否约 9000」，不对再改 GYRO_YAW_AXIS；
 *  - 积分必然漂：元素动作前、压线时调 MPU6050_ResetAngle() 清零重来。
 */

#define GYRO_SENS       131      /* ±250°/s 档灵敏度：131 LSB/(°/s)，对应 Init 里 0x1B=0x00 */
#define GYRO_DT_MS      10       /* 采样积分周期(ms)；挂在 Timer1 的 10ms 中断上 */
#define GYRO_YAW_AXIS   2        /* 0=X,1=Y,2=Z；平贴用 Z，竖装实测后改 */

static long g_gyro_bias[3] = {0, 0, 0};
static long g_angle_acc = 0;     /* 角速度累加器 Σ(rate×dt_ms)，读角度时再除 1310 得 0.01° */
static unsigned char g_gyro_ready = 0;  /* 校准完成前不采样、不积分 */

/**
 * @brief  上电静止时校准零偏：采 n 次取平均，芯片必须放平不动
 * @param  n 采样次数（100~200 次，配合采样周期约 1~2 秒）
 */
void MPU6050_CalibrateBias(unsigned char n)
{
	long sx = 0, sy = 0, sz = 0;
	int gx, gy, gz;
	unsigned char i;

	for (i = 0; i < n; i++)
	{
		MPU6050_ReadGyro(&gx, &gy, &gz);
		sx += gx;
		sy += gy;
		sz += gz;
		if (i < n - 1) MPU6050_DelayMs(10);   // 每 10ms 采一次：n=100 约 1 秒
	}
	g_gyro_bias[0] = sx / n;
	g_gyro_bias[1] = sy / n;
	g_gyro_bias[2] = sz / n;

	g_angle_acc = 0;        /* 校准完成后从 0 开始积分 */
	g_gyro_ready = 1;
}

/**
 * @brief  10ms 节拍采样一次：读 yaw 轴原始值 → 减零偏 → 累加
 *         在 Timer1 中断里每 GYRO_DT_MS 毫秒调一次，不受主循环其他耗时任务阻塞影响。
 *         这里只做乘加，不做除法：角度增量(0.01°) = rate × dt_ms / 1310，
 *         把分子累加起来，主循环读角度时再一次性除。
 */
void MPU6050_Tick10ms(void)
{
	unsigned char buf[2];
	int raw;

	if (!g_gyro_ready) return;   /* 校准完成前不采样、不积分 */

	MPU6050_ReadRegs((unsigned char)(0x43 + GYRO_YAW_AXIS * 2), buf, 2);
	raw = (int)((buf[0] << 8) | buf[1]);
	g_angle_acc += ((long)raw - g_gyro_bias[GYRO_YAW_AXIS]) * GYRO_DT_MS;
}

/**
 * @brief  读当前 yaw 角，单位 0.01°（4500 = 45°）
 */
long MPU6050_GetAngleX100(void)
{
	long acc;

	ET1 = 0;                 /* 关 Timer1 中断：读 32 位累加器时不让 Tick10ms 插进来改写（防撕裂读） */
	acc = g_angle_acc;
	ET1 = 1;
	return acc / (GYRO_SENS * GYRO_DT_MS);
}

/**
 * @brief  读当前 yaw 轴的零偏（原始 LSB），仅供调试观察（当前主流程未调用）
 */
long MPU6050_GetBiasRaw(void)
{
	return g_gyro_bias[GYRO_YAW_AXIS];
}

/**
 * @brief  角度清零：压线、元素动作前调用，压住积分漂移
 */
void MPU6050_ResetAngle(void)
{
	g_angle_acc = 0;
}
