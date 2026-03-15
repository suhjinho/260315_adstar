#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR WatchDogTimer 2 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	U32 tmcnt;
	U32 temp;
	U32 i=0,j=100;
	
	// About 500ms @ APB 54MHz
	// TMCNT = ( Set_time(s) * APB Clk(Hz) / (1/Pre-scaler Factor) )
	tmcnt = 26385/2;
	
	*R_INTEN(0) |= (1<<INTNUM_TIMER2);
	*R_INTEN(1) |= (1<<(INTNUM_WATCHDOG-0x20));
	
	*R_TP2CTRL = F_TPCTRL_CNTCLR;
	*R_TP2CTRL &= ~(F_TPCTRL_CNTCLR);
	
	*R_TM2CNT = tmcnt;
	*R_TM2CTRL = 0;
	
	// About 1000ms @ APB 54MHz
	// WDTCNT = ( Set_time(s) * APB Clk(Hz) )
	*R_WDTCNT = 0x337F980;
	*R_WDTCTRL = F_WDTCTRL_WDTMOD_INT | F_WDTCTRL_WDTEN_ENABLE;
	
	*R_TM2CTRL = F_TMCTRL_PFSEL_2048 | F_TMCTRL_TMEN;
	
	while(1)
	{
		if(i!=j)
		{
			debugprintf("i = %d\r\n",i);
			j = i;
		}
		
		temp = *R_INTPEND(1);
		
		if(temp &= (1<<(INTNUM_WATCHDOG-0x20)))
		{
			debugprintf("Watchdog Timer Interrupt\r\n");
			
			*R_WDTCNT = 0x337F980;
			*R_INTPENDCLR = (INTNUM_WATCHDOG+0x20);
			
			i++;
		}		
#if 1
		temp = *R_INTPEND(0);
		
		if(temp &= (1<<INTNUM_TIMER2))
		{
			debugprintf("Timer Interrupt\r\n");
			debugprintf("Watchdog Timer Clear\r\n\r\n");			
			
			*R_WDTCNT = 0x337F980;
			*R_INTPENDCLR = (INTNUM_TIMER2+0x20);
			
			i++;
		}
#endif
	}
	return 0;
}
