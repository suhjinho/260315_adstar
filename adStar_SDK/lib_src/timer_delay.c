/*****************************************************************************
*
* Copyright (C) 2014      Advanced Digital Chips, Inc. All Rights Reserved.
*						http://www.adc.co.kr
*
* THIS SOFTWARE IS PROVIDED BY ADCHIPS "AS IS" AND ANY EXPRESS OR IMPLIED
* WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT ARE
* EXPRESSLY AND SPECIFICALLY DISCLAIMED. IN NO EVENT SHALL ADCHIPS BE LIABLE FOR
* ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
* DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
* OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
* HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
* STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
* ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE
*
*****************************************************************************/

#include "adstar.h"

static void ISPM loopdelayms(U32 ms)
{
	register U32 i;
	register U32 cnt;
	cnt = ms*9850;
	for(i=0;i < cnt ;i++)
	{
		asm("nop"); 
	}
}
static void ISPM loopdelayus(U32 us)
{
	register U32 i;
	register U32 cnt;
	cnt = us*100;
	for(i=0;i < cnt ;i++)
	{
		asm("nop"); 
	}
}

/*
valid prescale value
2,8,32,128,512,2048,8192,23768
Tick/sec  = (APB clock)/prescale
if APB clock is 48Mhz and prescale is 2048.
	1 tick duration = 1000/(APB clock/prescale) = 0.042ms

if you want to more accuracy, PRESCALE value is should be down
*/
#define MAX_TIMER_PRESCALE 2048
static volatile int delaytimerisrtick=0;

static void delaytimerisr()
{
	delaytimerisrtick++;
}

BOOL delayus(U32 us)
{
	int nch;
	U32 r_tpcon;
	U32 r_tmcon;
	U32 r_tmcnt;

	U32 conval;
	for(nch=0;nch<MAX_TIMER_CHANNEL+1;nch++)
	{
		r_tmcon = TMCTRL_ADDR(nch);
		if(((*(volatile U32*)r_tmcon) & 1)==0)
			break;
	}
	
	r_tpcon = TPCTRL_ADDR(nch);
	r_tmcnt = TMCNT_ADDR(nch);
	
	if(nch==MAX_TIMER_CHANNEL+1)
	{
		//debugstring("software delay\r\n");
		loopdelayus(us);
		return TRUE;
	}

	conval = 0;  // PRESCALE = 2

	void* orgisr;
	INTERRUPT_TYPE intnum ;
	switch(nch)
	{
	case 0:
		intnum = INTNUM_TIMER0;
		break;
	case 1:
		intnum = INTNUM_TIMER1;
		break;
	case 2:
		intnum = INTNUM_TIMER2;
		break;
	case 3:
		intnum = INTNUM_TIMER3;
		break;
	default:
		return FALSE;
	}
	delaytimerisrtick=0;
	orgisr  = get_interrupt(intnum);
	set_interrupt(intnum,delaytimerisr);
	enable_interrupt(intnum,TRUE);
	
	U32 waitdelaytimerisrtick=0;
	U32 tickperms = get_apb_clock()/(2*1000000);  // PRESCALE = 2
	U32 waittick = tickperms*us;
	waitdelaytimerisrtick = waittick>>16;
	waittick= waittick&0xffff;
	
	//reset
	*(volatile U32*)r_tpcon = 1<<1;
	*(volatile U32*)r_tpcon = 0;
	
	*(volatile U32*)r_tmcnt = 0xffff;//max
	*(volatile U32*)r_tmcon = conval|1;
	
	while(1)
	{
		if(waitdelaytimerisrtick < delaytimerisrtick)
		{			
			break;
		}			
		else if(waitdelaytimerisrtick == delaytimerisrtick)
		{
			if(waittick< *(volatile U32*)r_tmcnt)
			{					
				break;
			}				
		}
	}
	*(volatile U32*)r_tmcon = 0;//stop		
	enable_interrupt(intnum,FALSE);
	set_interrupt(intnum,orgisr);
	return TRUE;
}

BOOL delayms(U32 ms)
{
	int nch;
	U32 r_tpcon;
	U32 r_tmcon;
	U32 r_tmcnt;

	U32 conval;
	for(nch=0;nch<MAX_TIMER_CHANNEL+1;nch++)
	{
		r_tmcon = TMCTRL_ADDR(nch);
		if(((*(volatile U32*)r_tmcon) & 1)==0)
			break;
	}
	r_tpcon = TPCTRL_ADDR(nch);
	r_tmcnt = TMCNT_ADDR(nch);
	
	if(nch==MAX_TIMER_CHANNEL+1)
	{
		//debugstring("software delay\r\n");
		loopdelayms(ms);
		return TRUE;
	}

#if (MAX_TIMER_PRESCALE==32768)
	conval = 7<<1;
#elif (MAX_TIMER_PRESCALE==8192)
	conval = 6<<1;
#elif (MAX_TIMER_PRESCALE==2048)
	conval = 5<<1;
#elif (MAX_TIMER_PRESCALE==512)
	conval = 4<<1;
#elif (MAX_TIMER_PRESCALE==128)
	conval = 3<<1;
#elif (MAX_TIMER_PRESCALE==32)
	conval = 2<<1;
#elif (MAX_TIMER_PRESCALE==8)
	conval = 1<<1;
#elif (MAX_TIMER_PRESCALE==2)
	conval = 0;
#else
#error invalid MAX_TIMER_PRESCALE
	debugstring("Error MAX_TIMER_PRESCALE\r\n");
	return FALSE;
#endif
	void* orgisr;
	INTERRUPT_TYPE intnum ;
	switch(nch)
	{
	case 0:
		intnum = INTNUM_TIMER0;
		break;
	case 1:
		intnum = INTNUM_TIMER1;
		break;
	case 2:
		intnum = INTNUM_TIMER2;
		break;
	case 3:
		intnum = INTNUM_TIMER3;
		break;
	default:
		return FALSE;
	}
	delaytimerisrtick=0;
	orgisr  = get_interrupt(intnum);
	set_interrupt(intnum,delaytimerisr);
	enable_interrupt(intnum,TRUE);
	
	U32 waitdelaytimerisrtick=0;
	U32 tickperms = get_apb_clock()/(MAX_TIMER_PRESCALE*1000);
	U32 waittick = tickperms*ms;
	waitdelaytimerisrtick = waittick>>16;
	waittick = waittick&0xffff;
	
	//reset
	*(volatile U32*)r_tpcon = 1<<1;
	*(volatile U32*)r_tpcon = 0;
	
	*(volatile U32*)r_tmcnt = 0xffff;//max
	*(volatile U32*)r_tmcon = conval|1;
		
	while(1)
	{
		if(waitdelaytimerisrtick < delaytimerisrtick)
		{			
			break;
		}			
		else if(waitdelaytimerisrtick == delaytimerisrtick)
		{
			if(waittick< *(volatile U32*)r_tmcnt)
			{					
				break;
			}				
		}
	}
	*(volatile U32*)r_tmcon = 0;//stop		
	enable_interrupt(intnum,FALSE);
	set_interrupt(intnum,orgisr);
	return TRUE;
}
