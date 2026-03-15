#include "adstar.h"


EGL_HANDLE hWin;
EGL_HANDLE slider1;
EGL_HANDLE slider2;

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

static void slider1_callback( EGL_HANDLE h, int event )
{
    if( event == SLR_CLICKED )
    {
		debugprintf("slider1 value : %d \r\n",egl_slider_get_pos(slider1));
    }
}

static void slider2_callback( EGL_HANDLE h, int event )
{
    if( event == SLR_CLICKED )
    {
		debugprintf("slider2 value : %d \r\n",egl_slider_get_pos(slider2));
    }
}

void slider_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	egl_init();
	
    hWin = egl_create_window("Window");
		
	slider1 = egl_create_slider(200,100,200,60,5,TICK_BOTH,FALSE);
	egl_window_add_object(hWin,slider1);
	egl_button_callback(slider1,slider1_callback);
	
	slider2 = egl_create_slider(500,100,60,200,5,TICK_BOTTOMRIGHT,TRUE);
	egl_slider_set_tickcolor(slider2,MAKE_COLORREF(0x0,0xff,0x0));
	egl_window_add_object(hWin,slider2);
	egl_button_callback(slider2,slider2_callback);
	
	egl_window_show( hWin, TRUE );

    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
        egl_draw();
    }	
}
