#include "adStar.h"
extern void boardinit();
extern void mass_storage_main();
int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	
	debugstring("================================================\r\n");
	debugprintf("ADSTAR USB Mass-Storage.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	usb_clock_init();
	mass_storage_main();
	while(1);
}
