

#include "egl.h"

extern EGL_FONT* batangfont;
extern SURFACE* surf_close_72_pressed;
extern SURFACE* surf_close_72;
extern EGL_HANDLE hWin_Intro;

static EGL_HANDLE hvoice_memo;


static EGL_HANDLE label_time;
static EGL_HANDLE label_freezer;
static EGL_HANDLE label_fridge;

static int freezer_meter = 0;
static int fridge_meter = 4;

static void exit_btn_callback(EGL_HANDLE h, int event)
{
	if(event==BTN_CLICKED)
	{
		egl_window_show(hWin_Intro,TRUE);
	}
}
void voice_memo_image_btn_callback(EGL_HANDLE h, int evt)
{
	if(evt==BTN_CLICKED)
	{
		egl_show_object(hvoice_memo,FALSE);
	}
}
void voice_memo_btn_callback(EGL_HANDLE h, int evt)
{
	if(evt==BTN_CLICKED)
	{
		egl_show_object(hvoice_memo,TRUE);
	}
}
void freezer_Btnplus_callback(EGL_HANDLE h, int evt)
{
	if(evt == BTN_CLICKED)
	{
		char str[8];
		freezer_meter++;
		sprintf(str,"%d",freezer_meter);
		egl_label_set_text(label_freezer,str);
	}
}

void freezer_Btnminus_callback(EGL_HANDLE h, int evt)
{
	if(evt == BTN_CLICKED)
	{
		char str[8];
		freezer_meter--;
		sprintf(str,"%d",freezer_meter);
		egl_label_set_text(label_freezer,str);
	}
}

void fridge_Btnplus_callback(EGL_HANDLE h, int evt)
{
	if(evt == BTN_CLICKED)
	{
		char str[8];
		fridge_meter++;
		sprintf(str,"%d",fridge_meter);
		egl_label_set_text(label_fridge,str);
	}
}

void fridge_Btnminus_callback(EGL_HANDLE h, int evt)
{
	if(evt == BTN_CLICKED)
	{
		char str[8];
		fridge_meter--;
		sprintf(str,"%d",fridge_meter);
		egl_label_set_text(label_fridge,str);
	}
}

EGL_HANDLE refrigerator_init()
{

	EGL_HANDLE hfreezer_Btnplus;
	EGL_HANDLE hfreezer_Btnminus;

	EGL_HANDLE hfridge_Btnplus;
	EGL_HANDLE hfridge_Btnminus;

	EGL_HANDLE voice_memo_btn;

	EGL_HANDLE hExitBtn;
	EGL_HANDLE hWin;


	SURFACE* bg;
	SURFACE* surf_plus;
	SURFACE* surf_minus;
	SURFACE* surf_voice_memo;
	
	bg =loadbmp("refrigerator.bmp");
	hWin = egl_create_window("refrigerator");
	egl_window_set_bg(hWin,bg);

	surf_plus = loadbmp("Button-plus.bmp");
	surf_minus = loadbmp("Button-minus.bmp");

	hfreezer_Btnminus = egl_create_image_button(surf_minus,NULL,10,366,surf_minus->w,surf_minus->h);
	egl_image_button_callback(hfreezer_Btnminus,freezer_Btnminus_callback);
	egl_window_add_object(hWin,hfreezer_Btnminus);

	hfreezer_Btnplus =  egl_create_image_button(surf_plus,NULL,80,366,surf_plus->w,surf_plus->h);
	egl_image_button_callback(hfreezer_Btnplus,freezer_Btnplus_callback);
	egl_window_add_object(hWin,hfreezer_Btnplus);

	hfridge_Btnminus = egl_create_image_button(surf_minus,NULL,305,366,surf_minus->w,surf_minus->h);
	egl_image_button_callback(hfridge_Btnminus,fridge_Btnminus_callback);
	egl_window_add_object(hWin,hfridge_Btnminus);

	hfridge_Btnplus =  egl_create_image_button(surf_plus,NULL,375,366,surf_plus->w,surf_plus->h);
	egl_image_button_callback(hfridge_Btnplus,fridge_Btnplus_callback);
	egl_window_add_object(hWin,hfridge_Btnplus);

	label_time= egl_create_label(340,50,200,30,"12:00:00");
	egl_label_set_redraw_bg(label_time,TRUE);
	egl_label_set_color(label_time,MAKE_COLORREF(255,255,0));
	egl_set_font(label_time,batangfont);
	egl_window_add_object(hWin,label_time);


	label_freezer = egl_create_label(50,320,60,30,"0");
	egl_label_set_redraw_bg(label_freezer,TRUE);
	egl_label_set_color(label_freezer,MAKE_COLORREF(255,255,255));
	egl_set_font(label_freezer,batangfont);
	egl_window_add_object(hWin,label_freezer);

	label_fridge = egl_create_label(340,320,60,30,"4");
	egl_label_set_redraw_bg(label_fridge,TRUE);
	egl_label_set_color(label_fridge,MAKE_COLORREF(0,255,0));
	egl_set_font(label_fridge,batangfont);
	egl_window_add_object(hWin,label_fridge);

	hExitBtn= egl_create_image_button(surf_close_72,surf_close_72_pressed,700,400,72,72);
	egl_image_button_callback(hExitBtn,exit_btn_callback);
	egl_window_add_object(hWin,hExitBtn);

	voice_memo_btn = egl_create_button(10,60,200,40,"VOICE MEMO");
	egl_button_callback(voice_memo_btn,voice_memo_btn_callback);
	egl_window_add_object(hWin,voice_memo_btn );

	surf_voice_memo = loadbmp("voice_memo.bmp");
	hvoice_memo = egl_create_image_button(surf_voice_memo,NULL,200,90,surf_voice_memo->w,surf_voice_memo->h);
	egl_image_button_callback(hvoice_memo,voice_memo_image_btn_callback);
	egl_window_add_object(hWin,hvoice_memo);
	egl_show_object(hvoice_memo,FALSE);

	return hWin;
}
