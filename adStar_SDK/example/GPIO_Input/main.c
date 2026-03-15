#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR GPIO INPUT MODE System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	U32 level_set;
	
	// Used Port 4.3
	
	// Port Alternate Function Register Set
	*R_PAF4 = F_PAF4_3_GP3;
	
	// Port Direction Input Mode Setting Register Set
	*R_GP4IDIR = (1<<3);

	level_set = 0;
	
	while(1)
	{
		// Port Input Data Level Register Compare		
		if((1<<3) == (*R_GP4ILEV & (1<<3)) )
		{
			if(level_set == 0)
			{				
				debugstring("GP4.3 HIGH Level\r\n");
				level_set = 1;
			}
		}
		else
		{
			if(level_set == 1)
			{
				debugstring("GP4.3 Low Level\r\n");
				debugstring("\r\n");
				level_set = 0;
			}
		}
	}
	
	return 0;
}
