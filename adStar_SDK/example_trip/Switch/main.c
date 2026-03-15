#include "adStar.h"
void boardinit();


void myledonoff(int n,int time)
{
	int i;
	*R_GPOHIGH(0) = 3;//off
	*R_GPODIR(0)=0x3;//OutPut Mode
	for(i=time;i>0;i--)
	{
		*R_GPOLOW(0) = 1<<n;
		delayms(200);
		*R_GPOHIGH(0) = 1<<n;
		delayms(200);
	}
}

int main()
{
	int oldkey;
	int key;
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("trip Led On/Off Program.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	*R_GPODIR(0)=0x3;//OutPut Mode
	*R_GPOLOW(0) = 1;
	delayms(200);
	*R_GPOLOW(0) = 2;
	delayms(200);
	*R_GPOLOW(0) = 3;//off
	
	*R_GPIDIR(0)=0x3;//InPut Mode
	oldkey = (*R_GPILEV(0))&3;
	while(1)
	{
		key = (*R_GPILEV(0))&3;
		if(key != oldkey)
		{
			PRINTVAR(key);
			if(((key&1)==1) && ((oldkey&1)==0))
			{
				debugstring("SW2 released\r\n");
				myledonoff(0,3);
				*R_GPIDIR(0)=0x3;//InPut Mode
			}
			else if(((key&1)==0) && ((oldkey&1)==1))
			{
				debugstring("SW2 pressed\r\n");
			}
			else if(((key&2)==2) && ((oldkey&2)==0))
			{
				debugstring("SW3 released\r\n");
				myledonoff(1,3);
				*R_GPIDIR(0)=0x3;//InPut Mode
			}
			else if(((key&2)==0) && ((oldkey&2)==2))
			{
				debugstring("SW3 pressed\r\n");
			}
		}
		
		oldkey = key;
	}

	return (0);
}
