#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR GPIO EDGE DETECT 1 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	U32 level_set;
	
	// Used Port 4.3
	
	// Port Alternate Function Register Set
	*R_PAF4 = F_PAF4_3_GP3;
	
	// Port Direction Input Mode Setting Register Set
	*R_GP4IDIR = (1<<3);
	
	// Port Rising Edge Detect Register Set
	*R_GP4RED = (1<<3);
	
	// Port Falling Edge Detect Register Set
	*R_GP4FED = (1<<3);

	level_set = 0;
	
	while(1)
	{
		// Port Edge Detect Status Register Compare
		if( (1<<3) == (*R_GP4EDS & (1<<3)) )
		{
			// Port Input Data Level Register Compare
			if( (1<<3) == (*R_GP4ILEV & (1<<3)) )
			{
				if(level_set == 0)
				{
					debugstring("GP4.3 Rising Edge Detected\r\n");
					level_set = 1;
				}
			}
			else
			{
				if(level_set == 1)
				{
					debugstring("GP4.3 Falling Edge Detected\r\n");
					debugstring("\r\n");
					level_set = 0;
				}
			}
			
			// Port Edge Detect Status Register Clear			
			*R_GP4EDS = (1<<3);
		}
	}
	
	return 0;
}
