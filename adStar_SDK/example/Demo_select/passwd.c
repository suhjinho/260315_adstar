
#include "egl.h"
#include <string.h>

#define MAX_PASSWD_LEN 16
extern EGL_FONT* batangfont;
extern SURFACE* surf_close_72_pressed;
extern SURFACE* surf_close_72;
extern EGL_HANDLE hWin_Intro;
BOOL my_touchinput( EGL_MSG* pMsg );

static EGL_HANDLE label_passwd;
static EGL_HANDLE hBtnNumber[12];

static int passwd_len=0;
static char passwd_str[MAX_PASSWD_LEN+1];

static void exit_btn_callback(EGL_HANDLE h, int event)
{
	if(event==BTN_CLICKED)
	{
		egl_window_show(hWin_Intro,TRUE);
	}
}

void numbers_btn_callback(EGL_HANDLE h, int event)
{
	int i;
	if(event==BTN_CLICKED)
	{
		if(passwd_len<MAX_PASSWD_LEN)
		{
			for(i=0;i<10;i++)
			{
				if(hBtnNumber[i]==h)
				{
					passwd_str[passwd_len]='0'+i;
					passwd_len++;
					passwd_str[passwd_len]=0;
					egl_label_set_text(label_passwd,passwd_str);
					if(strcmp(passwd_str,"0123456789")==0)
					{
						egl_show_messagebox("Door Opened",MB_OK,my_touchinput);
						passwd_len=0;
						passwd_str[passwd_len]=0;
						egl_label_set_text(label_passwd,passwd_str);
					}
					return;
				}
			}
		}
		if(hBtnNumber[10]==h)
		{
			passwd_len=0;
			passwd_str[passwd_len]=0;
			egl_label_set_text(label_passwd,passwd_str);
		}
	}
}


void numberstar_btn_callback(EGL_HANDLE h, int event)
{
	if(event==BTN_CLICKED)
	{
		if(passwd_len<MAX_PASSWD_LEN)
		{
			passwd_len=0;
			passwd_str[passwd_len]=0;
			egl_label_set_text(label_passwd,passwd_str);
		}
	}
}

EGL_HANDLE passwd_init()
{
	EGL_HANDLE hWin;
	EGL_HANDLE hBtnExit;
	SURFACE* bg;
	char numchar[2];
	int i;
	numchar[1] = 0;//null terminated 

	bg = loadbmp("passwd_bg.bmp");
	hWin = egl_create_window("PASSWORD");
	egl_window_set_bg(hWin,bg);
	hBtnExit= egl_create_image_button(surf_close_72,surf_close_72_pressed,700,400,72,72);
	egl_image_button_callback(hBtnExit,exit_btn_callback);
	egl_window_add_object(hWin,hBtnExit);

	label_passwd = egl_create_label(100,30,240,50,"");
	egl_window_add_object(hWin,label_passwd);
	egl_label_set_redraw_bg(label_passwd,TRUE);

	i=10;
	numchar[0]= '0';
	hBtnNumber[0]=egl_create_button(100+(80*(i%3)),100+(80*(i/3)),64,64,(const char*)&numchar);

	for(i=1;i<10;i++)
	{
		numchar[0]='0'+i;
		hBtnNumber[i]=egl_create_button(100+(80*((i-1)%3)),100+(80*((i-1)/3)),64,64,(const char*)&numchar);
	}
	i=9;
	numchar[0]= '*';
	hBtnNumber[10]=egl_create_button(100+(80*(i%3)),100+(80*(i/3)),64,64,(const char*)&numchar);
	i=11;
	numchar[0]= '#';
	hBtnNumber[11]=egl_create_button(100+(80*(i%3)),100+(80*(i/3)),64,64,(const char*)&numchar);
	

	for(i=0;i<12;i++)
	{
		egl_button_callback(hBtnNumber[i],numbers_btn_callback);
		egl_window_add_object(hWin,hBtnNumber[i]);
	}

	return hWin;
}
