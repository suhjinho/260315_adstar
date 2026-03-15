/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : frame.c
 * Date : 2020-01-15
 * Author : U-Hyun Cho
 * Description : frame layer implementation
 *                      This module is responsible for analyzing frame
 *                      perform commnucation protocol by analyzed packet
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "frame.h"
#include "common.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define LENGTH_SINGLE_FRAME	5

/****************************************************************************
 * Global Variables
 ****************************************************************************/
/****************************************************************************
 * Function Implementations
 ****************************************************************************/

extern int g_shot_count;
extern int g_state;
extern int g_dual_order;
extern int g_nTipID;	// 1 : M9R, 2 : RF Only
extern void set_touch_block(int iBlock);
extern sErrorStatus _g_Error_status;
// frame layer implementation : analyze frame and perform protocol

char g_ver_string[32]={0};	// added by Ken @ 20241217
char g_build_string[32]={0};	// added by Ken @ 20241217


void frame_layer(char *pFrame, int nLen)
{
    int nRemainLen = nLen;
    char *pCurFrame = pFrame;
	
	if(pCurFrame[0] == '*')
	{
		while(nRemainLen)
		{
			char cType = pCurFrame[1];
			char *pData = &pCurFrame[2];
			
			if(nRemainLen < 8)
			{
				debugprintf("Length Error=%d\r\n", nRemainLen);
				return;
			}
			else
			{
				int error_data;
				
				alive_time_reset();
				switch(cType)
				{
					case 'E':
						sscanf(pData, "%06x", &error_data);
						_g_Error_status.dword = error_data ;
						//error_process(error_data);
						//debugprintf("%x\r\n", _g_Error_status.dword);
						afl_event_push(EV_ERROR, 0, 0);
						break;
				}
				
				nRemainLen -= 8;
				if(nRemainLen > 0)
					pCurFrame += 8;
			}
		}
	}
	else
	{
		 while(nRemainLen)
		{
			if(nRemainLen < LENGTH_SINGLE_FRAME)
			{
				// Frame Length Error
				debugprintf("Length Error=%d\r\n", nRemainLen);
				return;
			}
			else
			{

				char cCmd = pCurFrame[0];
				char cType = pCurFrame[1];
				char *pData = &pCurFrame[2];
				int iValue;
				alive_time_reset();
				switch(cCmd)
				{
					case 'T':
						if(cType == 't')	// TIP ID
						{
							debugprintf("frame_layer>TIP id=%c\r\n", pData[2]);
							if(pData[2] == '0')
							{
								g_nTipID = 0;	// Injection or TIP disconnected		// 20250501
								if(GetTreatMode() == MODE_INJECT_RF)	// 20250516
								{
									SetTreatMode(MODE_INJECT_ONLY);
									if(egl_window_get_active() == get_window_handle(WIN_IDX_MAIN))
										afl_event_push(EV_MENU_SELECTED, MODE_INJECT_ONLY, NULL);
								}
								ShowRFLevel();
							}
							else if(pData[2] == '1')	// M9R
							{
								g_nTipID = 1;	// M9R
								ShowRFLevel();
							}
							else if(pData[2] == '2')
							{
								g_nTipID = 2;	// RF dedicated
							}
						}
						break;
					case 'B':
						switch(cType)
						{
							case 'r':	// shot count
	#if 1
								//sendStateCmd(STATE_BOOT);
								
								afl_event_push(EV_MAIN_REBOOT, 0, NULL);
								//debugprintf("recv reboot\r\n");
	#else
								*R_WDTCNT = 0x00;																									// set watchdog count 0  , Watchdog occurs when count reaches 0
								*R_WDTCTRL = F_WDTCTRL_WDTMOD_RST | F_WDTCTRL_WDTEN_ENABLE;		// watchdog mode = reset , watchdog enable	update bskim 08/17
	#endif
							break;
							
							case 'z' :
								sscanf(pData, "%03d", &iValue);
								afl_beep_mute(iValue);
								break;
						}
						break;
					case 'D':
					{
						switch(cType)
						{
							case 's':	// shot count
								sscanf(pData, "%03d", &g_shot_count);

								ShowTotalShot();
								if(g_shot_count > 0)
								{
									if(GetTreatMode() == MODE_INJECT_ONLY || (GetTreatMode()  == MODE_INJECT_RF && g_dual_order == 0))
									{
										if(g_shot_count == get_total_shot() /2)
										{
											afl_beep_half();
										}
										else if(g_shot_count == get_total_shot())
										{
											afl_beep_half();
										}
										else
											afl_beep_d4();
									}
								}
								break;
							case 'a':
									send_ack();
								break;
						}
					}
					break;

					case 'W':
					{
						switch(cType)
						{
							case 'b':	// shot count
								sscanf(pData, "%03d", &iValue);
								set_touch_block(iValue);
								//debugprintf("%d\r\n", iValue);
								break;
						}
					}
					break;

					case 'V':
					{
						sscanf(pData, "%03d", &iValue);
						set_calibration_tbl(0, cType-'a', iValue);
					}
					break;

					case 'O':
					{
						sscanf(pData, "%03d", &iValue);
						
						set_calibration_tbl(1, cType-'a', iValue-100);
					}
					break;

					case 'P':
					{
						sscanf(pData, "%04d", &iValue);
						debugprintf("%c, %d\r\n",cType,iValue);

						switch(cType-'a')
						{
							case H_IDX_INJECT_TRIGGER_CNT:				// Injection - Trigger Count						
							case H_IDX_BACKLASH_DISTANCE:				// Injection - Backlash Distance					
							case H_IDX_AUTODOSE_INTERVAL:				// Injection - Auto Dose Interval			
							case H_IDX_INJECT_RESTART_TIME:			// Injection - Pump Restart Time        
							case H_IDX_RF_TRIGGER_CNT:					// RF - Trigger Count
							case H_IDX_RF_REST_TIME:						// RF - Rest Time			
							case H_IDX_RF_RESTART_TIME:					// RF - Restart Time      
							case H_IDX_VACUUM_ADC:
							case H_IDX_VACUUM_TIME:
							case H_IDX_DUAL_ENABLE:						// Dual - Enable
							case H_IDX_DUAL_ORDER:						// Dual - order
							case H_IDX_DUAL_INTERVAL1:						// Dual - interval 0
							case H_IDX_DUAL_INTERVAL2:						// Dual - interval 1
							case H_IDX_DUAL_INTERVAL3:						// Dual - interval 1
							case H_IDX_DUAL_RESTART1:						// Dual - Restart 0
							case H_IDX_DUAL_RESTART2:						// Dual - Restart 1
							case H_IDX_DUAL_RESTART3:						// Dual - Restart 2
							case H_IDX_HP_OVERCURRENT_ADC:			// HP - Overcurrent ADC
							case H_IDX_HP_OVERCURRENT_TIME:		// HP - Overcurrent Time
							case H_IDX_TEMP_OVERHEAT:					// TEMP - Overheat
								set_sys_param(cType-'a', iValue);
							break;

						default:
						break;
						}

						nRemainLen -= 6;
						if(nRemainLen > 0)
							pCurFrame +=6;
						continue;
					}
					break;

					case 'S':
					{
						if(cType == 'p')
						{
							sscanf(pData, "%03d", &iValue);
							if(iValue == 0 || iValue == 1)
							{
								SetPumpState(iValue);
								ShowShotReady();
							}
						}
						else if(cType == 'r')
						{
							sscanf(pData, "%03d", &iValue);
							if(iValue == 1)
							{
								afl_beep_rf_ready();
							}
							else if(iValue == 2)
							{
								afl_beep_rf();
							}
							
						}
					}
					
					// case 'E':
					// {
						// sscanf(pData, "%03d", &iValue);
						// switch(cType)
						// {
							// case 's':

								// if(iValue == 0)
								// {

								// }
								// else
								// {
									// if (egl_window_isshow(get_window_handle(WIN_IDX_MAIN) ))
									// {
										// ShowError(iValue-1);
										// afl_beep_error_d4();
									// }
								// }
								// break;

							// case 'c':
								// break;
						// }
					// }
					// break;
					case 'G': // fw versions
					case 'H': // fw build numbers
						{
							sFWVerInfo* pVersionInfo=NULL;
							sscanf(pData, "%03d", &iValue);
							switch(cType)
							{
								case 'm': // main
									pVersionInfo=&g_version_info[BDTYPE_MAIN];
									break;
								case 'r' : // rf
									pVersionInfo=&g_version_info[BDTYPE_RF];
									break;
								case 'h' : // hp
									pVersionInfo=&g_version_info[BDTYPE_HP];
									break;
							}
							if (pVersionInfo!=NULL)
							{
								if (cCmd=='G') // fw version
								{
									sprintf(pVersionInfo->szVer, "%d.%d", iValue/100, (iValue%100)/10);
									pVersionInfo->fw_version = iValue;
									debugprintf("%s version : %d.%02d(#%03d)\r\n", cType=='m'?"Main":(cType=='h'?"HP":"RF"), iValue/100, iValue%100, pVersionInfo->fw_buildnum);
									//sprintf(pVersionInfo->szVer, "%d.%02d", iValue/100, iValue%100);
									memset(pVersionInfo->szVer, 0, sizeof(pVersionInfo->szVer));
									sprintf(pVersionInfo->szVer, "%d.%d", iValue/100, (iValue%100)/10);
									debugprintf("szVer=%s, szBuild=%s\r\n", pVersionInfo->szVer, pVersionInfo->szBuild);
								} else
								{
									sprintf(pVersionInfo->szBuild, "%03d", iValue);
									pVersionInfo->fw_buildnum=iValue;
									memset(pVersionInfo->szBuild, 0, sizeof(pVersionInfo->szBuild));
									sprintf(pVersionInfo->szBuild, "%03d", iValue);
								}
								afl_event_push(EV_SHOW_VERSION, cType, 0);
							}
						}
						break;
					case 'N':
					{
						switch(cType)
						{
							case 'a':
								alive_time_reset();
								break;
						}
					}
				}
				nRemainLen -= LENGTH_SINGLE_FRAME;
				if(nRemainLen > 0)
					pCurFrame += LENGTH_SINGLE_FRAME;
			}
		}
	}
}

