/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : uart_link.c
 * Date : 2020-06-02
 * Author : Bo-Seop Kim
 * Description :
 *
 *
 *
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "window.h"
#include "WndRFConfig.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/****************************************************************************
 * Global Variables
 ****************************************************************************/
EGL_HANDLE g_main_win;
EGL_HANDLE g_sub_win;
EGL_HANDLE g_intro_win;
EGL_HANDLE g_hwnd_MainMenu;		// ++smlee21
EGL_HANDLE g_hwnd_Passwd;			// ++smlee21
EGL_HANDLE g_hwnd_Calibration;		// Vacuum/RF Calibration Window
EGL_HANDLE g_hwnd_Param;				// Parameter Setting Window
EGL_HANDLE g_hwnd_Error;				// Error Window 
EGL_HANDLE g_hwnd_RFConfig;			// RF Config Popup Window (Ïã†Í∑ú)

EGL_HANDLE g_hSyringeType = NULL;
EGL_HANDLE g_hMode1 = NULL;
EGL_HANDLE g_hMode2 = NULL;
EGL_HANDLE g_hMode3 = NULL;
EGL_HANDLE g_hTotalShot = NULL;
EGL_HANDLE g_hRFLevel = NULL;
EGL_HANDLE g_hCalTitle = NULL;
EGL_HANDLE g_hCalLevel = NULL;
EGL_HANDLE g_hCalVal = NULL;

extern int g_nTipID;
extern int g_shot_count;
extern int nCal_V_level;
extern int nCal_RF_level;
unsigned char g_window_cnt = 0;
extern int g_nParam_temp[MAX_PARAM];
extern int g_nParam[MAX_PARAM];


_dual_status dual_status;

EGL_HANDLE g_hParam[MAX_PARAM] = {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

extern void set_touch_block(int iBlock);

/****************************************************************************
 * Function Implementations
 ****************************************************************************/

void rfi_window_create(int win_id, SURFACE* win_bg)
{
    BOOL bResultMakeWnd = FALSE;

    switch(win_id)
    {
    case WIN_IDX_MAIN:
        g_main_win = egl_create_window("Main Window");
        if ( win_bg != NULL )
            egl_window_set_bg(g_main_win, win_bg);
        bResultMakeWnd = TRUE;
        break;

    case WIN_IDX_TEST:
        g_sub_win = egl_create_window("SUB Window");
        if ( win_bg != NULL )
            egl_window_set_bg(g_sub_win, win_bg);
        bResultMakeWnd = TRUE;
        break;

    case WIN_IDX_INTRO:
        g_intro_win = egl_create_window("INTRO Window");
        if ( win_bg != NULL )
            egl_window_set_bg(g_intro_win, win_bg);
        bResultMakeWnd = TRUE;
        break;

    case WIN_IDX_MAIN_MENU:
        g_hwnd_MainMenu = egl_create_window("Win_MainMenu");
        if ( win_bg != NULL )
            egl_window_set_bg(g_hwnd_MainMenu, win_bg);
        else
            egl_window_set_color( g_hwnd_MainMenu, MAKE_RGB888(243, 243, 242) );
        bResultMakeWnd = TRUE;
        break;

    case WIN_IDX_CALIBRATION:	// Vacuum/RF Calibration Window
        g_hwnd_Calibration = egl_create_window("Win_Calibration");
        if ( win_bg != NULL )
            egl_window_set_bg(g_hwnd_Calibration, win_bg);
        else
            egl_window_set_color( g_hwnd_Calibration, MAKE_RGB888(231, 234, 242) );
        bResultMakeWnd = TRUE;
        break;

    case WIN_IDX_PARAMETER:		// Parameter Window
        g_hwnd_Param = egl_create_window("Win_Param");
        if ( win_bg != NULL )
            egl_window_set_bg(g_hwnd_Param, win_bg);
        else
            egl_window_set_color( g_hwnd_Param, MAKE_RGB888(231, 234, 242) );
        bResultMakeWnd = TRUE;
        break;

    case WIN_IDX_ERROR:		// Error Window
        g_hwnd_Error = egl_create_window("Win_Error");
        if ( win_bg != NULL )
            egl_window_set_bg(g_hwnd_Error, win_bg);
        else
            egl_window_set_color( g_hwnd_Error, MAKE_RGB888(231, 234, 242) );
        bResultMakeWnd = TRUE;
        break;

    case WIN_IDX_RF_CONFIG:		// RF Config Popup Window (Ïã†Í∑ú)
        g_hwnd_RFConfig = egl_create_window("Win_RFConfig");
        if ( win_bg != NULL )
            egl_window_set_bg(g_hwnd_RFConfig, win_bg);
        bResultMakeWnd = TRUE;
        break;

    default :
        bResultMakeWnd = FALSE;
        break;
    }

    if ( bResultMakeWnd == TRUE )
    {
        g_window_cnt++;
    }
}

EGL_HANDLE g_hLastWnd = NULL;

void rfi_window_show( const int win_id )
{
    EGL_HANDLE hWndActiveWnd;
    hWndActiveWnd = egl_window_get_active();
    EGL_RECT window_rect;

    if(hWndActiveWnd != get_window_handle(WIN_IDX_ERROR))		// ø°∑Ø ∆Àæ˜ ¡ﬂ∫πΩ√ø°¥¬ g_hLastWnd∏¶ ∞ªΩ≈«œ¡ˆ æ ¥¬¥Ÿ.
        g_hLastWnd = hWndActiveWnd;

    window_rect.x = 0;
    window_rect.y = 0;
    window_rect.w = SCREEN_W;
    window_rect.h = SCREEN_H;

    if(  egl_window_isshow( get_window_handle(win_id) )  )
    {
        set_draw_target( getbackframe() );
        egl_window_show( get_window_handle( win_id ), true );
        egl_window_redraw_rect( &window_rect );
        flip();
    }
    else
    {
        set_draw_target( getbackframe()) ;
        egl_window_show( get_window_handle( win_id ), true );
        flip();
        egl_window_show( hWndActiveWnd, false );
    }
}

void rfi_window_close(void)
{
    set_draw_target( getbackframe() );
    egl_window_show(g_hLastWnd, true);
    flip();
}

EGL_HANDLE get_window_handle(int win_id)
{
    switch(win_id)
    {
    case WIN_IDX_MAIN:
        return g_main_win;
        break;
    case WIN_IDX_TEST:
        return g_sub_win;
        break;
    case WIN_IDX_INTRO:
        return g_intro_win;
        break;
    case WIN_IDX_MAIN_MENU :
        return g_hwnd_MainMenu;
        break;
    case WIN_IDX_PASSWD:
        return g_hwnd_Passwd;
        break;
    case WIN_IDX_CALIBRATION:
        return g_hwnd_Calibration;
        break;
    case WIN_IDX_PARAMETER:
        return g_hwnd_Param;
        break;
    case WIN_IDX_ERROR:
        return g_hwnd_Error;
        break;
    case WIN_IDX_RF_CONFIG:
        return g_hwnd_RFConfig;
        break;
    default :
        break;
    }
    return 0;
}

int get_window_id(EGL_HANDLE hwin)
{
    register int window_id;
    for(window_id = 0; window_id < g_window_cnt; window_id++)
    {
        if(hwin == get_window_handle(window_id))
            return window_id;
    }
    return -1;
}

void SetRect(EGL_RECT *pRect, int x, int y, int w, int h)
{
    pRect->x = x;
    pRect->y = y;
    pRect->w = w;
    pRect->h = h;
}

// RFI
void Init_MainMenu(void)
{
    EGL_HANDLE hMainMenu = NULL;
    EGL_RECT r;
    hMainMenu = get_window_handle(WIN_IDX_MAIN_MENU);

    SURFACE *pMainMenuBg = loadbmp("im_bg.bmp");
    egl_window_set_bg(hMainMenu, pMainMenuBg);

    SURFACE *pNormalImg1 = loadbmp("menu_1n.bmp");
    SURFACE *pPressImg1 = loadbmp("menu_1p.bmp");
    //SetRect(&r, 58, 118, 204, 244);
	SetRect(&r, 111, 58, 254, 294);
    afl_button_create(BTN_MENU_INJECTION_ONLY, hMainMenu, r, pNormalImg1, pPressImg1, BS_NORMAL);
	
#if 0 //disable RF+Injection
    SURFACE *pNormalImg2 = loadbmp("menu_2n.bmp");
    SURFACE *pPressImg2 = loadbmp("menu_2p.bmp");
	
    r.x = 298;
    afl_button_create(BTN_MENU_INJECTION_RF, hMainMenu, r, pNormalImg2, pPressImg2, BS_NORMAL);
#endif
    SURFACE *pNormalImg3 = loadbmp("menu_3n.bmp");
    SURFACE *pPressImg3 = loadbmp("menu_3p.bmp");
    r.x = 435;
    afl_button_create(BTN_MENU_RFONLY, hMainMenu, r, pNormalImg3, pPressImg3, BS_NORMAL);
	
    SURFACE *pLogo = loadbmp("im_ci.bmp");
    EGL_HANDLE hTemp = egl_create_picture(pLogo, 290, 380, 220, 50);
    egl_window_add_object(hMainMenu, hTemp);
}

void Init_RFIMain(void)
{
    EGL_HANDLE hMain = NULL;
//    EGL_HANDLE hSub = NULL;
    EGL_RECT r;
//	SURFACE* sound_img[3];
	//EGL_RECT sound_point            =   afl_get_rect(734, 405, 48, 48);
	
    SURFACE* main_bg = loadbmp("main.bmp");
    rfi_window_create(WIN_IDX_MAIN, main_bg);
    hMain = get_window_handle(WIN_IDX_MAIN);

#if 0	// 20250430
    SURFACE* sub_bg = loadbmp("test.bmp");
    rfi_window_create( WIN_IDX_TEST, sub_bg );
    hSub = get_window_handle(WIN_IDX_TEST);
#endif

    // 20250428 Indicator Menu Button
    SetRect(&r, 100, 16, 100, 48);
    afl_button_create(BTN_MENU_INJECTION_ONLY, hMain, r, NULL,  NULL, BS_NORMAL);
    SetRect(&r, 203, 16, 100, 48);
    afl_button_create(BTN_MENU_RFONLY, hMain, r, NULL,  NULL, BS_NORMAL);

    // Mode
    SetRect(&r, 14, 322, 108, 112);
    afl_button_create(BTN_MODE, hMain, r, NULL,  NULL, BS_NORMAL);
    // One Dose
    SetRect(&r, 122, 322, 108, 112);
	
    afl_button_create(BTN_ONEDOSE, hMain, r, NULL,  NULL, BS_NORMAL);
    // Flow Rate
    SetRect(&r, 248, 322, 108, 112);
    afl_button_create(BTN_FLOWRATE, hMain, r, NULL,  NULL, BS_NORMAL);
    // Vacuum
    SetRect(&r, 356, 322, 108, 112);
    afl_button_create(BTN_VACUUM, hMain, r, NULL,  NULL, BS_NORMAL);
    // Rf Time
    SetRect(&r, 464, 322, 108, 112);
	
    afl_button_create(BTN_RFTIME, hMain, r, NULL,  NULL, BS_NORMAL);
    // Shot Ready
    SetRect(&r, 584, 316, 208, 124);
    afl_button_create(BTN_SHOT_READY, hMain, r, NULL,  NULL, BS_NORMAL);
    // Syringe Type Control
    SetRect(&r, 16, 136, 40, 88);
    afl_button_create(BTN_SYRINGE_DN, hMain, r, NULL,  NULL, BS_NORMAL);
    SetRect(&r, 212, 136, 40, 88);
    afl_button_create(BTN_SYRINGE_UP, hMain, r, NULL,  NULL, BS_NORMAL);
    // Total Shot Control
    SetRect(&r, 282, 136, 40, 88);
    afl_button_create(BTN_TOTALSHOT_DN, hMain, r, NULL,  NULL, BS_NORMAL);
    SetRect(&r, 478, 136, 40, 88);
    afl_button_create(BTN_TOTALSHOT_UP, hMain, r, NULL,  NULL, BS_NORMAL);
    // RF Levels Control
    SetRect(&r, 548, 136, 40, 88);
    afl_button_create(BTN_RFLEVEL_DN, hMain, r, NULL,  NULL, BS_NORMAL);
    SetRect(&r, 744, 136, 40, 88);
    afl_button_create(BTN_RFLEVEL_UP, hMain, r, NULL,  NULL, BS_NORMAL);
#if 0	// 20250430	
    // Back Button
    SetRect(&r, 16, 16, 48, 48);
    afl_button_create(BTN_BACK_MAIN, hMain, r, NULL,  NULL, BS_NORMAL);
#endif	// 20250430
    // Syringe Move Button
    SetRect(&r, 320, 16, 40, 48);
    afl_button_create(BTN_SYRINGE_REVERSE, hMain, r, NULL,  NULL, BS_NORMAL);
    SetRect(&r, 440, 16, 40, 48);
    afl_button_create(BTN_SYRINGE_FORWARD, hMain, r, NULL,  NULL, BS_NORMAL);
	
    // Memory Button
    SetRect(&r, 500, 16, 48, 48);
    afl_button_create(BTN_MEMORY1, hMain, r, NULL,  NULL, BS_LONG);
    SetRect(&r, 555, 16, 48, 48);
    afl_button_create(BTN_MEMORY2, hMain, r, NULL,  NULL, BS_LONG);
    SetRect(&r, 610, 16, 48, 48);
    afl_button_create(BTN_MEMORY3, hMain, r, NULL,  NULL, BS_LONG);
    SetRect(&r, 665, 16, 48, 48);
    afl_button_create(BTN_MEMORY4, hMain, r, NULL,  NULL, BS_LONG);
    SetRect(&r, 720, 16, 48, 48);
    afl_button_create(BTN_MEMORY5, hMain, r, NULL,  NULL, BS_LONG);
    int memory_arr[5]= {BTN_MEMORY1, BTN_MEMORY2, BTN_MEMORY3, BTN_MEMORY4, BTN_MEMORY5 };
    afl_button_grouping(hMain, memory_arr, 5, BS_LONG, NONE);
	
#if 0

#if 1
	sound_img[0] = loadsurf("sound1_on.suf");
	sound_img[1] = loadsurf("sound1_off.suf");
	sound_img[2] = loadsurf("sound1_off.suf");
#else
	sound_img[0] = loadsurf("sound2_on.suf");
	sound_img[1] = loadsurf("sound2_off.suf");
	sound_img[2] = loadsurf("sound2_off.suf");
#endif
	
	SetRect(&r, 734, 16, 48, 48);
	afl_button_grouping( hMain, &sound, 1, BS_3STATE, SOUND);
	afl_button_image_set( BTN_SOUND, sound_img[0], sound_img[1], sound_img[2] );
    afl_button_create( BTN_SOUND, hMain, r, NULL, NULL, BS_3STATE );
#endif
	//afl_change_button_face(BTN_SOUND, "btn_m1_a.bmp", "btn_m1_a.bmp", NULL, NULL, 0, 0);
	
    // Setup Button
   // SetRect(&r, 736, 16, 48, 48);
    //afl_button_create(BTN_TEST_WIN, hMain, r, NULL,  NULL, BS_NORMAL);
    afl_change_button_face(BTN_MENU_INJECTION_ONLY, "btn_main_injection_a.bmp", "btn_main_injection_p.bmp", NULL, NULL, 0, 0);	// 20250428
    afl_change_button_face(BTN_MENU_RFONLY, "btn_main_rf_a.bmp", "btn_main_rf_p.bmp", NULL, NULL, 0, 0);	// 20250428

    afl_change_button_face(BTN_RFTIME, "btn_normal.bmp", "btn_press.bmp", NULL, NULL, 0, 0);	// RF TIME: face text removed, ShowRFParam() handles ON/OFF/PLS display
    afl_change_button_face(BTN_SHOT_READY, "btn_shotready_a.bmp", "btn_shotready_a.bmp", NULL, NULL, 0, 0);
    afl_change_button_face(BTN_SYRINGE_DN, "btn_main_sub_a.bmp", "btn_main_sub_p.bmp", NULL, NULL, 0, 0);	// -
    afl_change_button_face(BTN_SYRINGE_UP, "btn_main_add_a.bmp", "btn_main_add_p.bmp", NULL, NULL, 0, 0);	// +
    afl_change_button_face(BTN_TOTALSHOT_DN, "btn_main_sub_a.bmp", "btn_main_sub_p.bmp", NULL, NULL, 0, 0);	// -
    afl_change_button_face(BTN_TOTALSHOT_UP, "btn_main_add_a.bmp", "btn_main_add_p.bmp", NULL, NULL, 0, 0);	// +
    afl_change_button_face(BTN_RFLEVEL_DN, "btn_main_sub_a.bmp", "btn_main_sub_p.bmp", NULL, NULL, 0, 0);	// -
    afl_change_button_face(BTN_RFLEVEL_UP, "btn_main_add_a.bmp", "btn_main_add_p.bmp", NULL, NULL, 0, 0);	// +
#if 0	// 20250430    
    afl_change_button_face(BTN_BACK_MAIN, "btn_back_a.bmp", "btn_back_p.bmp", NULL, NULL, 0, 0);	// back
#endif	// 20250430
    afl_change_button_face(BTN_SYRINGE_REVERSE, "btn_down_a.bmp", "btn_down_p.bmp", NULL, NULL, 0, 0);	// syringe down
    afl_change_button_face(BTN_SYRINGE_FORWARD, "btn_up_a.bmp", "btn_up_p.bmp", NULL, NULL, 0, 0);	// syringe up
    afl_change_button_face(BTN_MEMORY1, "btn_m1_a.bmp", "btn_m1_p.bmp", NULL, NULL, 0, 0);	// memory1
    afl_change_button_face(BTN_MEMORY2, "btn_m2_a.bmp", "btn_m2_p.bmp", NULL, NULL, 0, 0);	// memory2
    afl_change_button_face(BTN_MEMORY3, "btn_m3_a.bmp", "btn_m3_p.bmp", NULL, NULL, 0, 0);	// memory3
    afl_change_button_face(BTN_MEMORY4, "btn_m4_a.bmp", "btn_m4_p.bmp", NULL, NULL, 0, 0);	// memory4
    afl_change_button_face(BTN_MEMORY5, "btn_m5_a.bmp", "btn_m5_p.bmp", NULL, NULL, 0, 0);	// memory5
    //afl_change_button_face(BTN_TEST_WIN, "btn_setting_a.bmp", "btn_setting_p.bmp", NULL, NULL, 0, 0);	// setup

    // 20250430 - setup logo
    SURFACE *pLogo = loadbmp("logo.bmp");
    EGL_HANDLE hLogo = egl_create_picture(pLogo, 22, 22, 36, 36);
    egl_window_add_object(hMain, hLogo);

#if 0	// 20250430
    // Sub window
    // Back Button
    SetRect(&r, 16, 16, 48, 48);
    afl_button_create(BTN_BACK_TEST, hSub, r, NULL,  NULL, BS_NORMAL);
    afl_change_button_face(BTN_BACK_TEST, "btn_back_a.bmp", "btn_back_p.bmp", NULL, NULL, 0, 0);	// back
#endif	// 20250430
}


int g_nSyringeMount[11] =
{
    1000,
    2000,
    2500,
    3000,
    4000,
    5000,
    1500,
    2000,
    2500,
    3000,
    0
};

void ShowTreatMode(int nMode)
{
#if 0	// 20250429
    EGL_HANDLE hMain = get_window_handle(WIN_IDX_MAIN);

	// mode indicator
	SURFACE *pMode1;	
	SURFACE *pMode2;	

	switch(nMode)
	{
		case MODE_INJECT_ONLY:
			pMode1 = loadbmp("btn_main_injection_p.bmp");
			pMode2 = loadbmp("btn_main_rf_a.bmp");
			break;
		case MODE_RF_ONLY:
			pMode1 = loadbmp("btn_main_injection_a.bmp");
			pMode2 = loadbmp("btn_main_rf_p.bmp");
			break;

		case MODE_INJECT_RF: //dual
			pMode1 = loadbmp("btn_main_injection_p.bmp");
			pMode2 = loadbmp("btn_main_rf_p.bmp");
			break;
	}
	
    if(g_hMode1 == NULL)
    {
        g_hMode1 = egl_create_picture(pMode1, 100, 16, 100, 48);
        egl_window_add_object(hMain, g_hMode1);
    }
    else
        release_surface(egl_picture_set(g_hMode1, pMode1));
	
    if(g_hMode2 == NULL)
    {
        g_hMode2 = egl_create_picture(pMode2, 203, 16, 100, 48);
        egl_window_add_object(hMain, g_hMode2);
    }
    else
        release_surface(egl_picture_set(g_hMode2, pMode2));
#endif

	// 20250429
    if(nMode == MODE_INJECT_ONLY || nMode == MODE_INJECT_RF)
    {
	    afl_change_button_face(BTN_MENU_INJECTION_ONLY, "btn_main_injection_p.bmp", "btn_main_injection_p.bmp", NULL, NULL, 0, 0);
	    afl_change_button_face(BTN_MENU_RFONLY, "btn_main_rf_a.bmp", "btn_main_rf_p.bmp", NULL, NULL, 0, 0);
    }	
    else if(nMode == MODE_RF_ONLY)
    {
	    afl_change_button_face(BTN_MENU_INJECTION_ONLY, "btn_main_injection_a.bmp", "btn_main_injection_p.bmp", NULL, NULL, 0, 0);
	    afl_change_button_face(BTN_MENU_RFONLY, "btn_main_rf_p.bmp", "btn_main_rf_p.bmp", NULL, NULL, 0, 0);
    }	
}

void ShowSyringe()
{
    int nSyringe = afl_get_idex_value(SYRINGE, GetTreatMode());
    char sSyringe_file[MAX_FILE_NAME];
    sprintf(sSyringe_file, "syring_no_%d_%c.bmp", nSyringe, GetTreatMode() == MODE_RF_ONLY ? 'd' : 'a');
    SURFACE *pNormalText = loadbmp(sSyringe_file);

    if(g_hSyringeType == NULL)
    {
        EGL_HANDLE hMain = get_window_handle(WIN_IDX_MAIN);
        g_hSyringeType = egl_create_picture(pNormalText, 76, 156, 116, 44);
        egl_window_add_object(hMain, g_hSyringeType);
    }
    else
        release_surface(egl_picture_set(g_hSyringeType, pNormalText));
    if(GetTreatMode() == MODE_RF_ONLY)
    {
        afl_change_button_face(BTN_SYRINGE_DN, "btn_main_sub_d.bmp", "btn_main_sub_d.bmp", NULL, NULL, 0, 0);	// -
        afl_change_button_face(BTN_SYRINGE_UP, "btn_main_add_d.bmp", "btn_main_add_d.bmp", NULL, NULL, 0, 0);	// +
        btn_object_enable(BTN_SYRINGE_DN, false);
        btn_object_enable(BTN_SYRINGE_UP, false);
    }
    else
    {
        afl_change_button_face(BTN_SYRINGE_DN, "btn_main_sub_a.bmp", "btn_main_sub_p.bmp", NULL, NULL, 0, 0);	// -
        afl_change_button_face(BTN_SYRINGE_UP, "btn_main_add_a.bmp", "btn_main_add_p.bmp", NULL, NULL, 0, 0);	// +
        btn_object_enable(BTN_SYRINGE_DN, true);
        btn_object_enable(BTN_SYRINGE_UP, true);
    }
}


void ShowTotalShot()
{
    int nMode = afl_get_idex_value(INJECTOR, GetTreatMode());
    int nTotalShot = afl_get_idex_value(TOTALSHOT, GetTreatMode());
    char sTotalShot[MAX_FILE_NAME];
    if(nMode == MODE_MANUAL_CONT)	// continuous
        strcpy(sTotalShot, "---/---");
    else
        sprintf(sTotalShot, "%d/%d", g_shot_count, (nTotalShot + 1 ) * 10);
    SURFACE *pNormalText = get_totalshot_surface(sTotalShot, FALSE, nMode == MODE_MANUAL_CONT ? TRUE : FALSE);

    if(g_hTotalShot == NULL)
    {
        EGL_HANDLE hMain = get_window_handle(WIN_IDX_MAIN);
        g_hTotalShot = egl_create_picture(pNormalText, 337, 166, 126, 30);
        egl_window_add_object(hMain, g_hTotalShot);
    }
    else
        release_surface(egl_picture_set(g_hTotalShot, pNormalText));
	
    if(nMode == MODE_MANUAL_CONT)
    {
        afl_change_button_face(BTN_TOTALSHOT_DN, "btn_main_sub_d.bmp", "btn_main_sub_d.bmp", NULL, NULL, 0, 0);	// -
        afl_change_button_face(BTN_TOTALSHOT_UP, "btn_main_add_d.bmp", "btn_main_add_d.bmp", NULL, NULL, 0, 0);	// +
        btn_object_enable(BTN_TOTALSHOT_DN, false);
        btn_object_enable(BTN_TOTALSHOT_UP, false);
    }
    else
    {
        afl_change_button_face(BTN_TOTALSHOT_DN, "btn_main_sub_a.bmp", "btn_main_sub_p.bmp", NULL, NULL, 0, 0);	// -
        afl_change_button_face(BTN_TOTALSHOT_UP, "btn_main_add_a.bmp", "btn_main_add_p.bmp", NULL, NULL, 0, 0);	// +
        btn_object_enable(BTN_TOTALSHOT_DN, true);		// TotalShot -
        btn_object_enable(BTN_TOTALSHOT_UP, true);		// TotalShot +
    }
}


void ShowRFLevel()
{
    int nRFLevel = afl_get_idex_value(RFLEVEL, GetTreatMode());
    char sRFLevel[10];
    sprintf(sRFLevel, "%d", nRFLevel + 1);
    SURFACE *pNormalText = get_totalshot_surface(sRFLevel, FALSE, GetTreatMode() == MODE_INJECT_ONLY ? TRUE : FALSE);

    if(g_hRFLevel == NULL)
    {
        EGL_HANDLE hMain = get_window_handle(WIN_IDX_MAIN);
        g_hRFLevel = egl_create_picture(pNormalText, 603, 166, 126, 30);
        egl_window_add_object(hMain, g_hRFLevel);
    }
    else
        release_surface(egl_picture_set(g_hRFLevel, pNormalText));
    if(GetTreatMode() == MODE_INJECT_ONLY)
    {
        afl_change_button_face(BTN_RFLEVEL_DN, "btn_main_sub_d.bmp", "btn_main_sub_d.bmp", NULL, NULL, 0, 0);	// -
        afl_change_button_face(BTN_RFLEVEL_UP, g_nTipID == 1 ? "btn_main_add_a.bmp" : "btn_main_add_d.bmp", g_nTipID == 1 ? "btn_main_add_p.bmp" : "btn_main_add_d.bmp", NULL, NULL, 0, 0);	// +
        btn_object_enable(BTN_RFLEVEL_DN, false);
        btn_object_enable(BTN_RFLEVEL_UP, g_nTipID == 1 ? true : false);	// 20250430
    }
    else
    {
        afl_change_button_face(BTN_RFLEVEL_DN, "btn_main_sub_a.bmp", "btn_main_sub_p.bmp", NULL, NULL, 0, 0);	// -
        afl_change_button_face(BTN_RFLEVEL_UP, "btn_main_add_a.bmp", "btn_main_add_p.bmp", NULL, NULL, 0, 0);	// +
        btn_object_enable(BTN_RFLEVEL_DN, true);
        btn_object_enable(BTN_RFLEVEL_UP, true);
    }
}

void ShowMode()
{
    int i = afl_get_idex_value(INJECTOR, GetTreatMode());
    if(GetTreatMode() == MODE_INJECT_RF || GetTreatMode() == MODE_RF_ONLY)
    {
        if( !(i == MODE_AUTO_CONT || i == MODE_MANUAL_ONESHOT))	// if not autosensing or dose
        {
            i = MODE_AUTO_CONT;
            afl_set_idex_value(INJECTOR, i);
        }
    }
    static char* nfile[] = {"mode_autosensing_a.bmp", "mode_autodose_a.bmp", "mode_dose_a.bmp", "mode_continuous_a.bmp"};
    static char* pfile[] = {"mode_autosensing_p.bmp", "mode_autodose_p.bmp", "mode_dose_p.bmp", "mode_continuous_p.bmp"};
//    static char* dfile[] = {"mode_autosensing_d.bmp", "mode_autodose_d.bmp", "mode_dose_d.bmp", "mode_continuous_d.bmp"};
    afl_change_button_face(BTN_MODE, "btn_normal.bmp", "btn_press.bmp", nfile[i], pfile[i], 12, 26);
}

void ShowOneDose()
{
    int nSyringe = afl_get_idex_value(SYRINGE, GetTreatMode());
    int nTotalShot = afl_get_idex_value(TOTALSHOT, GetTreatMode());
    int nMode = afl_get_idex_value(INJECTOR, GetTreatMode());
    char sOneDose[10];
    if(nMode == MODE_MANUAL_CONT)	// continuous
        strcpy(sOneDose, "------");
    else
        sprintf(sOneDose, "%.04f", (double)g_nSyringeMount[nSyringe] / ((nTotalShot + 1) * 10) / 1000);

    // set one_dose
    SURFACE *pNormalImg = loadbmp("btn_normal.bmp");
    SURFACE *pPressImg = loadbmp("btn_press.bmp");
    SURFACE *pNormalText = get_onedose_surface(sOneDose, FALSE, (GetTreatMode() == MODE_RF_ONLY || nMode == MODE_MANUAL_CONT) ? TRUE : FALSE);
    SURFACE *pPressText = get_onedose_surface(sOneDose, TRUE, (GetTreatMode() == MODE_RF_ONLY || nMode == MODE_MANUAL_CONT) ? TRUE : FALSE);
    afl_set_button_surface(BTN_ONEDOSE, pNormalImg, pPressImg, pNormalText, pPressText, 15, 44);	// ≥—∞‹¡¯ surfaceµÈ¿∫ ¿⁄µø¿∏∑Œ release µ 
    btn_object_enable(BTN_ONEDOSE, (GetTreatMode() == MODE_RF_ONLY || nMode == MODE_MANUAL_CONT) ? false : true);		// One Dose
}

void ShowFlowRate()
{
    int i = afl_get_idex_value(FLOWRATE, GetTreatMode());
    static char* nfile[] = {"flowrate_no_slow_a.bmp", "flowrate_no_normal_a.bmp", "flowrate_no_fast_a.bmp"};
    static char* pfile[] = {"flowrate_no_slow_p.bmp", "flowrate_no_normal_p.bmp", "flowrate_no_fast_p.bmp"};
    static char* dfile[] = {"flowrate_no_slow_d.bmp", "flowrate_no_normal_d.bmp", "flowrate_no_fast_d.bmp"};
    if(GetTreatMode() == MODE_RF_ONLY)
        afl_change_button_face(BTN_FLOWRATE, "btn_normal.bmp", "btn_normal.bmp", dfile[i], dfile[i], 20, 44);
    else
        afl_change_button_face(BTN_FLOWRATE, "btn_normal.bmp", "btn_press.bmp", nfile[i], pfile[i], 20, 44);
    btn_object_enable(BTN_FLOWRATE, GetTreatMode() == MODE_RF_ONLY ? false : true);
}

void ShowVacuum()
{
    int i = afl_get_idex_value(VACUUM, GetTreatMode());
    char nfile[MAX_FILE_NAME];
    char pfile[MAX_FILE_NAME];
    sprintf(nfile, "number/vacuum_no_%d_a.bmp", i + 1);
    sprintf(pfile, "number/vacuum_no_%d_p.bmp", i + 1);
    afl_change_button_face(BTN_VACUUM, "btn_normal.bmp", "btn_press.bmp", nfile, pfile, 20, 44);
}

void ShowRFTime()
{
    /* [TO-BE] RF TIME ÏòÅÏó≠Ïóê ON/OFF/PLS 3Ï§Ñ ÌëúÏãúÎ°ú Î≥ÄÍ≤Ω */
    ShowRFParam();
}

void UpdateScreen()
{
    ShowMode();
    ShowSyringe();
    ShowOneDose();
    ShowTotalShot();
    ShowFlowRate();
    ShowVacuum();
    ShowRFLevel();
    ShowRFParam();		// ShowRFTime() ÎåÄÏã† ShowRFParam() - ON/OFF/PLS 3Ï§Ñ ÌëúÏãú
}

void Init_Hidden(void)
{
    int i = 0;
    EGL_HANDLE hCalibration = NULL;
    EGL_HANDLE hParam = NULL;
    EGL_RECT r, r2;

    rfi_window_create(WIN_IDX_CALIBRATION, NULL);
    hCalibration = get_window_handle(WIN_IDX_CALIBRATION);

    rfi_window_create(WIN_IDX_PARAMETER, NULL);
    hParam = get_window_handle(WIN_IDX_PARAMETER);

    // 1. Vacuum/RF Calibration Window
    // Circle
    SURFACE *pCircle = loadbmp("hidden/im_hidden_circle_a.bmp");
    EGL_HANDLE hCircle1 = egl_create_picture(pCircle, 62, 204, 156, 156);
    egl_window_add_object(hCalibration, hCircle1);
    EGL_HANDLE hCircle2 = egl_create_picture(pCircle, 322, 204, 156, 156);
    egl_window_add_object(hCalibration, hCircle2);
    // Label
    SURFACE *pLabel1 = loadbmp("hidden/txt_power_level.bmp");
    EGL_HANDLE hLabel1 = egl_create_picture(pLabel1, 62, 366, 156, 20);
    egl_window_add_object(hCalibration, hLabel1);
    SURFACE *pLabel2 = loadbmp("hidden/txt_calibration.bmp");
    EGL_HANDLE hLabel2 = egl_create_picture(pLabel2, 326, 366, 156, 20);
    egl_window_add_object(hCalibration, hLabel2);
    // Back Button
    SetRect(&r, 16, 16, 48, 48);
    afl_button_create(BTN_BACK_CAL, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Vacuum Calibration Button
    SetRect(&r, 76, 16, 80, 48);
    afl_button_create(BTN_PARAM_CAL, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // RF Calibration Button
    SetRect(&r, 156, 16, 80, 48);
    afl_button_create(BTN_RFCAL_CAL, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Parameter Button
    SetRect(&r, 236, 16, 80, 48);
    afl_button_create(BTN_VACCAL_CAL, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Power Level Up Button
    SetRect(&r, 14, 258, 48, 48);
    afl_button_create(BTN_CALLEV_DN, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Power Level Down Button
    SetRect(&r, 218, 258, 48, 48);
    afl_button_create(BTN_CALLEV_UP, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Calibration Up Button
    SetRect(&r, 274, 258, 48, 48);
    afl_button_create(BTN_CALVAL_DN, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Calibration Down Button
    SetRect(&r, 478, 258, 48, 48);
    afl_button_create(BTN_CALVAL_UP, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Factory Reset Button
    SetRect(&r, 560, 204, 202, 56);
    afl_button_create(BTN_CAL_RESET, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Save Button
    SetRect(&r, 560, 304, 202, 56);
    afl_button_create(BTN_CAL_SAVE, hCalibration, r, NULL,  NULL, BS_NORMAL);
    // Shot Button
    SetRect(&r, 560, 404, 202, 56);
    afl_button_create(BTN_CAL_SHOT, hCalibration, r, NULL,  NULL, BS_NORMAL);

    afl_change_button_face(BTN_BACK_CAL, "btn_back_a.bmp", "btn_back_p.bmp", NULL, NULL, 0, 0);	// back
    afl_change_button_face(BTN_VACCAL_CAL, "hidden/btn_hidden_vacuum_a.bmp", "hidden/btn_hidden_vacuum_d.bmp", NULL, NULL, 0, 0);	// Vacuum
    afl_change_button_face(BTN_RFCAL_CAL, "hidden/btn_hidden_rf_a.bmp", "hidden/btn_hidden_rf_d.bmp", NULL, NULL, 0, 0);	// RF
    afl_change_button_face(BTN_PARAM_CAL, "hidden/btn_hidden_parameter_a.bmp", "hidden/btn_hidden_parameter_d.bmp", NULL, NULL, 0, 0);	// Parameter
    afl_change_button_face(BTN_CALLEV_DN, "hidden/btn_down_a.bmp", "hidden/btn_down_p.bmp", NULL, NULL, 0, 0);	// up
    afl_change_button_face(BTN_CALLEV_UP, "hidden/btn_up_a.bmp", "hidden/btn_up_p.bmp", NULL, NULL, 0, 0);	// down
    afl_change_button_face(BTN_CALVAL_DN, "hidden/btn_down_a.bmp", "hidden/btn_down_p.bmp", NULL, NULL, 0, 0);	// up
    afl_change_button_face(BTN_CALVAL_UP, "hidden/btn_up_a.bmp", "hidden/btn_up_p.bmp", NULL, NULL, 0, 0);	// down
    afl_change_button_face(BTN_CAL_RESET, "hidden/btn_hidden_rf_reset_a.bmp", "hidden/btn_hidden_rf_reset_p.bmp", NULL, NULL, 0, 0);	// Factory Reset
    afl_change_button_face(BTN_CAL_SAVE, "hidden/btn_hidden_rf_save_a.bmp", "hidden/btn_hidden_rf_save_p.bmp", NULL, NULL, 0, 0);	// Save
    afl_change_button_face(BTN_CAL_SHOT, "hidden/btn_hidden_rf_shot_a.bmp", "hidden/btn_hidden_rf_shot_p.bmp", NULL, NULL, 0, 0);	// Shot

    // 2. Parameter Window
    // Text1
    SURFACE *pText1 = loadbmp("hidden/bg_hidden_parameter_01.bmp");
    EGL_HANDLE hText1 = egl_create_picture(pText1, 23, 75, 121, 141);
    egl_window_add_object(hParam, hText1);
    // Text2
    SURFACE *pText2 = loadbmp("hidden/bg_hidden_parameter_02.bmp");
    EGL_HANDLE hText2 = egl_create_picture(pText2, 23, 242, 99, 110);
    egl_window_add_object(hParam, hText2);
	
	SURFACE *pText3 = loadbmp("hidden/bg_hidden_parameter_03.bmp");
    EGL_HANDLE hText3 = egl_create_picture(pText3, 23, 376, 123, 79);
    egl_window_add_object(hParam, hText3);
	
	SURFACE *pText4 = loadbmp("hidden/bg_hidden_parameter_04.bmp");
    EGL_HANDLE hText4 = egl_create_picture(pText4, 441, 21, 99, 141);
    egl_window_add_object(hParam, hText4);
	
	SURFACE *pText5 = loadbmp("hidden/bg_hidden_parameter_05.bmp");
    EGL_HANDLE hText5 = egl_create_picture(pText5, 441, 183, 142, 108);
    egl_window_add_object(hParam, hText5);
	
	SURFACE *pText6 = loadbmp("hidden/bg_hidden_parameter_06.bmp");
    EGL_HANDLE hText6 = egl_create_picture(pText6, 441, 312, 135, 78);
    egl_window_add_object(hParam, hText6);
	
    // Back Button
    SetRect(&r, 16, 16, 48, 48);
    afl_button_create(BTN_BACK_PARAM, hParam, r, NULL,  NULL, BS_NORMAL);
    // Vacuum Calibration Button
    SetRect(&r, 76, 16, 80, 48);
    afl_button_create(BTN_PARAM_PARAM, hParam, r, NULL,  NULL, BS_NORMAL);
    // RF Calibration Button
    SetRect(&r, 156, 16, 80, 48);
    afl_button_create(BTN_RFCAL_PARAM, hParam, r, NULL,  NULL, BS_NORMAL);
    // Parameter Button
    SetRect(&r, 236, 16, 80, 48);
    afl_button_create(BTN_VACCAL_PARAM, hParam, r, NULL,  NULL, BS_NORMAL);
	
	
	
#if 1	
	SetRect(&r, 630, 48, 74, 26);
	afl_button_create(BTN_DUAL_ENABLE, hParam, r, NULL, NULL, BS_NORMAL);
	afl_change_button_face(BTN_DUAL_ENABLE, "hidden/BTN_Dual_Enable_a.bmp", "hidden/BTN_Dual_Enable_a.bmp", NULL, NULL, 0, 0);
	SetRect(&r, 711, 48, 74, 26);
	afl_button_create(BTN_DUAL_DISABLE, hParam, r, NULL, NULL, BS_NORMAL);
	afl_change_button_face(BTN_DUAL_DISABLE, "hidden/BTN_Dual_Disable_p.bmp", "hidden/BTN_Dual_Disable_p.bmp", NULL, NULL, 0, 0);
	

	SetRect(&r, 547, 80, 74, 26);
	afl_button_create(BTN_DUAL_ORDER_RF, hParam, r, NULL, NULL, BS_NORMAL);
	afl_change_button_face(BTN_DUAL_ORDER_RF, "hidden/RF_order_RF_d.bmp", "hidden/RF_order_RF_d.bmp", NULL, NULL, 0, 0);

	SetRect(&r, 629, 80, 74, 26);
	afl_button_create(BTN_DUAL_ORDER_INJECT, hParam, r, NULL, NULL, BS_NORMAL);
	afl_change_button_face(BTN_DUAL_ORDER_INJECT, "hidden/RF_order_Injection_d.bmp", "hidden/RF_order_Injection_d.bmp", NULL, NULL, 0, 0);

	SetRect(&r, 711, 80, 74, 26);

	afl_button_create(BTN_DUAL_ORDER_SAME, hParam, r, NULL, NULL, BS_NORMAL);
	afl_change_button_face(BTN_DUAL_ORDER_SAME, "hidden/RF_order_same_d.bmp", "hidden/RF_order_same_d.bmp", NULL, NULL, 0, 0);
	
	btn_object_enable(BTN_DUAL_ORDER_RF, FALSE);
	btn_object_enable(BTN_DUAL_ORDER_INJECT, FALSE);
	btn_object_enable(BTN_DUAL_ORDER_SAME, FALSE); 
	
#endif	
    // -, + Buttons
    SURFACE *pInput = loadbmp("hidden/hidden_input.bmp");

	
    SetRect(&r, 260, 102, 28, 28);
    SetRect(&r2, 344, 102, 28, 28);

	
    for(i = 0; i < H_TYPE_MAX; i++)
    {
        EGL_HANDLE hInput[H_TYPE_MAX];
        afl_button_create(BTN_PARAM_FIRST + (i * 2), hParam, r, NULL,  NULL, BS_NORMAL);
        afl_change_button_face(BTN_PARAM_FIRST + (i * 2), "hidden/btn_hidden_sub_a.bmp", "hidden/btn_hidden_sub_p.bmp", NULL, NULL, 0, 0);	// RF
        afl_button_create(BTN_PARAM_FIRST + (i * 2) + 1, hParam, r2, NULL,  NULL, BS_NORMAL);
        afl_change_button_face(BTN_PARAM_FIRST + (i * 2) + 1, "hidden/btn_hidden_add_a.bmp", "hidden/btn_hidden_add_p.bmp", NULL, NULL, 0, 0);	// RF
        hInput[i] = egl_create_picture(pInput, r.x + 28, r.y, 56, 28);
        egl_window_add_object(hParam, hInput[i]);

		
        r.y += 31;
        r2.y += 31;

		if(i == 3)
        {
            r.y = 269;
            r2.y = 269;
        }
		else if(i == 6)
		{
			r.y = 403;
            r2.y = 403;
		}
		else if(i == 8)
		{
			r.x = 679;
			r.y = 110;
			r2.x = 763;
			r2.y = 110;
		}
		else if(i == 10)
		{
			r.y = 210;
			r2.y = 210;
		}
    } 
    // Factory Reset Button
    SetRect(&r, 436, 408, 174, 56);
    afl_button_create(BTN_PARAM_RESET, hParam, r, NULL,  NULL, BS_NORMAL);
    // Save Button
    SetRect(&r, 610, 408, 174, 56);
    afl_button_create(BTN_PARAM_SAVE, hParam, r, NULL,  NULL, BS_NORMAL);
	
    afl_change_button_face(BTN_BACK_PARAM, "btn_back_a.bmp", "btn_back_p.bmp", NULL, NULL, 0, 0);	// back
    afl_change_button_face(BTN_VACCAL_PARAM, "hidden/btn_hidden_vacuum_a.bmp", "hidden/btn_hidden_vacuum_d.bmp", NULL, NULL, 0, 0);			// Vacuum
    afl_change_button_face(BTN_RFCAL_PARAM, "hidden/btn_hidden_rf_a.bmp", "hidden/btn_hidden_rf_d.bmp", NULL, NULL, 0, 0);					// RF
    afl_change_button_face(BTN_PARAM_PARAM, "hidden/btn_hidden_parameter_a.bmp", "hidden/btn_hidden_parameter_d.bmp", NULL, NULL, 0, 0);	// Parameter
    afl_change_button_face(BTN_PARAM_RESET, "hidden/btn_hidden_par_reset_a.bmp", "hidden/btn_hidden_par_reset_p.bmp", NULL, NULL, 0, 0);	// Factory Reset
    afl_change_button_face(BTN_PARAM_SAVE, "hidden/btn_hidden_par_save_a.bmp", "hidden/btn_hidden_par_save_p.bmp", NULL, NULL, 0, 0);		// Save
	
	set_dual_enable(FALSE);
	//  UpdateCalScreen();
	//  UpdateParam();
}

void ShowParam(int nParamId, int x, int y)
{
	if(nParamId >= 0 && nParamId < MAX_PARAM)
	{
		char sNumber[5];

		sprintf(sNumber, "%d", get_sys_param(nParamId));
		SURFACE *pNormalText = get_param_surface(sNumber);

		printf("button id :%d (%d, %d) , value : %d\r\n ", nParamId, x, y, get_sys_param(nParamId));
		if(g_hParam[nParamId] == NULL)
		{
		    EGL_HANDLE hParam = get_window_handle(WIN_IDX_PARAMETER);
		    g_hParam[nParamId] = egl_create_picture(pNormalText, x, y, 32, 16);
		    egl_window_add_object(hParam, g_hParam[nParamId]);
		}
		else
		    release_surface(egl_picture_set(g_hParam[nParamId], pNormalText));
	}
	else
		printf("%s>>nParamId Error=%d\r\n", __func__, nParamId);
}

void ShowParam_temp(int nParamId, int x, int y)
{
	if(nParamId >= 0 && nParamId < MAX_PARAM)
	{
		char sNumber[5];

		sprintf(sNumber, "%d", get_sys_param_temp(nParamId));
		SURFACE *pNormalText = get_param_surface(sNumber);

		printf("button id :%d (%d, %d) , value : %d\r\n ", nParamId, x, y, get_sys_param_temp(nParamId));
		if(g_hParam[nParamId] == NULL)
		{
		    EGL_HANDLE hParam = get_window_handle(WIN_IDX_PARAMETER);
		    g_hParam[nParamId] = egl_create_picture(pNormalText, x, y, 32, 16);
		    egl_window_add_object(hParam, g_hParam[nParamId]);
		}
		else
		    release_surface(egl_picture_set(g_hParam[nParamId], pNormalText));
	}
	else
		printf("%s>>nParamId Error=%d\r\n", __func__, nParamId);
}

void ShowCalLevel(int nLevel)
{
    char sNumber[5];
    sprintf(sNumber, "%d", nLevel);
    SURFACE *pNormalText = get_totalshot_surface(sNumber, FALSE, FALSE);

    if(g_hCalLevel == NULL)
    {
        EGL_HANDLE hCalWin = get_window_handle(WIN_IDX_CALIBRATION);
        g_hCalLevel = egl_create_picture(pNormalText, 77, 267, 126, 30);
        egl_window_add_object(hCalWin, g_hCalLevel);
    }
    else
        release_surface(egl_picture_set(g_hCalLevel, pNormalText));
}


void ShowCalVal(int nValue)
{
    char sNumber[5];
    sprintf(sNumber, "%d", nValue);
    SURFACE *pNormalText = get_totalshot_surface(sNumber, FALSE, FALSE);

    if(g_hCalVal == NULL)
    {
        EGL_HANDLE hCalWin = get_window_handle(WIN_IDX_CALIBRATION);
        g_hCalVal = egl_create_picture(pNormalText, 337, 267, 126, 30);
        egl_window_add_object(hCalWin, g_hCalVal);
    }
    else
        release_surface(egl_picture_set(g_hCalVal, pNormalText));
}

void UpdateCalScreen(void)
{
    SURFACE *pTitle = loadbmp(g_nCalMode == MODE_VAC_CAL? "hidden/txt_vacuum_calibration.bmp" : "hidden/txt_rf_power_calibration.bmp");

    // Title
    if(g_hCalTitle == NULL)
    {
        EGL_HANDLE hCalWin = get_window_handle(WIN_IDX_CALIBRATION);
        g_hCalTitle = egl_create_picture(pTitle, 282, 95, 236, 36);
        egl_window_add_object(hCalWin, g_hCalTitle);
    }
    else
        release_surface(egl_picture_set(g_hCalTitle, pTitle));

	int nLevel = 0;
	
	if(g_nCalMode == MODE_VAC_CAL)
	{
		
		nCal_V_level = 0;
		nLevel = nCal_V_level;
	}
	else
	{
		nCal_RF_level = 0;
		nLevel = nCal_RF_level;
	}
	sendLiveCalCmd(nCal_V_level);
	
    ShowCalLevel(nLevel + 1);
    ShowCalVal(get_calibration_tbl(g_nCalMode, nLevel));

    btn_object_show(BTN_CAL_SHOT, g_nCalMode ? true : false);
}

void UpdateParam()
{
    int i = 0;
    int x, y;
	
    for(i = 0; i < H_TYPE_MAX; i++)
    {
		switch(i)
		{
			case H_TYPE_INJECT_TRIGGER_CNT:
			   	x = 301;
			    y = 108;
				break;
			case H_TYPE_BACKLASH_DISTANCE:											// Injection - Backlash Distance					
			case H_TYPE_AUTODOSE_INTERVAL:											// Injection - Auto Dose Interval			
			case H_TYPE_INJECT_RESTART_TIME:
				y += 31;
				break;
			case H_TYPE_RF_TRIGGER_CNT:
				y = 275;
				break;
			case H_TYPE_RF_REST_TIME:													// RF - Rest Time			
			case H_TYPE_RF_RESTART_TIME:	
				y += 31;
				break;
			case H_TYPE_VACUUM_ADC:
				y = 409;
				break;
			case H_TYPE_VACUUM_TIME:
				y += 31;
				break;
			case H_TYPE_DUAL_INTERVAL:
				x = 720;
				y = 116;
				break;
			case H_TYPE_DUAL_RESTART:
				y += 31;
				break;
				
				break;
			case H_TYPE_HP_OVERCURRENT_ADC:										// HP - Overcurrent ADC
				y =216;
				break;
			case H_TYPE_HP_OVERCURRENT_TIME:									// HP - Overcurrent Time
			case H_TYPE_TEMP_OVERHEAT:
				y += 31;			
				break;

			default:
				continue;
				break;
		}	
        ShowParam_temp(i, x, y);	
    }

	//set_dual_order(g_nParam_temp[H_IDX_DUAL_ORDER]);
	//set_dual_enable(g_nParam_temp[H_IDX_DUAL_ENABLE]);

}

SURFACE *g_pSurfError[MAX_ERROR] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
EGL_HANDLE g_hErrorPopup = NULL;

void set_dual_enable(int set)
{
	if(set == 1)
	{
		afl_change_button_face(BTN_DUAL_ENABLE, "hidden/BTN_Dual_Enable_p.bmp", "hidden/BTN_Dual_Enable_p.bmp", NULL, NULL, 0, 0);
		afl_change_button_face(BTN_DUAL_DISABLE, "hidden/BTN_Dual_Disable_a.bmp", "hidden/BTN_Dual_Disable_a.bmp", NULL, NULL, 0, 0);

		btn_object_enable(BTN_DUAL_ORDER_RF, TRUE); 
		btn_object_enable(BTN_DUAL_ORDER_INJECT, TRUE);
		btn_object_enable(BTN_DUAL_ORDER_SAME, TRUE); 

		btn_object_enable(BTN_PARAM_FIRST + (10 * 2), TRUE); 
		btn_object_enable(BTN_PARAM_FIRST + (10 * 2)+1, TRUE); 

		afl_change_button_face(BTN_PARAM_FIRST + (9 * 2), "hidden/btn_hidden_sub_a.bmp", "hidden/btn_hidden_sub_p.bmp", NULL, NULL, 0, 0);	
		afl_change_button_face(BTN_PARAM_FIRST + (9* 2)+1, "hidden/btn_hidden_add_a.bmp", "hidden/btn_hidden_add_p.bmp", NULL, NULL, 0, 0);
		afl_change_button_face(BTN_PARAM_FIRST + (10 * 2), "hidden/btn_hidden_sub_a.bmp", "hidden/btn_hidden_sub_p.bmp", NULL, NULL, 0, 0);	
		afl_change_button_face(BTN_PARAM_FIRST + (10* 2)+1, "hidden/btn_hidden_add_a.bmp", "hidden/btn_hidden_add_p.bmp", NULL, NULL, 0, 0);
	}
	else if(set == 0)
	{
		
		btn_object_enable(BTN_DUAL_ORDER_RF, FALSE); 
		btn_object_enable(BTN_DUAL_ORDER_INJECT, FALSE);
		btn_object_enable(BTN_DUAL_ORDER_SAME, FALSE); 

		btn_object_enable(BTN_PARAM_FIRST + (9 * 2), FALSE); 
		btn_object_enable(BTN_PARAM_FIRST + (9 * 2)+1, FALSE); 
		btn_object_enable(BTN_PARAM_FIRST + (10 * 2), FALSE); 
		btn_object_enable(BTN_PARAM_FIRST + (10 * 2)+1, FALSE); 
		
		afl_change_button_face(BTN_DUAL_ENABLE, "hidden/BTN_Dual_Enable_a.bmp", "hidden/BTN_Dual_Enable_a.bmp", NULL, NULL, 0, 0);
		afl_change_button_face(BTN_DUAL_DISABLE, "hidden/BTN_Dual_Disable_p.bmp", "hidden/BTN_Dual_Disable_p.bmp", NULL, NULL, 0, 0);
		afl_change_button_face(BTN_DUAL_ORDER_RF, "hidden/RF_order_RF_d.bmp", "hidden/RF_order_RF_d.bmp", NULL, NULL, 0, 0);
		afl_change_button_face(BTN_DUAL_ORDER_INJECT, "hidden/RF_order_Injection_d.bmp", "hidden/RF_order_Injection_d.bmp", NULL, NULL, 0, 0);
		afl_change_button_face(BTN_DUAL_ORDER_SAME, "hidden/RF_order_same_d.bmp", "hidden/RF_order_same_d.bmp", NULL, NULL, 0, 0);
		
		afl_change_button_face(BTN_PARAM_FIRST + (9 * 2), "hidden/btn_hidden_sub_d.bmp", "hidden/btn_hidden_sub_d.bmp", NULL, NULL, 0, 0);	
		afl_change_button_face(BTN_PARAM_FIRST + (9* 2)+1, "hidden/btn_hidden_add_d.bmp", "hidden/btn_hidden_add_d.bmp", NULL, NULL, 0, 0);	
		afl_change_button_face(BTN_PARAM_FIRST + (10 * 2), "hidden/btn_hidden_sub_d.bmp", "hidden/btn_hidden_sub_d.bmp", NULL, NULL, 0, 0);	
		afl_change_button_face(BTN_PARAM_FIRST + (10* 2)+1, "hidden/btn_hidden_add_d.bmp", "hidden/btn_hidden_add_d.bmp", NULL, NULL, 0, 0);
	}
	g_nParam_temp[H_IDX_DUAL_ENABLE] = set;
	
}

void set_dual_order(int set)
{
	if(g_nParam_temp[H_IDX_DUAL_ENABLE] == false)
	{
		return;
	}
	switch (set)
	{
		case 0:
			afl_change_button_face(BTN_DUAL_ORDER_RF, "hidden/RF_order_RF_p.bmp", "hidden/RF_order_RF_p.bmp", NULL, NULL, 0, 0);
			afl_change_button_face(BTN_DUAL_ORDER_INJECT, "hidden/RF_order_Injection_a.bmp", "hidden/RF_order_Injection_a.bmp", NULL, NULL, 0, 0);
			afl_change_button_face(BTN_DUAL_ORDER_SAME, "hidden/RF_order_same_a.bmp", "hidden/RF_order_same_a.bmp", NULL, NULL, 0, 0);
			
			if(g_nParam_temp[H_IDX_DUAL_ORDER] == 2)
			{
				afl_change_button_face(BTN_PARAM_FIRST + (9 * 2), "hidden/btn_hidden_sub_a.bmp", "hidden/btn_hidden_sub_p.bmp", NULL, NULL, 0, 0);	
				afl_change_button_face(BTN_PARAM_FIRST + (9* 2)+1, "hidden/btn_hidden_add_a.bmp", "hidden/btn_hidden_add_p.bmp", NULL, NULL, 0, 0);
				btn_object_enable(BTN_PARAM_FIRST + (9* 2), TRUE); 
				btn_object_enable(BTN_PARAM_FIRST + (9* 2)+1, TRUE); 
			}		
			
			//UpdateParam();
			break;

		case 1:
			afl_change_button_face(BTN_DUAL_ORDER_RF, "hidden/RF_order_RF_a.bmp", "hidden/RF_order_RF_a.bmp", NULL, NULL, 0, 0);
			afl_change_button_face(BTN_DUAL_ORDER_INJECT, "hidden/RF_order_Injection_p.bmp", "hidden/RF_order_Injection_p.bmp", NULL, NULL, 0, 0);
			afl_change_button_face(BTN_DUAL_ORDER_SAME, "hidden/RF_order_same_a.bmp", "hidden/RF_order_same_a.bmp", NULL, NULL, 0, 0);
			
			if(g_nParam_temp[H_IDX_DUAL_ORDER] == 2)
			{
				afl_change_button_face(BTN_PARAM_FIRST + (9 * 2), "hidden/btn_hidden_sub_a.bmp", "hidden/btn_hidden_sub_p.bmp", NULL, NULL, 0, 0);	
				afl_change_button_face(BTN_PARAM_FIRST + (9* 2)+1, "hidden/btn_hidden_add_a.bmp", "hidden/btn_hidden_add_p.bmp", NULL, NULL, 0, 0);
				btn_object_enable(BTN_PARAM_FIRST + (9* 2), TRUE); 
				btn_object_enable(BTN_PARAM_FIRST + (9* 2)+1, TRUE); 
			}
			
			//UpdateParam();
			break;

		case 2:
			afl_change_button_face(BTN_DUAL_ORDER_RF, "hidden/RF_order_RF_a.bmp", "hidden/RF_order_RF_a.bmp", NULL, NULL, 0, 0);
			afl_change_button_face(BTN_DUAL_ORDER_INJECT, "hidden/RF_order_Injection_a.bmp", "hidden/RF_order_Injection_a.bmp", NULL, NULL, 0, 0);
			afl_change_button_face(BTN_DUAL_ORDER_SAME, "hidden/RF_order_same_p.bmp", "hidden/RF_order_same_p.bmp", NULL, NULL, 0, 0);

			afl_change_button_face(BTN_PARAM_FIRST + (9 * 2), "hidden/btn_hidden_sub_d.bmp", "hidden/btn_hidden_sub_d.bmp", NULL, NULL, 0, 0);	
			afl_change_button_face(BTN_PARAM_FIRST + (9* 2)+1, "hidden/btn_hidden_add_d.bmp", "hidden/btn_hidden_add_d.bmp", NULL, NULL, 0, 0);	
			btn_object_enable(BTN_PARAM_FIRST + (9* 2), FALSE); 
			btn_object_enable(BTN_PARAM_FIRST + (9* 2)+1, FALSE); 
			
			//UpdateParam();
			break;

		default:
			break;
			
	}
	
	g_nParam_temp[H_IDX_DUAL_ORDER] =  set;
}
void Init_ErrorWnd()
{
    int i;
    EGL_RECT r;
    SURFACE *pErrorBg = loadbmp("error/im_error_bg.bmp");
    rfi_window_create(WIN_IDX_ERROR, pErrorBg);
    EGL_HANDLE hErrorWin = get_window_handle(WIN_IDX_ERROR);
    for(i = 0; i < MAX_ERROR; i++)
    {
        char sErrorFile[MAX_FILE_NAME];
        sprintf(sErrorFile, "error/im_error_%02d.bmp", i + 1);
        g_pSurfError[i] = loadbmp(sErrorFile);
    }
    g_hErrorPopup = egl_create_picture(g_pSurfError[0], 20, 134, 760, 212);
    egl_window_add_object(hErrorWin, g_hErrorPopup);
    // Close Button
    SetRect(&r, 696, 168, 48, 48);
    SURFACE *pNormalImg = loadbmp("btn_close_a.bmp");
    SURFACE *pPressImg = loadbmp("btn_close_p.bmp");
    afl_button_create(BTN_ERROR_CLOSE, hErrorWin, r, pNormalImg,  pPressImg, BS_NORMAL);
}

void ShowError(int nError)
{
    if(nError < 0 || nError >= MAX_ERROR)
        return;

    egl_picture_set(g_hErrorPopup, g_pSurfError[nError]);
    rfi_window_show(WIN_IDX_ERROR);
}

static bool g_bPumpState = PUMP_OFF;

bool GetPumpState(void)
{
    return g_bPumpState;
}

bool SetPumpState(int nShot)
{
    if(nShot == PUMP_TOGGLE)
        g_bPumpState = !g_bPumpState;
    else
        g_bPumpState = nShot;

    return g_bPumpState;
}

void ShowShotReady(void)
{
    afl_change_button_face(BTN_SHOT_READY, g_bPumpState ? "btn_shotready_p.bmp" : "btn_shotready_a.bmp", g_bPumpState ? "btn_shotready_p.bmp" : "btn_shotready_a.bmp", NULL, NULL, 0, 0);
}
