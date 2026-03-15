/******************************************************************************
 Copyright (C) 2012      Advanced Digital Chips Inc. 
						http://www.adc.co.kr
******************************************************************************/

#include "AD1008.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 write. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="addr">	register sub address </param>
/// <param name="data">	write data value </param>
///
/// <returns> TRUE or FALSE </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_Write(U8 addr,U8 data)
{
	*R_TWIDATA = AD1008_DEVICE_ADDR;
	*R_TWICTRL = F_TWICTRL_TWIEN | F_TWICTRL_TWIMOD_MSTART | F_TWICTRL_TWITR_MTRM;	// Start Condition
    if(FALSE == twi_trans_complete())
	{
		return FALSE;
	}

	*R_TWIDATA = addr;
    if(FALSE == twi_trans_complete())
	{
		return FALSE;
	}

	*R_TWIDATA = data;

    if(FALSE == twi_trans_complete())
	{
		return FALSE;
	}


	*R_TWICTRL = F_TWICTRL_TWIEN;	// Stop Condtion
    
	if(FALSE == twi_wait_busy())	// on
	{
		return FALSE;
	}
	
    return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 read. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="addr">	register sub address </param>
/// <param name="data">	read data value </param>
///
/// <returns> TRUE or FALSE </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_Read(U8 addr, U8 *data)
{
    U16 status;
	
	// Write Pointer
	*R_TWIDATA = AD1008_DEVICE_ADDR;
	*R_TWICTRL = F_TWICTRL_TWIEN | F_TWICTRL_TWIMOD_MSTART | F_TWICTRL_TWITR_MTRM;
    if(FALSE == twi_trans_complete()) 	{
		return FALSE;
	}
	
	*R_TWIDATA = addr;
    if(FALSE == twi_trans_complete()) 	{
		return FALSE;
	}
	
	// Write Addr
	*R_TWIDATA = AD1008_DEVICE_ADDR+1;
	*R_TWICTRL = F_TWICTRL_TWIEN | F_TWICTRL_TWIMOD_MSTART | F_TWICTRL_REPST_RSTART;
	if(FALSE == twi_trans_complete()) 	{
		return FALSE;
	}

	status  = *R_TWIDATA;

	// Read Data
	*R_TWICTRL = F_TWICTRL_TWIEN | F_TWICTRL_TWIMOD_MSTART | F_TWICTRL_TWIAK_NACK;
	
	if(FALSE == twi_trans_complete()) {
		return FALSE;
	}
    *data = *R_TWIDATA;
	
	*R_TWICTRL = F_TWICTRL_TWIEN;
	
    if(FALSE == twi_wait_busy()) {
		return FALSE;
	}
	
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 detect read. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="data">	[in,out] If non-null, the data. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_DetectRead(U8 *data)
{
	U16 tmp;

	if(FALSE == twi_wait_busy()) {
		debugprintf("AD1008 Detect Read Error #0 : ");
		*R_TWISTAT &= ~(1<<5);
		*R_TWICTRL = 0;
		return FALSE;
	}

	// Read Data
	*R_TWIDATA = AD1008_DEVICE_ADDR | 1;
	*R_TWICTRL = F_TWICTRL_TWIEN | F_TWICTRL_TWIMOD_MSTART | F_TWICTRL_TWIAK_NACK;
	if(FALSE == twi_trans_complete()) 	{
		debugprintf("AD1008 Detect Read Error #1 : ");
		*R_TWISTAT &= ~(1<<5);
		*R_TWICTRL = 0;
		return FALSE;
	}

	tmp  = *R_TWIDATA;	 // dummy read

	*R_TWICTRL = F_TWICTRL_TWIEN | F_TWICTRL_TWIMOD_MSTART | F_TWICTRL_TWIAK_NACK;
	
	if(FALSE == twi_trans_complete()) 	{
		debugprintf("AD1008 Detect Read Error #2 : ");
		*R_TWISTAT &= ~(1<<5);
		*R_TWICTRL = 0;
		return FALSE;
	}
	
    data[0] = *R_TWIDATA;
	
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 single multi. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="Mode">	The mode. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_SingleMulti(U8 Mode)
{
	U8 tmp;

	if(AD1008_Read(AD1008_REG00, &tmp) == FALSE) return FALSE;

	tmp &= 0xf7;
	tmp |= Mode;

	if(AD1008_Write(AD1008_REG00, tmp) == FALSE) return FALSE;

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 operating mode. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="Mode">	The mode. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_OperatingMode(U8 Mode)
{
	U8 tmp;
	
	if(AD1008_Read(AD1008_REG00, &tmp) == FALSE) return FALSE;

	tmp &= 0xf8;
	tmp |= Mode;

	if(AD1008_Write(AD1008_REG00, tmp) == FALSE) return FALSE;

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 LED display type. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="Mode">	Operation mode. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_LedDisplayType(U8 Mode)
{
	U8 tmp;

	if(AD1008_Read(AD1008_REG01, &tmp) == FALSE) return FALSE;

	tmp &= 0xe7;
	tmp |= Mode;

	if(AD1008_Write(AD1008_REG01, tmp) == FALSE) return FALSE;

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 LED dimming. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="Value"> The value. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_LedDimming(U8 Value)
{
	U8 tmp;

	if(AD1008_Read(AD1008_REG01, &tmp) == FALSE) return FALSE;

	tmp &= 0xf8;
	tmp |= Value;

	if(AD1008_Write(AD1008_REG01, tmp) == FALSE) return FALSE;

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 detect mode. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="Value"> The value. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_DetectMode(U8 Value)
{
	U8 tmp;

	if(AD1008_Read(AD1008_REG02, &tmp) == FALSE) return FALSE;

	tmp &= 0xf3;
	tmp |= Value;

	if(AD1008_Write(AD1008_REG02, tmp) == FALSE) return FALSE;

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 LED display delay. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="Value">	The value. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_LedDisplayDelay(U8 Value)
{
	U8 tmp;

	if(AD1008_Read(AD1008_REG02, &tmp) == FALSE) return FALSE;

	tmp &= 0xfc;
	tmp |= Value;

	if(AD1008_Write(AD1008_REG02, tmp) == FALSE) return FALSE;

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	AD1008 sensitivity set. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <param name="channel">	The channel. </param>
/// <param name="Value">  	The value. </param>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_SensitivitySet(U16 channel, U8 Value)
{
	U8 tmp;
	U8 regAddr;

	regAddr = (U8)((channel&0xf00) >> 8);

	if(AD1008_Read(regAddr, &tmp) == FALSE) return FALSE;

	tmp &= (U8)(channel&0xff);

	if((channel&0xf) == 0xf) tmp |= (Value<<4);
	else tmp |= Value;

	if(AD1008_Write(regAddr, tmp) == FALSE) return FALSE;

	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
/// <summary>	Gets the AD1008 initialise. </summary>
///
/// <remarks>	Advanced Digital Chips Inc., 2012-12-21. </remarks>
///
/// <returns>	. </returns>
////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL AD1008_Init(void)
{
	*R_PAF4 |= F_PAF4_1_EIRQ1|F_PAF4_4_TWI_SCL|F_PAF4_5_TWI_SDA; 
	*R_EINTMOD = F_EINTMOD_1MOD_FEDGE;
	
	if(AD1008_SingleMulti(AD1008_SINGLE) == FALSE) {
		debugprintf("##Error : AD1008_SingleMulti Error!\r\n");
		return FALSE;
	}
	if(AD1008_OperatingMode(BF_Mode) == FALSE) {
		debugprintf("##Error : AD1008_OperatingMode Error!\r\n");
		return FALSE;
	}
	if(AD1008_LedDisplayType(LED_Select_ON) == FALSE) {
		debugprintf("##Error : AD1008_LedDisplayType Error!\r\n");
		return FALSE;
	}
	if(AD1008_LedDimming(LED_Dimming_0) == FALSE) {
		debugprintf("##Error : AD1008_LedDimming Error!\r\n");
		return FALSE;
	}
	if(AD1008_DetectMode(Detect_Mode_F3) == FALSE) {
		debugprintf("##Error : AD1008_DetectMode Error!\r\n");
		return FALSE;
	}
	if(AD1008_LedDisplayDelay(LED_Disp_1Sec) == FALSE) {
		debugprintf("##Error : AD1008_DetectMode Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH1_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH1 Sensitivity Setting Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH2_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH2 Sensitivity Setting Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH3_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH3 Sensitivity Setting Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH4_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH4 Sensitivity Setting Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH5_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH5 Sensitivity Setting Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH6_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH6 Sensitivity Setting Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH7_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH7 Sensitivity Setting Error!\r\n");
		return FALSE;
	}
	if(AD1008_SensitivitySet(AD1008_CH8_Mask, AD1008_SENSITIVITY) == FALSE) {
		debugprintf("##Error : CH8 Sensitivity Setting Error!\r\n");
		return FALSE;
	}

	return TRUE;

}
