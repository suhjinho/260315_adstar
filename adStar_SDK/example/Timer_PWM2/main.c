#include "adStar.h"

extern void boardinit();

int main()
{
	init_interrupt();
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR TIMER PWM MODE 2 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	U32 pulse_period;
	U32 pulse_cnt;
	U32 temp;
	
	*R_PAF3 = F_PAF3_5_TM_OUT2;

	*R_INTEN(0) |= (1<<INTNUM_TIMER2);
	
	*R_TP2CTRL = F_TPCTRL_CNTCLR;
	*R_TP2CTRL &= ~(F_TPCTRL_CNTCLR);
	
	// About 500ms @ APB 54MHz
	// TMCNT = ( Set_time(s) * APB Clk(Hz) / (1/Pre-scaler Factor) )
	pulse_period = 53000;
	
	*R_TM2CNT = pulse_period;
	*R_TM2DUT = pulse_period/2;
	
	pulse_cnt = 3;
	// pulse_cnt = 0xFFFF;
	*R_TM2PUL = pulse_cnt;
	
	*R_TM2CTRL = F_TMCTRL_TMOD_PWM | F_TMCTRL_PWMO
	| F_TMCTRL_PWML_HIGH | F_TMCTRL_PFSEL_512;
	
	*R_TM2CTRL |= F_TMCTRL_TMEN;
	
	while(1)
	{
		temp = *R_INTPEND(0);
		
		if(temp & (1<<INTNUM_TIMER2))
		{
			*R_INTPENDCLR = (INTNUM_TIMER2+0x20);
			debugprintf("PWM Pulse Generated = 0x%x\r\n",pulse_cnt);
		}
	}
	
	return 0;
}
