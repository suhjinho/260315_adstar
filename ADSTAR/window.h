/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : d3_textbitmap.h
 * Date : 2020-06-02
 * Author : Bo-Seop Kim
 * Description :
 ****************************************************************************/
 #ifndef __D4V_WINDOW_H__
#define __D4V_WINDOW_H__
  /****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "common.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
typedef struct  // button infomation
{
    int enable;
	int order;
	int mode_activate;
	
} _dual_status;

/****************************************************************************
 * Global Definitions
 ****************************************************************************/
 
void setting_main_frame(void);
void rfi_window_create(int win_id, SURFACE* win_bg);
void rfi_window_show( const int win_id );
void rfi_window_close(void);
EGL_HANDLE get_window_handle(int win_id);
int get_window_id(EGL_HANDLE hwin);
// 20230904_AGAPAO RFI
void Init_MainMenu(void);
void Init_RFIMain(void);
void Init_Hidden(void);
void ShowTreatMode(int nMode);
void ShowSyringe(void);
void ShowTotalShot(void);
void ShowRFLevel(void);
void ShowMode(void);
void ShowOneDose(void);
void ShowTotalShot(void);
void ShowFlowRate(void);
void ShowVacuum(void);
void ShowRFTime(void);
void ShowRFParam(void);
void UpdateScreen(void);
void ShowParam(int nParamId, int x, int y);
void ShowParam_temp(int nParamId, int x, int y);
void ShowCalLevel(int nLevel);
void ShowCalVal(int nValue);
void UpdateCalScreen(void);
void UpdateParam(void);
void Init_ErrorWnd(void);
void Init_RFConfigWnd(void);
void ShowError(int nError);
bool GetPumpState(void);
bool SetPumpState(int nShot);
void ShowShotReady(void);
void set_dual_enable(int set);
void set_dual_order(int set);
#endif
