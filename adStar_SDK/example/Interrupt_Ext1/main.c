#include "adStar.h"

extern void boardinit();

// #define EIRQ0_MASKET_ENABLE

//========================================================================================
// Interrupt Service Routine

#pragma interrupt
void predef_isr0()
{
	if(*R_EINTMOD & (F_EINTMOD_0ST) )
	{
		debugstring("EIRQ0 Rising Edge In ISR\r\n\r\n");
	}
	else
	{
		debugstring("EIRQ0 Falling Edge In ISR\r\n");
	}
	
	// Interrupt Pending Clear Register - EIRQ0 Pending Clear
	*R_INTPENDCLR = (INTNUM_EIRQ0+0x20); 
}
//========================================================================================

int main()
{
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR External INTERRUPT 1 System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	*R_PAF4 = F_PAF4_0_EIRQ0;
	
	*R_EINTMOD = F_EINTMOD_0MOD_AEDGE;
	
	// Interrupt Mask Set Register - EIRQ0 Mask Set
	#ifdef EIRQ0_MASKET_ENABLE
	
	*R_INTMASKSET(0) |= (1<<INTNUM_EIRQ0);
	
	#endif
	
	// Interrupt Enable Register - EIRQ0 Enable
	*R_INTEN(0) |= (1<<INTNUM_EIRQ0);
	
	while(1)
	{
		#ifndef EIRQ0_MASKET_ENABLE
		if(*R_INTPEND(0) & (1<<INTNUM_EIRQ0) )
		{
			if(*R_EINTMOD & (F_EINTMOD_0ST) )
			{
				debugstring("EIRQ0 Rising Edge\r\n\r\n");			
			}
			else
			{
				debugstring("EIRQ0 Falling Edge\r\n");
			}
			*R_INTPENDCLR = (INTNUM_EIRQ0+0x20);
		}
		#endif

	}
	return 0;
}
