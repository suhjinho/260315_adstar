
/*
FreeRTOS V5.4.1 - Copyright (C) 2009 Real Time Engineers Ltd.

This file is part of the FreeRTOS distribution.

FreeRTOS is free software; you can redistribute it and/or modify it	under 
the terms of the GNU General Public License (version 2) as published by the 
Free Software Foundation and modified by the FreeRTOS exception.
**NOTE** The exception to the GPL is included to allow you to distribute a
combined work that includes FreeRTOS without being obliged to provide the 
source code for proprietary components outside of the FreeRTOS kernel.  
Alternative commercial license and support terms are also available upon 
request.  See the licensing section of http://www.FreeRTOS.org for full 
license details.

FreeRTOS is distributed in the hope that it will be useful,	but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
more details.

You should have received a copy of the GNU General Public License along
with FreeRTOS; if not, write to the Free Software Foundation, Inc., 59
Temple Place, Suite 330, Boston, MA  02111-1307  USA.


***************************************************************************
*                                                                         *
* Looking for a quick start?  Then check out the FreeRTOS eBook!          *
* See http://www.FreeRTOS.org/Documentation for details                   *
*                                                                         *
***************************************************************************

1 tab == 4 spaces!

Please ensure to read the configuration and relevant port sections of the
online documentation.

http://www.FreeRTOS.org - Documentation, latest information, license and
contact details.

http://www.SafeRTOS.com - A version that is certified for use in safety
critical systems.

http://www.OpenRTOS.com - Commercial support, development, porting,
licensing and training services.
*/

/*-----------------------------------------------------------
* Implementation of functions defined in portable.h for the EISC AE32000 port.
*----------------------------------------------------------*/

/* Scheduler includes. */
#include "FreeRTOS.h"
#include "task.h"

#include "adstar.h"

/*
* Initialize the stack of a task to look exactly as if a call to
* portSAVE_CONTEXT had been called.
*
* See header file for description.
*/
portSTACK_TYPE *pxPortInitialiseStack( portSTACK_TYPE *pxTopOfStack, pdTASK_CODE pxCode, void *pvParameters )
{	
	pxTopOfStack--;
	pxTopOfStack -= 8;//for argument back-write when compiler optimize level is none.
	*pxTopOfStack-- = ( portSTACK_TYPE ) 0x3000;		// SR : SVC Mode + Enable Interrupt, vectored mode 
	*pxTopOfStack-- = ( portSTACK_TYPE ) pxCode;		// PC
	*pxTopOfStack-- = ( portSTACK_TYPE ) 0;				// LR
	*pxTopOfStack-- = ( portSTACK_TYPE ) 0;				// ER
	*pxTopOfStack-- = ( portSTACK_TYPE ) 0;				// MH
	*pxTopOfStack-- = ( portSTACK_TYPE ) 0;				// ML
	*pxTopOfStack-- = ( portSTACK_TYPE ) 0;				// CR1
	*pxTopOfStack-- = ( portSTACK_TYPE ) 0;				// CR0
	*pxTopOfStack-- = ( portSTACK_TYPE ) 15;			// R15
	*pxTopOfStack-- = ( portSTACK_TYPE ) 14;			// R14
	*pxTopOfStack-- = ( portSTACK_TYPE ) 13;			// R13
	*pxTopOfStack-- = ( portSTACK_TYPE ) 12;			// R12
	*pxTopOfStack-- = ( portSTACK_TYPE ) 11;			// R11
	*pxTopOfStack-- = ( portSTACK_TYPE ) 10;			// R10
	*pxTopOfStack-- = ( portSTACK_TYPE ) 9;			// R9
	*pxTopOfStack-- = ( portSTACK_TYPE ) pvParameters;				// R8 first arg
	*pxTopOfStack-- = ( portSTACK_TYPE ) 7;			// R7
	*pxTopOfStack-- = ( portSTACK_TYPE ) 6;			// R6
	*pxTopOfStack-- = ( portSTACK_TYPE ) 5;			// R5
	*pxTopOfStack-- = ( portSTACK_TYPE ) 4;			// R4
	*pxTopOfStack-- = ( portSTACK_TYPE ) 3;			// R3
	*pxTopOfStack-- = ( portSTACK_TYPE ) 2;			// R2
	*pxTopOfStack-- = ( portSTACK_TYPE ) 1;			// R1
	*pxTopOfStack = ( portSTACK_TYPE ) 0;			// R0
	return pxTopOfStack;
}
/* Start the first task. */
void vPortStartFirstTask();
__asm__ (
		 "	.global _SWIYield\n"
		 "	.section .text\n"
		 ".type _vPortStartFirstTask, @function \n"
		 "_vPortStartFirstTask:\n"
		 "jal	_vTaskSwitchContext \n"
		 "ldi	_pxCurrentTCB,%r0 \n" 
		 "ld		(%r0,0),%r0\n"
		 "ld		(%r0,0),%r2\n"
		 "mov	%r2,%sp\n" // _pxCurrentTCB->pxTopOfStack,change new task stack
		 "pop	%R0 - %R7\n"
		 "pop	%R8 - %R15\n"
		 "pop	%cr0,%cr1,%ml,%mh,%er,%lr,%pc,%sr\n"
		 );

void prvSetupTimerInterrupt()
{
	set_timer(0,1000/configTICK_RATE_HZ);
}

//called by vTaskStartScheduler at task.c
portBASE_TYPE xPortStartScheduler( void )
{
	//timer interrupt enable
	prvSetupTimerInterrupt();
	/* Start the first task. */
	vPortStartFirstTask();
	/* Should not get here! */
	return 0;
}

void vPortEndScheduler( void )
{

}

void vPortEnterCritical( void )
{
	portDISABLE_INTERRUPTS();
}
/*-----------------------------------------------------------*/

void vPortExitCritical( void )
{
	portENABLE_INTERRUPTS();
}
/*-----------------------------------------------------------*/

	// Time0 Tick ISR, 
void predef_isr1();
__asm__ (
		 ".section .ispm,\"ax\",@progbits\n"
		 ".align 1\n"
		 ".type _predef_isr1, @function\n"
		 "	.global _predef_isr1\n"
		 "_predef_isr1:\n"
		 "push	%cr0,%cr1,%ml,%mh,%er,%lr\n" // pc, sr pushed by H/W
		 "push	%R8 - %r15\n"
		 "push	%R0 - %R7\n"
		 "ldi	0x21,%r8\n"
		 "ldi	0xffff0000,%r9\n" //int clear
		 "st		%r8,(%r9,0)\n"

		 "jal	_vTaskIncrementTick \n"
		 
#if configUSE_PREEMPTION == 1
		 "mov	%sp,%r1 \n"
		 "ldi	_pxCurrentTCB,%r0 \n" 
		 "ld		(%r0,0),%r2\n"
		 "st		%r1,(%r2,0) \n" // _pxCurrentTCB->pxTopOfStack == sp
		 "jal	_vTaskSwitchContext\n"
		 "ld		(%r0,0),%r2\n"
		 "ld		(%r2,0),%r2\n"
		 "mov	%r2,%sp\n" // change new task stack
#endif
		 "pop	%R0 - %R7\n"
		 "pop	%R8 - %R15\n"
		 "pop	%cr0,%cr1,%ml,%mh,%er,%lr,%pc,%sr\n"
		 );

void swi1isr();
__asm__ (
		".section .ispm,\"ax\",@progbits\n"
		".align 1\n"
		".type _swi1isr, @function\n"
		"	.global _swi1isr\n"
		 "_swi1isr:\n"
		 "push	%cr0,%cr1,%ml,%mh,%er,%lr\n" // pc, sr pushed by H/W
		 "push	%R8 - %r15\n"
		 "push	%R0 - %R7\n"
		 "mov	%sp,%r1 \n"
		 "ldi	_pxCurrentTCB,%r0 \n" 
		 "ld		(%r0,0),%r2\n"
		 "st		%r1,(%r2,0) \n" // _pxCurrentTCB->pxTopOfStack == sp
		 "jal	_vTaskSwitchContext \n"
		 "ld		(%r0,0),%r2\n"
		 "ld		(%r2,0),%r3\n" // _pxCurrentTCB->pxTopOfStack
		 "mov	%r3,%sp\n" // change new task stack
		 "pop	%R0 - %R7\n"
		 "pop	%R8 - %R15\n"
		 "pop	%cr0,%cr1,%ml,%mh,%er,%lr,%pc,%sr\n"
		 );


