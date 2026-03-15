#include "adstar.h"

BOOL my_touchinput( EGL_MSG* pMsg );

EGL_FONT* nanumfont;
EGL_FONT* batangfont;

EGL_HANDLE passwd_init();
EGL_HANDLE mp3player_init();
void mp3plyer_proc();
EGL_HANDLE car_info();
void car_info_proc();
EGL_HANDLE refrigerator_init();

EGL_HANDLE hWin_Car;
EGL_HANDLE hWin_Intro;
EGL_HANDLE hWin_mp3;
EGL_HANDLE hWin_refrigerator;
EGL_HANDLE hWin_passwd;

SURFACE* surf_close_72;
SURFACE* surf_close_72_pressed;

extern BOOL process_touch( BOOL* touchdown, EGL_POINT* pPoint );

static void btn_car_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        egl_window_show( hWin_Car, TRUE );
    }
}
static void btn_mp3_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
		egl_window_show( hWin_mp3, TRUE );
    }
}
static void btn_refrigerator_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        egl_window_show( hWin_refrigerator, TRUE );
    }
}
static void btn_passwd_callback( EGL_HANDLE h, int event )
{
    if( event == BTN_CLICKED )
    {
        egl_window_show(hWin_passwd,TRUE);
    }
}


void* my_msg_handler( EGL_MSG* pMsg )
{
    //type casting
    switch ( pMsg->msgID )
    {
    case EGL_MSG_DRAW:
        //my draw
        break;
    default:
        break;
    }
    return NULL;
}


void msgboxtest()
{
    egl_show_messagebox( "messagebox test", MB_OKCANCEL, my_touchinput );
}


void intro_window()
{
	EGL_HANDLE btn_car ;
	EGL_HANDLE btn_ani ;
	EGL_HANDLE btn_mp3 ;
	EGL_HANDLE btn_refrigerator;
	EGL_HANDLE btn_passwd;

	SURFACE* intro_bg;
	SURFACE* surf_mp3;
	SURFACE* surf_mp3_pressed;
	SURFACE* surf_car;
	SURFACE* surf_car_pressed;
	SURFACE* surf_refrigerator;
	SURFACE* surf_refrigerator_pressed;
	SURFACE* surf_passwd;
	SURFACE* surf_passwd_pressed;

	int i;
	SURFACE* surf_ani[10];
	char fname[12];

	hWin_Intro = egl_create_window("MAIN Window");
	intro_bg = loadbmp("intro_bg.bmp");
	egl_window_set_bg(hWin_Intro,intro_bg);

	surf_mp3 = loadbmp("mp3player.bmp");
	surf_mp3_pressed = loadbmp("mp3player_pressed.bmp");
	btn_mp3 = egl_create_image_button(surf_mp3,surf_mp3_pressed,50,150,128,128);
	egl_image_button_callback(btn_mp3,btn_mp3_callback);
	egl_window_add_object(hWin_Intro,btn_mp3);

	surf_car = loadbmp("car.bmp");
	surf_car_pressed = loadbmp("car_pressed.bmp");
	btn_car = egl_create_image_button(surf_car,surf_car_pressed,200,150,128,128);
	egl_image_button_callback(btn_car,btn_car_callback);
	egl_window_add_object(hWin_Intro,btn_car);

	//load animation
	for(i=0;i<10;i++)
	{
		sprintf(fname,"Frame%d.bmp",i);
		surf_ani[i]=loadbmp(fname);
	}
	btn_ani= egl_create_animation(350,150+19,128,128,surf_ani,10,0);	
	egl_window_add_object(hWin_Intro,btn_ani);

	surf_refrigerator= loadbmp("refrigerator_close.bmp");
	surf_refrigerator_pressed = loadbmp("refrigerator_open.bmp");
	btn_refrigerator= egl_create_image_button(surf_refrigerator,surf_refrigerator_pressed,500,150,128,128);
	egl_image_button_callback(btn_refrigerator,btn_refrigerator_callback);
	egl_window_add_object(hWin_Intro,btn_refrigerator);

	surf_passwd= loadbmp("passwd_icon.bmp");
	surf_passwd_pressed = loadbmp("passwd_icon_pressed.bmp");
	btn_passwd= egl_create_image_button(surf_passwd,surf_passwd_pressed,650,150,128,128);
	egl_image_button_callback(btn_passwd,btn_passwd_callback);
	egl_window_add_object(hWin_Intro,btn_passwd);

	surf_close_72= loadpng("close_72.png");
	surf_close_72_pressed= loadpng("close_72_pressed.png");
}
void intro_main()
{
    EGL_POINT touch_pt;
    BOOL touchdown = FALSE;
    
	egl_init();

	nanumfont=create_bmpfont("font/nanum_outline.fnt");
	batangfont=create_bmpfont("font/batang_20.fnt");

    intro_window();

	hWin_Car = car_info();
	hWin_mp3= mp3player_init();
	hWin_refrigerator = refrigerator_init();
	hWin_passwd= passwd_init();

    egl_window_show( hWin_passwd, TRUE );
    //msgboxtest();
    while( 1 )
    {
        if( process_touch( &touchdown, &touch_pt ) )
            egl_user_touch_input( touchdown, &touch_pt );
		if(egl_window_isshow(hWin_Car)==TRUE)
			car_info_proc();
		else if(egl_window_isshow(hWin_mp3)==TRUE)
			mp3plyer_proc();
        egl_draw();
    }
}
