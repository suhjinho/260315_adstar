#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR TIMER TIMER/COUNTER MODE 1 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	U32 tmcnt;
	U32 temp;
	U32 i=0;
	
	// About 999ms @ APB 54MHz
	// TMCNT = ( Set_time(s) * APB Clk(Hz) / (1/Pre-scaler Factor) )
	tmcnt = 1647;
	
	*R_TP2CTRL = F_TPCTRL_CNTCLR;
	*R_TP2CTRL &= ~(F_TPCTRL_CNTCLR);
	
	*R_TM2CNT = 0xFFFF;
	*R_TM2CTRL = 0;
	
	while(1)
	{
		debugprintf("i = %d\r\n",i);
		
		*R_TM2CTRL = (F_TMCTRL_PFSEL_32768 | F_TMCTRL_TMEN);
		
		while(1)
		{			
			temp = *R_TM2CNT;
			// PRINTVAR(temp);
			if(temp >= tmcnt)
			{
				*R_TM2CTRL = 0;
				
				*R_TP2CTRL = F_TPCTRL_CNTCLR;
				*R_TP2CTRL &= ~(F_TPCTRL_CNTCLR);
				
				i++;
				
				break;
			}
		}
	}
	return 0;
}
