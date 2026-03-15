#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR GPIO OUTPUT MODE 1 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	// Used Port 4.3
	
	// Port Alternate Function Register Set
	*R_PAF4 = F_PAF4_3_GP3;
	
	// Port Direction Output Mode Setting Register Set
	*R_GP4ODIR = (1<<3);
	
	// Output Control by Pin Mode Set
	*R_GP4IDIR = (1<<8);
	
	while(1)
	{
		debugstring("F_GP4OHIGH_3OH\r\n");
		
		// Port Output Data High Level Setting Register Set
		*R_GP4OHIGH = (1<<3);
		
		// Port Output Data Level Register Compare
		while(!(*R_GP4OLEV & (1<<3)));
		delayms(100);
		
		debugstring("F_GP4OLOW_3OL\r\n");
		debugstring("\r\n\r\n");
		
		// Port Output Data Low Level Setting Register Set
		*R_GP4OLOW = (1<<3);
		
		// Port Output Data Level Register Compare
		while((*R_GP4OLEV & (1<<3)));
		delayms(100);
	}
	
	return 0;
}
