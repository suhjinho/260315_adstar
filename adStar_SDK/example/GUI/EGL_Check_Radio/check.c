#include "adstar.h"

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

EGL_HANDLE hWin;
EGL_HANDLE check1;
EGL_HANDLE check2;
EGL_HANDLE radio1;
EGL_HANDLE radio2;
EGL_HANDLE radio3;

static void check1_callback( EGL_HANDLE h, int event )
{
    if( event == CHECK_CHECKED )
    {
        debugprintf("check1 checked!!\r\n");
    }
	else if(event == CHECK_UNCHECKED)
	{
		debugprintf("check1 unchecked!!\r\n");		
	}
}

static void check2_callback( EGL_HANDLE h, int event )
{
    if( event == CHECK_CHECKED )
    {
        debugprintf("check2 checked!!\r\n");
    }
	else if(event == CHECK_UNCHECKED)
	{
		debugprintf("check2 unchecked!!\r\n");		
	}
}

static void radio1_callback( EGL_HANDLE h, int event )
{
    if( event == CHECK_CHECKED )
    {
        egl_checkbutton_set_check(radio1, TRUE);
		egl_checkbutton_set_check(radio2, FALSE);
		egl_checkbutton_set_check(radio3, FALSE);
		debugprintf("radio1 selected!!\r\n");
    }
	else if(event == CHECK_UNCHECKED)
		egl_checkbutton_set_check(radio1, TRUE);		
}

static void radio2_callback( EGL_HANDLE h, int event )
{
    if( event == CHECK_CHECKED )
    {
        egl_checkbutton_set_check(radio1, FALSE);
		egl_checkbutton_set_check(radio2, TRUE);
		egl_checkbutton_set_check(radio3, FALSE);
		debugprintf("radio2 selected!!\r\n");
    }
	else if(event == CHECK_UNCHECKED)
		egl_checkbutton_set_check(radio2, TRUE);	
}

static void radio3_callback( EGL_HANDLE h, int event )
{
    if( event == CHECK_CHECKED )
    {
        egl_checkbutton_set_check(radio1, FALSE);
		egl_checkbutton_set_check(radio2, FALSE);
		egl_checkbutton_set_check(radio3, TRUE);
		debugprintf("radio3 selected!!\r\n");
    }
	else if(event == CHECK_UNCHECKED)
		egl_checkbutton_set_check(radio3, TRUE);	
}

void check_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	egl_init();
	
    hWin =	egl_create_window("Window 1");
	
	check1 = egl_create_checkbutton(250,200,100,40,"Check 1",CHECK_STYLE_CHECKBUTTON);
	egl_checkbutton_callback(check1,check1_callback);
	egl_window_add_object(hWin, check1);
	
	check2 = egl_create_checkbutton(250,250,100,40,"Check 2",CHECK_STYLE_CHECKBUTTON);
	egl_checkbutton_callback(check2,check2_callback);
	egl_window_add_object(hWin, check2);
	
	radio1 = egl_create_checkbutton(450,200,100,40,"Radio 1",CHECK_STYLE_RADIOBUTTON);
	egl_checkbutton_callback(radio1,radio1_callback);
	egl_checkbutton_set_check(radio1,TRUE);
	egl_window_add_object(hWin, radio1);
	
	radio2 = egl_create_checkbutton(450,250,100,40,"Radio 2",CHECK_STYLE_RADIOBUTTON);
	egl_checkbutton_callback(radio2,radio2_callback);
	egl_window_add_object(hWin, radio2);
	
	radio3 = egl_create_checkbutton(450,300,100,40,"Radio 3",CHECK_STYLE_RADIOBUTTON);
	egl_checkbutton_callback(radio3,radio3_callback);
	egl_window_add_object(hWin, radio3);
	
	egl_window_show( hWin, TRUE );

    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
        egl_draw();
    }	
	
}
