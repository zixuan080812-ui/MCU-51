#include <REGX52.H>

void Delay1ms(unsigned int xms)		//@12.000MHz
{
	unsigned char i, j;
	
	while(xms>0)
	{
		i = 2;
	j = 239;
	do
	{
		while (--j);
	} while (--i);
	xms--;
	}
}


void main()
{
	while(1)
	{	P2=0XFE;
		Delay1ms(500);//1111 1110
		P2=0XFD;
		Delay1ms(400);//1111 1101
		P2=0XFB;
		Delay1ms(300);//1111 1011
		P2=0XF7;
		Delay1ms(250);//1111 0111
		P2=0XEF;
		Delay1ms(200);//1110 1111
		P2=0XDF;
		Delay1ms(150);//1101 1111
		P2=0XBF;
		Delay1ms(100);//1011 1111
		P2=0X7F;
		Delay1ms(50);//0111 1111
	}
	
}