/*
***************************************************************************
* 			uC/OS-III
*		The Real-Time Kernel
*
* EISC AE32000 Port
*
* File	: OS_CPU_A.S
* By	:S/W team ( Advanced Digital Chips Inc. www.adc.co.kr)
* Toolchain : GCC
***************************************************************************
*/
/*
***************************************************************************
*                          START MULTITASKING
*                       void OSStartHighRdy(void)
*
* Note : OSStartHighRdy() MUST:
*           1) OSTaskSwHook() 
*           2) SP = OSTCBHighRdyPtr->StkPtr
*           3) Switch to the highest priority task.
***************************************************************************
*/

.global _OSStartHighRdy					
.type _OSStartHighRdy, @function									
.section .dspm, "ax", @progbits
_OSStartHighRdy: 						
	jal   _OSTaskSwHook          # Call user defined task switch hook 

	ldi   _OSTCBHighRdyPtr, %r0										
	ld    (%r0, 0), %r0											   

	ld    (%r0, 0), %r1											   
	mov   %r1, %sp               # SP = OSTCBHighRdy->OSTCBStkPtr	   
	# Get SP of a new high priority task							   
	pop   %r0 - %r7												   
	pop   %r8 - %r15												   
	pop   %ml, %mh, %er, %lr, %pc, %sr								
	.size	_OSStartHighRdy, .-_OSStartHighRdy

/*
***************************************************************************
*                          
*                       void OSIntCtxSw(void)
*
* Note : 
*           1) OSTaskSwHook()
*           2) OSPrioCur = OSPrioHighRdy
*           3) OSTCBCurPtr = OSTCBHighRdyPtr
*			4) SP = OSTCBCurPtr->StkPtr
*			5) OS_CTX_RESTORE
***************************************************************************
*/

.global _OSIntCtxSw									
.type _OSIntCtxSw, @function						
.section .dspm, "ax", @progbits
_OSIntCtxSw:										
	jal  _OSTaskSwHook									

	ldi   _OSPrioHighRdy, %r0							
	ldbu  (%r0, 0), %r1
	ldi   _OSPrioCur, %r0								
	stb   %r1, (%r0, 0) # OSPrioCur = OSPrioHighRdy

	ldi   _OSTCBHighRdyPtr, %r0						
	ld    (%r0, 0), %r1  
	ldi	_OSTCBCurPtr, %r0
	st	  %r1, (%r0, 0)  # OSTCBCurPtr = OSTCBHighRdyPtr	


	ld    (%r1, 0), %r2								
	mov   %r2, %sp         # Get new task's stack ptr	

	pop   %r0 - %r7									
	pop   %r8 - %r15									
	pop   %ml, %mh, %er, %lr, %pc, %sr					
	.size	_OSIntCtxSw, .-_OSIntCtxSw

	
/*
***************************************************************************
*                          
*                       void OSCtxSw(void)
*
* Note : 
*           1) OS_CTX_SAVE
*           2) OSTCBCurPtr->StkPtr = SP
*           3) OSTaskSwHook()
*			4) OSPrioCur = OSPrioHighRdy
*			5) SP = OSTCBCurPtr->StkPtr
*			6) OS_CTX_RESTORE
***************************************************************************
*/
	
.global _OSCtxSw											
.type _OSCtxSw, @function				
.section .dspm, "ax", @progbits
_OSCtxSw:													
# This is a software interrupt service routine, %pc,%sr pushed by H/W
	push  %ml, %mh, %er, %lr
	push  %r8 - %r15		
	push  %r0 - %r7		

	ldi   _OSTCBCurPtr, %r3
	ld    (%r3, 0), %r0	
	mov   %sp, %r1			
	st    %r1, (%r0, 0)  # Save stack ptr in current task's TCB

	jal  _OSTaskSwHook										

	ldi   _OSTCBHighRdyPtr, %r0							
	ld    (%r0, 0), %r2  # OSTCBCur <= OSTCBHighRdy,		
	st	  %r2, (%r3, 0)  # so this is now current TCB		

	ldi   _OSPrioHighRdy, %r0								
	ldbu  (%r0, 0), %r1									
	ldi   _OSPrioCur, %r0									
	stb   %r1, (%r0, 0)									

	ld    (%r2, 0), %r2									
	mov   %r2, %sp         # Get new task's stack ptr		

	pop   %r0 - %r7										
	pop   %r8 - %r15										
	pop   %ml, %mh, %er, %lr, %pc, %sr					    
	.size	_OSCtxSw, .-_OSCtxSw
	
/*
***************************************************************************
*                                          TIME TICK HANDLER
*
* Note : 
*			1) OS_CTX_SAVE
*			2) OSIntNestingCtr__
*			3) if(OSIntNestingCtr==1){
*				OSTCBCurPtr->StkPtr = SP
*				}
*			4) Vector Clear
*			5) OSTimeTick()
*			6) OS_CTX_RESTORE
*
***************************************************************************
*/

.global _OSTickISR
.type _OSTickISR, @function					
.section .ispm, "ax", @progbits
_OSTickISR:					
	push  %ml, %mh, %er, %lr	
	push  %r8 - %r15			
	push  %r0 - %r7				

	ldi	_OSIntNestingCtr, %r2	
	ldbu	(%r2, 0), %r1		
	addq	1, %r1				
	stb	%r1, (%r2, 0)			
	cmp	1, %r1					
	jnz	1f						
	ldi	_OSTCBCurPtr,%r3		
	ld	(%r3,0),%r3
	mov	%sp, %r0				
	st		%r0, (%r3, 0)		

	1:							
	ldi		0x21 ,%r8				
	ldi		0xFFFF0000,%r9			
	st		%r8,(%r9,0)			
	jal		_OSTimeTick			
	jal		_OSIntExit				

	pop   %r0 - %r7				
	pop   %r8 - %r15			
	pop   %ml, %mh, %er, %lr, %pc, %sr
	.size	_OSTickISR, .-_OSTickISR
