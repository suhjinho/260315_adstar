#include "adstar.h"

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

static void btn_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        debugprintf("button click!!\r\n");
    }
}

static void imgbtn_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        debugprintf("image button click!!\r\n");
    }
}

static void togglebtn_callback( EGL_HANDLE h, int event )
{
    if( event == TOGGLE_IMAGE_OFF )
    {
        debugprintf("toggle image off\r\n");
    }
	else if(event == TOGGLE_IMAGE_ON)
	{
		
		debugprintf("toggle image on\r\n");
	}
}

void button_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	SURFACE* btnimg1 = loadbmp("refrigerator_close.bmp");
	SURFACE* btnimg2 = loadbmp("refrigerator_open.bmp");
	SURFACE* toggleimg1 = loadbmp("off.bmp");
	SURFACE* toggleimg2 = loadbmp("on.bmp");
	
	EGL_HANDLE hWin;
	EGL_HANDLE btn;
	EGL_HANDLE imgbtn;
	EGL_HANDLE togglebtn;
	EGL_HANDLE label1;
	EGL_HANDLE label2;
	EGL_HANDLE label3;
	
	egl_init();	
	
    hWin =	egl_create_window("Window 1");
	
	btn = egl_create_button(100,250,100,50,"Button");
	egl_window_add_object(hWin,btn);
	egl_button_callback(btn,btn_callback);
	
	imgbtn = egl_create_image_button(btnimg1,btnimg2,310,172,128,128);
	egl_window_add_object(hWin,imgbtn);
	egl_image_button_callback(imgbtn,imgbtn_callback);
	
	togglebtn = egl_create_toggle_image(toggleimg1, toggleimg2, 550,250,144,46);
	egl_window_add_object(hWin, togglebtn);
	egl_toggle_image_callback(togglebtn,togglebtn_callback);
	
	label1 = egl_create_label(100,310,100,50,"Button");	
	egl_label_set_redraw_bg(label1,TRUE);
	egl_label_set_color(label1,MAKE_COLORREF(0,0,0));
	egl_window_add_object(hWin,label1);
		
	label2 = egl_create_label(310,310,128,50,"Image Button");	
	egl_label_set_redraw_bg(label2,TRUE);
	egl_label_set_color(label2,MAKE_COLORREF(0,255,0));
	egl_window_add_object(hWin,label2);
	
	label3 = egl_create_label(550,310,144,50,"Toggle Button");	
	egl_label_set_redraw_bg(label3,TRUE);
	egl_label_set_color(label3,MAKE_COLORREF(0,0,255));
	egl_window_add_object(hWin,label3);
	
	
	egl_window_show( hWin, TRUE );

    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
        egl_draw();		
		
    }	
	
}
