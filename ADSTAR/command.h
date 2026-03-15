/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : command.h
 * Date : 2020-01-14
 * Author : U-Hyun Cho
 * Description : composing command and send command to uart.
 ****************************************************************************/

 /****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define MAX_CMD_BUF					256			// max command buffer size
 
#define CMD_PRESSURE_CAL			'V'
#define CMD_PRESSURE_CAL_LIVE		'S'
#define CMD_HIDDEN_PARAM			'P'			//bskim 231031 hidden param
#define CMD_RF_CAL						'O'
#define CMD_MOTOR						'W'
#define CMD_TEST_SHOT				'T'
#define CMD_REQ							'Q'
 // Motor Command Parameter
#define CMD_MOTOR_UP				1			// when arrow up, move syringe up
#define CMD_MOTOR_DOWN			2			// when arrow down, move syringe down
#define CMD_MOTOR_RELEASE		0			// when arrow release, syringe motor stop
 
 // Suction Command Parameter
#define CMD_SUCTION_ON				1			// suction on
#define CMD_SUCTION_OFF			0			// suction off

#define OFFSET_INJECT_MODE_DERMA		(4)
 
#define PARAM_SUCTION_START_BTN_PRESS	(1)
#define PARAM_SUCTION_START_BTN_RELEASE	(0)

#define PARAM_SUCTION_STOP_BTN_PRESS	(2)
#define PARAM_SUCTION_STOP_BTN_RELEASE	(3)


 
 
 //TEST Mode Command
 
 /****************************************************************************
 * Function Prototypes
 ****************************************************************************/
//BOOL sendPowerLevelCmd(int nLevel);
BOOL sendMotorMoveCmd(int nCmd);
BOOL sendSuctionCmd(int nCmd);
BOOL sendLoadMemoryCmd(void);
//BOOL sendInjectorCmd(int index);
//BOOL sendFlowrateCmd(int index);
//BOOL sendTotal_OnedoseCmd(int index);
//BOOL sendSyringeCmd(int index);
//BOOL sendMotorMoveError(void);
BOOL sendTreatModeCmd(int nMode);
BOOL sendLiveCalCmd(int nLevel);
//BOOL sendPoweronCmd(void);
BOOL sendInitValueCmd( const int sInTreatMode );							// ++smlee 20210710 수정; 인자 추가
BOOL sendStateCmd( int nState );
//BOOL sendToPicCmd(int onoff); // pump off
//BOOL A1Cmd(void);
//BOOL E1Cmd(void);
//BOOL NFC_Cmd(bool flag);
//BOOL nfc_read_stop(void);
//BOOL nfc_activate(void);
//BOOL ValveCmd(int num,  int onoff);
//BOOL nfc_read_start(void); //nfc start
//BOOL nfc_cmd(u32 cmd); // nfc_cmd , valid , invalid... 추가중
void SendParamCmd( const int parameter, const int sInTreatMode );	// ++smlee 20210710 수정; 인자 추가
BOOL test_mode_Cmd(int nCmd, bool bOnOff);
//BOOL motor_end_position(void);
BOOL sendCalibration_table(void);
BOOL sendHiddenParam_table(void);
//BOOL sendSysmodeCmd(void);
//BOOL sendPedal_lock(int enable);
BOOL sendReq_table(void);
BOOL sendCalSave(void);
int send_alive_req(void);
int send_error_check(void);
int send_test_shot(int level);
int send_ack(void);
int send_req_RFoffset(void);
int get_sys_paramAll(int H_Index);

