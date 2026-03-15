/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_button.c
 * Date : 2020-06-02
 * Author :Bo-Seop Kim
 * Description : Main code
 *
 *
 ****************************************************************************/
/****************************************************************************
* Included Files
****************************************************************************/
#include "adStar.h"
#include "driver/tsc2046.h"
#include "common.h"
#include "WndPassword.h"
#include "WndAdminMode.h"
#include "WndRFConfig.h"
#include "time.h"
#include "window.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/****************************************************************************
 * Pre-processor Definitions
 ***************************************************** n ***********************/
#define STABILIZATION_TIME_FOR_LCD_INIT				(500)					/* LCD ÃÊ±âÈ­¸¦ À§ÇÑ ¾ÈÁ¤È­ ½Ã°£ Á¤ÀÇ */


/***************************************************************************
 * Global Variables
 ****************************************************************************/
int g_nTipID = 0;	// 0 : Injection, 1 : M9R, 2 : RF Only
extern bool get_touchxy(int* x, int* y);
extern int get_free_mem();
extern _dual_status dual_status;
extern void lcdon();
void set_touch_block(int iBlock);
void set_state(int nState);
//static void process_Dual_hidden(int x, int y);
extern int g_nParam_temp[MAX_PARAM];
int current_error = ERRIDEX_ERROR_CLEAR;
extern EGL_HANDLE g_intro_win;
extern EGL_HANDLE g_hwnd_MainMenu;					// ++smlee21	20220109
extern EGL_HANDLE g_hwnd_Passwd;						// ++smlee21	20220109
//extern EGL_HANDLE g_hwnd_AdminConfig;					// ++smlee21	20220109

struct _EV ev;						// event struct
struct _UI_EV u_ev;				// ui(animation) event struct

static int g_touch_flag	= 0; 	// duplicate touch prevention Flag
static int g_chattering	= 0;	// for inhibit chattering
extern sErrorStatus _g_Error_status;
int g_state = 0;						// main state
extern int g_alive_handle;
// 20250502 - HP_INVALID => HP_COMM Image, TP_INVALID => TP_ID Image
int errIMG_index[32] = 
{
	IMGIDX_MAIN_COMM,			IMGIDX_HP_ABSENT,			IMGIDX_HP_COMM,			IMGIDX_RF_COMM, 			IMGIDX_UNDER_VOL, 			IMGIDX_TEMP, 
	IMGIDX_TIP_ABSENT, 			IMGIDX_TIP_ID,					IMGIDX_CURRENT,			IMGIDX_ENCODER,  			IMGIDX_PAD_DISCONNECT,	IMGIDX_PAD_ATTACH,
	IMGIDX_IMPEDANCE,  			IMGIDX_HP_COMM,			IMGIDX_TIP_ID,										0,										0,											0,
	0,											0,											0,										0,										0,											0,		
	0,											0,											0,										0,										0,											0,
	0,											0		
};
int g_touch_block = 0;
/* Function Definitions ----------------------------------------------------------------------------*/
BOOL 			process_touch			(BOOL* touchdown, EGL_POINT* pPoint);
void 			change_state			(int nState);
void 			main_state				(void);
static void 	cb_chattering			(void *param1, void *param2);


/****************************************************************************
 * Function Implementations
 ****************************************************************************/
/*FUNCTION*-------------------------------------------------------------------------------*//**
*
* @fn		extern BOOL GetTouchInputForMsgBox( EGL_MSG* pMsg  )
* @return     none.
* @brief      .
* @author     smlee
*
*//*----------------------------------------------------------------------------------Doxygen*/
extern BOOL GetTouchInputForMsgBox( EGL_MSG* pMsg  )
{
    static EGL_POINT touch_pt_old;
    BOOL touchdown;
    EGL_POINT touch_pt;

    if( process_touch( &touchdown, &touch_pt ) )
    {
        if( touchdown )
        {
            afl_beep_d4();

            pMsg->msgID = EGL_MSG_TOUCHED;
            pMsg->param.point.x = touch_pt.x;
            pMsg->param.point.y = touch_pt.y;

            touch_pt_old.x = touch_pt.x;
            touch_pt_old.y = touch_pt.y;
        }
        else
        {
            pMsg->msgID = EGL_MSG_UNTOUCHED;
            touch_pt.x = touch_pt_old.x;
            touch_pt.y = touch_pt_old.y;
        }

        return TRUE;
    }
    return FALSE;
} /* [END] GetTouchInputForMsgBox() */

static void process_show_hidden(int x, int y)
{
	static int count = 0;
#if 0
	if(x >= 300&& x <= 340 && y >= 380 && y <= 415)
#endif
	if(g_touch_block == 0 && x >= 372 && x <= (372 + 60) && y >= 24 && y <= (24 + 32))	// 20250502 - Syringe Image
	{
		count++;
		
		if(count >= 5)	// 10 times pressed->clicked
		{
			sendStateCmd(STATE_MENU);	// 20250430 - to show hidden menu, always go to menu state in MAIN b'd 
			afl_event_push(EV_CONFIG_SHOW, 0, NULL); // show hidden menu , Vacuum Cal window
			count = 0;
		}		
	}

	else
		count = 0;
}

#if 0
static void process_Dual_hidden(int x, int y)
{
    static int count = 0;
    static U32 last_touch_time = 0;

    U32 current_time = afl_get_systick();

    if(x >= 100 && x <= 200 && y >= 16 && y <= 48)
    {
    	//debugprintf("touched\r\n");
        if (count == 0)
        {
            last_touch_time = current_time;
            count = 1;
        }
        else
        {
            U32 time_diff_ms = current_time - last_touch_time;

            if (time_diff_ms <= 40) //400ms
            {
            	if(dual_status.mode_activate == 0 )
        		{
        			dual_status.mode_activate = 1;
			        SetTreatMode(MODE_INJECT_RF);
		            load_last_profile(MODE_INJECT_RF);
		            ShowTreatMode(MODE_INJECT_RF);
		            sendTreatModeCmd(MODE_INJECT_RF);
		            sendInitValueCmd(MODE_INJECT_RF);
            
           			UpdateScreen();
					afl_beep_d4();
					
					//SURFACE *pOldTarget = get_draw_target();
   					//set_draw_target(pNormal);
					//afl_event_push(EV_MENU_SELECTED, 0, NULL);	// 20230727_AGAPAO temp
        		}
				else
				{
					dual_status.mode_activate = 0;
			        SetTreatMode(MODE_RF_ONLY);
		            load_last_profile(MODE_RF_ONLY);
		            ShowTreatMode(MODE_RF_ONLY);
		            sendTreatModeCmd(MODE_RF_ONLY);
		            sendInitValueCmd(MODE_RF_ONLY);
		
					UpdateScreen();
					afl_beep_d4();
					//afl_event_push(EV_MENU_SELECTED, 0, NULL);	// 20230727_AGAPAO temp
				}

            }
            count = 0;
        }
    }
    else
    {
        count = 0;
    }
}
#endif



BOOL process_touch(BOOL* touchdown, EGL_POINT* pPoint) // touch point detection
{
    if(Is_Touching() == TSC2046_STATUS_TOUCHING)
    {
        if(g_touch_flag == 0 && g_chattering == 0)
        {
            if(get_touchxy(&pPoint->x, &pPoint->y))
            {
#if 0	// 20250428
				//debugprintf("%d, %d\r\n", pPoint->x, pPoint->y);
				if(egl_window_isshow(get_window_handle(WIN_IDX_MAIN_MENU)))
				{
					process_show_hidden(pPoint->x, pPoint->y);
				}
				else if(egl_window_isshow(get_window_handle(WIN_IDX_MAIN)))
				{
					if(GetTreatMode() == MODE_RF_ONLY || GetTreatMode() == MODE_INJECT_RF)
					{
						if(g_nParam[H_IDX_DUAL_ENABLE] == 1)
							process_Dual_hidden(pPoint->x, pPoint->y);
					}	
				}
#else	// 20250428
				if(egl_window_isshow(get_window_handle(WIN_IDX_MAIN)))
				{
					process_show_hidden(pPoint->x, pPoint->y);
				}
#endif
                *touchdown 	= TRUE;
                g_touch_flag 	= 1;
                g_chattering 	= 1;
                afl_timer_set(100, TIMER_ONCE , cb_chattering, NULL, NULL);
                return TRUE;
            }
        }
    }
    else
    {
        if(g_touch_flag && g_chattering == 0)
        {
            *touchdown 	= FALSE;
            g_touch_flag 	= 0;
            g_chattering 	= 1;
            afl_timer_set(100, TIMER_ONCE , cb_chattering, NULL, NULL);
            return TRUE;
        }
    }

    return FALSE;
}

bool is_touch_enable(EGL_POINT tPoint)
{
	bool bRet = false;

	if(g_touch_block == 2 && tPoint.x >= 584 && tPoint.y >= 316 && tPoint.x <= 792 && tPoint.y <= 440)
	{
		bRet = true;
	}
	else
		bRet = !g_touch_block;
	
	return bRet;
}


EGL_POINT 	touch_pt;											// [EGL Lib] Touch À§Ä¡
BOOL 		touchdown 	= FALSE;								// [EGL Lib] Touch ¹ß»ý ¿©ºÎ

void set_touch_block(int iBlock)
{
    g_touch_block = iBlock;

	if(g_touch_block !=0 && touchdown)
	{
		egl_image_button_cancel(get_button_handle(get_active_button()));
	}
	
}

#define FW_VER_INFO		0
#define FW_BUILD_INFO	1

char version_strings[2][32]={{0},{0}};

char* make_fw_info(int version_or_build)
{
	int ii;
	char* pStr=&version_strings[version_or_build][0];
	memset(pStr, 0, 32);
	
	for (ii=BDTYPE_UI; ii<BDTYPE_MAX; ii++)
	{
#ifdef USE_VERSION_AS_STRING
		if (version_or_build==FW_VER_INFO)
		{
			sprintf(&pStr[strlen(pStr)], "%d.%d", g_version_info[ii].fw_version/100, (g_version_info[ii].fw_version%100)/10);
		} else
		{
			sprintf(&pStr[strlen(pStr)], "%03d", g_version_info[ii].fw_buildnum);
		}
#else
		sprintf(&pStr[strlen(pStr)], "%s", version_or_build==FW_VER_INFO?g_version_info[ii].szVer:g_version_info[ii].szBuild);
#endif // USE_VERSION_AS_STRING
		if (ii!=BDTYPE_HP)
		{
			sprintf(&pStr[strlen(pStr)], "/");
		}
	}
	debugprintf("%s string : %s\r\n", version_or_build==FW_VER_INFO?"version":"revision", pStr);
	return pStr;
}

int main(void)
{
    FATFS 		fs;
   // EGL_POINT 	touch_pt;											// [EGL Lib] Touch À§Ä¡
    //BOOL 		touchdown 	= FALSE;								// [EGL Lib] Touch ¹ß»ý ¿©ºÎ


    /****************************************************************************
     * Hardware initialize
     ****************************************************************************/
    system_init();													// egl_init() ÇÔ¼ö°¡ Æ÷ÇÔ µÇ¾î ÀÖÀ½.

    uart_config(CONSOLE_PORT, 115200, DATABITS_8, STOPBITS_1, UART_PARNONE);	// UART configuration for CONSOLE PORT
    uart_config(COMM_PORT, 38400, DATABITS_8, STOPBITS_1, UART_PARNONE); 	// UART configuration for COMM PORT

    nand_set_cfg(0x1111);		// fastest
    twi_set_freq (400000);

    f_mount( DRIVE_NAND, &fs );
    debugprintf("Mount Filesystem.\r\n");


    /****************************************************************************
     * Software initialize
     ****************************************************************************/
    lcd_init();

    delayms(STABILIZATION_TIME_FOR_LCD_INIT);

    touch_init();													// TSC2046 touch screen init


    derma_init();												// timer init, event init,  buzzer init, image init  , intro start
	

	afl_event_push(EV_BOOTED, 0, 0);

	
    g_hwnd_Passwd = InitWnd_Passwd(g_hwnd_MainMenu);

    DEBUGPRINTF("[main()] Run Superloop\r\n");

    while(1)
    {
//        if(!g_touch_block && process_touch(&touchdown,&touch_pt))					// [EGL Lib] Touch ÀÔ·Â Ã¼Å©
        if(process_touch(&touchdown,&touch_pt))					// [EGL Lib] Touch ÀÔ·Â Ã¼Å©
        {
            if(is_touch_enable(touch_pt))
			{
	            egl_user_touch_input(touchdown, &touch_pt);			// [EGL Lib] Touch ÀÔ·Â ÁÂÇ¥¿¡ µû¸¥ ¸Þ½ÃÁö Ã³¸®
			}
			else
			{
				//egl_user_touch_input(0, &touch_pt);			// ¹öÆ° ºí¶ô ½Ã Release Ã³¸®
			}
        }
        main_state();
        egl_draw();													// [EGL Lib] ½ÇÇà ÁßÀÎ WindowÀÇ Objet¸¦ Ãâ·Â

        uart_link_layer();	// execute UART link layer

    } // end while(1)
    return 0;
}

void error_process(void)
{
	int bit_pos;
	//debugprintf("Error\r\n");
	for(bit_pos = 0; bit_pos < ERRIDX_MAX; bit_pos++)
	{
		//debugprintf("%x\r\n", _g_Error_status.dword);
		if(_g_Error_status.dword & (1<<bit_pos))
		{
			
			if(current_error != bit_pos)
			{
				
				if(bit_pos == ERRIDX_MAIN_COMM)
				{
					//debugprintf("here %s-%d\r\n", __FILE__, __LINE__);
					set_state(STATE_MENU);
					//sendStateCmd(STATE_MENU); // main Åë½ÅÀÌ ²÷°å´Âµ¥, ÆÐÅ¶À» º¸³½´Ù±¸?..
//					rfi_window_show( WIN_IDX_MAIN_MENU );
					rfi_window_show( WIN_IDX_MAIN );
					egl_show_object(get_button_handle(BTN_ERROR_CLOSE),  FALSE); // do not egl draw, ¿¡·¯¹öÆ° ºñÈ°¼º
				}
				else if(bit_pos == ERRIDX_OVER_CURRENT || bit_pos == ERRIDX_ENCODER || bit_pos == ERRIDX_IMPEDANCE || bit_pos == ERRIDX_PAD_ATTACH || bit_pos == ERRIDX_TEMP || bit_pos == ERRIDX_TIP_INVALID || bit_pos == ERRIDX_TIP_ID || bit_pos == ERRIDX_TIP_DISCN) // ¾Ë¶÷ ¿À·ù(X¹öÆ° °¡´É )
				{
					btn_object_show(BTN_ERROR_CLOSE, TRUE);	// ¿¡·¯ Ãë¼Ò ¹öÆ° È°¼º
				}
				else
				{						
					
					egl_show_object(get_button_handle(BTN_ERROR_CLOSE),  FALSE); // do not egl draw, ¿¡·¯¹öÆ° ºñÈ°¼º
				}
				if(bit_pos == ERRIDX_TIP_DISCN)	// When TIP Disconnected		// 20250430
				{
					g_nTipID = 0;
				}

				current_error = bit_pos;
				//debugprintf("%d\r\n", bit_pos);
				egl_image_button_cancel(get_button_handle(get_active_button()));
				ShowError(errIMG_index[bit_pos]);
				
				afl_beep_error_d4();
			}
			break;
		}
	}
	
	if(_g_Error_status.dword == 0 && current_error != ERRIDEX_ERROR_CLEAR)	//Error Clear index 99
	{
//		debugprintf("current error=%d, _g_Errror_status.dword=%08x\r\n", current_error, _g_Error_status.dword);
		if(current_error == ERRIDX_OVER_CURRENT || current_error == ERRIDX_ENCODER || current_error == ERRIDX_IMPEDANCE || current_error == ERRIDX_PAD_ATTACH || current_error == ERRIDX_TEMP || current_error == ERRIDX_TIP_ID || current_error ==  ERRIDX_TIP_DISCN || current_error == ERRIDX_TIP_INVALID  )
		{
		}
		else
		{
			rfi_window_close();
			afl_beep_error_clear();
			afl_event_push(EV_MENU_SELECTED, GetTreatMode(), NULL);	// clear screen and go to current mode
		}
		current_error = ERRIDEX_ERROR_CLEAR;	
	}
}

static void cb_chattering(void *param1, void *param2)
{
    CRITICAL_ENTER();
    g_chattering = 0;
    CRITICAL_EXIT();
}

static int g_prior_state;

void set_state(int nState)
{
	g_prior_state = g_state;
	g_state = nState;
}

int get_prior_state(void)
{
	return g_prior_state;
}

void main_state(void)
{
    if (afl_event_check() && afl_event_pop(&ev) == RET_OK)
    {
		switch(g_state)
		{
			case STATE_BOOT:
				if(ev.event == EV_BOOTED)
				{
					set_state(STATE_INTRO);
					lcdon();														//bskim 230328 update lcd on time

					play_intro();
					// Version 2
/*						
					InitWnd_MainMenu();
*/					
					Init_RFIMain();
					Init_Hidden();
					Init_ErrorWnd();
					Init_RFConfigWnd();		// RF Config Popup Window ì´ˆê¸°í™”
					set_lcd_brightness(10); // by Ken
					//create_versionpane();
				}
				
				
				break;
				
			case STATE_INTRO:
				 if(ev.event == EV_INTRO_FINISH)
				{
#if 0				
					// set_state(STATE_LOGIN);				240122 bskim disable password - by huons 
					
					// load_last_profile( MEM_IDX_MODE0_LAST_TREAT );
					// load_last_profile( MEM_IDX_MODE1_LAST_TREAT );
					// load_last_profile( MEM_IDX_MODE2_LAST_TREAT );
					
					// wait_for_buzzer_to_finish();
					// afl_beep_d4();
					// rfi_window_show( WIN_IDX_PASSWD );
#else
//					rfi_window_show( WIN_IDX_MAIN_MENU );
					//afl_beep_d4();	// move to first main window
					set_state(STATE_MENU);
					alive_time_reset();										// Main Communicatioin Check Timer Set
					send_error_check();
					sendReq_table();
#endif
					// 20250428
					afl_event_push(EV_MENU_SELECTED, MODE_INJECT_ONLY, NULL);					
				}
				break;
				
				
			case STATE_LOGIN:
				if(ev.event == EV_LOGIN_SUCCESS)
				{
//					rfi_window_show( WIN_IDX_MAIN_MENU );
					rfi_window_show( WIN_IDX_MAIN );
					set_state(STATE_MENU);
					//send_error_check();
				}
				
				break;
				
			case STATE_MENU:
				if(ev.event == EV_MENU_SELECTED)
				{
					// 20250428
					SetTreatMode(ev.param1);
					load_last_profile(ev.param1);
					ShowTreatMode(ev.param1);
					UpdateScreen();
//					sendTreatModeCmd(ev.param1);
					sendInitValueCmd(ev.param1);
				
					if(GetTreatMode() != MODE_INJECT_RF)
					{
						dual_status.mode_activate = 0;
					}
					// 20250520
					if(get_prior_state() == STATE_INTRO)	
						afl_beep_d4();
					
					set_state(STATE_OPERATION);
					sendStateCmd(STATE_OPERATION);
					rfi_window_show(WIN_IDX_MAIN);
				}
				else if(ev.event == EV_ERROR)
				{
					error_process(); //bskim update 240718
				}
				else if(ev.event == EV_MAIN_REBOOT)
				{
					//_g_Error_status.dword = 0;
					
					sendStateCmd(STATE_BOOT);
					//send_error_check();
				}
				else if(ev.event == EV_CONFIG_SHOW)
				{
					set_state(STATE_CONFIG);
					sendStateCmd(STATE_PARAM);
					//g_nCalMode = MODE_VAC_CAL;
					//UpdateCalScreen();
					memcpy(g_nParam_temp, g_nParam, sizeof(g_nParam));
					set_dual_enable(g_nParam_temp[H_IDX_DUAL_ENABLE]);
					set_dual_order(g_nParam_temp[H_IDX_DUAL_ORDER]);
					UpdateParam();
					ShowVersion(630, 345, make_fw_info(FW_VER_INFO));
					ShowRev(630, 376, make_fw_info(FW_BUILD_INFO));
					rfi_window_show(WIN_IDX_PARAMETER);
				}
				break;
				
			case STATE_OPERATION:				
#if 0			// 20250502
				if( ev.event == EV_MENU_RETURN)
				{
					sendStateCmd(STATE_MENU);
					afl_event_push(EV_MENU_SELECTED, GetTreatMode(), NULL);	// clear screen and go to current mode
				}
#endif			// 20250502				
				// 20250429 Begin
				if(ev.event == EV_MENU_SELECTED)
				{
					sendStateCmd(STATE_MENU);	// 20250502 important
					SetTreatMode(ev.param1);
					load_last_profile(ev.param1);
					ShowTreatMode(ev.param1);
					UpdateScreen();
//					sendTreatModeCmd(ev.param1);
					sendInitValueCmd(ev.param1);
				
					if(GetTreatMode() != MODE_INJECT_RF)
					{
						dual_status.mode_activate = 0;
					}
					sendStateCmd(STATE_OPERATION);
				}
				// 20250429 End
				else if(ev.event == EV_ERROR)
				{
					error_process();
				}
				else if(ev.event == EV_MAIN_REBOOT)
				{
					set_state(STATE_MENU);
//					rfi_window_show( WIN_IDX_MAIN_MENU );
					rfi_window_show( WIN_IDX_MAIN );
					sendStateCmd(STATE_BOOT);
					//_g_Error_status.dword = 0;
					
					current_error = ERRIDEX_ERROR_CLEAR;
					send_error_check();
				}
				// 20250429 Begin
				else if(ev.event == EV_CONFIG_SHOW)
				{
					set_state(STATE_CONFIG);
					sendStateCmd(STATE_PARAM);
					//g_nCalMode = MODE_VAC_CAL;
					//UpdateCalScreen();
					memcpy(g_nParam_temp, g_nParam, sizeof(g_nParam));
					set_dual_enable(g_nParam_temp[H_IDX_DUAL_ENABLE]);
					set_dual_order(g_nParam_temp[H_IDX_DUAL_ORDER]);
					UpdateParam();
					ShowVersion(630, 345, make_fw_info(FW_VER_INFO));
					ShowRev(630, 376, make_fw_info(FW_BUILD_INFO));
					rfi_window_show(WIN_IDX_PARAMETER);
				}
				// 20250429 End
				break;
				
			case STATE_CONFIG:
				if(ev.event == EV_OPERATION_RETURN)
				{
					set_state(STATE_MENU);
					sendStateCmd(STATE_MENU);
					// 20250430
					afl_event_push(EV_MENU_SELECTED, GetTreatMode(), NULL);	// clear screen and go to current mode
				}
				else if (ev.event==EV_SHOW_VERSION)
				{
					ShowVersion(630, 345, make_fw_info(FW_VER_INFO));
					ShowRev(630, 376, make_fw_info(FW_BUILD_INFO));
//					rfi_window_show(WIN_IDX_PARAMETER);
				}
				break;
#if 0			//bskim temp state
			case STATE_ERROR:
				
				break;
#endif		
				
			default :
				break;
		}
	}
}
