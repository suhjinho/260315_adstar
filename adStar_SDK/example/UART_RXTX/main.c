#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR UART Rx/Tx System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");	

// #define UART_SINGLE_CHAR
	
	while(1)
	{		
#ifdef UART_SINGLE_CHAR
		char ch;
		
		if(TRUE == uart_getch(0,&ch))
		{
			uart_putstring(0,"\r\nRx_Data:");
			uart_putch(0,ch);
		}
#else
		char rx_data[1024];
		char rx_len;
	
		rx_len = uart_getdata(0,rx_data,1024);
		if(rx_len != 0)
		{
			uart_putstring(0,"\r\nRx_Data:");			
			uart_putdata(0,rx_data,rx_len);
		}
#endif
	}
	
	return 0;
}
