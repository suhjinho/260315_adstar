#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR GPIO OUTPUT MODE 2 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	// Used Port 4.3 / 4.2
	
	// Port Alternate Function Register Set	
	*R_PAF4 = F_PAF4_3_GP3 | F_PAF4_2_GP2;

	// Port Direction Output Mode Setting Register Set
	*R_GP4ODIR = (1<<3) | (1<<2);

	// Output Control by Port Mode Set
	*R_GP4ODIR |= (1<<8);
	
	while(1)
	{
		debugstring("Set\tF_GP4DOUT_3DO | F_GP4DOUT_2DO\r\n");
		
		// Port Output Data Register Set
		*R_GP4DOUT = (1<<3) | (1<<2);
	
		// Port Output Data Level Register Compare
		while(!(*R_GP4OLEV & ((1<<3) | (1<<2)) ));
		delayms(100);
		
		debugstring("Clear\tF_GP4DOUT_3DO | F_GP4DOUT_2DO\r\n");
		debugstring("\r\n\r\n");
		
		// Port Output Data Register Set		
		*R_GP4DOUT &= ~((1<<3) | (1<<2));
	
		// Port Output Data Level Register Compare	
		while((*R_GP4OLEV & ((1<<3) | (1<<2)) ));
		delayms(100);
	}
	
	return 0;
}
