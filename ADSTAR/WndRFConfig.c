/****************************************************************************
 *
 * Copyright 2025 All Rights Reserved.
 * Filename : WndRFConfig.c
 * Date     : 2025-03-10
 * Author   : Ken (assisted by Claude)
 * Description : RF Configuration Popup Window Implementation
 *
 *  BMP Resources Used:
 *    Background : popup_prame.bmp (800x480) - full screen with circles, +/- buttons, labels
 *    OK button  : popup_ok.bmp (239x76), popup_ok_select.bmp (239x76)
 *    Values     : popup_10ms.bmp ~ popup_150ms.bmp, popup_1.bmp ~ popup_5.bmp
 *    Main screen: main_on.bmp, main_off.bmp, main_pls.bmp, main_1~5.bmp, main_10~150.bmp
 *
 *  Layout (coordinates from popup_prame.bmp pixel analysis):
 *    Panel        : full 800x480, white rounded panel y=73~409
 *    Circle centers: ON-TIME(140,190), OFF-TIME(396,190), PULSE(652,190)
 *    - buttons    : (32,172), (289,172), (546,172)  [cyan pixels in bg]
 *    + buttons    : (246,170), (503,170), (760,170)  [cyan pixels in bg]
 *    OK button    : centered at (400, 358), size 239x76
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "window.h"
#include "button.h"
#include "WndRFConfig.h"
#include "afl_buzzer.h"
#include "command.h"
#include "uart_link.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/*-------------------------------------------------------------------
 * +/- Button Touch Areas (invisible - background already has visuals)
 * Generous size for reliable finger touch
 *-------------------------------------------------------------------*/
#define BTN_TOUCH_W         48
#define BTN_TOUCH_H         80

/* ON-TIME - : cyan center at (32, 172) */
#define RFCFG_ONTIME_DN_X   8
#define RFCFG_ONTIME_DN_Y   132
/* ON-TIME + : cyan center at (246, 170) */
#define RFCFG_ONTIME_UP_X   222
#define RFCFG_ONTIME_UP_Y   130
/* OFF-TIME - : cyan center at (289, 172) */
#define RFCFG_OFFTIME_DN_X  265
#define RFCFG_OFFTIME_DN_Y  132
/* OFF-TIME + : cyan center at (503, 170) */
#define RFCFG_OFFTIME_UP_X  479
#define RFCFG_OFFTIME_UP_Y  130
/* PULSE - : cyan center at (546, 172) */
#define RFCFG_PULSE_DN_X    522
#define RFCFG_PULSE_DN_Y    132
/* PULSE + : cyan center at (760, 170) */
#define RFCFG_PULSE_UP_X    736
#define RFCFG_PULSE_UP_Y    130

/*-------------------------------------------------------------------
 * Value Display Positions (centered inside each circle)
 *-------------------------------------------------------------------*/
#define RFCFG_VAL_W_TIME    90      /* popup_XXms.bmp width */
#define RFCFG_VAL_W_PULSE   60      /* popup_X.bmp width */
#define RFCFG_VAL_H         44      /* popup value BMP height */

#define RFCFG_ONTIME_VAL_X  95      /* circle center 140 - width/2 */
#define RFCFG_ONTIME_VAL_Y  168
#define RFCFG_OFFTIME_VAL_X 351     /* circle center 396 - width/2 */
#define RFCFG_OFFTIME_VAL_Y 168
#define RFCFG_PULSE_VAL_X   622     /* circle center 652 - width/2 */
#define RFCFG_PULSE_VAL_Y   168

/*-------------------------------------------------------------------
 * OK Button: popup_ok.bmp = 239x76, centered horizontally
 *-------------------------------------------------------------------*/
#define RFCFG_OK_X          280
#define RFCFG_OK_Y          320
#define RFCFG_OK_W          239
#define RFCFG_OK_H          76

/*-------------------------------------------------------------------
 * Main Screen: RF TIME area (BTN_RFTIME = 464, 322, 108, 112)
 *-------------------------------------------------------------------*/
#define RF_PARAM_LABEL_W    37
#define RF_PARAM_VALUE_W    33
#define RF_PARAM_LINE_H     21
#define RF_PARAM_GAP        3
#define RF_PARAM_TOTAL_W    (RF_PARAM_LABEL_W + 4 + RF_PARAM_VALUE_W)

/****************************************************************************
 * Global Variables
 ****************************************************************************/
static int g_nRFOnTimeIdx   = RF_ONTIME_DEFAULT;
static int g_nRFOffTimeIdx  = RF_OFFTIME_DEFAULT;
static int g_nRFPulseIdx    = RF_PULSE_DEFAULT;

static int g_nRFOnTimeTemp;
static int g_nRFOffTimeTemp;
static int g_nRFPulseTemp;

extern EGL_HANDLE g_hwnd_RFConfig;

static EGL_HANDLE g_hRFCfgOnTimeVal  = NULL;
static EGL_HANDLE g_hRFCfgOffTimeVal = NULL;
static EGL_HANDLE g_hRFCfgPulseVal   = NULL;

static EGL_HANDLE g_hRFParamLine1    = NULL;
static EGL_HANDLE g_hRFParamLine2    = NULL;
static EGL_HANDLE g_hRFParamLine3    = NULL;

static SURFACE* g_pMainLabelOn       = NULL;
static SURFACE* g_pMainLabelOff      = NULL;
static SURFACE* g_pMainLabelPls      = NULL;

/****************************************************************************
 * Private Helpers
 ****************************************************************************/
static SURFACE* LoadPopupTimeBmp(int nMs)
{
    char f[MAX_FILE_NAME];
    sprintf(f, "popup_%dms.bmp", nMs);
    return loadbmp(f);
}

static SURFACE* LoadPopupPulseBmp(int nPulse)
{
    char f[MAX_FILE_NAME];
    sprintf(f, "popup_%d.bmp", nPulse);
    return loadbmp(f);
}

static SURFACE* LoadMainValueBmp(int nValue)
{
    char f[MAX_FILE_NAME];
    sprintf(f, "main_%d.bmp", nValue);
    return loadbmp(f);
}

static SURFACE* CreateRFParamLineSurface(SURFACE* pLabel, int nValue)
{
    SURFACE* pVal = LoadMainValueBmp(nValue);
    SURFACE* pLine = create_surface(RF_PARAM_TOTAL_W, RF_PARAM_LINE_H, 32);
    SURFACE* pOld = get_draw_target();

    set_draw_target(pLine);
    draw_rectfill(0, 0, RF_PARAM_TOTAL_W, RF_PARAM_LINE_H, MAKE_RGB888(231, 234, 242));
    if(pLabel) draw_surface(pLabel, 0, 0);
    if(pVal)   { draw_surface(pVal, RF_PARAM_LABEL_W + 4, 0); release_surface(pVal); }
    set_draw_target(pOld);

    return pLine;
}

/****************************************************************************
 * Get/Set RF Config
 ****************************************************************************/
int  GetRFConfigIndex(int t) { return t==RF_CFG_ONTIME?g_nRFOnTimeIdx:t==RF_CFG_OFFTIME?g_nRFOffTimeIdx:g_nRFPulseIdx; }
void SetRFConfigIndex(int t, int v)
{
    if(t==RF_CFG_ONTIME  && v>=RF_ONTIME_INDEX_MIN  && v<=RF_ONTIME_INDEX_MAX)  g_nRFOnTimeIdx=v;
    if(t==RF_CFG_OFFTIME && v>=RF_OFFTIME_INDEX_MIN  && v<=RF_OFFTIME_INDEX_MAX) g_nRFOffTimeIdx=v;
    if(t==RF_CFG_PULSE   && v>=RF_PULSE_INDEX_MIN    && v<=RF_PULSE_INDEX_MAX)   g_nRFPulseIdx=v;
}
int GetRFOnTimeMs(void)   { return RF_ONTIME_VALUE(g_nRFOnTimeIdx);  }
int GetRFOffTimeMs(void)  { return RF_OFFTIME_VALUE(g_nRFOffTimeIdx); }
int GetRFPulseCount(void) { return RF_PULSE_VALUE(g_nRFPulseIdx);    }

/****************************************************************************
 * Main Screen: ShowRFParam()
 * Draws ON/OFF/PLS 3 lines inside BTN_RFTIME area
 ****************************************************************************/
void ShowRFParam(void)
{
    EGL_HANDLE hMain = get_window_handle(WIN_IDX_MAIN);
    int nOn  = GetRFOnTimeMs();
    int nOff = GetRFOffTimeMs();
    int nPls = GetRFPulseCount();

    if(!g_pMainLabelOn)  g_pMainLabelOn  = loadbmp("main_on.bmp");
    if(!g_pMainLabelOff) g_pMainLabelOff = loadbmp("main_off.bmp");
    if(!g_pMainLabelPls) g_pMainLabelPls = loadbmp("main_pls.bmp");

    int bx = 464 + (108 - RF_PARAM_TOTAL_W) / 2;
    int by = 335;

    /* Line 1: ON xxx */
    SURFACE* p1 = CreateRFParamLineSurface(g_pMainLabelOn, nOn);
    if(!g_hRFParamLine1) {
        g_hRFParamLine1 = egl_create_picture(p1, bx, by, RF_PARAM_TOTAL_W, RF_PARAM_LINE_H);
        egl_window_add_object(hMain, g_hRFParamLine1);
    } else
        release_surface(egl_picture_set(g_hRFParamLine1, p1));

    /* Line 2: OFF xx */
    SURFACE* p2 = CreateRFParamLineSurface(g_pMainLabelOff, nOff);
    if(!g_hRFParamLine2) {
        g_hRFParamLine2 = egl_create_picture(p2, bx, by + RF_PARAM_LINE_H + RF_PARAM_GAP, RF_PARAM_TOTAL_W, RF_PARAM_LINE_H);
        egl_window_add_object(hMain, g_hRFParamLine2);
    } else
        release_surface(egl_picture_set(g_hRFParamLine2, p2));

    /* Line 3: PLS x */
    SURFACE* p3 = CreateRFParamLineSurface(g_pMainLabelPls, nPls);
    if(!g_hRFParamLine3) {
        g_hRFParamLine3 = egl_create_picture(p3, bx, by + (RF_PARAM_LINE_H + RF_PARAM_GAP)*2, RF_PARAM_TOTAL_W, RF_PARAM_LINE_H);
        egl_window_add_object(hMain, g_hRFParamLine3);
    } else
        release_surface(egl_picture_set(g_hRFParamLine3, p3));

    /* Button state */
    if(GetTreatMode() == MODE_INJECT_ONLY) {
        afl_change_button_face(BTN_RFTIME, "btn_normal.bmp", "btn_normal.bmp", NULL, NULL, 0, 0);
        btn_object_enable(BTN_RFTIME, false);
    } else {
        afl_change_button_face(BTN_RFTIME, "btn_normal.bmp", "btn_press.bmp", NULL, NULL, 0, 0);
        btn_object_enable(BTN_RFTIME, true);
    }
}

/****************************************************************************
 * Init_RFConfigWnd() - Create popup window
 *
 * Background: popup_prame.bmp (800x480) already contains:
 *   circles, +/- button visuals, ON-TIME/OFF-TIME/PULSE labels
 * We overlay: invisible touch targets, value pictures, OK button
 ****************************************************************************/
void Init_RFConfigWnd(void)
{
    EGL_RECT r;
    EGL_HANDLE hWin;

    SURFACE* pBg = loadbmp("popup_prame.bmp");
    rfi_window_create(WIN_IDX_RF_CONFIG, pBg);
    hWin = get_window_handle(WIN_IDX_RF_CONFIG);

    /* ---- Invisible touch areas for +/- buttons ---- */
    SetRect(&r, RFCFG_ONTIME_DN_X, RFCFG_ONTIME_DN_Y, BTN_TOUCH_W, BTN_TOUCH_H);
    afl_button_create(BTN_RFCFG_ONTIME_DN, hWin, r, NULL, NULL, BS_NORMAL);

    SetRect(&r, RFCFG_ONTIME_UP_X, RFCFG_ONTIME_UP_Y, BTN_TOUCH_W, BTN_TOUCH_H);
    afl_button_create(BTN_RFCFG_ONTIME_UP, hWin, r, NULL, NULL, BS_NORMAL);

    SetRect(&r, RFCFG_OFFTIME_DN_X, RFCFG_OFFTIME_DN_Y, BTN_TOUCH_W, BTN_TOUCH_H);
    afl_button_create(BTN_RFCFG_OFFTIME_DN, hWin, r, NULL, NULL, BS_NORMAL);

    SetRect(&r, RFCFG_OFFTIME_UP_X, RFCFG_OFFTIME_UP_Y, BTN_TOUCH_W, BTN_TOUCH_H);
    afl_button_create(BTN_RFCFG_OFFTIME_UP, hWin, r, NULL, NULL, BS_NORMAL);

    SetRect(&r, RFCFG_PULSE_DN_X, RFCFG_PULSE_DN_Y, BTN_TOUCH_W, BTN_TOUCH_H);
    afl_button_create(BTN_RFCFG_PULSE_DN, hWin, r, NULL, NULL, BS_NORMAL);

    SetRect(&r, RFCFG_PULSE_UP_X, RFCFG_PULSE_UP_Y, BTN_TOUCH_W, BTN_TOUCH_H);
    afl_button_create(BTN_RFCFG_PULSE_UP, hWin, r, NULL, NULL, BS_NORMAL);

    /* ---- Value displays inside circles ---- */
    SURFACE* pOn = LoadPopupTimeBmp(RF_ONTIME_VALUE(RF_ONTIME_DEFAULT));
    if(pOn) {
        g_hRFCfgOnTimeVal = egl_create_picture(pOn, RFCFG_ONTIME_VAL_X, RFCFG_ONTIME_VAL_Y, RFCFG_VAL_W_TIME, RFCFG_VAL_H);
        egl_window_add_object(hWin, g_hRFCfgOnTimeVal);
    }

    SURFACE* pOff = LoadPopupTimeBmp(RF_OFFTIME_VALUE(RF_OFFTIME_DEFAULT));
    if(pOff) {
        g_hRFCfgOffTimeVal = egl_create_picture(pOff, RFCFG_OFFTIME_VAL_X, RFCFG_OFFTIME_VAL_Y, RFCFG_VAL_W_TIME, RFCFG_VAL_H);
        egl_window_add_object(hWin, g_hRFCfgOffTimeVal);
    }

    SURFACE* pPls = LoadPopupPulseBmp(RF_PULSE_VALUE(RF_PULSE_DEFAULT));
    if(pPls) {
        g_hRFCfgPulseVal = egl_create_picture(pPls, RFCFG_PULSE_VAL_X, RFCFG_PULSE_VAL_Y, RFCFG_VAL_W_PULSE, RFCFG_VAL_H);
        egl_window_add_object(hWin, g_hRFCfgPulseVal);
    }

    /* ---- OK Button ---- */
    SetRect(&r, RFCFG_OK_X, RFCFG_OK_Y, RFCFG_OK_W, RFCFG_OK_H);
    afl_button_create(BTN_RFCFG_OK, hWin, r, NULL, NULL, BS_NORMAL);
    afl_change_button_face(BTN_RFCFG_OK, "popup_ok.bmp", "popup_ok_select.bmp", NULL, NULL, 0, 0);
}

/****************************************************************************
 * Show / Close Popup
 ****************************************************************************/
void ShowRFConfigPopup(void)
{
    g_nRFOnTimeTemp  = g_nRFOnTimeIdx;
    g_nRFOffTimeTemp = g_nRFOffTimeIdx;
    g_nRFPulseTemp   = g_nRFPulseIdx;
    UpdateRFConfigDisplayAll();
    rfi_window_show(WIN_IDX_RF_CONFIG);
}

void CloseRFConfigPopup(void)
{
    rfi_window_close();
}

/****************************************************************************
 * Update Popup Value Displays
 ****************************************************************************/
void UpdateRFConfigDisplay(int nParam)
{
    SURFACE* pNew = NULL;
    switch(nParam)
    {
        case RF_CFG_ONTIME:
            pNew = LoadPopupTimeBmp(RF_ONTIME_VALUE(g_nRFOnTimeTemp));
            if(pNew && g_hRFCfgOnTimeVal) release_surface(egl_picture_set(g_hRFCfgOnTimeVal, pNew));
            break;
        case RF_CFG_OFFTIME:
            pNew = LoadPopupTimeBmp(RF_OFFTIME_VALUE(g_nRFOffTimeTemp));
            if(pNew && g_hRFCfgOffTimeVal) release_surface(egl_picture_set(g_hRFCfgOffTimeVal, pNew));
            break;
        case RF_CFG_PULSE:
            pNew = LoadPopupPulseBmp(RF_PULSE_VALUE(g_nRFPulseTemp));
            if(pNew && g_hRFCfgPulseVal) release_surface(egl_picture_set(g_hRFCfgPulseVal, pNew));
            break;
    }
}

void UpdateRFConfigDisplayAll(void)
{
    UpdateRFConfigDisplay(RF_CFG_ONTIME);
    UpdateRFConfigDisplay(RF_CFG_OFFTIME);
    UpdateRFConfigDisplay(RF_CFG_PULSE);
}

/****************************************************************************
 * Button Handler - call from normal_callback() in button.c
 ****************************************************************************/
void RFConfig_ButtonHandler(int button_id, int event)
{
    if(event == BTN_PRESSED)
    {
        afl_beep_d4();
        return;
    }

    if(event != BTN_CLICKED)
        return;

    switch(button_id)
    {
        case BTN_RFCFG_ONTIME_DN:
            g_nRFOnTimeTemp = (g_nRFOnTimeTemp > RF_ONTIME_INDEX_MIN) ? g_nRFOnTimeTemp - 1 : RF_ONTIME_INDEX_MAX;
            UpdateRFConfigDisplay(RF_CFG_ONTIME);
            break;

        case BTN_RFCFG_ONTIME_UP:
            g_nRFOnTimeTemp = (g_nRFOnTimeTemp < RF_ONTIME_INDEX_MAX) ? g_nRFOnTimeTemp + 1 : RF_ONTIME_INDEX_MIN;
            UpdateRFConfigDisplay(RF_CFG_ONTIME);
            break;

        case BTN_RFCFG_OFFTIME_DN:
            g_nRFOffTimeTemp = (g_nRFOffTimeTemp > RF_OFFTIME_INDEX_MIN) ? g_nRFOffTimeTemp - 1 : RF_OFFTIME_INDEX_MAX;
            UpdateRFConfigDisplay(RF_CFG_OFFTIME);
            break;

        case BTN_RFCFG_OFFTIME_UP:
            g_nRFOffTimeTemp = (g_nRFOffTimeTemp < RF_OFFTIME_INDEX_MAX) ? g_nRFOffTimeTemp + 1 : RF_OFFTIME_INDEX_MIN;
            UpdateRFConfigDisplay(RF_CFG_OFFTIME);
            break;

        case BTN_RFCFG_PULSE_DN:
            g_nRFPulseTemp = (g_nRFPulseTemp > RF_PULSE_INDEX_MIN) ? g_nRFPulseTemp - 1 : RF_PULSE_INDEX_MAX;
            UpdateRFConfigDisplay(RF_CFG_PULSE);
            break;

        case BTN_RFCFG_PULSE_UP:
            g_nRFPulseTemp = (g_nRFPulseTemp < RF_PULSE_INDEX_MAX) ? g_nRFPulseTemp + 1 : RF_PULSE_INDEX_MIN;
            UpdateRFConfigDisplay(RF_CFG_PULSE);
            break;

        case BTN_RFCFG_OK:
            g_nRFOnTimeIdx  = g_nRFOnTimeTemp;
            g_nRFOffTimeIdx = g_nRFOffTimeTemp;
            g_nRFPulseIdx   = g_nRFPulseTemp;
            SendRFConfigCmd();
            ShowRFParam();
            afl_beep_save();
            CloseRFConfigPopup();
            break;
    }
}

/****************************************************************************
 * Send RF Config to dsPIC
 * Format: Ro%03d Re%03d Rc%03d
 ****************************************************************************/
void SendRFConfigCmd(void)
{
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'R'; bCmd[len++] = 'o';
    sprintf(&bCmd[len], "%03d", GetRFOnTimeMs());  len += 3;

    bCmd[len++] = 'R'; bCmd[len++] = 'e';
    sprintf(&bCmd[len], "%03d", GetRFOffTimeMs()); len += 3;

    bCmd[len++] = 'R'; bCmd[len++] = 'c';
    sprintf(&bCmd[len], "%03d", GetRFPulseCount()); len += 3;

    sendUartCmd(bCmd, len);
    debugprintf("RF Config: ON=%dms OFF=%dms PLS=%d\r\n", GetRFOnTimeMs(), GetRFOffTimeMs(), GetRFPulseCount());
}
