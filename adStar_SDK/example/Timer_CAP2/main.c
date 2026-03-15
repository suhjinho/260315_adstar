#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR TIMER CAPTURE MODE 2 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	*R_PAF3 = F_PAF3_4_CAP_IN2;

	*R_INTEN(0) |= (1<<INTNUM_TIMER2);
	*R_INTEN(1) |= (1<<INTNUM_CAPOVERFLOW);
	
	*R_TP2CTRL = F_TPCTRL_CNTCLR;
	*R_TP2CTRL &= ~(F_TPCTRL_CNTCLR);
	
	*R_TM2CTRL = F_TMCTRL_TMOD_CAP | F_TMCTRL_CAPMOD_RR | F_TMCTRL_PFSEL_512;
	*R_TM2CTRL |= F_TMCTRL_TMEN;
	
	U32 i,temp,temp2,temp3,period;
	U32 ovcnt=0;
	i=0;
	
	while(1)
	{
		temp  = *R_INTPEND(0);
		temp2 = *R_INTPEND(1);
		
		if(temp2 & (1<<INTNUM_CAPOVERFLOW))
		{
			*R_INTPENDCLR = (INTNUM_CAPOVERFLOW+0x20);
			
			temp3 = *R_TM2CTRL;
			ovcnt ++;			
		}
		
		if(temp & (1<<INTNUM_TIMER2))
		{
			if(i!=0)
			{
				i=0;
				period = *R_TM2DUT;
				if(ovcnt != 0)
				{
					debugprintf("Capture Overflow Cnt = %d\r\n",ovcnt);
					debugprintf("Period = %d, 0x%x\r\n\r\n",period+(ovcnt*65535),period+(ovcnt*65535));
				}
				else
				{
					debugprintf("Period = %d, 0x%x\r\n\r\n",period,period);
				}
				
				*R_INTPENDCLR = (INTNUM_TIMER2+0x20);
			}
			else
			{
				i++;
				*R_INTPENDCLR = (INTNUM_TIMER2+0x20);
			}
			ovcnt = 0;
		}
	}
	
	return 0;
}
