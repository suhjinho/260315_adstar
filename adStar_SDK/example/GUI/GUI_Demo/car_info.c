
#include "adstar.h"
#include <string.h>

extern SURFACE* surf_close_72_pressed;
extern SURFACE* surf_close_72;
extern EGL_HANDLE hWin_Intro;

static EGL_HANDLE hWin;
static EGL_HANDLE c_gauge ;
static EGL_HANDLE b_gauge ;
static EGL_HANDLE b_gauge2 ;
static EGL_HANDLE hPrgBar;
static EGL_HANDLE hAccelBtn;
static EGL_HANDLE hBreakBtn;
static SURFACE* gauge_bg;

static int gauge_value=0;
static BOOL accel_on=FALSE;
static BOOL break_on=FALSE;
#define MAX_GAUGE_VALUE 120
#define MAX_RPM_VALUE 8000

static void accel_btn_callback(EGL_HANDLE h, int event)
{
	if(event==BTN_CLICKED)
	{
		accel_on=FALSE;
	}
	else if(event==BTN_PRESSED)
	{
		accel_on=TRUE;
	}
}
static void exit_btn_callback(EGL_HANDLE h, int event)
{
	if(event==BTN_CLICKED)
	{
		egl_window_show(hWin_Intro,TRUE);
	}
}

static void break_btn_callback(EGL_HANDLE h, int event)
{
	if(event==BTN_CLICKED)
	{
		break_on=FALSE;
	}
	else if(event==BTN_PRESSED)
	{
		break_on=TRUE;
	}
}

EGL_HANDLE car_info()
{
	SURFACE* winbg;
	SURFACE* surf_breakon;
	SURFACE* surf_breakoff;
	SURFACE* surf_accelon;
	SURFACE* surf_acceloff;
	EGL_HANDLE hExitBtn;


	EGL_CIRCLE_GAUGE_INFO CGInfo;
	EGL_BAR_GAUGE_INFO BGInfo;

	memset(&CGInfo,0,sizeof(EGL_CIRCLE_GAUGE_INFO));
	//memset(&BGInfo,0,sizeof(EGL_BAR_GAUGE_INFO));

	hWin = egl_create_window("CAR Window");
	winbg = loadbmp("car_bg.bmp");
	egl_window_set_bg(hWin,winbg);


	surf_acceloff=loadbmp("accel_off.bmp");
	surf_accelon=loadbmp("accel_on.bmp");

	surf_breakoff=loadbmp("break_off.bmp");
	surf_breakon=loadbmp("break_on.bmp");

	hBreakBtn = egl_create_image_button(surf_breakoff,surf_breakon,180,315,145,150);
	egl_image_button_callback(hBreakBtn,break_btn_callback);
	egl_window_add_object(hWin,hBreakBtn);

	hAccelBtn = egl_create_image_button(surf_acceloff,surf_accelon,475,225,110,240);
	egl_image_button_callback(hAccelBtn,accel_btn_callback);
	egl_window_add_object(hWin,hAccelBtn);

	hExitBtn= egl_create_image_button(surf_close_72,surf_close_72_pressed,700,400,72,72);
	egl_image_button_callback(hExitBtn,exit_btn_callback);
	egl_window_add_object(hWin,hExitBtn);

	CGInfo.needle_x = 113;
	CGInfo.needle_y = 101;
	CGInfo.min_angle = -42;
	CGInfo.max_angle = 222;
	CGInfo.min_value = 0;
	CGInfo.max_value = MAX_GAUGE_VALUE;
	CGInfo.needle_length = 80;
	CGInfo.needle_thick= 3;

	gauge_bg = loadbmp("car_gauge.bmp");
	c_gauge = egl_create_circle_gauge(gauge_bg,286,37,&CGInfo);
	egl_window_add_object(hWin,c_gauge);

	BGInfo.min_value = 0;
	BGInfo.max_value = MAX_RPM_VALUE;
	BGInfo.bVertical = TRUE;
	BGInfo.tickmarksize = 5;
	BGInfo.tickmarkmajorstep= 1000;
	BGInfo.tickmarkstep = 500;
	BGInfo.bg=NULL;

	b_gauge = egl_create_bar_gauge(10,40,60,300,&BGInfo);
	egl_window_add_object(hWin,b_gauge);
	egl_bar_gauge_set_value(b_gauge,MAX_RPM_VALUE);
	hPrgBar = egl_create_progressbar(75,40,40,300,"RPM",PGBAR_STYLE_NOMAL,TRUE);
	egl_window_add_object(hWin,hPrgBar);


	BGInfo.min_value = 0;
	BGInfo.max_value = MAX_GAUGE_VALUE;
	BGInfo.bVertical = TRUE;
	BGInfo.tickmarksize = 5;
	BGInfo.tickmarkmajorstep= 10;
	BGInfo.tickmarkstep = 5;
	BGInfo.bg=NULL;

	b_gauge2 = egl_create_bar_gauge(700,40,60,300,&BGInfo);
	egl_window_add_object(hWin,b_gauge2);

	return hWin;
}
void car_info_proc()
{

	if(accel_on)
	{
		gauge_value++;
		if(gauge_value>MAX_GAUGE_VALUE)
			gauge_value = MAX_GAUGE_VALUE;
	}
	else
	{
		gauge_value--;
		if(gauge_value < 0)
			gauge_value = 0;
	}
	if(break_on)
	{
		gauge_value-=3;
		if(gauge_value < 0)
			gauge_value = 0;
	}

	egl_circle_gauge_set_value(c_gauge,gauge_value);
	egl_bar_gauge_set_value(b_gauge,(gauge_value*MAX_RPM_VALUE)/MAX_GAUGE_VALUE);
	egl_bar_gauge_set_value(b_gauge2,gauge_value);
	egl_progressbar_set_pos(hPrgBar,gauge_value*100/MAX_GAUGE_VALUE);
}
