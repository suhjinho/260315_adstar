#ifndef __SWTIMER_H__
#define __SWTIMER_H__

#include "adStar.h"
#include "common.h"
#ifndef ON
#define ON 1
#endif

#ifndef OFF
#define OFF 0
#endif

#ifndef NULL
#define NULL 0
#endif

#ifndef TIMER_MAX
#define TIMER_MAX       			30
#endif

#define TIMER_ONCE          		1
#define TIMER_REPEAT         	2

#define TIMER_RESOLUTION 	10		// basic tick 10ms

void afl_timer_init(void);
void afl_watchdog_init(void);
int afl_timer_set(int set_ms, int mode, void(*fnct)(void*, void*), void *args1, void *args2);
void afl_timer_stop(int handle);
U32 afl_get_systick(void);
int afl_check_timer(U32 handle);
#endif //  __SWTIMER_H__
