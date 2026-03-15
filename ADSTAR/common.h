/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_button.c
 * Date : 2020-01-22
 * Author :Beom-Seok Kim
 * Description : Main code
 *
 *
 ****************************************************************************/
#ifndef __COMMON_H__
#define __COMMON_H__

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "adStar.h"
#include "afl_timer.h"
#include "derma_injector.h"
#include "window.h"
#include "afl_event.h"
#include "button.h"
#include "textbitmap.h"
#include "profile.h"
#include "picture.h"
//#include "infopane.h"
#include "intro.h"
#include "afl_buzzer.h"
#include "command.h"
#include "uart_link.h"
#include "afl_surface.h"
#include "frame.h"
#include "afl_cli.h"
#include "cli_cmd.h"
#include "version.h"
#include "WndRFConfig.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
//#define EMC_TEST_MODE														/* EMC Test�� ���� ���� �ݺ� ���.	*/
#define MAX_PARAM_TYPE	16
#define MAX_PARAM		20


#define MAX_LEVEL	10
#define MAX_ERROR	13
#define MIN_VACCAL	0
#define MAX_VACCAL	400
#define MIN_RFCAL	(-99)
#define MAX_RFCAL	99

#define D4_DEBUG_LEVEL	g_d4_debug_level

#define MODE_VAC_CAL		0
#define MODE_RF_CAL		1

#define PUMP_OFF		0
#define PUMP_ON			1
#define PUMP_TOGGLE	2

 typedef enum         
{
	H_IDX_INJECT_TRIGGER_CNT = 0,								//0
	H_IDX_BACKLASH_DISTANCE,									//1
	H_IDX_AUTODOSE_INTERVAL,									//2
	H_IDX_INJECT_RESTART_TIME,									//3			
	H_IDX_RF_TRIGGER_CNT,                                        //4
	H_IDX_RF_REST_TIME,                                             //5
	H_IDX_RF_RESTART_TIME,                                         //6
	H_IDX_VACUUM_ADC,                                               //7
	H_IDX_VACUUM_TIME,                                              //8
	H_IDX_DUAL_ENABLE,                                               //9
	H_IDX_DUAL_ORDER,                                                 //10
	H_IDX_DUAL_INTERVAL1,                                            //11
	H_IDX_DUAL_INTERVAL2,                                            //12
	H_IDX_DUAL_INTERVAL3,                                            //13
	H_IDX_DUAL_RESTART1,                                             //14
	H_IDX_DUAL_RESTART2,                                             //15
	H_IDX_DUAL_RESTART3,                                            //16
	H_IDX_HP_OVERCURRENT_ADC,                                		//17
	H_IDX_HP_OVERCURRENT_TIME,                               	   //18
	H_IDX_TEMP_OVERHEAT,                                           //19

	H_IDX_MAX
} eHidden_Index; 

 
  typedef enum		   
 {
	 H_TYPE_INJECT_TRIGGER_CNT = 0,								 //0
	 H_TYPE_BACKLASH_DISTANCE,									 //1
	 H_TYPE_AUTODOSE_INTERVAL,									 //2
	 H_TYPE_INJECT_RESTART_TIME, 								 //3		 
	 H_TYPE_RF_TRIGGER_CNT,										 //4
	 H_TYPE_RF_REST_TIME,										 //5
	 H_TYPE_RF_RESTART_TIME, 									//6
	 H_TYPE_VACUUM_ADC,											 //7
	 H_TYPE_VACUUM_TIME, 										 //8											 //10
	 H_TYPE_DUAL_INTERVAL,										 //9										  
	 H_TYPE_DUAL_RESTART,										 //10						
	 H_TYPE_HP_OVERCURRENT_ADC,									 //11
	 H_TYPE_HP_OVERCURRENT_TIME, 								//12
	 H_TYPE_TEMP_OVERHEAT,										//13
 
	 H_TYPE_MAX
 } eHidden_Type; 

 typedef union 
{
    uint32_t dword;
    struct 
    {   
      
        uint32_t Main_CommErr           	:1;     //Main Commnunication Error, Use Only UI 
        uint32_t HP_DisCN               		:1;     //HP Disconnected
        uint32_t HP_COMErr          		:1;     //HP Commnunication Error
        uint32_t RF_COMErr          		:1;     //RF Communication Error
        uint32_t Under_voltage      		:1;     //48V failure (ErrorStatus.bit.Under_voltage=1)
        uint32_t TEMP                   		:1;     //temperature error
		uint32_t TIP_DisCN            		:1;     //Tip is Disconnected
        uint32_t TIP_invalid           		:1;     //Tip is Invalid
        uint32_t Overcurrent         		:1;     //motor Overcurrent
        uint32_t Encoder               		:1;     //motor encoder error
        uint32_t G_PAD_DisCN      		:1;     //G-PAD is not plugged
        uint32_t G_PAD_Attach      		:1;     //G-PAD misplaced
        uint32_t impedance_Err    		:1;     //RF impedence is out of controlable range(ErrorStatus.bit.?)   
		uint32_t HP_invalid            		:1;     //HP Invalid
		uint32_t TIP_ID							:1;	//TIP ID Not Match
        uint32_t reserved               		:17;    //should be 0
		
    }bit;
} sErrorStatus;

typedef enum         
{
	ERRIDX_MAIN_COMM = 0,
	ERRIDX_HP_DISCN,
	ERRIDX_HP_COMM,
	ERRIDX_RF_COMM,
	ERRIDX_UNDER_VOL,
	ERRIDX_TEMP,
	ERRIDX_TIP_DISCN,
	ERRIDX_TIP_INVALID,
	ERRIDX_OVER_CURRENT,
	ERRIDX_ENCODER,
	ERRIDX_PAD_DISCN,
	ERRIDX_PAD_ATTACH,
	ERRIDX_IMPEDANCE,
	ERRIDX_HP_INVALID,
	ERRIDX_TIP_ID,
	
	
	ERRIDX_MAX = 32,
	ERRIDEX_ERROR_CLEAR =99
} eError_Index; 

typedef enum         
{
	IMGIDX_UNDER_VOL = 0,       					// 48V failure (ErrorStatus.bit.Under_voltage=1)
	IMGIDX_HP_ABSENT = 1,      					// HP disconnected
	IMGIDX_TIP_ABSENT,      				// valid Tip is not inserted
	IMGIDX_CURRENT,          					// motor over current(ErrorStatus.bit.Overcurrent=1)
	IMGIDX_ENCODER,          				// motor encoder error(ErrorStatus.bit.Encoder=1)
	IMGIDX_TEMP,  							// System temperature is too high(ErrorStatus.bit.TEMP=1)
	IMGIDX_TIP_ID,                				// wrong tip id (when trying a RF operation with injection only tip or vice versa
	IMGIDX_RF_COMM,          				// RF alive signal not received in time  (ErrorStatus.bit.RF_DisCN=1)
	IMGIDX_HP_COMM,         				// HP alive signal not received in time
	IMGIDX_MAIN_COMM,
	IMGIDX_PAD_DISCONNECT ,        // G-PAD is not plugged
	IMGIDX_PAD_ATTACH,           		// G-PAD misplaced
	IMGIDX_IMPEDANCE,
	
	IMGIDX_TIP_INVALID,                      					// unauthorized TIP inserted
	IMGIDX_HP_INVALID,
	
	IMGERR_MAX
} eErrorIMG_Index; 

/*
 * @brief	Definition of Windows index
 */
#define WIN_IDX_MAIN					(0)		/* RFI Treatment Window	*/
#define WIN_IDX_TEST					(1)		/* Test Window			*/
#define WIN_IDX_INTRO					(2)		/* Intro Window(Huons Logo Ani.) 	*/
#define WIN_IDX_MAIN_MENU				(3)		/* Main Menu Window 			*/
#define WIN_IDX_PASSWD				(4)		/* Password Window 			*/
#define WIN_IDX_CALIBRATION			(5)		/* Vacuum/RF Calibration Window */
#define WIN_IDX_PARAMETER				(6)		/* Parameter Setting Window */
#define WIN_IDX_ERROR					(7)		/* Error Window */
#define WIN_IDX_RF_CONFIG				(8)		/* RF Config Popup Window */



/*******************************/
// User Event		//BSKim update 231229
typedef enum         
{
	EV_INTRO_FINISH = 0,       					// 48V failure (ErrorStatus.bit.Under_voltage=1)
	EV_BOOTED,
	EV_LOGIN_SUCCESS,
	EV_MENU_SELECTED,
	EV_MENU_RETURN,
	EV_SYSTEM_ERROR,
	EV_SYSTEM_ALRAM,
	EV_CONFIG_SHOW,
	EV_OPERATION_RETURN,
	EV_MAIN_REBOOT,
	EV_SHOW_VERSION,
	
	
	
	EV_ERROR,
	
	
	
	EV_MAX
} eEventt_Index;
	


/*******************************/
#define EV_TEST_MODE				0x220
/*******************************/
#define EV_MAIN_UI					(0x300)	//g_state = MAIN_PROCESS
#define EV_SHOW_MAIN				(0x301)
#define EV_SLIDER_CHANGE			(0x302)
#define EV_SHOTCOUNT_RESET 			(0x303)
#define EV_SHOW_MAIN_MANU			(0x304)		// ++smlee 2021.5.20  Add for Derma Treatment
#define EV_SHOW_ERROR				(0x305)		// bskim update
//#define EV_MAIN_REBOOT				(0x306)		// bskim , main board reboot!
	

#define EV_ANIMATION					(0x334)
#define EV_PEDAL_STATUS				(0x335)
#define EV_PUMP_STATUS				(0x336)
#define EV_READY_STATUS				(0x337)
/*******************************/
#define EV_SUCTION_MODE		0x310
#define EV_SWITCH_RELEASE		0x311
#define EV_SWITCH_PRESS		0x312
#define EV_FLANGE_BACK			0x313
#define EV_SHOT_COUNT			0x314
#define EV_SHOT_COUNT_FULL	0x315
#define EV_SYRINGE_END			0x316
#define EV_SYRINGE_START		0x317
#define EV_SYRINGE_INIT			0x318
/*******************************/
#define EV_STATE_CHANGE		0x400
/*******************************/

//PARAMETER
#define SOUND				0
#define VACUUM 				1
#define INJECTOR 			2
#define FLOWRATE 			3
#define SYRINGE 				4
#define ONEDOSE				5
#define TOTALSHOT 			6
#define BLOW_FUNC			7
#define RFLEVEL				8
#define RFTIME				9
#define ALL 					10
#define NONE					11
/*******************************/
//Debug Level
#define EVENT_LOG							1;
#define PROTOCOL_LOG					2;
#define FUNCTION_LOG					3;
#define WARNING_LOG					4;
#define TOUCH_POINT_LOG			5;

// Error
#define ERROR_UNDER_VOLTAGE			0
#define ERROR_HP_DISCONNET			1
#define ERROR_TIP_DISCONNET			2
#define ERROR_OVERCURRENT				3
#define ERROR_ENCODER					4
#define ERROR_TEMP_HIGH				5
#define ERROR_TIP_ID					6
#define ERROR_RF_COMM					7

#define HW_TIMER0 0
#define HW_TIMER1	1
#define HW_TIMER2	2
#define HW_TIMER3	3
	
typedef enum         
{
  STATE_BOOT = 0,          
  STATE_INTRO,
  STATE_LOGIN,
  STATE_MENU,
  STATE_OPERATION,
  STATE_CONFIG,
  STATE_PARAM,
  STATE_VACUUM_CAL,
  STATE_RF_CAL,
  STATE_ERROR,
  
  
  
  STATE_MAX
    
} eState_Indexr;

//����
#define EV_W3								0xD

#ifdef D4_DEBUG_LEVEL
#define debug_console(level, fmt, args...) \
do \
{\
	if(level <=g_d4_debug_level && g_d4_debug_level <6)\
	{\
		debugprintf(fmt, ##args);\
	}\
	else if(g_d4_debug_level>5 && level == g_d4_debug_level-5)\
	{ \
		debugprintf(fmt, ##args);\
	}\
} while (0)
#else
#define debug_console(level, fmt, args...){}
#endif

/****************************************************************************
 * Global Variables
 ****************************************************************************/
extern int g_nCalMode;
extern int g_d4_debug_level;
extern int g_nParam[MAX_PARAM];
extern int g_nParamMinMax[2][MAX_PARAM];

typedef struct
{
  char szVer[8];
  char szBuild[8];
  uint16_t fw_version;
  uint16_t fw_buildnum;
}  sFWVerInfo;

enum    // BoardType
{
  BDTYPE_UI=0,
  BDTYPE_MAIN,
  BDTYPE_RF,
  BDTYPE_HP,
  BDTYPE_MAX
};

extern sFWVerInfo g_version_info[BDTYPE_MAX];
/****************************************************************************
 * Function Prototypes
 ****************************************************************************/
void pump_status_set(int flag);
int pump_status_get(void);
void set_sys_param(int iIndex, int iValue);
int get_sys_param(int iIndex);
int get_sys_param_temp(int iIndex);
void reset_sys_param(void);
int get_calibration_tbl(int nMode, int nLv);
void set_calibration_tbl(int nMode, int nLv, int iValue);
void reset_calibration_tbl(int nMode);
#endif

