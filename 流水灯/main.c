#include<REGX52.H>

void Delay(unsigned int xms)
{
	unsigned char i,j;
	while(xms--)
	{i=2;
		j=239;
		do{
		while(--j);
		}while(--i);}}

	void main()
	{unsigned char n;
		while(1)
		{for(n=0;n<8;n++)
			{P2=~(1<<n);
				Delay(200);
			}
		}
	}