/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_event.c
 * Date : 2020-02-04
 * Author :Bo-Seop Kim
 * Description : Circular queqe Implementation
 *
 ****************************************************************************/

 /****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "afl_event.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
 
/****************************************************************************
 * Global Variables
 ****************************************************************************/
static struct _EV g_ev [MAX_QUEUE];
static int g_ev_front;
static int g_ev_rear;
static int g_ev_cnt;

/****************************************************************************
 * Function Implementations
 ****************************************************************************/
 
void afl_event_init()
{
	int i;
	for(i = 0; i <= g_ev_cnt; i++)
	{
		g_ev[i].event 		= 0;
		g_ev[i].param1	= 0;
		g_ev[i].param2 	= NULL;
	}
	g_ev_front	= 0;
	g_ev_rear 	= 0;
	g_ev_cnt 		= 0;
}

int afl_event_push( int event, int param1, void* param2 )
{
	struct _EV* pTempEV;
	
	if (g_ev_cnt < MAX_QUEUE)
	{
		pTempEV = &g_ev[g_ev_front++];
		g_ev_front %= MAX_QUEUE;
		pTempEV->param1 = param1;
		pTempEV->param2 = param2;
		pTempEV->event = event;
		g_ev_cnt++;
		
		return RET_OK;
	}
	else
		return RET_ERROR;
}

int afl_event_pop(struct _EV *pEV)
{
	struct _EV* pTempEV;
	if (g_ev_cnt > 0)
	{
		pTempEV = &g_ev[g_ev_rear++];
		g_ev_rear %= MAX_QUEUE;
		pEV->param1 = pTempEV->param1;
		pEV->param2 = pTempEV->param2;
		pEV->event = pTempEV->event;
		g_ev_cnt--;
		
		return RET_OK;
	}
	else
		return RET_ERROR;
}

int afl_event_check()
{
	return g_ev_cnt;
}
