#include "adstar.h"

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

void circlegauge_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	SURFACE* gauge_bg = loadbmp("car_gauge.bmp");
	EGL_HANDLE hWin;
	EGL_HANDLE c_gauge;
	EGL_CIRCLE_GAUGE_INFO CGInfo;
	
	egl_init();
	
	CGInfo.needle_x = 113;
	CGInfo.needle_y = 101;
	CGInfo.min_angle = -42;
	CGInfo.max_angle = 222;
	CGInfo.min_value = 0;
	CGInfo.max_value = 120;
	CGInfo.needle_length = 80;
	CGInfo.needle_thick = 3;
	
    hWin = egl_create_window("Window");
	
	c_gauge = egl_create_circle_gauge(gauge_bg, 286,37, &CGInfo);	
	
	egl_window_add_object(hWin, c_gauge);
		
	egl_window_show(hWin, TRUE);

	int gauge_value = 0;
	int gauge_flag = 0;
	
    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
		
		if(gauge_flag)
		{
			gauge_value++;
			if(gauge_value > 120)
			{
				gauge_value = 120;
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
		
		egl_circle_gauge_set_value(c_gauge, gauge_value);
			
        egl_draw();
    }		
}
