/**
  *************************************************************************************************
  * @file      	WndAdminMode.h
  * @date      	2022/01/09
  * @author  	¿ÃªÛ∏È(smlee21@huonsmedical.com)
  * @brief    	Admin Mode page Windows.
  *************************************************************************************************
  * @copy
  *
  * This software embodies materials and concepts which are confidential to Huons Mdeical Co.Ltd. and is made available 
  * solely pursuant to the terms of a written license agreement with Huons Mdeical Co.Ltd.
  *
  * <h2><center>&copy; COPYRIGHT 2022 Huons Mdeical Co.Ltd.</center></h2>
  */

/* Define to prevent recursive inclusion -----------------------------------------------------------------*/  
#ifndef __WND_ADMIN_MODE_H__
#define __WND_ADMIN_MODE_H__


/* Includes ---------------------------------------------------------------------------------------*/
#include "common.h"
	
/* Definitions -------------------------------------------------------------------------------------*/
#define WND_ADMIN_TITLE					("Win_AdminConfig")	
	
#define WND_ADMIN_BG_COLOR_R 			(245)
#define WND_ADMIN_BG_COLOR_G 			(245)
#define WND_ADMIN_BG_COLOR_B 			(244)

/* Admin Config */	
// NFC Function Ena/Disable 
#define TXT_ADMIN_NFC_FUNC_NAME			("NFC FUNCTION     :")
#define TXT_ADMIN_NFC_FUNC_POS_X		(100)	
#define TXT_ADMIN_NFC_FUNC_POS_Y		(100)	
#define TXT_ADMIN_NFC_FUNC_W			(200)	
#define TXT_ADMIN_NFC_FUNC_H			(32)		

#define RADIO_ADMIN_NFC_ENA_NAME		("ENABLE")
#define RADIO_ADMIN_NFC_ENA_POS_X		(300)	
#define RADIO_ADMIN_NFC_ENA_POS_Y		(100)	
#define RADIO_ADMIN_NFC_ENA_W			(100)	
#define RADIO_ADMIN_NFC_ENA_H			(32)		
	
#define RADIO_ADMIN_NFC_DIS_NAME		("DISABLE")
#define RADIO_ADMIN_NFC_DIS_POS_X		(410)	
#define RADIO_ADMIN_NFC_DIS_POS_Y		(100)	
#define RADIO_ADMIN_NFC_DIS_W			(100)	
#define RADIO_ADMIN_NFC_DIS_H			(32)		

// Derma Treatment Ena/Disable	
#define TXT_ADMIN_DERMA_FUNC_NAME		("DERMA. TREATMENT :")
#define TXT_ADMIN_DERMA_FUNC_POS_X		(100)	
#define TXT_ADMIN_DERMA_FUNC_POS_Y		(150)	
#define TXT_ADMIN_DERMA_FUNC_W			(200)	
#define TXT_ADMIN_DERMA_FUNC_H			(32)		
	
#define RADIO_ADMIN_DERMA_ENA_NAME		("ENABLE")
#define RADIO_ADMIN_DERMA_ENA_POS_X		(300)	
#define RADIO_ADMIN_DERMA_ENA_POS_Y		(150)	
#define RADIO_ADMIN_DERMA_ENA_W			(100)	
#define RADIO_ADMIN_DERMA_ENA_H			(32)		
	
#define RADIO_ADMIN_DERMA_DIS_NAME		("DISABLE")
#define RADIO_ADMIN_DERMA_DIS_POS_X		(410)	
#define RADIO_ADMIN_DERMA_DIS_POS_Y		(150)	
#define RADIO_ADMIN_DERMA_DIS_W			(100)	
#define RADIO_ADMIN_DERMA_DIS_H			(32)		

// Save Button
#define BTN_ADMIN_SAVE_NAME				("SAVE")
#define BTN_ADMIN_SAVE_POS_X			(650)	
#define BTN_ADMIN_SAVE_POS_Y			(350)	
#define BTN_ADMIN_SAVE_W				(100)	
#define BTN_ADMIN_SAVE_H				(50)		

// Save Button
#define BTN_ADMIN_UPGRADE_NAME			("UPGRADE")
#define BTN_ADMIN_UPGRADE_POS_X			(100)	
#define BTN_ADMIN_UPGRADE_POS_Y			(350)	
#define BTN_ADMIN_UPGRADE_W				(100)	
#define BTN_ADMIN_UPGRADE_H				(50)		
	
	
/* Type Definitions --------------------------------------------------------------------------------*/
	
/* Extern Variable ---------------------------------------------------------------------------------*/	
extern unsigned char g_NfcFuncState;
extern unsigned char g_DermaFuncState;

/* Extern Function Prototype -------------------------------------------------------------------------*/
extern BOOL process_touch(BOOL* touchdown, EGL_POINT* pPoint);

/* Public Function Prototype -------------------------------------------------------------------------*/
EGL_HANDLE 		InitWnd_AdminConf				( void );

// @brief   Callback Function
void 			CallBack_RadioBtn_AdminWnd_Nfc	( const EGL_HANDLE h, const int event );
void 			CallBack_RadioBtn_AdminWnd_Derma( const EGL_HANDLE h, const int event );

void 			CallBack_Btn_AdminWnd_Save		( EGL_HANDLE hBtn, int event );

BOOL 			my_touchinput					( EGL_MSG* pMsg );
#endif /* __WND_ADMIN_MODE_H__ */
