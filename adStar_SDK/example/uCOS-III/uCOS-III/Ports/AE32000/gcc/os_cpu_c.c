/*
*********************************************************************************************************
*                                                uC/OS-III
*                                          The Real-Time Kernel
*
*
*                           (c) Copyright 2009-2010; Micrium, Inc.; Weston, FL
*                    All rights reserved.  Protected by international copyright laws.
*
*                                           EISC AE32000 Port
*
* File      : OS_CPU_C.C
* Version   : V3.01.2
* By        : S/W team , Advanced Digital Chips Inc. http://www.adc.co.kr
*             
* Toolchain : GNU C Compiler
*********************************************************************************************************
*/

#define   OS_CPU_GLOBALS

/*$PAGE*/
/*
*********************************************************************************************************
*                                             INCLUDE FILES
*********************************************************************************************************
*/

#include  <os.h>

/*
*********************************************************************************************************
*                                           IDLE TASK HOOK
*
* Description: This function is called by the idle task.  This hook has been added to allow you to do
*              such things as STOP the CPU to conserve power.
*
* Arguments  : None.
*
* Note(s)    : None.
*********************************************************************************************************
*/

void  OSIdleTaskHook (void)
{
#if OS_CFG_APP_HOOKS_EN > 0u
	if (OS_AppIdleTaskHookPtr != (OS_APP_HOOK_VOID)0) {
		(*OS_AppIdleTaskHookPtr)();
	}
#endif
}


/*$PAGE*/
/*
*********************************************************************************************************
*                                       OS INITIALIZATION HOOK
*
* Description: This function is called by OSInit() at the beginning of OSInit().
*
* Arguments  : None.
*
* Note(s)    : None.
*********************************************************************************************************
*/

void  OSInitHook (void)
{
	//Nothing
}


/*$PAGE*/
/*
*********************************************************************************************************
*                                         STATISTIC TASK HOOK
*
* Description: This function is called every second by uC/OS-III's statistics task.  This allows your
*              application to add functionality to the statistics task.
*
* Arguments  : None.
*
* Note(s)    : None.
*********************************************************************************************************
*/

void  OSStatTaskHook (void)
{
#if OS_CFG_APP_HOOKS_EN > 0u
	if (OS_AppStatTaskHookPtr != (OS_APP_HOOK_VOID)0) {
		(*OS_AppStatTaskHookPtr)();
	}
#endif
}


/*$PAGE*/
/*
*********************************************************************************************************
*                                          TASK CREATION HOOK
*
* Description: This function is called when a task is created.
*
* Arguments  : p_tcb        Pointer to the task control block of the task being created.
*
* Note(s)    : None.
*********************************************************************************************************
*/

void  OSTaskCreateHook (OS_TCB  *p_tcb)
{
#if OS_CFG_APP_HOOKS_EN > 0u
	if (OS_AppTaskCreateHookPtr != (OS_APP_HOOK_TCB)0) {
		(*OS_AppTaskCreateHookPtr)(p_tcb);
	}
#else
	(void)p_tcb;                                            /* Prevent compiler warning                               */
#endif
}


/*$PAGE*/
/*
*********************************************************************************************************
*                                           TASK DELETION HOOK
*
* Description: This function is called when a task is deleted.
*
* Arguments  : p_tcb        Pointer to the task control block of the task being deleted.
*
* Note(s)    : None.
*********************************************************************************************************
*/

void  OSTaskDelHook (OS_TCB  *p_tcb)
{
#if OS_CFG_APP_HOOKS_EN > 0u
	if (OS_AppTaskDelHookPtr != (OS_APP_HOOK_TCB)0) {
		(*OS_AppTaskDelHookPtr)(p_tcb);
	}
#else
	(void)p_tcb;                                            /* Prevent compiler warning                               */
#endif
}


/*$PAGE*/
/*
*********************************************************************************************************
*                                            TASK RETURN HOOK
*
* Description: This function is called if a task accidentally returns.  In other words, a task should
*              either be an infinite loop or delete itself when done.
*
* Arguments  : p_tcb        Pointer to the task control block of the task that is returning.
*
* Note(s)    : None.
*********************************************************************************************************
*/

void  OSTaskReturnHook (OS_TCB  *p_tcb)
{
#if OS_CFG_APP_HOOKS_EN > 0u
	if (OS_AppTaskReturnHookPtr != (OS_APP_HOOK_TCB)0) {
		(*OS_AppTaskReturnHookPtr)(p_tcb);
	}
#else
	(void)p_tcb;                                            /* Prevent compiler warning                               */
#endif
}


/*$PAGE*/
/*
**********************************************************************************************************
*                                       INITIALIZE A TASK'S STACK
*
* Description: This function is called by OS_Task_Create() or OSTaskCreateExt() to initialize the stack
*              frame of the task being created. This function is highly processor specific.
*
* Arguments  : p_task       Pointer to the task entry point address.
*
*              p_arg        Pointer to a user supplied data area that will be passed to the task
*                               when the task first executes.
*
*              p_stk_base   Pointer to the base address of the stack.
*
*              stk_size     Size of the stack, in number of CPU_STK elements.
*
*              opt          Options used to alter the behavior of OS_Task_StkInit().
*                            (see OS.H for OS_TASK_OPT_xxx).
*
* Returns    : Always returns the location of the new top-of-stack' once the processor registers have
*              been placed on the stack in the proper order.
*
* Note(s)    : 1) Interrupts are enabled when task starts executing.
*
*              2) All tasks run in Thread mode, using process stack.
**********************************************************************************************************
*/

CPU_STK  *OSTaskStkInit (OS_TASK_PTR    p_task,
	void          *p_arg,
	CPU_STK       *p_stk_base,
	CPU_STK       *p_stk_limit,
	CPU_STK_SIZE   stk_size,
	OS_OPT         opt)
{
	CPU_STK  *p_stk;


	(void)opt;                                              /* Prevent compiler warning                               */

	p_stk = &p_stk_base[stk_size];                          /* Load stack pointer                                     */
	/* Registers stacked as if auto-saved on exception        */
	
	--p_stk ;*p_stk = (CPU_STK)0x3000;                   /* SR : SVC Mode + Enable Interrupt, vectored mode                                                    */
	--p_stk ;*p_stk = (CPU_STK)p_task;                   /* PC : Entry Point                                            */
	--p_stk ;*p_stk = (CPU_STK)OS_TaskReturn;            /* LR */
	--p_stk ;*p_stk = (CPU_STK)0;                        /* ER */
	--p_stk ;*p_stk = (CPU_STK)0;                        /* MH */
	--p_stk ;*p_stk = (CPU_STK)0;                        /* ML */
//	--p_stk ;*p_stk = (CPU_STK)0;                        /* CR1 */
//	--p_stk ;*p_stk = (CPU_STK)0;                        /* CR0 */
	--p_stk ;*p_stk = (CPU_STK)15;                        /* R15 */
	--p_stk ;*p_stk = (CPU_STK)14;                        /* R14 */
	--p_stk ;*p_stk = (CPU_STK)13;                        /* R13 */
	--p_stk ;*p_stk = (CPU_STK)12;                        /* R12 */
	--p_stk ;*p_stk = (CPU_STK)11;                        /* R11 */
	--p_stk ;*p_stk = (CPU_STK)10;                        /* R10 */
	--p_stk ;*p_stk = (CPU_STK)9;                        /* R9 */
	--p_stk ;*p_stk = (CPU_STK)p_arg;                        /* R8  argument 0*/
	--p_stk ;*p_stk = (CPU_STK)7;                        /* R7 */
	--p_stk ;*p_stk = (CPU_STK)6;                        /* R6 */
	--p_stk ;*p_stk = (CPU_STK)5;                        /* R5 */
	--p_stk ;*p_stk = (CPU_STK)4;                        /* R4 */
	--p_stk ;*p_stk = (CPU_STK)3;                        /* R3 */
	--p_stk ;*p_stk = (CPU_STK)2;                        /* R2 */
	--p_stk ;*p_stk = (CPU_STK)1;                        /* R1 */
	--p_stk ;*p_stk = (CPU_STK)0;                        /* R0 */
	
	return (p_stk);
}


/*$PAGE*/
/*
*********************************************************************************************************
*                                           TASK SWITCH HOOK
*
* Description: This function is called when a task switch is performed.  This allows you to perform other
*              operations during a context switch.
*
* Arguments  : None.
*
* Note(s)    : 1) Interrupts are disabled during this call.
*              2) It is assumed that the global pointer 'OSTCBHighRdyPtr' points to the TCB of the task
*                 that will be 'switched in' (i.e. the highest priority task) and, 'OSTCBCurPtr' points
*                 to the task being switched out (i.e. the preempted task).
*********************************************************************************************************
*/

void  OSTaskSwHook (void)
{
#if OS_CFG_TASK_PROFILE_EN > 0u
	CPU_TS  ts;
#endif
#ifdef  CPU_CFG_INT_DIS_MEAS_EN
	CPU_TS  int_dis_time;
#endif



#if OS_CFG_APP_HOOKS_EN > 0u
	if (OS_AppTaskSwHookPtr != (OS_APP_HOOK_VOID)0) {
		(*OS_AppTaskSwHookPtr)();
	}
#endif

#if OS_CFG_TASK_PROFILE_EN > 0u
	ts = OS_TS_GET();
	if (OSTCBCurPtr != OSTCBHighRdyPtr) {
		OSTCBCurPtr->CyclesDelta  = ts - OSTCBCurPtr->CyclesStart;
		OSTCBCurPtr->CyclesTotal += (OS_CYCLES)OSTCBCurPtr->CyclesDelta;
	}

	OSTCBHighRdyPtr->CyclesStart = ts;
#endif

#ifdef  CPU_CFG_INT_DIS_MEAS_EN
	int_dis_time = CPU_IntDisMeasMaxCurReset();             /* Keep track of per-task interrupt disable time          */
	if (OSTCBCurPtr->IntDisTimeMax < int_dis_time) {
		OSTCBCurPtr->IntDisTimeMax = int_dis_time;
	}
#endif

#if OS_CFG_SCHED_LOCK_TIME_MEAS_EN > 0u
	/* Keep track of per-task scheduler lock time             */
	if (OSTCBCurPtr->SchedLockTimeMax < OSSchedLockTimeMaxCur) {
		OSTCBCurPtr->SchedLockTimeMax = OSSchedLockTimeMaxCur;
	}
	OSSchedLockTimeMaxCur = (CPU_TS)0;                      /* Reset the per-task value                               */
#endif
}


/*$PAGE*/
/*
*********************************************************************************************************
*                                              TICK HOOK
*
* Description: This function is called every tick.
*
* Arguments  : None.
*
* Note(s)    : 1) This function is assumed to be called from the Tick ISR.
*********************************************************************************************************
*/

void  OSTimeTickHook (void)
{
#if OS_CFG_APP_HOOKS_EN > 0u
	if (OS_AppTimeTickHookPtr != (OS_APP_HOOK_VOID)0) {
		(*OS_AppTimeTickHookPtr)();
	}
#endif
}



	



