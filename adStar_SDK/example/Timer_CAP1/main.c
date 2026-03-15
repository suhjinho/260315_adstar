#include "adStar.h"

extern void boardinit();

int main()
{
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR TIMER CAPTURE MODE 1 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	*R_PAF3 = F_PAF3_4_CAP_IN2;

	*R_INTEN(0) |= (1<<INTNUM_TIMER2);
	
	*R_TP2CTRL = F_TPCTRL_CNTCLR;
	*R_TP2CTRL &= ~(F_TPCTRL_CNTCLR);
	
	*R_TM2CTRL = F_TMCTRL_TMOD_CAP | F_TMCTRL_CAPMOD_RR | F_TMCTRL_PFSEL_512;
	*R_TM2CTRL |= F_TMCTRL_TMEN;
	
	U32 i,temp,period;
	i=0;
	
	while(1)
	{
		temp = *R_INTPEND(0);
		
		if(temp & (1<<INTNUM_TIMER2))
		{
			if(i!=0)
			{
				// *R_TM2CTRL &= ~(F_TMCTRL_TMEN);
				
				i=0;
				period = *R_TM2DUT;
				debugprintf("Period = %d, 0x%x\r\n",period,period);
				
				// *R_TM2CTRL |= F_TMCTRL_TMEN;
				*R_INTPENDCLR = (INTNUM_TIMER2+0x20);
			}
			else
			{
				i++;
				*R_INTPENDCLR = (INTNUM_TIMER2+0x20);
			}
		}
	}
	
	return 0;
}
