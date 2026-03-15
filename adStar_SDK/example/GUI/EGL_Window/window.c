#include "adstar.h"

EGL_HANDLE hWin1;
EGL_HANDLE hWin2;
EGL_HANDLE btn1;
EGL_HANDLE btn2;

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

static void btn1_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        egl_window_show( hWin2, TRUE );
    }
}

static void btn2_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        egl_window_show( hWin1, TRUE );
    }
}

void window_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	SURFACE* bg1 = loadbmp("bg.bmp");
	SURFACE* bg2 = loadbmp("mp3bg.bmp");
	
	egl_init();
	
    hWin1 =	egl_create_window("Window 1");
	egl_window_set_bg(hWin1, bg1);	
	
	hWin2 = egl_create_window("Window 2");
	egl_window_set_bg(hWin2, bg2);
	
	btn1 = egl_create_button(100,300,200,50,"Go To 2nd Window");
	egl_window_add_object(hWin1,btn1);
	egl_button_callback(btn1,btn1_callback);
	
	btn2 = egl_create_button(500,300,200,50,"Go To 1st Window");
	egl_window_add_object(hWin2,btn2);
	egl_button_callback(btn2,btn2_callback);
	
	egl_window_show( hWin1, TRUE );

    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
        egl_draw();
    }	
	
}
