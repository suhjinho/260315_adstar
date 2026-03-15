/**
  *************************************************************************************************
  * @file      	WndPassword.c
  * @date      	2022/01/09
  * @author  	¿ÃªÛ∏È(smlee21@huonsmedical.com)
  * @brief    	Password Windows.
  *************************************************************************************************
  * @copy
  *
  * This software embodies materials and concepts which are confidential to Huons Mdeical Co.Ltd. and is made available
  * solely pursuant to the terms of a written license agreement with Huons Mdeical Co.Ltd.
  *
  * <h2><center>&copy; COPYRIGHT 2022 Huons Mdeical Co.Ltd.</center></h2>
  */

/* Includes ---------------------------------------------------------------------------------------*/
#include "WndPassword.h"
#include <string.h>

/* Definitions --------------------------------------------------------------------------------------*/
/* Macro Function ----------------------------------------------------------------------------------*/


/* Private Variable ----------------------------------------------------------------------------------*/
static EGL_HANDLE label_passwd;
static EGL_HANDLE hBtnNumber[12];
static int passwd_len=0;
static char passwd_str[MAX_PASSWD_LEN+1];
static char passwd_strDisp[MAX_PASSWD_LEN+1];

/* Private Function Prototype -------------------------------------------------------------------------*/

void ClearPassword()
{
    passwd_len = 0;
    memset(passwd_str, 0, MAX_PASSWD_LEN + 1);
    memset(passwd_strDisp, 0, MAX_PASSWD_LEN + 1);
}

/* Public Function ----------------------------------------------------------------------------------*/

/*FUNCTION*-----------------------------------------------------------------------------------*//**
*
* @fn		extern void Callback_BtnNumber( EGL_HANDLE h, int event )
* @return	none.
* @brief		Call Back Function.
* @author 	smlee21
*
*//*--------------------------------------------------------------------------------------Doxygen*/
extern void Callback_BtnNumber( const EGL_HANDLE h, const int event )
{
    int i;

    if(event==BTN_CLICKED)
    {
        afl_beep_d4();
        if(passwd_len<MAX_PASSWD_LEN)
        {
            for(i=0; i<10; i++)
            {
                if(hBtnNumber[i]==h)
                {
                    passwd_strDisp[passwd_len] = '*';
                    passwd_str[passwd_len]='0'+i;
                    passwd_len++;
                    passwd_str[passwd_len]=0;
                    passwd_strDisp[passwd_len] = 0;
                    egl_label_set_text(label_passwd,passwd_strDisp);
                    if( strcmp(passwd_str, WND_DEFAULT_PASSWD) == 0 )
                    {
                        // clear password
                        ClearPassword();
                        egl_label_set_text(label_passwd,passwd_strDisp);
                        //g_NfcFuncState = LoadNfcFuncVal();
                        //g_DermaFuncState = LoadDermaFuncVal();
						
                        afl_event_push(EV_LOGIN_SUCCESS, 0 ,NULL);	// 20230727_AGAPAO temp

                    }
                    return;
                }
            }
        }
        if(hBtnNumber[10]==h)	// clear
        {
            ClearPassword();
            egl_label_set_text(label_passwd, passwd_strDisp);
        }
        else if(hBtnNumber[11] == h)	// back
        {
            if(passwd_len > 0)
            {
                passwd_len--;
                passwd_str[passwd_len] = 0;
                passwd_strDisp[passwd_len] = 0;
                egl_label_set_text(label_passwd, passwd_strDisp);
            }
        }
    }
} /* [END] Callback_BtnNumber() */


extern void Callback_BtnNumStar( const EGL_HANDLE h, const int event )
{
    if(event==BTN_CLICKED)
    {
        afl_beep_d4();
        ClearPassword();
        egl_label_set_text(label_passwd,passwd_strDisp);
    }
}/* [END] Callback_BtnNumStar()  */

EGL_HANDLE InitWnd_Passwd( const EGL_HANDLE wndRtnPage)
{
    EGL_HANDLE hWin;
    char numchar[2];
    int i;
    int x, y, cx, cy, rx, ry;
    numchar[1] = 0;//null terminated

    i=10;
    cx = 80;	// button width
    cy = 50;	// button height
    rx = cx + 10;
    ry = cy + 10;
    x = (800 / 2) - (rx * 3 /2);
    y = 150;

    hWin = egl_create_window( WND_PASS_TITLE );
    egl_window_set_color( hWin, MAKE_RGB888(WND_PASS_BG_COLOR_R, WND_PASS_BG_COLOR_G, WND_PASS_BG_COLOR_B) );

    label_passwd = egl_create_label( x, 80, (rx * 3) - 10, cy, "" );
    egl_window_add_object( hWin, label_passwd );
    egl_label_set_redraw_bg( label_passwd, TRUE);


    numchar[0]= '0';
    hBtnNumber[0]=egl_create_button(x+(rx*(i%3)),y+(ry*(i/3)),cx,cy,(const char*)&numchar);

    for(i=1; i<10; i++)
    {
        numchar[0]='0'+i;
        hBtnNumber[i]=egl_create_button(x+(rx*((i-1)%3)),y+(ry*((i-1)/3)),cx,cy,(const char*)&numchar);
    }
    i=9;
    hBtnNumber[10]=egl_create_button(x+(rx*(i%3)),y+(ry*(i/3)),cx,cy,"clr");
    i=11;
    hBtnNumber[11]=egl_create_button(x+(rx*(i%3)),y+(ry*(i/3)),cx,cy,"back");


    for(i=0; i<12; i++)
    {
        egl_button_callback( hBtnNumber[i], Callback_BtnNumber );
        egl_window_add_object( hWin, hBtnNumber[i] );
    }

    // clear password
    ClearPassword();

    return hWin;
} /* [END] InitWnd_Passwd() */
