/**
  *************************************************************************************************
  * @file      	WndPassword.h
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

/* Define to prevent recursive inclusion -----------------------------------------------------------------*/  
#ifndef __WND_PASSWORD_H__
#define __WND_PASSWORD_H__


/* Includes ---------------------------------------------------------------------------------------*/
#include "common.h"
	
/* Definitions -------------------------------------------------------------------------------------*/
#define MAX_PASSWD_LEN 				(16)
#define WND_DEFAULT_PASSWD		("00")
#define WND_PASS_TITLE				("passwd")	
#define WND_PASS_BG_COLOR_R 		(245)
#define WND_PASS_BG_COLOR_G 		(245)
#define WND_PASS_BG_COLOR_B 		(244)
	
/* Type Definitions --------------------------------------------------------------------------------*/
	
/* Extern Variable ---------------------------------------------------------------------------------*/	
extern unsigned char g_NfcFuncState;
extern unsigned char g_DermaFuncState;

/* Extern Function ---------------------------------------------------------------------------------*/	


/* Public Function Prototype -------------------------------------------------------------------------*/
EGL_HANDLE 		InitWnd_Passwd				( const EGL_HANDLE wndRtnPage );

// @brief   Callback Function
void 			Callback_BtnNumber			( const EGL_HANDLE h, const int event );
void 			Callback_BtnNumStar			( const EGL_HANDLE h, const int event );

#endif /* __WND_PASSWORD_H__ */
