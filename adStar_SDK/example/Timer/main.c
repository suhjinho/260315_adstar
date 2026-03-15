#include "adstar.h"
extern void boardinit();

int timer_tick=0;
void timer0isr()
{
	timer_tick++;
	PRINTVAR(timer_tick);
}
int main()
{

	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR timer.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	set_interrupt(INTNUM_TIMER0,timer0isr);
	set_timer(0,1000);
	delayms(10000);
	stop_timer(0);
	PRINTLINE;
	while(1);
	return 0;
}
