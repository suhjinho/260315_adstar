#include "adStar.h"

extern void boardinit();

void GPIO4_ISR()
{
	// Port Input Data Level Register Compare
	if((1<<3) == (*R_GP4ILEV & (1<<3)) )
	{
		debugstring("GP4.3 Rising Edge Detected\r\n");
	}
	else
	{
		debugstring("GP4.3 Falling Edge Detected\r\n");
		debugstring("\r\n");
	}
	
	// Port Edge Detect Status Register Clear
	*R_GP4EDS = (1<<3);
}
int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR GPIO EDGE DETECT 2 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	// Used Port 4.3
	
	// Port Alternate Function Register Set
	*R_PAF4 = F_PAF4_3_GP3;
	
	// Port Direction Input Mode Setting Register Set
	*R_GP4IDIR = (1<<3);
	
	// Port Rising Edge Detect Register Set
	*R_GP4RED = (1<<3);
	
	// Port Falling Edge Detect Register Set
	*R_GP4FED = (1<<3);

	// Interrupt Vector INTNUM_GPIO4's ISR is GPIO4_ISR()
	set_interrupt(INTNUM_GPIOE,GPIO4_ISR);

	// Interrupt Vector INTNUM_GPIO4's Interrupt Enable
	enable_interrupt(INTNUM_GPIOE,TRUE);
	
	while(1)
	{
		
	}
	
	return 0;
}
