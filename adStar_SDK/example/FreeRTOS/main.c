#include "adstar.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

void boardinit();
void lcdon();

//for malloc in task

static char* main_sptr;
caddr_t _sbrk (size_t incr)
{
  extern char end;		/* Defined by the linker */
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
      debugstring("Heap and stack collision\n");
	  return (caddr_t)-1;
    }
  heap_end += incr;
  return (caddr_t) prev_heap_end;
}

xSemaphoreHandle xSemaphoreFAT = NULL;
xSemaphoreHandle xSemaphoreUART0 = NULL;
xSemaphoreHandle xSemaphoreLCD= NULL;
SURFACE* freertosBMP;

FATFS fs;
EGL_FONT* g_pFont;
void prvSetupHardware()
{
	FRESULT res;
	boardinit();

	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf(" FreeRTOS. System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	crtc_clock_init();
	lcdon();

	SURFACE* frame = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
	setframebuffer(frame);
	set_draw_target(frame);
	
	draw_rectfill(0,0,800,480,MAKE_COLORREF(255,255,255));	
	
	res = f_mount(DRIVE_NAND,&fs);
	if(res != FR_OK)
	{
		debugstring("File system mount error\r\n");
	}
	f_chdir("font");
	g_pFont = create_bmpfont("nanum_outline.fnt");
	if(!g_pFont)			
		debugprintf("Error BitMap Font \r\n");	
	bmpfont_settextencoding(g_pFont,NONE);
	f_chdir("..");	
	freertosBMP = loadbmp("FreeRTOS.bmp");	
	sound_init();

	bmpfont_draw(g_pFont,100,100,"FreeRTOS Demo program");
	bmpfont_draw(g_pFont,100,200,"Advanced Digital Chips Inc. http://www.adc.co.kr");
}

void lcdputstring(int x, int y,char* str)
{
	while(xSemaphoreTake(xSemaphoreLCD,10)!=pdTRUE);
	bmpfont_draw(g_pFont,x,y,str);
	xSemaphoreGive(xSemaphoreLCD);	
}
void lcdputbox(int x, int y,int w, int h,U8 r, U8 g, U8 b)
{
	while(xSemaphoreTake(xSemaphoreLCD,10)!=pdTRUE);	
	draw_rectfill(x,y,w,h,MAKE_COLORREF(r,g,b));
	xSemaphoreGive(xSemaphoreLCD);	
}
void lcdputbmp(int x, int y)
{
	while(xSemaphoreTake(xSemaphoreLCD,10)!=pdTRUE);
	drawsurface(freertosBMP,x,y);
	xSemaphoreGive(xSemaphoreLCD);	
}



#if _FS_REENTRANT==0
#error "you should define _FS_REENTRANT as 1 at fatfs/ff.h, and re-build library"
#endif
BOOL ff_cre_syncobj(BYTE vol, _SYNC_t* xSemaphore)
{
	xSemaphoreFAT = xSemaphoreCreateMutex();
	*(xSemaphoreHandle*)xSemaphore = xSemaphoreFAT;
	return TRUE;
}

BOOL ff_del_syncobj(_SYNC_t xSemaphore)
{
	return TRUE;
}
BOOL ff_req_grant(_SYNC_t xSemaphore)
{
	while(xSemaphoreTake(xSemaphore,10)!=pdTRUE);
		return TRUE;
}
void ff_rel_grant(_SYNC_t xSemaphore)
{
	xSemaphoreGive(xSemaphore);	
}


void safe_debugprintf(const char * rsp,	...)
{
	short	int len = 0;
	char print_buf[512];
	va_list args;
	while(xSemaphoreTake(xSemaphoreUART0,10)!=pdTRUE);
	if	(rsp) {	
		va_start(args, rsp);
		len = vsnprintf(print_buf, sizeof(print_buf), rsp, args);
		va_end(args);
	}
	debugstring(print_buf);
	xSemaphoreGive(xSemaphoreUART0);	
}

void vUartTask(void *pvParameters )
{
	int i=0;	
	while(1)
	{
		i++;		
		safe_debugprintf("UartTask %d\r\n",i);
		lcdputstring(rand()%(800-30),rand()%(480-20),(char*)__FUNCTION__);
		while(xSemaphoreTake(xSemaphoreLCD,10)!=pdTRUE);				
		xSemaphoreGive(xSemaphoreLCD);				
		vTaskDelay(configTICK_RATE_HZ/10);
	}
	
}

void vUartTask2(void *pvParameters )
{
	int i=0;
	while(1)
	{
		i++;
		safe_debugprintf("UartTask2 %d\r\n",i);
		lcdputbmp(rand()%(800-30),rand()%(480-20));
		vTaskDelay(configTICK_RATE_HZ);
	}
}

int main()
{
	main_sptr = (char*)get_cur_sp()-0x100;
	xTaskHandle xCreatedTask;
	prvSetupHardware();
	xSemaphoreUART0= xSemaphoreCreateMutex();
	xSemaphoreLCD= xSemaphoreCreateMutex();
	if( xTaskCreate( vUartTask, ( signed portCHAR * ) "vUartTask", configMINIMAL_STACK_SIZE + 1024, 0, tskIDLE_PRIORITY+1, &xCreatedTask ) != pdPASS )
	{
		debugstring("vSegTask create failed\r\n");
		while(1);
	}
	if( xTaskCreate( vUartTask2, ( signed portCHAR * ) "vUartTask2", configMINIMAL_STACK_SIZE + 1024, 0, tskIDLE_PRIORITY+2, &xCreatedTask ) != pdPASS )
	{
		debugstring("vSegTask create failed\r\n");
		while(1);
	}	
	
	vTaskStartScheduler();
	debugstring("\r\n======== Error ============\r\n");
	while(1);
	return 0;
}

void vApplicationTickHook( void )
{
	int tickcnt=xTaskGetTickCount();
	//1sec 
	if((tickcnt% configTICK_RATE_HZ)==0)
	{
		
	}

}
void vApplicationStackOverflowHook( xTaskHandle *pxTask, signed portCHAR *pcTaskName )
{
	asm("clr 13");//disable interrupt
	debugprintf("%s stack overlow\r\n",pcTaskName);
	asm("halt 1");
}
/*-----------------------------------------------------------*/

void vApplicationIdleHook( void )
{
const unsigned long ulMSToSleep = 5;

	/* Sleep to reduce CPU load, but don't sleep indefinitely in case there are
	tasks waiting to be terminated by the idle task. */
	delayms( ulMSToSleep );
}


/*-----------------------------------------------------------*/

void vApplicationMallocFailedHook( void )
{
	/* Can be implemented if required, but probably not required in this 
	environment and running this demo. */
}


/*-----------------------------------------------------------*/

void vAssertCalled( void )
{
	taskDISABLE_INTERRUPTS();
	for( ;; );
}


