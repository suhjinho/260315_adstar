#include "adstar.h"

EGL_HANDLE hWin;

EGL_HANDLE pgbar1;
EGL_HANDLE pgbar2;
EGL_HANDLE pgbar3;

int count = 0;
extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

void TIMER0ISR()
{
	count++;
	if(count>100)
		count = 0;
}

void progressbar_main()
{
	EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
	
	char str[10];
	
	egl_init();
	
    hWin =	egl_create_window("Window 1");
	
	pgbar1 = egl_create_progressbar(200,150,200,50,"pgbar1",PGBAR_STYLE_NOMAL,FALSE);
	egl_window_add_object(hWin,pgbar1);
	
	pgbar2 = egl_create_progressbar(200,300,200,50,"pgbar2",PGBAR_STYLE_DIV,FALSE);
	egl_progressbar_set_barcolor(pgbar2,MAKE_COLORREF(255,255,0));
	egl_window_add_object(hWin,pgbar2);
	
	pgbar3 = egl_create_progressbar(450,150,50,200,"pgbar3",PGBAR_STYLE_NOMAL,TRUE);
	egl_progressbar_set_textcolor(pgbar3,MAKE_COLORREF(0,200,200));
	egl_window_add_object(hWin,pgbar3);
	
	egl_window_show( hWin, TRUE );

	set_interrupt(INTNUM_TIMER0, TIMER0ISR);
	set_timer(0,50);
	
    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		
		sprintf(str,"%3d%%",count);
		
		egl_progressbar_set_pos(pgbar1,count);
		egl_progressbar_set_text(pgbar1,str);
		egl_progressbar_set_pos(pgbar2,count);
		egl_progressbar_set_text(pgbar2,str);
		egl_progressbar_set_pos(pgbar3,count);
		egl_progressbar_set_text(pgbar3,str);
		
        egl_draw();
    }	
	
}
