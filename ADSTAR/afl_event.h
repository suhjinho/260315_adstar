#ifndef __EVENT_H__
#define __EVENT_H__

#include "adStar.h"

#define MAX_QUEUE	30
#define RET_OK		0
#define RET_ERROR	-1



struct _EV
{	
	int event;
	int param1;
	void* param2;
};

void afl_event_init();

int afl_event_push( int event,int param1, void* param2);
int afl_event_pop(struct _EV* pEV);
int afl_event_check();

#endif //__EVENT_H__
