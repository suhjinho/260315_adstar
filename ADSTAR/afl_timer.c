/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_timer.c
 * Date : 2020-03-27
 * Author : Seop-Bo KIM
 * Description : Software timer Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "afl_timer.h"
#include <time.h>
 
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
 
/****************************************************************************
 * Global Variables
 ****************************************************************************/
typedef struct
{
  int En;									// 타이머 인에이블 신호(할당중)		구조체 변수의 첫글자는 대문자
  int Mode;								// 타이머 모드
  int Cnt;									// 현재의 타이머 값
  int Init;									// 타이머 초기화될때의 카운트 값
  U32 Handle;								//	타이머 핸들
  void (*Function)(void *, void *);       	// 만료될때 실행될 유저 콜백 함수
  void *PFunctionagrs1;             // 유저 콜백 함수로 전달할 인수들
  void *PFunctionagrs2;				// 유저 콜백 함수로 전달할 인수들
  
} _swtimer;								//	구조체는 _로 네이밍
	
static _swtimer g_timer_table[TIMER_MAX];
static int g_last_timer_num = 0;
static U32 g_system_tick = 0;

/****************************************************************************
 * Local Function Prototypes
 ****************************************************************************/
static void timer_isr(void);
static int find_empty(void);
static int create_handle(void);
static void watchdog_isr(void);

/****************************************************************************\
 * Function Implementations
 ****************************************************************************/
void afl_timer_init(void)
{
	register int r_timer_id;		//register value r_을 붙인다.
	for(r_timer_id =	0; r_timer_id	<	TIMER_MAX;	r_timer_id++)
	{
		_swtimer *Ptimer				=	&g_timer_table[r_timer_id];
		Ptimer->En						=	OFF;
		Ptimer->Cnt 						= 	0;
		Ptimer->Init 						= 	0;
		Ptimer->Handle				=	0;
		Ptimer->Function 			= 	NULL;
		Ptimer->PFunctionagrs1 	= 	NULL;
		Ptimer->PFunctionagrs2	= 	NULL;
	}
	set_interrupt(INTNUM_TIMER0, timer_isr);
	set_timer(HW_TIMER0, TIMER_RESOLUTION);
}

static void timer_isr(void)
{
	register int r_timer_id;
	
	for(r_timer_id = 0; r_timer_id	< TIMER_MAX; r_timer_id++)
	{
		_swtimer *Ptimer	=	&g_timer_table[r_timer_id];
		
		if(Ptimer->En == ON)
		{
			Ptimer->Cnt--;
			if(Ptimer->Cnt == 0)
			{
				if(Ptimer->Mode == TIMER_ONCE)
					Ptimer->En = OFF;
				else
					Ptimer->Cnt	=	Ptimer->Init;
				if(*Ptimer->Function == NULL)
				{
					//afl_event_push()	//이벤트 추가
				}
				else
					(*Ptimer->Function)(Ptimer->PFunctionagrs1, Ptimer->PFunctionagrs2);
			}
		}
	}
	
	g_system_tick++;
	//if(g_system_tick <= 2000)	// test
	if(g_system_tick % 50 == 0)
		*R_WDTCNT = 0x66FF300;	// watchdog wakeup
}

void afl_watchdog_init(void)
{
	// About 1000ms @ APB 54MHz
	// WDTCNT = ( Set_time(s) * APB Clk(Hz) )
	*R_WDTCNT = 0x66FF300;
//	*R_WDTCTRL = F_WDTCTRL_WDTMOD_RST | F_WDTCTRL_WDTEN_ENABLE;
	*R_WDTCTRL = F_WDTCTRL_WDTMOD_INT | F_WDTCTRL_WDTEN_ENABLE;
	set_interrupt(INTNUM_WATCHDOG, watchdog_isr);
	enable_interrupt(INTNUM_WATCHDOG, TRUE);
}

static void watchdog_isr(void)
{
	debugprintf("watchdog expired!\r\n");
	*R_WDTCTRL = F_WDTCTRL_WDTMOD_RST | F_WDTCTRL_WDTEN_ENABLE;
}

static int find_empty(void)
{
	register int r_timer_id;
	for(r_timer_id = 0; r_timer_id < TIMER_MAX; r_timer_id++)
	{
		g_last_timer_num++;
		g_last_timer_num %= TIMER_MAX;
		
			if(g_timer_table[g_last_timer_num].En == OFF)
		{
			return g_last_timer_num;
		}
	}
	return RET_ERROR;
}

void afl_timer_stop(int handle)
{
	register int r_timer_id;
	for(r_timer_id = 0; r_timer_id < TIMER_MAX; r_timer_id++)
	{
		_swtimer *Ptimer = &g_timer_table[r_timer_id];
		if(Ptimer->Handle == handle && Ptimer->En == ON)
		{
			Ptimer->En = OFF;
		}
	}
}

static int create_handle(void)
{
	u32 handle = 0;
	while(handle == 0)
	{
		handle = rand() % 32768;
	}

	return handle;
}

int afl_timer_set(int set_ms, int mode, void(*fnct)(void*, void*), void *args1, void *args2)
{
	register int r_timer_id = find_empty();
	if(r_timer_id >= 0)		// if allocate success, else timer full error
	{
		_swtimer *Ptimer = &g_timer_table[r_timer_id];
		
		Ptimer->En 						= ON;
		Ptimer->Mode 					= mode;
		Ptimer->Function 			= fnct;
		Ptimer->PFunctionagrs1 	= args1;
		Ptimer->PFunctionagrs2 	= args2;
		Ptimer->Cnt 						= set_ms / TIMER_RESOLUTION;
		Ptimer->Init 						= set_ms / TIMER_RESOLUTION;
		Ptimer->Handle				= create_handle();
		// debugprintf("%d\r\n", Ptimer->Handle);
		return Ptimer->Handle;
	}
	return -1;
}

U32 afl_get_systick(void)
{
	return g_system_tick;
}

int afl_check_timer(U32 handle)
{
	register int r_timer_id;
	for(r_timer_id = 0; r_timer_id < TIMER_MAX; r_timer_id++)
	{
		_swtimer *Ptimer = &g_timer_table[r_timer_id];
		if(Ptimer->Handle == handle && Ptimer->En == ON)
		{
			return ON;
		}
		else if(Ptimer->Handle == handle && Ptimer->En == OFF)
		{
			return OFF;
		}
	}
	return -1;
}
