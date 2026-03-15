/****************************************************************************
 *
 * Copyright 2025 All Rights Reserved.
 * Filename : WndRFConfig.h
 * Date     : 2025-03-10
 * Author   : Ken (assisted by Claude)
 * Description : RF Configuration Popup Window
 *               - ON-TIME  : 10ms ~ 150ms (step 10ms)
 *               - OFF-TIME : 10ms ~ 50ms  (step 10ms)
 *               - PULSE    : 1 ~ 5
 *
 ****************************************************************************/

#ifndef _WND_RF_CONFIG_H_
#define _WND_RF_CONFIG_H_

/* included via common.h */

/*==========================================================================
 * RF Config Parameter Definitions
 *==========================================================================*/
#define RF_CFG_ONTIME       0
#define RF_CFG_OFFTIME      1
#define RF_CFG_PULSE        2
#define RF_CFG_PARAM_MAX    3

/* ON-TIME : index 0~14 => value (index+1)*10 = 10ms ~ 150ms */
#define RF_ONTIME_INDEX_MIN     0
#define RF_ONTIME_INDEX_MAX     14
#define RF_ONTIME_VALUE(idx)    (((idx) + 1) * 10)
#define RF_ONTIME_INDEX(val)    (((val) / 10) - 1)

/* OFF-TIME : index 0~4  => value (index+1)*10 = 10ms ~ 50ms  */
#define RF_OFFTIME_INDEX_MIN    0
#define RF_OFFTIME_INDEX_MAX    4
#define RF_OFFTIME_VALUE(idx)   (((idx) + 1) * 10)
#define RF_OFFTIME_INDEX(val)   (((val) / 10) - 1)

/* PULSE : index 0~4 => value index+1 = 1 ~ 5 */
#define RF_PULSE_INDEX_MIN      0
#define RF_PULSE_INDEX_MAX      4
#define RF_PULSE_VALUE(idx)     ((idx) + 1)
#define RF_PULSE_INDEX(val)     ((val) - 1)

/* Default values (indices) */
#define RF_ONTIME_DEFAULT       14      /* 150ms */
#define RF_OFFTIME_DEFAULT      4       /* 50ms  */
#define RF_PULSE_DEFAULT        4       /* 5     */

/*==========================================================================
 * New Parameter Enum Values
 * (Add these to your existing parameter enum in common.h or profile.h)
 *==========================================================================*/
/* 
 * Example - add after existing RFTIME enum:
 *   RFONTIME,    // RF ON-TIME index
 *   RFOFFTIME,   // RF OFF-TIME index 
 *   RFPULSE,     // RF Pulse Count index
 */

/*==========================================================================
 * New Button IDs
 * (Add these to your existing button enum in button.h)
 *==========================================================================*/
/*
 * BTN_RF_CONFIG,           // RF Config button on top bar (optional)
 * BTN_RFCFG_ONTIME_DN,    // ON-TIME minus
 * BTN_RFCFG_ONTIME_UP,    // ON-TIME plus
 * BTN_RFCFG_OFFTIME_DN,   // OFF-TIME minus
 * BTN_RFCFG_OFFTIME_UP,   // OFF-TIME plus
 * BTN_RFCFG_PULSE_DN,     // PULSE minus
 * BTN_RFCFG_PULSE_UP,     // PULSE plus
 * BTN_RFCFG_OK,           // OK confirm button
 */

/*==========================================================================
 * New Window ID
 * (Add to your existing window enum in window.h)
 *==========================================================================*/
/*
 * WIN_IDX_RF_CONFIG
 */

/*==========================================================================
 * Function Prototypes
 *==========================================================================*/

/* Initialization - call from Init_RFIMain() or Init_Hidden() */
void Init_RFConfigWnd(void);

/* Show/Close the RF Config popup */
void ShowRFConfigPopup(void);
void CloseRFConfigPopup(void);

/* Update display values inside the popup */
void UpdateRFConfigDisplay(int nParamType);
void UpdateRFConfigDisplayAll(void);

/* Main screen RF TIME area: show ON/OFF/PLS values instead of single RF TIME */
void ShowRFParam(void);

/* RF Config button callback handler - call from normal_callback() */
void RFConfig_ButtonHandler(int button_id, int event);

/* Get/Set RF Config values (index-based) */
int  GetRFConfigIndex(int nParamType);
void SetRFConfigIndex(int nParamType, int nIndex);

/* Get actual values in ms or count */
int  GetRFOnTimeMs(void);
int  GetRFOffTimeMs(void);
int  GetRFPulseCount(void);

/* Send RF Config commands to dsPIC */
void SendRFConfigCmd(void);

#endif /* _WND_RF_CONFIG_H_ */
