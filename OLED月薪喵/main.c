#include <REGX52.H>
#include "OLED.h"
#include "Delay.h"
#include "cat_anim.h"

static unsigned int rle_pos;

/**
 * @brief  RLE 解码一页到 buf（51 字节）
 * @param  buf 解码结果缓冲区
 * @retval 无
 */
static void Cat_DecodePage(unsigned char *buf)
{
	unsigned char i = 0, c, v;
	while(i < CAT_FRAME_WIDTH)
	{
		c = CatData[rle_pos++];
		if(c & 0x80)
		{
			c = (c & 0x7F) + 1;
			v = CatData[rle_pos++];
			while(c--) buf[i++] = v;
		}
		else
		{
			while(c--) buf[i++] = CatData[rle_pos++];
		}
	}
}

void main()
{
	unsigned char f, pg;
	unsigned char idata Buf[51];
	OLED_Init();
	while(1)
	{
		for(f = 0; f < CAT_FRAME_COUNT; f++)
		{
			rle_pos = CatOffset[f];
			for(pg = 0; pg < 8; pg++)
			{
				Cat_DecodePage(Buf);
				OLED_DrawRegion(pg, CAT_FRAME_X, Buf, CAT_FRAME_WIDTH);
			}
			Delay(CAT_DELAY_MS);
		}
	}
}
