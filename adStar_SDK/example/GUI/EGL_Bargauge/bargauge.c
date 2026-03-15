#include "adstar.h"

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

int gauge_value = 0;
int gauge_flag = 0;

void TIMER0ISR()
{
	if(gauge_flag)
	{
		gauge_value++;
		if(gauge_value > 50)
		{
			gauge_value = 50;
			gauge_flag = 0;
		}
    }
    else
    {
		gauge_value--;
		if(gauge_value < 0)
		{
			gauge_value = 0;
			gauge_flag = 1;
		}
	}	
}

void bargauge_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	EGL_HANDLE hWin;
	EGL_HANDLE b_gauge1;
	EGL_BAR_GAUGE_INFO BGInfo1;
	
	EGL_HANDLE b_gauge2;
	EGL_BAR_GAUGE_INFO BGInfo2;
	
	egl_init();
	
	hWin =	egl_create_window("Window");
	
	BGInfo1.min_value = 0;
	BGInfo1.max_value = 50;
	BGInfo1.bVertical = TRUE;
	BGInfo1.tickmarksize = 5;
	BGInfo1.tickmarkstep = 5;
	BGInfo1.tickmarkmajorstep = 10;
	BGInfo1.bg = NULL;
	
	b_gauge1 = egl_create_bar_gauge(200,100,60,300,&BGInfo1);
	egl_window_add_object(hWin,b_gauge1);
	
	BGInfo2.min_value = 0;
	BGInfo2.max_value = 50;
	BGInfo2.bVertical = FALSE;
	BGInfo2.tickmarksize = 5;
	BGInfo2.tickmarkstep = 5;
	BGInfo2.tickmarkmajorstep = 10;
	BGInfo2.bg = NULL;
	
	b_gauge2 = egl_create_bar_gauge(300,200,300,60,&BGInfo2);
	egl_window_add_object(hWin,b_gauge2);
	
	egl_window_show( hWin, TRUE );

	set_interrupt(INTNUM_TIMER0,TIMER0ISR);
	set_timer(0,100);
		
	
	while(1)
    {
		if( process_touch( &touchdown, &touch_pt ) )  
			egl_user_touch_input( touchdown, &touch_pt );
		
       egl_bar_gauge_set_value(b_gauge1, gauge_value);
       egl_bar_gauge_set_value(b_gauge2, gauge_value);
       egl_draw();   
    }

}
