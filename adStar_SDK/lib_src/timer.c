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

BOOL set_timer(int nCh,U32 ms)
{
	static const int timerintnum[] = {INTNUM_TIMER0,INTNUM_TIMER1,INTNUM_TIMER2,INTNUM_TIMER3};
	if(nCh > MAX_TIMER_CHANNEL)
		return FALSE;
	U32 r_tpcon = TPCTRL_ADDR(nCh);
	U32 r_tmcon = TMCTRL_ADDR(nCh);
	U32 r_tmcnt = TMCNT_ADDR(nCh);
	int conval;
	int i;

	U32 nanosecpertick;
	U32 cnt;
	U32 pres;
	
	U32 scaler[] = {2,8,32,128,512,2048,8192,32768,0};
	
	U64 usec = ms*1000;
	i=0;
	while(1)
	{
		pres = scaler[i];
		if(pres == 0)
			return FALSE;
		nanosecpertick = 1000000000/(get_apb_clock()/pres);
		cnt = (usec*1000) / nanosecpertick;
		
		if(cnt < 0xffff) // ms is too big to set, adjust PRESACLE.
			break;
		i++;
	}

	//reset
	*(volatile U32*)r_tpcon = 1<<1;
	*(volatile U32*)r_tpcon = 0;
	
	conval = i<<1;
	*(volatile U32*)r_tmcnt = cnt;
	*(volatile U32*)r_tmcon = conval|1;
	enable_interrupt(timerintnum[nCh],TRUE);
	return TRUE;
}

BOOL stop_timer(int nCh)
{
	if(nCh>MAX_TIMER_CHANNEL)
		return FALSE;
	U32 r_tmcon = TMCTRL_ADDR(nCh);
	*(volatile U32*)r_tmcon = 0;//stop
	return TRUE;
}
