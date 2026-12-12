#include <REGX52.H>
void Delay(unsigned xms)		//@11.0592MHz
{
	unsigned char i, j;

	while(xms--)
	{
	i = 2;
	j = 199;
	do
	{
		while (--j);
	} while (--i);
	}
}

void main()
{
	unsigned char LEDNum=1;
	while(1)
	{
		if(P3_1==0||P3_0==0)
		{
			Delay(20);
			while(P3_0==0||P3_1==0);
			Delay(20);
			P2=~LEDNum;
			LEDNum<<=1;
			if(LEDNum==0)
				LEDNum=1;
		}
	}
}
	