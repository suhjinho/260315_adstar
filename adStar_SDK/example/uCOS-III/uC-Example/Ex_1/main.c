#include "adstar.h"
#include "includes.h"

#define SAFE_PRINTLINE		safe_debugprintf("%s , %d \r\n",__FILE__,__LINE__)
#define SAFE_PRINTVAR(A)	safe_debugprintf("%s , %d :%s=0x%x(%d)\r\n",__FILE__,__LINE__,#A,A,A)

/*
*********************************************************************************************************
*                                         GLOBAL VARIABLES
*********************************************************************************************************
*/

#define TERMINAL
#define AppTask_N	10
#define AppTask_stk_SIZE 512

static  OS_TCB   AppTaskStartTCB;
static  OS_TCB   AppTask_TCB[AppTask_N];

static  OS_MUTEX UartMutex;
static  OS_Q	AppQ;

static  CPU_STK  AppTaskStartStk[APP_TASK_START_STK_SIZE];
static  CPU_STK  AppTask_stk[AppTask_N][AppTask_stk_SIZE];
CPU_INT16U AppTaskData[AppTask_N];

static OS_SEM RandomSem;
static OS_SEM DrawSem;
static CPU_INT16U  RndNext;		// Used by Random generator

static SURFACE* frame;
static SURFACE* frame2;

/*
*********************************************************************************************************
*                                         FUNCTION PROTOTYPES
*********************************************************************************************************
*/

static void AppTaskStart(void* p_arg);
static void AppTask(void* p_arg);
static void TaskStartDispInit(void);

static CPU_INT16U Random (CPU_INT16U n);

static void sysinit(void);

static void safe_debugprintf ( const char *rsp,	... );
static void safe_debugstring ( const char *str );
static void safe_putch( char ch );

extern BOOL set_interrupt_direct ( int intnum, void ( *fp ) () );

#define  BLACK     0  /* VT102 Color Codes*/
#define  RED       1
#define  GREEN     2
#define  BROWN     3
#define  BLUE      4
#define  MAGENTA   5
#define  CYAN      6
#define  WHITE     7

void PutDec (CPU_INT08U x2);
void PutHex (CPU_INT08U x2);
void PutHex16 (CPU_INT16S x2);
void VT102DispStr(CPU_INT08U x, CPU_INT08U y, CPU_INT08U *s, CPU_INT08U fgcolor, CPU_INT08U bgcolor);
void VT102Attribute (CPU_INT08U fgcolor, CPU_INT08U bgcolor);
void VT102DispClrScr (CPU_INT08U fgcolor, CPU_INT08U bgcolor);
void VT102DispChar (CPU_INT08U x, CPU_INT08U y, CPU_INT08U c, CPU_INT08U fgcolor, CPU_INT08U bgcolor);

/*
*********************************************************************************************************
*                                         EXTERNAL FUNCTION PROTOTYPES
*********************************************************************************************************
*/

extern void boardinit(void);
extern void lcdon(void);
extern void	bf_init(void);
extern int bf_drawstring(int x, int y, char* str);

/*
*********************************************************************************************************
*                                         FOR MALLOC IN TASK
*********************************************************************************************************
*/

static char* main_sptr;
extern int _write(int file, char* ptr, size_t);

caddr_t _sbrk (size_t incr)
{
	extern char end;  /* Defined by the linker */
	char *prev_heap_end;
	static char *heap_end=0;

	char *sp = main_sptr;


	if (heap_end == 0)
	{
		heap_end = &end;
	}

	prev_heap_end = heap_end;

	if (heap_end + incr > sp)
	{
		_write (1, "Heap and stack collision\n", 25);
		return -1;
	}
	heap_end += incr;
	
	return (caddr_t) prev_heap_end;
}

/*
*********************************************************************************************************
*                                         MAIN FUNCTION
*********************************************************************************************************
*/

int main()
{
	main_sptr = (char*)(get_cur_sp()-0x100);
	
	OS_ERR  err;
	
	// Must be First
	sysinit();
	
	// Init uC/OS-III
	OSInit ( &err );
	
	OSMutexCreate( &UartMutex,
					"Uart Mutx",
					&err);
				
	OSQCreate( &AppQ,
		"My App Queue",
		10,
		&err);
	
	OSSemCreate( &RandomSem,
		"Random Semaphore",
		1,
		&err);
	
	OSSemCreate( &DrawSem,
		"Draw Semaphore",
		1,
		&err);
	
	// Create the start task
	OSTaskCreate ( ( OS_TCB * ) &AppTaskStartTCB,
	               ( CPU_CHAR * ) "App Task Start",
	               ( OS_TASK_PTR ) AppTaskStart,
	               ( void * ) 0,
	               ( OS_PRIO     ) APP_TASK_START_PRIO,
	               ( CPU_STK * ) &AppTaskStartStk[0],
	               ( CPU_STK_SIZE ) APP_TASK_START_STK_SIZE / 10,
	               ( CPU_STK_SIZE ) APP_TASK_START_STK_SIZE,
	               ( OS_MSG_QTY  ) 0,
	               ( OS_TICK     ) 0,
	               ( void * ) 0,
	               ( OS_OPT      ) ( OS_OPT_TASK_STK_CHK | OS_OPT_TASK_STK_CLR ),
	               ( OS_ERR * ) &err );

	// Start multitasking (i.e. give control to uC/OS-III)
	OSStart ( &err );
	
	return ( 0 );
}

/*
*********************************************************************************************************
*                                          STARTUP TASK
*
* Description : This is an example of a startup task.  As mentioned in the book's text, you MUST
*               initialize the ticker only once multitasking has started.
*
* Arguments   : p_arg   is the argument passed to 'AppTaskStart()' by 'OSTaskCreate()'.
*
* Returns     : none
*
* Notes       : 1) The first line of code is used to prevent a compiler warning because 'p_arg' is not
*                  used.  The compiler should not generate any code for this statement.
*********************************************************************************************************
*/

static  void  AppTaskStart ( void *p_arg )
{
	OS_ERR      err;
	( void ) p_arg;
	CPU_TS ts;
	OS_SEM_CTR ret;
	char string[100];
	
	CPU_Init();                                                   /* Initialize the uC/CPU services                   */
	set_timer ( 0, 1000 / OSCfg_TickRate_Hz );

	OSStatTaskCPUUsageInit(&err);
	
#ifdef TERMINAL
#else
	drawsetrgb(100, 100, 255);
	drawrectfill(0,0,getscreenwidth(),getscreenheight());
#endif
	
	TaskStartDispInit();
	
	CPU_INT32U i;
	for(i=0;i<AppTask_N;i++)
	{
		AppTaskData[i] = i+'0';
		OSTaskCreate ( ( OS_TCB * ) &AppTask_TCB[i],
			( CPU_CHAR * ) "App Task",
			( OS_TASK_PTR ) AppTask,
			( void * ) &AppTaskData[i],
			( OS_PRIO     ) i+1,
			( CPU_STK * ) &AppTask_stk[i][0],
			( CPU_STK_SIZE ) 0,
			( CPU_STK_SIZE ) AppTask_stk_SIZE,
			( OS_MSG_QTY  ) 0,
			( OS_TICK     ) 0,
			( void * ) 0,
			( OS_OPT      ) ( OS_OPT_TASK_STK_CHK | OS_OPT_TASK_STK_CLR ),
			( OS_ERR * ) &err );
		// SAFE_PRINTVAR(err);
	}
	
	while ( 1 )                                            /* Task body, always written as an infinite loop.   */
	{
#ifdef TERMINAL
		
		// Display Tasks Running
		OSMutexPend(&UartMutex,0,OS_OPT_PEND_BLOCKING,&ts,&err);
		sprintf(string,"%5d",(CPU_INT16U)OSTaskQty);
		VT102DispStr(19,22,string,WHITE,BLUE);
		
		// Display CPU Usage in %
		sprintf(string,"%3d",(CPU_INT16U)OSStatTaskCPUUsage);
		VT102DispStr(37,22,string,WHITE,BLUE);
		
		// Display Context Switches Per Second
		sprintf(string,"%10d",(CPU_INT16U)OSTaskCtxSwCtr);
		VT102DispStr(19,23,string,WHITE,BLUE);
		OSMutexPost(&UartMutex,OS_OPT_NONE,&err);
#else

		ret = OSSemPend( &DrawSem,
			0,
			OS_OPT_PEND_BLOCKING,
			&ts,
			&err);
		
		drawrectfill(0,390,getscreenwidth(),30);
		sprintf(string,"#Task            :  %5d   CPU Usage :  %5d%% ",(CPU_INT16U)OSTaskQty,(CPU_INT16U)OSStatTaskCPUUsage);
		bf_drawstring(0,390,string);
		
		drawrectfill(0,420,getscreenwidth(),30);
		sprintf(string,"#Task Switch/Sec :  %5d",(CPU_INT16U)OSTaskCtxSwCtr);
		bf_drawstring(0,420,string);
		
		OSSemPost( &DrawSem,
				OS_OPT_POST_1,
				&err);
#endif
		OSTaskCtxSwCtr = 0;

		OSTimeDly(OS_CFG_TICK_RATE_HZ/1,OS_OPT_TIME_DLY,&err);
	}
}
static void TaskStartDispInit(void)
{
	
#ifdef TERMINAL
	VT102DispClrScr(WHITE,BLACK);

	// 80 x 25
	
	// VT102DispStr( 1,  1,"================================================================================", WHITE, GREEN);
	// VT102DispStr( 1,  2,"12345678901234567890123456789012345678901234567890123456789012345678901234567890", WHITE, GREEN);
	// VT102DispStr( 1,  3,"1         2         3         4         5         6         7         8         ", WHITE, GREEN);
	// VT102DispStr( 1, 24,"===============================================================================", WHITE, GREEN);
	VT102DispStr(26,  1,"uC/OS-III, The Real-Time Kernel", WHITE, RED);
	VT102DispStr(33,  2,"Jean J. Labrosse", WHITE, BLACK);
	VT102DispStr(35,  4,"EXAMPLE #1", WHITE, BLACK);
	VT102DispStr( 1, 22, "#Tasks          : xxxxx  CPU Usage: xxx %", WHITE, BLACK);
	VT102DispStr( 1, 23, "#Task switch/sec: xxxxx", WHITE, BLACK);
	VT102DispStr(28, 24,"Advanced Digital Chips, Inc.", WHITE, BLACK);
#else
	
 // bf_drawstring(0,0     ,"01234567890123456789012345678901234567890123456789");
 // bf_drawstring(0,30    ,"         1         2         3         4         5");
	bf_drawstring(0,0     ,"                                                  ");
	bf_drawstring(0,30	  ,"          uC/OS-III, The Real-Time Kernel         ");
	bf_drawstring(0,60    ,"                Jean J. Labrosse                  ");
	bf_drawstring(0,90    ,"                                                  ");
	bf_drawstring(0,120   ,"                   EXAMPLE #1                     ");
	bf_drawstring(0,150   ,"                                                  ");
	bf_drawstring(0,180   ,"                                                  ");
	bf_drawstring(0,210   ,"                                                  ");
	bf_drawstring(0,240   ,"                                                  ");
	bf_drawstring(0,270   ,"                                                  ");
	bf_drawstring(0,300   ,"                                                  ");
	bf_drawstring(0,330   ,"                                                  ");
	bf_drawstring(0,360   ,"                                                  ");
	bf_drawstring(0,390   ,"#Task            :        CPU Usage :       %     ");
	bf_drawstring(0,420   ,"#Task Switch/Sec :                                ");
	bf_drawstring(0,450   ,"            Advanced Digital Chips, Inc           ");
#endif
}

static void AppTask(void* p_arg)
{
	OS_ERR err;
	CPU_TS ts;
	p_arg = p_arg;//avoid warning
	
	CPU_INT08U x;
	CPU_INT08U y;
	
	OS_SEM_CTR ret;
	
	while(1)
	{
		ret = OSSemPend( &RandomSem,
			0,
			OS_OPT_PEND_BLOCKING,
			&ts,
			&err);
		
		if(err == OS_ERR_NONE)
		{
#ifdef TERMINAL
			x = Random(80);
			y = Random(15);

			OSSemPost( &RandomSem,
				OS_OPT_POST_1,
				&err);
			
			OSMutexPend(&UartMutex,0,OS_OPT_PEND_BLOCKING,&ts,&err);
			VT102DispChar(x + 1, y + 6, *((char*)p_arg), WHITE, BLACK);
			OSMutexPost(&UartMutex,OS_OPT_NONE,&err);
#else
			x = Random(49);			
			y = Random(5);
			
			OSSemPost( &RandomSem,
				OS_OPT_POST_1,
				&err);
			
			ret = OSSemPend( &DrawSem,
			0,
			OS_OPT_PEND_BLOCKING,
			&ts,
			&err);
			
			drawrectfill( x*16, (y+6)*30, 16, 24);
			bf_drawstring( x*16, (y+6)*30, (char*)p_arg);

			OSSemPost( &DrawSem,
				OS_OPT_POST_1,
				&err);
#endif
		}
		
		OSTimeDly(OS_CFG_TICK_RATE_HZ/100,OS_OPT_TIME_DLY,&err);
	}
}

static CPU_INT16U Random (CPU_INT16U n)
{
	RndNext = (CPU_INT16U)RndNext * 515245 + 12345;
	return ((CPU_INT16U)(RndNext / 256) % (n + 1));
}

static void sysinit()
{
	// swi 1
	set_interrupt_direct ( 0x11, OSCtxSw );
	
	// tick timer
	set_interrupt_direct ( 0x21, OSTickISR );
	
	boardinit();
	uart_config(DEBUG_CHANNEL,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR uC/OS-III System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
#ifdef TERMINAL
#else
	FATFS fs;
	f_mount(DRIVE_NAND,&fs);

	crtc_clock_init();
	
	frame = createframe(800,480,16);
	frame2 = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);

	setdoubleframebuffer(frame,frame2);
	
	setdrawtarget(frame);
	drawsetrgb(0, 0, 0);
	drawrectfill(0,0,getscreenwidth(),getscreenheight());
	
	bf_init();

	lcdon();
#endif
	
	return ;
}

void PutDec (CPU_INT08U x2)
{
	CPU_INT08U x0;
	CPU_INT08U x1;

	x0 = (x2 % 10);
	x2 /= 10;
	x1 = (x2 % 10);
	x2 /= 10;
	if (x2) {
		uart_putch(DEBUG_CHANNEL, x2 + '0');
	}
	if (x1 || x2) {
		uart_putch(DEBUG_CHANNEL, x1 + '0');
	}
	uart_putch(DEBUG_CHANNEL, x0 + '0');
}

void PutHex (CPU_INT08U x2)
{
	CPU_INT08U	x0;
	CPU_INT08U	x1;

	x0 = (x2 % 16);
	x2 /= 16;
	x1 = (x2 % 16);
	x2 /= 16;

	if (x2)
		uart_putch(DEBUG_CHANNEL, x2 + '0');
	if (x1 || x2)
		uart_putch(DEBUG_CHANNEL, x1 + '0');
	uart_putch(DEBUG_CHANNEL, x0 + '0');
}

void PutHex16 (CPU_INT16S x2)
{
    CPU_INT08U  data;

    data = (CPU_INT08U)((x2 & 0xff00) >> 8);
    PutHex (data);
    data = (CPU_INT08U)(x2 & 0xff);
    PutHex (data);
}

void VT102Attribute (CPU_INT08U fgcolor, CPU_INT08U bgcolor)
{
	uart_putch(DEBUG_CHANNEL, 0x1b);
	uart_putch(DEBUG_CHANNEL, '[');
	PutDec(30 + fgcolor);
	uart_putch(DEBUG_CHANNEL, ';');
	PutDec(40 + bgcolor);
	uart_putch(DEBUG_CHANNEL, 'm');
}

void VT102DispClrScr (CPU_INT08U fgcolor, CPU_INT08U bgcolor)
{
	VT102Attribute(fgcolor, bgcolor);
	debugstring("\x1B[2J");
}

void VT102DispChar (CPU_INT08U x, CPU_INT08U y, CPU_INT08U c, CPU_INT08U fgcolor, CPU_INT08U bgcolor)
{
	VT102Attribute(fgcolor, bgcolor);
	uart_putch(DEBUG_CHANNEL, 0x1B);
	uart_putch(DEBUG_CHANNEL, '[');
	PutDec(y);
	uart_putch(DEBUG_CHANNEL, ';');
	PutDec(x);
	uart_putch(DEBUG_CHANNEL, 'H');
	uart_putch(DEBUG_CHANNEL, c);
}

void VT102DispStr(CPU_INT08U x, CPU_INT08U y, CPU_INT08U *s, CPU_INT08U fgcolor, CPU_INT08U bgcolor)
{
	VT102Attribute(fgcolor, bgcolor);
	uart_putch(DEBUG_CHANNEL, 0x1B);
	uart_putch(DEBUG_CHANNEL, '[');
	PutDec(y);
	uart_putch(DEBUG_CHANNEL, ';');
	PutDec(x);
	uart_putch(DEBUG_CHANNEL, 'H');
	debugstring(s);	
}

static void safe_debugprintf ( const char *rsp,	... )
{
	CPU_TS ts;
	OS_ERR err;
	short	int len = 0;
	char print_buf[128];
	va_list args;
	
	OSMutexPend(&UartMutex,0,OS_OPT_PEND_BLOCKING,&ts,&err);
	
	if	( rsp )
	{
		va_start ( args, rsp );
		len = vsnprintf ( print_buf, sizeof ( print_buf ), rsp, args );
		va_end ( args );
	}

	debugstring ( print_buf );
	OSMutexPost(&UartMutex,OS_OPT_NONE,&err);
}

static void safe_debugstring ( const char *str)
{
	CPU_TS ts;
	OS_ERR err;
	
	OSMutexPend(&UartMutex,0,OS_OPT_PEND_BLOCKING,&ts,&err);
	debugstring (str);
	OSMutexPost(&UartMutex,OS_OPT_NONE,&err);
}

static void safe_putch(char ch)
{
	CPU_TS ts;
	OS_ERR err;

	OSMutexPend(&UartMutex,0,OS_OPT_PEND_BLOCKING,&ts,&err);	
	uart_putch(DEBUG_CHANNEL, ch);
	OSMutexPost(&UartMutex,OS_OPT_NONE,&err);
}
