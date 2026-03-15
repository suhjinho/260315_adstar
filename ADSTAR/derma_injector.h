/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : derma_injector.h
 * Date : 2020-06-02
 * Author : Bo-Seop Kim
 * Description :
 ****************************************************************************/
#ifndef __D4V_CONFIG_H__
#define __D4V_CONFIG_H__
/****************************************************************************
* Included Files
****************************************************************************/
#include "common.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define SCREEN_W					800
#define SCREEN_H					480


//Injector Mode
#define MODE_AUTO_CONT			0	// auto continuous mode
#define MODE_AUTO_ONESHOT			1	// auto oneshot mode
#define MODE_MANUAL_ONESHOT		2	// manual oneshot mode
#define MODE_MANUAL_CONT			3	// manual continuous mode

//Injector Mode for Derma Treatment
#define INJECT_MODE_AUTO_SEN 			(4)
#define INJECT_MODE_AUTO_DOSE 		(5)
#define INJECT_MODE_MAN_DOSE 			(6)
#define INJECT_MODE_CONTI 				(7)


//SYRINGE STATUS
#define SYRINGE_INIT_POSITION		0			//ST -> ADSTAR  	M0
#define SYRINGE_FORWARD			1			//ST -> ADSTAR  	M1
#define SYRINGE_BACK_START			2			//ST -> ADSTAR  	M2
#define SYRINGE_BACK_END			3			//ST -> ADSTAR  	M3
#define SYRINGE_INIT_START			4			//ST -> ADSTAR  	M4
#define SYRINGE_USED				5			//ST -> ADSTAR  	M5 ,  NFC count decrease
#define SYRINGE_ERROR				6			//Syringe Error : Under suction, Over suction, Overcurrent 

 
//Main Button
#define BTN_MENU_INJECTION_ONLY	0
#define BTN_MENU_INJECTION_RF		1
#define BTN_MENU_RFONLY			2

#define BTN_MODE					3
#define BTN_ONEDOSE				4
#define BTN_FLOWRATE				5
#define BTN_VACUUM					6
#define BTN_RFTIME					7
#define BTN_SHOT_READY				8
#define BTN_SYRINGE_DN				9
#define BTN_SYRINGE_UP				10
#define BTN_TOTALSHOT_DN			11
#define BTN_TOTALSHOT_UP			12
#define BTN_RFLEVEL_DN				13
#define BTN_RFLEVEL_UP				14
#define BTN_BACK_MAIN				15
#define BTN_SYRINGE_REVERSE		16
#define BTN_SYRINGE_FORWARD		17

#define BTN_MEMORY1				18
#define BTN_MEMORY2				19
#define BTN_MEMORY3				20
#define BTN_MEMORY4				21
#define BTN_MEMORY5				22

#define BTN_TEST_WIN				23
#define BTN_BACK_TEST				27

#define BTN_BACK_CAL				30
#define BTN_VACCAL_CAL				31
#define BTN_RFCAL_CAL				32
#define BTN_PARAM_CAL				33

#define BTN_CALLEV_DN				34
#define BTN_CALLEV_UP				35
#define BTN_CALVAL_DN				36
#define BTN_CALVAL_UP				37
#define BTN_CAL_RESET				38
#define BTN_CAL_SAVE				39
#define BTN_CAL_SHOT				40

#define BTN_BACK_PARAM				41
#define BTN_VACCAL_PARAM			42
#define BTN_RFCAL_PARAM			43
#define BTN_PARAM_PARAM			44

#define BTN_PARAM_FIRST			45

#define BTN_SOUND					83

#define BTN_PARAM_RESET			80
#define BTN_PARAM_SAVE				81

#define BTN_ERROR_CLOSE			82

#define BTN_DUAL_ENABLE			83
#define BTN_DUAL_DISABLE			84

#define BTN_DUAL_ORDER_RF			85
#define BTN_DUAL_ORDER_INJECT		86
#define BTN_DUAL_ORDER_SAME			87

/* RF Config Popup Buttons (신규) */
#define BTN_RFCFG_ONTIME_DN			90
#define BTN_RFCFG_ONTIME_UP			91
#define BTN_RFCFG_OFFTIME_DN			92
#define BTN_RFCFG_OFFTIME_UP			93
#define BTN_RFCFG_PULSE_DN			94
#define BTN_RFCFG_PULSE_UP			95
#define BTN_RFCFG_OK					96



#define BTN_AUTO_CONT				5
#define BTN_FINISH					7
#define BTN_AUTO_DOSE				8
#define BTN_MANUAL_DOSE			10
#define BTN_MANUAL_CONT			11

#define BTN_DOSE_UP				13
#define BTN_TOTAL_UP				14
#define BTN_DOSE_DN				16
#define BTN_TOTAL_DN				17
#define BTN_CONFIG					19
#define BTN_START					22
#define BTN_STOP					23
#define BTN_SUB_CONFIG			24

#define BTN_VACUUM_IDX_1		25
#define BTN_VACUUM_IDX_2		26
#define BTN_VACUUM_IDX_3		27
#define BTN_VACUUM_IDX_4		28
#define BTN_VACUUM_IDX_5		29
#define BTN_VACUUM_IDX_6		30
#define BTN_VACUUM_IDX_7		31

#define BTN_BLOWING_IDX_1		32
#define BTN_BLOWING_IDX_2		33
#define BTN_BLOWING_IDX_3		34
#define BTN_BLOWING_IDX_4		35
#define BTN_BLOWING_IDX_5		36
#define BTN_BLOWING_IDX_6		37
#define BTN_BLOWING_IDX_7		38

//SUB Button
//#define BTN_SOUND				39
#define BTN_T_SHOT				40
#define BTN_T_VACUUM			41
#define BTN_T_BLOWING			42

#define BTN_IDX_BLOWING_ON_OFF			(43)			// ++smlee 20210622
#define BTN_RTN_MAIN_MANU				(44)			// ++smlee 20210602	Add to returning Main Manu

//Main manu Button 	++smlee 20210520
#define BTN_IDX_M_MANU_DERMA			(45)
#define BTN_IDX_M_MANU_GYN				(46)

// Derma Treatment Window  Button 	++smlee 20210606
#define BTN_IDX_DERMA_MEM1				(47)
#define BTN_IDX_DERMA_MEM2				(48)
#define BTN_IDX_DERMA_MEM3				(49)
#define BTN_IDX_DERMA_MEM4				(50)
#define BTN_IDX_DERMA_MEM5				(51)

#define BTN_IDX_DERMA_A_SENSING			(52)
#define BTN_IDX_DERMA_A_DOSE			(53)
#define BTN_IDX_DERMA_M_DOSE			(54)
#define BTN_IDX_DERMA_CONTI				(55)

#define BTN_IDX_DERMA_FAST				(56)
#define BTN_IDX_DERMA_NORMAL			(57)
#define BTN_IDX_DERMA_SLOW				(58)

#define BTN_IDX_DERMA_DOSE_UP			(59)
#define BTN_IDX_DERMA_DOSE_DN			(60)
#define BTN_IDX_DERMA_SHOT_UP			(61)
#define BTN_IDX_DERMA_SHOT_DN			(62)
#define BTN_IDX_DERMA_SYRI_UP			(63)
#define BTN_IDX_DERMA_SYRI_DN			(64)

#define BTN_IDX_DERMA_CONFIG			(65)
#define BTN_IDX_DERMA_FORWARD			(66)
#define BTN_IDX_DERMA_REVERSE			(67)
#define BTN_IDX_DERMA_START				(68)
#define BTN_IDX_DERMA_STOP				(69)
#define BTN_IDX_DERMA_RETURN_MANU		(70)

// Derma Conf. Window Button
#define BTN_IDX_DERMA_CONF_SOUND		(71)
#define BTN_IDX_DERMA_CONF_BACK			(72)
#define BTN_IDX_DERMA_CONF_TEST			(73)
#define BTN_IDX_DERMA_CONF_T_VACUUM		(74)

#define BTN_IDX_DERMA_VACUUM_IDX_1		(75)
#define BTN_IDX_DERMA_VACUUM_IDX_2		(76)
#define BTN_IDX_DERMA_VACUUM_IDX_3		(77)
#define BTN_IDX_DERMA_VACUUM_IDX_4		(78)
#define BTN_IDX_DERMA_VACUUM_IDX_5		(79)
#define BTN_IDX_DERMA_VACUUM_IDX_6		(80)
#define BTN_IDX_DERMA_VACUUM_IDX_7		(81)

#define BTN_IDX_DERMA_BLOWING_IDX_1		(82)
#define BTN_IDX_DERMA_BLOWING_IDX_2		(83)
#define BTN_IDX_DERMA_BLOWING_IDX_3		(84)
#define BTN_IDX_DERMA_BLOWING_IDX_4		(85)
#define BTN_IDX_DERMA_BLOWING_IDX_5		(86)
#define BTN_IDX_DERMA_BLOWING_IDX_6		(87)
#define BTN_IDX_DERMA_BLOWING_IDX_7		(88)

#define BTN_IDX_M_MANU_ADMIN 			(89)

// for Main Manu
#define BTN_M_MANU_DERMA_NORMAL_IMG		("menu/derma_btn_disable.suf")
#define BTN_M_MANU_DERMA_PRESS_IMG		("menu/derma_btn_select.suf")
#define BTN_M_MANU_DERMA_POS_X			(71)
#define BTN_M_MANU_DERMA_POS_Y			(118)
#define BTN_M_MANU_DERMA_W				(316)
#define BTN_M_MANU_DERMA_H				(263)

#define BTN_M_MANU_GYN_NORMAL_IMG		("menu/gyn_btn_disable.suf")
#define BTN_M_MANU_GYN_PRESS_IMG		("menu/gyn_btn_select.suf")
#define BTN_M_MANU_GYN_POS_X			(414)
#define BTN_M_MANU_GYN_POS_Y			(118)
#define BTN_M_MANU_GYN_W				(316)
#define BTN_M_MANU_GYN_H				(263)

#define IMG_M_MANU_INJECTOR_DERAM 		("derma/side_start.suf")
#define IMG_M_MANU_INJECTOR_GYN 		("derma/side_notice_change_syringe.suf")
#define IMG_M_MANU_INJECTOR_W			(226)
#define IMG_M_MANU_INJECTOR_H			(250)

#define BTN_M_MANU_ADMIN_IMG			("menu/btn_blank.suf")
#define BTN_M_MANU_ADMIN_POS_X			(0)
#define BTN_M_MANU_ADMIN_POS_Y			(450)
#define BTN_M_MANU_ADMIN_W				(40)
#define BTN_M_MANU_ADMIN_H				(30)

// for Derma Treatment
#define BG_IMG_FILE						("blank_image.suf")
#define BOX_IMG_FILE					("config_box.suf")

// Create Memory Button
#define BTN_DERMA_MEM_1_NORMAL_IMG		("derma/m1_btn_normal.suf")
#define BTN_DERMA_MEM_1_PRESS_IMG		("derma/m1_btn_select.suf")
#define BTN_DERMA_MEM_1_POS_X			(117)
#define BTN_DERMA_MEM_1_POS_Y			(0)
#define BTN_DERMA_MEM_1_W				(69)
#define BTN_DERMA_MEM_1_H				(47)

#define BTN_DERMA_MEM_2_NORMAL_IMG		("derma/m2_btn_normal.suf")
#define BTN_DERMA_MEM_2_PRESS_IMG		("derma/m2_btn_select.suf")
#define BTN_DERMA_MEM_2_POS_X			(188)
#define BTN_DERMA_MEM_2_POS_Y			(0)
#define BTN_DERMA_MEM_2_W				(65)
#define BTN_DERMA_MEM_2_H				(47)

#define BTN_DERMA_MEM_3_NORMAL_IMG		("derma/m3_btn_normal.suf")
#define BTN_DERMA_MEM_3_PRESS_IMG		("derma/m3_btn_select.suf")
#define BTN_DERMA_MEM_3_POS_X			(255)
#define BTN_DERMA_MEM_3_POS_Y			(0)
#define BTN_DERMA_MEM_3_W				(65)
#define BTN_DERMA_MEM_3_H				(47)

#define BTN_DERMA_MEM_4_NORMAL_IMG		("derma/m4_btn_normal.suf")
#define BTN_DERMA_MEM_4_PRESS_IMG		("derma/m4_btn_select.suf")
#define BTN_DERMA_MEM_4_POS_X			(322)
#define BTN_DERMA_MEM_4_POS_Y			(0)
#define BTN_DERMA_MEM_4_W				(65)
#define BTN_DERMA_MEM_4_H				(47)

#define BTN_DERMA_MEM_5_NORMAL_IMG		("derma/m5_btn_normal.suf")
#define BTN_DERMA_MEM_5_PRESS_IMG		("derma/m5_btn_select.suf")
#define BTN_DERMA_MEM_5_POS_X			(389)
#define BTN_DERMA_MEM_5_POS_Y			(0)
#define BTN_DERMA_MEM_5_W				(69)
#define BTN_DERMA_MEM_5_H				(47)

// Create Injection Mode Button
#define BTN_DERMA_A_SEN_IDX				(0)
#define BTN_DERMA_A_SEN_NORMAL_IMG		("derma/autosensing_btn_normal.suf")
#define BTN_DERMA_A_SEN_PRESS_IMG		("derma/autosensing_btn_select.suf")
#define BTN_DERMA_A_SEN_POS_X			(0)
#define BTN_DERMA_A_SEN_POS_Y			(56)
#define BTN_DERMA_A_SEN_W					(134)
#define BTN_DERMA_A_SEN_H					(58)

#define BTN_DERMA_A_ONE_IDX				(1)
#define BTN_DERMA_A_ONE_NORMAL_IMG		("derma/autodose_btn_normal.suf")
#define BTN_DERMA_A_ONE_PRESS_IMG		("derma/autodose_btn_select.suf")
#define BTN_DERMA_A_ONE_POS_X			(0)
#define BTN_DERMA_A_ONE_POS_Y			(115)
#define BTN_DERMA_A_ONE_W				(134)
#define BTN_DERMA_A_ONE_H				(53)

#define BTN_DERMA_M_ONE_IDX				(2)
#define BTN_DERMA_M_ONE_NORMAL_IMG		("derma/dose_btn_normal.suf")
#define BTN_DERMA_M_ONE_PRESS_IMG		("derma/dose_btn_select.suf")
#define BTN_DERMA_M_ONE_POS_X			(0)
#define BTN_DERMA_M_ONE_POS_Y			(171)
#define BTN_DERMA_M_ONE_W				(134)
#define BTN_DERMA_M_ONE_H				(53)

#define BTN_DERMA_CON_M_IDX				(3)
#define BTN_DERMA_CON_M_NORMAL_IMG		("derma/continuous_btn_normal.suf")
#define BTN_DERMA_CON_M_PRESS_IMG		("derma/continuous_btn_select.suf")
#define BTN_DERMA_CON_M_POS_X			(0)
#define BTN_DERMA_CON_M_POS_Y			(226)
#define BTN_DERMA_CON_M_W				(119)
#define BTN_DERMA_CON_M_H				(58)

// Create Flow Rate Button
#define BTN_DERMA_FAST_NORMAL_IMG		("derma/fast_btn_normal.suf")
#define BTN_DERMA_FAST_PRESS_IMG		("derma/fast_btn_select.suf")
#define BTN_DERMA_FAST_POS_X			(440)
#define BTN_DERMA_FAST_POS_Y			(56)
#define BTN_DERMA_FAST_W				(134)
#define BTN_DERMA_FAST_H				(75)

#define BTN_DERMA_NOR_NORMAL_IMG		("derma/normal_btn_normal.suf")
#define BTN_DERMA_NOR_PRESS_IMG			("derma/normal_btn_select.suf")
#define BTN_DERMA_NOR_POS_X				(440)
#define BTN_DERMA_NOR_POS_Y				(133)
#define BTN_DERMA_NOR_W					(134)
#define BTN_DERMA_NOR_H					(74)

#define BTN_DERMA_SLOW_NORMAL_IMG		("derma/slow_btn_normal.suf")
#define BTN_DERMA_SLOW_PRESS_IMG		("derma/slow_btn_select.suf")
#define BTN_DERMA_SLOW_POS_X			(447)
#define BTN_DERMA_SLOW_POS_Y			(209)
#define BTN_DERMA_SLOW_W				(127)
#define BTN_DERMA_SLOW_H				(75)

// Create 1 Dose Button
#define TITLE_DERMA_ONE_DOSE_IMG 		("txt_1dose.suf")
#define TITLE_DERMA_ONE_DOSE_POS_X		(141)
#define TITLE_DERMA_ONE_DOSE_POS_Y		(243)
#define TITLE_DERMA_ONE_DOSE_W			(54)
#define TITLE_DERMA_ONE_DOSE_H			(13)

#define BTN_DERMA_DOSE_UP_NORMAL_IMG	("derma/1dose_up_btn_normal.suf")
#define BTN_DERMA_DOSE_UP_PRESS_IMG		("derma/1dose_up_btn_select.suf")
#define BTN_DERMA_DOSE_UP_POS_X			(136)
#define BTN_DERMA_DOSE_UP_POS_Y			(263)
#define BTN_DERMA_DOSE_UP_W				(65)
#define BTN_DERMA_DOSE_UP_H				(33)

#define BTN_DERMA_DOSE_DN_NORMAL_IMG 	("derma/1dose_down_btn_normal.suf")
#define BTN_DERMA_DOSE_DN_PRESS_IMG		("derma/1dose_down_btn_select.suf")
#define BTN_DERMA_DOSE_DN_POS_X			(136)
#define BTN_DERMA_DOSE_DN_POS_Y			(335)
#define BTN_DERMA_DOSE_DN_W				(65)
#define BTN_DERMA_DOSE_DN_H				(33)

// Create Total Shot Button
#define TITLE_DERMA_SHOT_IMG 			("txt_shot.suf")
#define TITLE_DERMA_SHOT_POS_X			(268)
#define TITLE_DERMA_SHOT_POS_Y			(231)
#define TITLE_DERMA_SHOT_W				(39)
#define TITLE_DERMA_SHOT_H				(12)

#define BTN_DERMA_SHOT_UP_NORMAL_IMG 	("derma/shot_up_btn_normal.suf")
#define BTN_DERMA_SHOT_UP_PRESS_IMG		("derma/shot_up_btn_select.suf")
#define BTN_DERMA_SHOT_UP_POS_X			(245)
#define BTN_DERMA_SHOT_UP_POS_Y			(251)
#define BTN_DERMA_SHOT_UP_W				(86)
#define BTN_DERMA_SHOT_UP_H				(39)

#define BTN_DERMA_SHOT_DN_NORMAL_IMG 	("derma/shot_down_btn_normal.suf")
#define BTN_DERMA_SHOT_DN_PRESS_IMG		("derma/shot_down_btn_select.suf")
#define BTN_DERMA_SHOT_DN_POS_X			(245)
#define BTN_DERMA_SHOT_DN_POS_Y			(340)
#define BTN_DERMA_SHOT_DN_W				(86)
#define BTN_DERMA_SHOT_DN_H				(39)

// Create Syringe Type Button
#define TITLE_DERMA_SYRINGE_IMG 		("txt_syringe.suf")
#define TITLE_DERMA_SYRINGE_POS_X		(375)
#define TITLE_DERMA_SYRINGE_POS_Y		(244)
#define TITLE_DERMA_SYRINGE_W			(62)
#define TITLE_DERMA_SYRINGE_H			(10)

#define BTN_DERMA_SYRI_UP_NORMAL_IMG 	("derma/1dose_up_btn_normal.suf")
#define BTN_DERMA_SYRI_UP_PRESS_IMG		("derma/1dose_up_btn_select.suf")
#define BTN_DERMA_SYRI_UP_POS_X			(373)
#define BTN_DERMA_SYRI_UP_POS_Y			(263)
#define BTN_DERMA_SYRI_UP_W				(65)
#define BTN_DERMA_SYRI_UP_H				(33)

#define BTN_DERMA_SYRI_DN_NORMAL_IMG 	("derma/1dose_down_btn_normal.suf")
#define BTN_DERMA_SYRI_DN_PRESS_IMG		("derma/1dose_down_btn_select.suf")
#define BTN_DERMA_SYRI_DN_POS_X			(373)
#define BTN_DERMA_SYRI_DN_POS_Y			(335)
#define BTN_DERMA_SYRI_DN_W				(65)
#define BTN_DERMA_SYRI_DN_H				(33)

// Create Config Button
#define BTN_DERMA_CONFIG_NORMAL_IMG 	("derma/setting_btn_normal.suf")
#define BTN_DERMA_CONFIG_PRESS_IMG		("derma/setting_btn_select.suf")
#define BTN_DERMA_CONFIG_POS_X			(14)
#define BTN_DERMA_CONFIG_POS_Y			(405)
#define BTN_DERMA_CONFIG_W				(52)
#define BTN_DERMA_CONFIG_H				(52)

// Create Syringe Fr/Re Button
#define BTN_DERMA_FORWARD_NORMAL_IMG 	("derma/syringe_back_btn_normal.suf")
#define BTN_DERMA_FORWARD_PRESS_IMG		("derma/syringe_back_btn_select.suf")
#define BTN_DERMA_FORWARD_POS_X			(100)
#define BTN_DERMA_FORWARD_POS_Y			(407)
#define BTN_DERMA_FORWARD_W					(62)
#define BTN_DERMA_FORWARD_H					(48)

#define BTN_DERMA_REVERSE_NORMAL_IMG 	("derma/syringe_next_btn_normal.suf")
#define BTN_DERMA_REVERSE_PRESS_IMG		("derma/syringe_next_btn_select.suf")
#define BTN_DERMA_REVERSE_POS_X			(416)
#define BTN_DERMA_REVERSE_POS_Y			(407)
#define BTN_DERMA_REVERSE_W					(63)
#define BTN_DERMA_REVERSE_H					(48)

// Create Treatment Start/Stop Button
#define BTN_DERMA_START_NORMAL_IMG 		("derma/btn_start_normal.suf")
#define BTN_DERMA_START_PRESS_IMG		("derma/btn_start_select.suf")
#define BTN_DERMA_START_POS_X			(582)
#define BTN_DERMA_START_POS_Y			(404)
#define BTN_DERMA_START_W				(102)
#define BTN_DERMA_START_H				(54)

#define BTN_DERMA_STOP_NORMAL_IMG 		("derma/btn_stop_normal.suf")
#define BTN_DERMA_STOP_PRESS_IMG		("derma/btn_stop_select.suf")
#define BTN_DERMA_STOP_POS_X			(690)
#define BTN_DERMA_STOP_POS_Y			(404)
#define BTN_DERMA_STOP_W				(102)
#define BTN_DERMA_STOP_H				(54)

// Create to returning Main manu
#define BTN_DERMA_RETURN_NORMAL_IMG 	("derma/back_menu_btn_normal.suf")
#define BTN_DERMA_RETURN_PRESS_IMG		("derma/back_menu_btn_select.suf")
#define BTN_DERMA_RETURN_POS_X			(18)
#define BTN_DERMA_RETURN_POS_Y			(9)
#define BTN_DERMA_RETURN_W				(44)
#define BTN_DERMA_RETURN_H				(33)

/* Derma Config Window */
#define BTN_D_CONF_BACK_NORMAL_IMG		("derma/btn_back_page_normal.suf")
#define BTN_D_CONF_BACK_PRESS_IMG		("derma/btn_back_page_select.suf")
#define BTN_D_CONF_BACK_POS_X			(14)
#define BTN_D_CONF_BACK_POS_Y			(404)	// (405)	//bskim 230411 update
#define BTN_D_CONF_BACK_W					(52)
#define BTN_D_CONF_BACK_H					(52)

#define BTN_D_CONF_SOUND_NORMAL_IMG		("derma/btn_speaker_normal.suf")
#define BTN_D_CONF_SOUND_PRESS_IMG		("derma/btn_speaker_select.suf")
#define BTN_D_CONF_SOUND_MUTE_IMG		("derma/btn_speaker_mute_normal.suf")
#define BTN_D_CONF_SOUND_POS_X				(734) //(717)			bskim update 230411
#define BTN_D_CONF_SOUND_POS_Y				(405)
#define BTN_D_CONF_SOUND_W					(52)
#define BTN_D_CONF_SOUND_H						(52)

#define BTN_D_CONF_TEST_NORMAL_IMG		("derma/btn_shot_normal.suf")
#define BTN_D_CONF_TEST_PRESS_IMG		("derma/btn_shot_select.suf")
#define BTN_D_CONF_TEST_POS_X			(275)
#define BTN_D_CONF_TEST_POS_Y			(264)
#define BTN_D_CONF_TEST_W				(72)
#define BTN_D_CONF_TEST_H				(46)

#define BTN_D_CONF_VACUUM_NORMAL_IMG	("derma/btn_vacuum_normal.suf")
#define BTN_D_CONF_VACUUM_PRESS_IMG		("derma/btn_vacuum_select.suf")
#define BTN_D_CONF_VACUUM_POS_X			(387)
#define BTN_D_CONF_VACUUM_POS_Y			(264)
#define BTN_D_CONF_VACUUM_W				(72)
#define BTN_D_CONF_VACUUM_H				(46)

#define BOX_D_CONF_BOX1_POS_X			(167)
#define BOX_D_CONF_BOX1_POS_Y			(112)
#define BOX_D_CONF_BOX1_W				(466)
#define BOX_D_CONF_BOX1_H				(103)

#define BOX_D_CONF_BOX2_POS_X			(167)
#define BOX_D_CONF_BOX2_POS_Y			(248)
#define BOX_D_CONF_BOX2_W				(466)
#define BOX_D_CONF_BOX2_H				(103)

#define TXT_D_CONF_VACUUM_IMG			("derma/txt_vacuum_m.suf")
#define TXT_D_CONF_VACUUM_POS_X			(188)
#define TXT_D_CONF_VACUUM_POS_Y			(156)
#define TXT_D_CONF_VACUUM_W				(62)
#define TXT_D_CONF_VACUUM_H				(11)

#define TXT_D_CONF_TEST_IMG				("derma/txt_test_m.suf")
#define TXT_D_CONF_TEST_POS_X			(188)
#define TXT_D_CONF_TEST_POS_Y			(291)
#define TXT_D_CONF_TEST_W				(30)
#define TXT_D_CONF_TEST_H				(11)

#define TXT_D_CONF_BTN_NAME_IMG			("derma/txt_button_name.suf")
#define TXT_D_CONF_BTN_NAME_POS_X		(298)
#define TXT_D_CONF_BTN_NAME_POS_Y		(321)
#define TXT_D_CONF_BTN_NAME_W			(148)
#define TXT_D_CONF_BTN_NAME_H			(10)

#define BTN_D_CONF_EQU_NORMAL_IMG		("derma/btn_level_normal.suf")
#define BTN_D_CONF_EQU_PRESS_IMG		("derma/btn_level_select.suf")
#define BTN_D_CONF_EQU_POS_X			(274)
#define BTN_D_CONF_EQU_POS_Y			(130)
#define BTN_D_CONF_EQU_W				(35)
#define BTN_D_CONF_EQU_H				(42)

/* Gyn Treatment */
// Create to returning Main manu
#define BTN_GYN_RETURN_NORMAL_IMG 		("back_menu_btn_normal.suf")
#define BTN_GYN_RETURN_PRESS_IMG		("back_menu_btn_select.suf")
#define BTN_GYN_RETURN_POS_X			(18)
#define BTN_GYN_RETURN_POS_Y			(9)
#define BTN_GYN_RETURN_W				(44)
#define BTN_GYN_RETURN_H				(33)

#define BTN_GYN_START_BG_IMG 			("btn_start_disable.suf")
#define BTN_GYN_START_BG_POS_X			(582)
#define BTN_GYN_START_BG_POS_Y			(404)
#define BTN_GYN_START_BG_W				(102)
#define BTN_GYN_START_BG_H				(54)

#define BTN_GYN_STOP_BG_IMG 			("btn_stop_disable.suf")
#define BTN_GYN_STOP_BG_POS_X			(690)
#define BTN_GYN_STOP_BG_POS_Y			(404)
#define BTN_GYN_STOP_BG_W				(102)
#define BTN_GYN_STOP_BG_H				(54)

#define BTN_GYN_NFC_FINISH_BG_IMG 		("btn_nfc_finish_disable.suf")
#define BTN_GYN_NFC_FINISH_POS_X		(629)
#define BTN_GYN_NFC_FINISH_POS_Y		(93)
#define BTN_GYN_NFC_FINISH_W			(116)
#define BTN_GYN_NFC_FINISH_H			(30)

#define PIC_GYN_BAR_IMG 				("bar.suf")
#define PIC_GYN_BAR_POS_X				(683)
#define PIC_GYN_BAR_POS_Y				(25)
#define PIC_GYN_BAR_W					(3)
#define PIC_GYN_BAR_H					(50)

#define TXT_GYN_ONE_DOSE_IMG 			("txt_1dose.suf")
#define TXT_GYN_ONE_DOSE_POS_X			(141)
#define TXT_GYN_ONE_DOSE_POS_Y			(243)
#define TXT_GYN_ONE_DOSE_W				(54)
#define TXT_GYN_ONE_DOSE_H				(13)

#define TXT_GYN_SHOT_IMG 				("txt_shot.suf")
#define TXT_GYN_SHOT_POS_X				(268)
#define TXT_GYN_SHOT_POS_Y				(231)
#define TXT_GYN_SHOT_W					(39)
#define TXT_GYN_SHOT_H					(12)

#define TXT_GYN_SYRINGE_IMG 			("txt_syringe.suf")
#define TXT_GYN_SYRINGE_POS_X			(375)
#define TXT_GYN_SYRINGE_POS_Y			(244)
#define TXT_GYN_SYRINGE_W				(62)
#define TXT_GYN_SYRINGE_H					(10)
/***********************************************************
	//++bskim 230313 Bug List No. 17 remove Blowing Fnc
	- Vacuum Box image position update
*********************************************************/
#if 0
#define BOX_G_CONF_VACC_POS_X			(167)
#define BOX_G_CONF_VACC_POS_Y			(64)
#define BOX_G_CONF_VACC_W				(466)
#define BOX_G_CONF_VACC_H				(103)
#else
#define BOX_G_CONF_VACC_POS_X			(167)
#define BOX_G_CONF_VACC_POS_Y			(112)
#define BOX_G_CONF_VACC_W				(466)
#define BOX_G_CONF_VACC_H				(103)
#endif
/***********************************************************
	//++bskim 230313 Bug List No. 17 remove Blowing Fnc
	- Vacuum Text image position update
*********************************************************/
#if 0
#define TXT_G_CONF_VACUUM_IMG			("txt_vacuum_m.suf")
#define TXT_G_CONF_VACUUM_POS_X			(188)
#define TXT_G_CONF_VACUUM_POS_Y			(108)
#define TXT_G_CONF_VACUUM_W				(62)
#define TXT_G_CONF_VACUUM_H				(11)

#else
#define TXT_G_CONF_VACUUM_IMG			("txt_vacuum_m.suf")
#define TXT_G_CONF_VACUUM_POS_X			(188)
#define TXT_G_CONF_VACUUM_POS_Y			(156)
#define TXT_G_CONF_VACUUM_W				(62)
#define TXT_G_CONF_VACUUM_H				(11)
#endif

#define BOX_G_CONF_BLOW_POS_X			(167)
#define BOX_G_CONF_BLOW_POS_Y			(185)
#define BOX_G_CONF_BLOW_W				(466)
#define BOX_G_CONF_BLOW_H				(103)

#define TXT_G_CONF_BLOW_IMG				("txt_blowing_m.suf")
#define TXT_G_CONF_BLOW_POS_X			(188)
#define TXT_G_CONF_BLOW_POS_Y			(229)
#define TXT_G_CONF_BLOW_W				(67)
#define TXT_G_CONF_BLOW_H				(11)
/***********************************************************
	//++bskim 230313 Bug List No. 17 remove Blowing Fnc
	- Test Box image position update
*********************************************************/
#if 0
#define BOX_G_CONF_TEST_POS_X			(167)
#define BOX_G_CONF_TEST_POS_Y			(306)
#define BOX_G_CONF_TEST_W				(466)
#define BOX_G_CONF_TEST_H				(103)
#else
#define BOX_G_CONF_TEST_POS_X			(167)
#define BOX_G_CONF_TEST_POS_Y			(248)
#define BOX_G_CONF_TEST_W				(466)
#define BOX_G_CONF_TEST_H				(103)
#endif

/***********************************************************
	//++bskim 230313 Bug List No. 17 remove Blowing Fnc
	- Test Box  Test  image position update
*********************************************************/
#define TXT_G_CONF_TEST_IMG				("txt_test_m.suf")
#if 0
#define TXT_G_CONF_TEST_POS_X			(188)
#define TXT_G_CONF_TEST_POS_Y			(354)
#define TXT_G_CONF_TEST_W				(30)
#define TXT_G_CONF_TEST_H				(11)
#else
#define TXT_G_CONF_TEST_POS_X			(188)
#define TXT_G_CONF_TEST_POS_Y			(291)
#define TXT_G_CONF_TEST_W				(30)
#define TXT_G_CONF_TEST_H				(11)
#endif
/***********************************************************
	//++bskim 230313 Bug List No. 17 remove Blowing Fnc
	- Test Box  Button Name image position update
*********************************************************/
#if 0
#define TXT_G_CONF_BTN_NAME_IMG			("txt_button_name.suf")
#define TXT_G_CONF_BTN_NAME_POS_X		(282)
#define TXT_G_CONF_BTN_NAME_POS_Y		(376)
#define TXT_G_CONF_BTN_NAME_W			(315)
#define TXT_G_CONF_BTN_NAME_H			(25)
#else
#define TXT_G_CONF_BTN_NAME_IMG			("derma/txt_button_name.suf")
#define TXT_G_CONF_BTN_NAME_POS_X		(298)
#define TXT_G_CONF_BTN_NAME_POS_Y		(321)
#define TXT_G_CONF_BTN_NAME_W			(148)
#define TXT_G_CONF_BTN_NAME_H			(10)
#endif
#define BTN_G_CONF_SHOT_NORMAL_IMG 		("btn_shot_normal.suf")
#define BTN_G_CONF_SHOT_PRESS_IMG		("btn_shot_select.suf")
/***********************************************************
	//++bskim 230313 Bug List No. 17 remove Blowing Fnc
	- Test Box Shot Test Button image position update
*********************************************************/
#if 0
#define BTN_G_CONF_SHOT_POS_X			(261)
#define BTN_G_CONF_SHOT_POS_Y			(321)
#define BTN_G_CONF_SHOT_W				(72)
#define BTN_G_CONF_SHOT_H				(46)
#else
#define BTN_G_CONF_SHOT_POS_X			(275)
#define BTN_G_CONF_SHOT_POS_Y			(264)
#define BTN_G_CONF_SHOT_W				(72)
#define BTN_G_CONF_SHOT_H				(46)
#endif
#define BTN_G_CONF_VACUUM_NORMAL_IMG 	("btn_vacuum_normal.suf")
#define BTN_G_CONF_VACUUM_PRESS_IMG		("btn_vacuum_select.suf")
/***********************************************************
	//++bskim 230313 Bug List No. 17 remove Blowing Fnc
	- Test Box Vacuum Button image position update
*********************************************************/
#if 0
#define BTN_G_CONF_VACUUM_POS_X			(351)
#define BTN_G_CONF_VACUUM_POS_Y			(321)
#define BTN_G_CONF_VACUUM_W				(72)
#define BTN_G_CONF_VACUUM_H				(46)
#else
#define BTN_G_CONF_VACUUM_POS_X			(387)
#define BTN_G_CONF_VACUUM_POS_Y			(264)
#define BTN_G_CONF_VACUUM_W				(72)
#define BTN_G_CONF_VACUUM_H				(46)
#endif


#define BTN_G_CONF_BLOWING_NORMAL_IMG 	("btn_blowing_normal.suf")
#define BTN_G_CONF_BLOWING_PRESS_IMG	("btn_blowing_select.suf")
#define BTN_G_CONF_BLOWING_POS_X		(442)
#define BTN_G_CONF_BLOWING_POS_Y		(321)
#define BTN_G_CONF_BLOWING_W			(72)
#define BTN_G_CONF_BLOWING_H			(46)

#define BTN_G_CONF_BLOW_FUNC_OFF_IMG 	("btn_blowing_off_select.suf")
#define BTN_G_CONF_BLOW_FUNC_ON_IMG		("btn_blowing_on_select.suf")
#define BTN_G_CONF_BLOW_FUNC_POS_X		(532)
#define BTN_G_CONF_BLOW_FUNC_POS_Y		(321)
#define BTN_G_CONF_BLOW_FUNC_W			(72)
#define BTN_G_CONF_BLOW_FUNC_H			(46)

#define BTN_G_CONF_EQU_POS_X			(274)
#define BTN_G_CONF_EQU_POS_Y			(130)
#define BTN_G_CONF_EQU_W				(35)
#define BTN_G_CONF_EQU_H				(42)

extern unsigned char g_NfcFuncState;
extern unsigned char g_DermaFuncState;


/****************************************************************************
 * Global Definitions
 ****************************************************************************/

void derma_init(void);
void lcd_init(void);
void sub_window_init(void);
void play_intro(void);
void check_test(void);
void d4_object_draw( int sInTreatMode );
void enable_nfc_button(bool flag);
void parameter_button_block(bool bEnabled);
void suction_button_operation(int state);
void system_init(void);
void set_syringe_status(int flag);
int get_syringe_status(void);
void set_pedal_status(int push);
int get_pedal_status(void);
void set_injection_state(int nSyringeStatus);
bool get_injection_state(void);

/* Public Function Prototype ----------------------------------------------------*/
void 		InitWnd_MainMenu			( void );		// ++smlee 2021.05.20 		Add window for Derma Treatment


// temp brightness controlling API related
void  set_lcd_brightness(int level);

void alive_check_callback(int param1, int param2);
void alive_time_reset(void);
 
#endif

