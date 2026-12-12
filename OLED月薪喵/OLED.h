#ifndef __OLED_H__
#define __OLED_H__

//用户调用函数：
void OLED_Init();
void OLED_Clear();
void OLED_ClearLine(unsigned char Line);
void OLED_ShowChar(unsigned char Line,unsigned char Column,char Char);
void OLED_ShowString(unsigned char Line,unsigned char Column,char *String);
void OLED_ShowNum(unsigned char Line,unsigned char Column,unsigned int Number,unsigned char Length);
void OLED_ShowSignedNum(unsigned char Line,unsigned char Column,int Number,unsigned char Length);
void OLED_ShowHexNum(unsigned char Line,unsigned char Column,unsigned int Number,unsigned char Length);
void OLED_ShowBinNum(unsigned char Line,unsigned char Column,unsigned int Number,unsigned char Length);
void OLED_DrawRegion(unsigned char Page,unsigned char X,unsigned char *Buf,unsigned char Len);

#endif
