#include "adstar.h"


static void scroll1_callback( EGL_HANDLE h, int event )
{		
    if( event == SCBAR_CLICKED )
    {
		debugprintf("scroll 1 total count : %d   viewcount : %d  upcount : %d\r\n",egl_scroll_get_totalcount(h),egl_scroll_get_viewcount(h),egl_scroll_get_upcount(h));
    }
}

static void scroll2_callback( EGL_HANDLE h, int event )
{
    if( event == SCBAR_CLICKED )
    {
        debugprintf("scroll 2 total count : %d   viewcount : %d  upcount : %d\r\n",egl_scroll_get_totalcount(h),egl_scroll_get_viewcount(h),egl_scroll_get_upcount(h));
    }
}

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

void scroll_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	EGL_HANDLE hWin;
	EGL_HANDLE scroll1;
	EGL_HANDLE scroll2;

	egl_init();
	
    hWin =	egl_create_window("Window");		
	
	scroll1 = egl_create_scrollbar(200,100,200,40,20,5,FALSE);
	egl_window_add_object(hWin,scroll1);	
	egl_scrollbar_callback(scroll1,scroll1_callback);
	
	scroll2 = egl_create_scrollbar(450,100,40,200,40,10,TRUE);
	egl_window_add_object(hWin,scroll2);
	egl_scrollbar_callback(scroll2,scroll2_callback);
	
	egl_window_show(hWin, TRUE);	
    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
        egl_draw();
    }	
	
}
