/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : command.c
 * Date : 2020-01-14
 * Author : U-Hyun Cho
 * Description : composing command and send command to uart.
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "uart_link.h"
#include "command.h"
#include "derma_injector.h"
#include "WndRFConfig.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/****************************************************************************
 * Global Variables
 ****************************************************************************/
extern _suction_data D4VR_pressure_tbl;
extern int g_nParam_temp[MAX_PARAM];
extern int g_nParam[MAX_PARAM];
/****************************************************************************
 * Function Implementations
 ****************************************************************************/
#if 0
BOOL sendTreatModeCmd(int nMode)
{
    BOOL bRet;
    int len =0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'D';
    bCmd[len++] = 'm';
    sprintf(&bCmd[len], "%03d", nMode);
    len += 3;

    bRet = sendUartCmd(bCmd, len);
    return bRet;
}
#endif

BOOL sendLiveCalCmd(int nLevel)
{
    BOOL bRet;
    int len =0;
    char bCmd[MAX_CMD_BUF + 1];

    if(g_nCalMode == MODE_VAC_CAL) 	//VACUUM
    {
        bCmd[len++] = CMD_PRESSURE_CAL_LIVE;
        bCmd[len++] = nLevel + 0x61;	//cmd 'a'
        sprintf(&bCmd[len], "%03d", get_calibration_tbl(g_nCalMode, nLevel));
        len +=3;
    }
    else
    {
		//debugprintf("rf calibration\r\n");
        bCmd[len++] = CMD_RF_CAL;
        bCmd[len++] = nLevel+0x61;	//cmd 'a'
        sprintf(&bCmd[len], "%03d", get_calibration_tbl(g_nCalMode, nLevel)+100);
        len +=3;
    }

    bRet = sendUartCmd(bCmd, len);
    return bRet;
}

BOOL sendCalibration_table(void)
{
    BOOL bRet;
    int len =0;
    char bCmd[MAX_CMD_BUF + 1];
    int nIndex = 0;

    for(nIndex = 0; nIndex < MAX_LEVEL; nIndex++)
    {
        if(g_nCalMode == MODE_VAC_CAL) 	//VACUUM
        {
            bCmd[len++] = CMD_PRESSURE_CAL;
            bCmd[len++] = nIndex+0x61;	//cmd 'a'
            sprintf(&bCmd[len], "%03d", get_calibration_tbl(g_nCalMode, nIndex));
            len +=3;
        }
        else
        {
            bCmd[len++] = CMD_RF_CAL;
            bCmd[len++] = nIndex+0x61;	//cmd 'a'
            sprintf(&bCmd[len], "%03d", get_calibration_tbl(g_nCalMode, nIndex)+100);
            len +=3;
        }
    }

    bRet = sendUartCmd(bCmd, len);
    return bRet;
}

BOOL sendHiddenParam_table(void)
{
    int len =0;
    BOOL bRet = FALSE;
    int nIndex = 0;
    int iValue = 0;
    char bCmd[MAX_CMD_BUF + 1];
	
	memcpy(g_nParam, g_nParam_temp, sizeof(g_nParam_temp));
	
    for(nIndex = 0; nIndex < MAX_PARAM; nIndex++)
    {
        bCmd[len++] = CMD_HIDDEN_PARAM;
        bCmd[len++] = nIndex+0x61;	//cmd 'a'
        iValue = get_sys_paramAll(nIndex);
		debugprintf("%d, %c, %d\r\n",nIndex, bCmd[len-1], iValue);
        sprintf(&bCmd[len], "%04d", iValue);
        len +=4;
    }
	
    bRet = sendUartCmd(bCmd, len);
	
    return bRet;
}

BOOL sendReq_table(void)
{
    BOOL bRet;
    int len =0;
    char bCmd[MAX_CMD_BUF + 1];

    sprintf(bCmd, "Qv000Qr000");
    len = 10;

    bRet = sendUartCmd(bCmd, len);
    return bRet;
}

BOOL sendInitValueCmd( const int sInTreatMode )
{
    BOOL bRet;
    char bCmd[MAX_CMD_BUF + 1];
    int nMode = afl_get_idex_value(INJECTOR, sInTreatMode);
    int nFlowRate = afl_get_idex_value(FLOWRATE, sInTreatMode);
    int nSyringeType = afl_get_idex_value(SYRINGE, sInTreatMode);
    int nTotalShot = afl_get_idex_value(TOTALSHOT, sInTreatMode);
    int nVacLevel = afl_get_idex_value(VACUUM, sInTreatMode);
    int nRfLevel = afl_get_idex_value(RFLEVEL, sInTreatMode);
    /* [TO-BE] RF Config: ON-TIME, OFF-TIME, PULSE */
    int nRfOnTime  = GetRFOnTimeMs();
    int nRfOffTime = GetRFOffTimeMs();
    int nRfPulse   = GetRFPulseCount();

    // 20250526 Send SysMode comand together
    if ( sInTreatMode == MODE_INJECT_ONLY)	// Injection Only
        sprintf(bCmd, "Dm%03dIi%03dIf%03dIs%03dIt%03dIp%03d", sInTreatMode, nMode, nFlowRate, nSyringeType, (nTotalShot + 1) * 10, nVacLevel);
    else if( sInTreatMode == MODE_INJECT_RF)	// Injection + RF => Only M9R + RF Enable (20250430)
        sprintf(bCmd, "Dm%03dIi%03dIf%03dIs%03dIt%03dIp%03dRp%03dRo%03dRe%03dRc%03d", sInTreatMode, nMode, nFlowRate, nSyringeType, (nTotalShot + 1) * 10, nVacLevel, nRfLevel, nRfOnTime, nRfOffTime, nRfPulse);
    else if( sInTreatMode  == MODE_RF_ONLY)	// RF only
        sprintf(bCmd, "Dm%03dIi%03dIt%03dIp%03dRp%03dRo%03dRe%03dRc%03d", sInTreatMode, nMode,(nTotalShot + 1) * 10, nVacLevel, nRfLevel, nRfOnTime, nRfOffTime, nRfPulse);

    bRet = sendUartCmd(bCmd, strlen(bCmd));

    return bRet;
}

void SendParamCmd( const int parameter, const int sInTreatMode )
{
    char bCmd[MAX_CMD_BUF + 1];
    int len = 0;

    switch(parameter)
    {
        case FLOWRATE:
            bCmd[len++] = 'I';
            bCmd[len++] = 'f';
            sprintf(&bCmd[len], "%03d", afl_get_idex_value(parameter, sInTreatMode));
            len += 3;
            break;

        case INJECTOR:
            bCmd[len++] = 'I';
            bCmd[len++] = 'i';
            sprintf(&bCmd[len], "%03d", afl_get_idex_value(parameter, sInTreatMode));
            len += 3;
            break;

        case VACUUM:
            bCmd[len++] = 'I';
            bCmd[len++] = 'p';
            sprintf(&bCmd[len], "%03d", afl_get_idex_value(parameter, sInTreatMode));
            len += 3;
            break;

        case SYRINGE:
            bCmd[len++] = 'I';
            bCmd[len++] = 's';
            sprintf(&bCmd[len], "%03d", afl_get_idex_value(parameter, sInTreatMode));
            len += 3;
            break;

        case TOTALSHOT:
            bCmd[len++] = 'I';
            bCmd[len++] = 't';
            sprintf(&bCmd[len], "%03d", (afl_get_idex_value(parameter, sInTreatMode) + 1) * 10);
            len += 3;
            break;

        case RFLEVEL:
            bCmd[len++] = 'R';
            bCmd[len++] = 'p';
            sprintf(&bCmd[len], "%03d", afl_get_idex_value(parameter, sInTreatMode));
            len += 3;
            break;

        case RFTIME:
            /* [TO-BE] RF Config으로 대체 - SendRFConfigCmd() 사용 */
            /* 하위 호환을 위해 RF Config 전체를 전송 */
            SendRFConfigCmd();
            return;		/* sendUartCmd는 SendRFConfigCmd 내부에서 호출됨 */
    }
    sendUartCmd(bCmd, len);
}

// Function for sending suction command to dsPIC
BOOL sendSuctionCmd(int nCmd)
{
    BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'C';
    bCmd[len++] = 'p';
    sprintf(&bCmd[len], "%03d", nCmd);
    len += 3;

    bRet = sendUartCmd(bCmd, len);

    return bRet;
}


BOOL sendStateCmd(int nState)
{
    BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'D';
    bCmd[len++] = 's';
    sprintf(&bCmd[len], "%03d", nState);
    len += 3;

    bRet = sendUartCmd(bCmd, len);

    return bRet;
}

BOOL test_mode_Cmd(int nCmd, bool bOnOff)
{
    BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = CMD_TEST_SHOT;
    bCmd[len++] = nCmd + 0x30;
    bCmd[len++] = bOnOff + 0x30;
    bRet = sendUartCmd(bCmd, len);

    return bRet;
}

// Function for sending motor move command to dsPIC
BOOL sendMotorMoveCmd(int nCmd)
{
    BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'C';
    bCmd[len++] = 's';
    sprintf(&bCmd[len], "%03d", nCmd);
    len += 3;

    bRet = sendUartCmd(bCmd, len);

    return bRet;
}

int send_test_shot(int level)
{
	BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'T';
    bCmd[len++] = 's';
    sprintf(&bCmd[len], "%03d", level);
    len += 3;
	
	bRet = sendUartCmd(bCmd, len);
	return bRet;
}

int send_alive_req(void)
{
	BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'Q';
    bCmd[len++] = 'a';
    sprintf(&bCmd[len], "000");
    len += 3;
	
	bRet = sendUartCmd(bCmd, len);
	return bRet;
}

int send_error_check(void)
{
	BOOL bRet;
	int len = 0;
	char bCmd[MAX_CMD_BUF + 1];

	bCmd[len++] = 'Q';
	bCmd[len++] = 'e';
	sprintf(&bCmd[len], "%03d", 0);
	len += 3;
	
	bRet = sendUartCmd(bCmd, len);
	return bRet;
}

int send_req_RFoffset(void)
{
	BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'Q';
    bCmd[len++] = 'r';
    sprintf(&bCmd[len], "%03d", 0);
    len += 3;
	
	bRet = sendUartCmd(bCmd, len);
	return bRet;
}

int sendCalSave(void)
{
	BOOL bRet = FALSE;
	char bCmd[MAX_CMD_BUF + 1];

       if(g_nCalMode == MODE_VAC_CAL) 	//VACUUM
       {
		// Injection Calibration
		sprintf(bCmd, "Vj000");		
		bRet = sendUartCmd(bCmd, 5);
       }
	else if(g_nCalMode == MODE_RF_CAL)
	{
		// RF Only
		sprintf(bCmd, "Oz000");
		bRet = sendUartCmd(bCmd, 5);
	}
	return bRet;
}

int send_ack(void)
{
	BOOL bRet;
    int len = 0;
    char bCmd[MAX_CMD_BUF + 1];

    bCmd[len++] = 'N';
    bCmd[len++] = 'a';
    sprintf(&bCmd[len], "%03d", 0);
    len += 3;
	
	bRet = sendUartCmd(bCmd, len);
	return bRet;
}
