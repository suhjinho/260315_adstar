#include "adstar.h"

EGL_HANDLE hWin;
EGL_HANDLE btn;
EGL_HANDLE label;

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

BOOL my_touchinput( EGL_MSG* pMsg )
{
	BOOL touchdown;
	EGL_POINT touch_pt;
	if( process_touch( &touchdown, &touch_pt ) )
	{
		if( touchdown )
			pMsg->msgID = EGL_MSG_TOUCHED;
		else
			pMsg->msgID = EGL_MSG_UNTOUCHED;
		pMsg->param.point.x = touch_pt.x;
		pMsg->param.point.y = touch_pt.y;
		return TRUE;
	}
	return FALSE;
}

static void btn_callback( EGL_HANDLE h, int event )
{
	int msgtype = 0;
    if(event == BTN_CLICKED)
	{
		msgtype = egl_show_messagebox("Message box test",MB_OKCANCEL,my_touchinput);
		if(msgtype == IDOK)
			egl_label_set_text(label,"Click OK");
		else if(msgtype == IDCANCEL)
			egl_label_set_text(label,"Click Cancel");
	}
}

void messagebox_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	egl_init();	
	
    hWin =	egl_create_window("Window");
	
	btn = egl_create_button(300,200,200,50,"MessageBox");
	egl_window_add_object(hWin,btn);
	egl_button_callback(btn,btn_callback);
	
	label = egl_create_label(300, 150, 200, 50,"");
	egl_label_set_redraw_bg(label,TRUE);
	egl_window_add_object(hWin,label);
	
	egl_window_show( hWin, TRUE );
    
    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
        egl_draw();		
		
    }	
	
}
