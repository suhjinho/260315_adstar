
#include "adstar.h"
extern void boardinit();
extern void lcdon();
extern void touchinit();
extern bool get_touchxy(int* x, int* y);
extern void messagebox_main();

BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint)
{
	static BOOL mypushed=FALSE;
	static int oldx,oldy;
	if(get_touchxy(&pPoint->x,&pPoint->y))
	{
		mypushed = TRUE;
		oldx = pPoint->x;
		oldy = pPoint->y;
		*touchdown=TRUE;

		return TRUE;
	}
	else
	{
		if(mypushed)
		{
			mypushed=FALSE;
			pPoint->x = oldx ;
			pPoint->y = oldy ;
			*touchdown=FALSE;

			return TRUE;
		}
		return FALSE;
	}
}

extern void messagebox_main();

int main()
{
	FATFS fs;
	boardinit();
	init_interrupt();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	DEBUGPRINTF("ADSTAR EGL Messagebox.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	sound_init();

	f_mount(DRIVE_NAND,&fs);
	twi_set_freq (100000);
	
	touchinit();
	
	crtc_clock_init();

	SURFACE *frame = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
	setframebuffer(frame);
	lcdon();

	set_draw_target(frame);
	draw_rectfill(0,0,800,480,MAKE_COLORREF(0xff,0xff,0xff));
		
	messagebox_main();

	return 0;
}
