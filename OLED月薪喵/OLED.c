
#include <REGX52.H>
#include <INTRINS.H>
#include "OLED.h"
#include "OLED_Font.h"

//引脚配置：
sbit OLED_SCL = P2^1;
sbit OLED_SDA = P2^0;

//模块地址：0x3C<<1=0x78，0x3D<<1=0x7A，Init 自动识别
static unsigned char OLED_Addr = 0x78;

/**  * @brief  I2C 延时  * @param  无  * @retval 无  */
static void I2C_Delay(void)
{
	_nop_();
}

/**  * @brief  I2C 起始信号  * @param  无  * @retval 无  */
static void I2C_Start(void)
{
	OLED_SDA = 1;
	OLED_SCL = 1;
	I2C_Delay();
	OLED_SDA = 0;
	I2C_Delay();
	OLED_SCL = 0;
}

/**  * @brief  I2C 停止信号  * @param  无  * @retval 无  */
static void I2C_Stop(void)
{
	OLED_SDA = 0;
	I2C_Delay();
	OLED_SCL = 1;
	I2C_Delay();
	OLED_SDA = 1;
	I2C_Delay();
}

/**  * @brief  I2C 发送一个字节并读应答  * @param  Byte 要发送的字节  * @retval 1=应答，0=无应答  */
static unsigned char I2C_SendByte(unsigned char Byte)
{
	unsigned char i, Ack, Mask;
	Mask = 0x80;
	for(i = 0; i < 8; i++)
	{
		if(Byte & Mask) OLED_SDA = 1;
		else            OLED_SDA = 0;
		Mask >>= 1;
		I2C_Delay();
		OLED_SCL = 1;
		I2C_Delay();
		OLED_SCL = 0;
	}
	OLED_SDA = 1;
	I2C_Delay();
	OLED_SCL = 1;
	I2C_Delay();
	Ack = (OLED_SDA == 0) ? 1 : 0;
	OLED_SCL = 0;
	return Ack;
}

/**  * @brief  I2C 数据相位发一个字节（不读应答，第 9 个时钟仍要给）  * @param  Byte 要发送的字节  * @retval 无  */
static void I2C_SendDataByte(unsigned char Byte)
{
	unsigned char i, Mask;
	Mask = 0x80;
	for(i = 0; i < 8; i++)
	{
		if(Byte & Mask) OLED_SDA = 1;
		else            OLED_SDA = 0;
		Mask >>= 1;
		I2C_Delay();
		OLED_SCL = 1;
		I2C_Delay();
		OLED_SCL = 0;
	}
	OLED_SDA = 1;
	I2C_Delay();
	OLED_SCL = 1;
	I2C_Delay();
	OLED_SCL = 0;
}

/**  * @brief  SSD1306 写命令  * @param  Command 要写入的命令  * @retval 无  */
static void OLED_WriteCommand(unsigned char Command)
{
	I2C_Start();
	I2C_SendByte(OLED_Addr);
	I2C_SendByte(0x00);
	I2C_SendByte(Command);
	I2C_Stop();
}

/**  * @brief  SSD1306 写数据  * @param  Data 要写入的数据  * @retval 无  */
static void OLED_WriteData(unsigned char Data)
{
	I2C_Start();
	I2C_SendByte(OLED_Addr);
	I2C_SendByte(0x40);
	I2C_SendByte(Data);
	I2C_Stop();
}

/**  * @brief  SSD1306 设置光标位置  * @param  Page 页号 0~7，一页 8 行像素  * @param  X 列地址 0~127  * @retval 无  */
static void OLED_SetCursor(unsigned char Page, unsigned char X)
{
	OLED_WriteCommand(0xB0 | Page);
	OLED_WriteCommand(0x10 | (X & 0xF0) >> 4);
	OLED_WriteCommand(0x00 | (X & 0x0F));
}

/**  * @brief  整页连续写，一次传 128 字节  * @param  Page 页号 0~7  * @param  Buf  128 字节数据  * @retval 无  */
void OLED_WritePage(unsigned char Page, unsigned char *Buf)
{
	unsigned char x;
	OLED_WriteCommand(0xB0 | Page);
	OLED_WriteCommand(0x10);
	OLED_WriteCommand(0x00);
	I2C_Start();
	I2C_SendByte(OLED_Addr);
	I2C_SendByte(0x40);
	for(x = 0; x < 128; x++)
	{
		I2C_SendDataByte(Buf[x]);
	}
	I2C_Stop();
}

/**  * @brief  初始化 OLED，使用前先调用  * @param  无  * @retval 无  */
void OLED_Init(void)
{
	unsigned char i;
	OLED_SCL = 1;
	OLED_SDA = 1;
	for(i = 0; i < 2; i++)
	{
		I2C_Start();
		if(I2C_SendByte(OLED_Addr) == 1)
		{
			I2C_Stop();
			break;
		}
		I2C_Stop();
		OLED_Addr = 0x7A;
	}
	OLED_WriteCommand(0xAE);
	OLED_WriteCommand(0xD5);
	OLED_WriteCommand(0x80);
	OLED_WriteCommand(0xA8);
	OLED_WriteCommand(0x3F);
	OLED_WriteCommand(0xD3);
	OLED_WriteCommand(0x00);
	OLED_WriteCommand(0x40);
	OLED_WriteCommand(0x8D);
	OLED_WriteCommand(0x14);
	OLED_WriteCommand(0x20);
	OLED_WriteCommand(0x02);
	OLED_WriteCommand(0xA1);
	OLED_WriteCommand(0xC8);
	OLED_WriteCommand(0xDA);
	OLED_WriteCommand(0x12);
	OLED_WriteCommand(0x81);
	OLED_WriteCommand(0xCF);
	OLED_WriteCommand(0xD9);
	OLED_WriteCommand(0xF1);
	OLED_WriteCommand(0xDB);
	OLED_WriteCommand(0x30);
	OLED_WriteCommand(0xA4);
	OLED_WriteCommand(0xA6);
	OLED_WriteCommand(0x2E);
	OLED_WriteCommand(0xAF);
	OLED_Clear();
}

/**  * @brief  OLED 清屏，全黑  * @param  无  * @retval 无  */
void OLED_Clear(void)
{
	unsigned char page, x;
	for(page = 0; page < 8; page++)
	{
		OLED_SetCursor(page, 0);
		for(x = 0; x < 128; x++)
		{
			OLED_WriteData(0x00);
		}
	}
}

/**  * @brief  清除第 Line 行文字  * @param  Line 行号 1~4  * @retval 无  */
void OLED_ClearLine(unsigned char Line)
{
	unsigned char page, x;
	if(Line < 1 || Line > 4) return;
	for(page = (Line - 1) * 2; page < (Line - 1) * 2 + 2; page++)
	{
		OLED_SetCursor(page, 0);
		for(x = 0; x < 128; x++)
		{
			OLED_WriteData(0x00);
		}
	}
}

/** * @brief  在指定位置显示一个字符  
		* @param  Line 行号 1~4 
		* @param  Column 列号 1~16  
		* @param  Char 要显示的字符  
		* @retval 无  */
void OLED_ShowChar(unsigned char Line, unsigned char Column, char Char)
{
	unsigned char i, Page, X, Index;
	Page = (Line - 1) * 2;
	X = (Column - 1) * 8;
	if(Char < ' ' || Char > '~') Char = ' ';
	Index = Char - ' ';
	OLED_SetCursor(Page, X);
	for(i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Index][i]);
	}
	OLED_SetCursor(Page + 1, X);
	for(i = 8; i < 16; i++)
	{
		OLED_WriteData(OLED_F8x16[Index][i]);
	}
}

/**  * @brief  在指定位置显示字符串  * @param  Line 行号 1~4  * @param  Column 列号 1~16  * @param  String 要显示的字符串  * @retval 无  */
void OLED_ShowString(unsigned char Line, unsigned char Column, char *String)
{
	unsigned char i = 0;
	while(String[i] != '\0')
	{
		if(Column + i > 16) break;
		OLED_ShowChar(Line, Column + i, String[i]);
		i++;
	}
}

/**  * @brief  在指定位置显示数字  * @param  Line 行号 1~4  * @param  Column 列号 1~16  * @param  Number 要显示的数字 0~65535  * @param  Length 显示位数  * @retval 无  */
void OLED_ShowNum(unsigned char Line, unsigned char Column, unsigned int Number, unsigned char Length)
{
	unsigned char i;
	unsigned int Pow = 1;
	for(i = 1; i < Length; i++) Pow *= 10;
	for(i = 0; i < Length; i++)
	{
		OLED_ShowChar(Line, Column + i, '0' + Number / Pow % 10);
		Pow /= 10;
	}
}

/**  * @brief  在指定位置显示有符号数字  * @param  Line 行号 1~4  * @param  Column 列号 1~16  * @param  Number 要显示的数字  * @param  Length 数字位数，不含符号位  * @retval 无  */
void OLED_ShowSignedNum(unsigned char Line, unsigned char Column, int Number, unsigned char Length)
{
	unsigned int Num;
	if(Number >= 0)
	{
		OLED_ShowChar(Line, Column, '+');
		Num = Number;
	}
	else
	{
		OLED_ShowChar(Line, Column, '-');
		Num = -Number;
	}
	OLED_ShowNum(Line, Column + 1, Num, Length);
}

/**  * @brief  在指定位置显示十六进制数字  * @param  Line 行号 1~4  * @param  Column 列号 1~16  * @param  Number 要显示的数字  * @param  Length 显示位数  * @retval 无  */
void OLED_ShowHexNum(unsigned char Line, unsigned char Column, unsigned int Number, unsigned char Length)
{
	unsigned char i, t;
	unsigned int Pow = 1;
	for(i = 1; i < Length; i++) Pow *= 16;
	for(i = 0; i < Length; i++)
	{
		t = Number / Pow % 16;
		if(t < 10) OLED_ShowChar(Line, Column + i, '0' + t);
		else       OLED_ShowChar(Line, Column + i, 'A' + t - 10);
		Pow /= 16;
	}
}

/**  * @brief  在指定位置显示二进制数字  * @param  Line 行号 1~4  * @param  Column 列号 1~16  * @param  Number 要显示的数字  * @param  Length 显示位数  * @retval 无  */
void OLED_ShowBinNum(unsigned char Line, unsigned char Column, unsigned int Number, unsigned char Length)
{
	unsigned char i, t;
	unsigned int Pow = 1;
	for(i = 1; i < Length; i++) Pow *= 2;
	for(i = 0; i < Length; i++)
	{
		t = Number / Pow % 2;
		OLED_ShowChar(Line, Column + i, '0' + t);
		Pow /= 2;
	}
}

/**
 * @brief  在指定页的指定列开始写一段数据（动画用，不整屏刷）
 * @param  Page 页号 0~7
 * @param  X    起始列 0~127
 * @param  Buf  数据缓冲区
 * @param  Len  字节数
 * @retval 无
 */
void OLED_DrawRegion(unsigned char Page, unsigned char X, unsigned char *Buf, unsigned char Len)
{
	unsigned char i;
	OLED_WriteCommand(0xB0 | Page);
	OLED_WriteCommand(0x10 | (X & 0xF0) >> 4);
	OLED_WriteCommand(0x00 | (X & 0x0F));
	I2C_Start();
	I2C_SendByte(OLED_Addr);
	I2C_SendByte(0x40);
	for(i = 0; i < Len; i++)
	{
		I2C_SendDataByte(Buf[i]);
	}
	I2C_Stop();
}
