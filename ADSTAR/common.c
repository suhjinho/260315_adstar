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
/****************************************************************************
* Included Files
****************************************************************************/
#include "common.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/****************************************************************************
 * Global Variables
 ****************************************************************************/
int g_nCalMode = MODE_VAC_CAL;
int g_d4_debug_level = 0;
int g_dual_order = 0;

sFWVerInfo g_version_info[BDTYPE_MAX];  // added by Ken @ 20241217
	
sErrorStatus _g_Error_status = {0};
extern _dual_status dual_status;

int g_nParamDefault[MAX_PARAM] =
{
    // Trigger Count          Backlash Distance      AutoDose Interval        Pump Restart
    1,                       2500,                  1600,                     300,
    
    // Trigger Count          Rest Time             RF Pump Restart Time
    1,                       	200,                   	1000,
    
	//Vacuum Trigger ADC		Vacuum Trigger Time
    50,                   			200,                

	 // Dual Enable            Dual Order                   
    1,                      			 0,                 

	 //Dual Interval1  			Dual Interval2  		Dual Interval3  
	 200,                         200,				0,
	    
    //  Pump Restart Time1			//pump restart time 2			//pump restart time 3
    1000,								1000,							1000,


	//Overcurrent ADC Threshold    Overcurrent Time Threshold    	Overheat Fault Threshold
    1000,                           	300,                         	50
};

int g_nParam[MAX_PARAM] =
{
    // Trigger Count          Backlash Distance      AutoDose Interval        Pump Restart
    1,                       2500,                  1600,                     300,
    
    // Trigger Count          Rest Time             RF Pump Restart Time
    1,                       	200,                   	1000,
    
	//Vacuum Trigger ADC		Vacuum Trigger Time
    50,                   				200,                

	 // Dual Enable            Dual Order                   
    1,                      		 0,                 

	 //Dual Interval1  			Dual Interval2  		Dual Interval3  
	    200,                      200,				0,
	    
    //  Pump Restart Time1			//pump restart time 2			//pump restart time 3
    1000,								1000,							1000,


	//Overcurrent ADC Threshold    Overcurrent Time Threshold    	Overheat Fault Threshold
    1000,                           	300,                         	50
};

int g_nParam_temp[MAX_PARAM] =
{
    // Trigger Count          Backlash Distance      AutoDose Interval        Pump Restart
    1,                       2500,                  1600,                     300,
    
    // Trigger Count          Rest Time             RF Pump Restart Time
    1,                       	200,                   	1000,
    
	//Vacuum Trigger ADC		Vacuum Trigger Time
    50,                   			200,                

	 // Dual Enable            Dual Order                   
    1,                      	 0,                 

	 //Dual Interval1  			Dual Interval2  		Dual Interval3  
	    200,                      200,				0,
	    
    //  Pump Restart Time1			//pump restart time 2			//pump restart time 3
    1000,								1000,							1000,


	//Overcurrent ADC Threshold    Overcurrent Time Threshold    	Overheat Fault Threshold
    1000,                           	300,                         	50
};


int g_nParamMinMax[2][MAX_PARAM] =
{
    {
		// Trigger Count		  Backlash Distance 	 AutoDose Interval		  Pump Restart
		1,						 200,					1000,					  300,
		
		// Trigger Count		  Rest Time 			RF Pump Restart Time
		1,							200,					1000,
		
		//Vacuum Trigger ADC		Vacuum Trigger Time
		10, 							200,				 
		
		 // Dual Enable 		   Dual Order					
		0,							 0, 				
		
		 //Dual Interval1			Dual Interval2			Dual Interval3	
			200,					   		200,							0,
			
		//	Pump Restart Time1			//pump restart time 2			//pump restart time 3
		1000,								1000,							1000,
		
		
		//Overcurrent ADC Threshold    Overcurrent Time Threshold		Overheat Fault Threshold
		1000,								100,							40

    },
    {
		// Trigger Count		  Backlash Distance 	 AutoDose Interval		  Pump Restart
		10,						 5000,					2000,					  1000,
		
		// Trigger Count		  Rest Time 			RF Pump Restart Time
		10,							1000,					5000,
		
		//Vacuum Trigger ADC		Vacuum Trigger Time
		50, 							2000,				 
		
		 // Dual Enable 		   Dual Order					
		1,							 2, 				
		
		 //Dual Interval1			Dual Interval2			Dual Interval3	
			9000,					   9000,							0,
			
		//	Pump Restart Time1			//pump restart time 2			//pump restart time 3
		9000,								9000,							9000,
		
		
		//Overcurrent ADC Threshold    Overcurrent Time Threshold		Overheat Fault Threshold
		2000,								1000,							99

    }
};

int g_calibration_default[2][MAX_LEVEL] =
{
    //1LV ,  2LV,		3LV,		4LV,		5LV,		6LV,		7LV,		8LV,		9LV		10LV
    {148, 	125, 		94, 		83, 		67, 		50, 		42, 		33, 		32, 		0},	//Valve Open Time, Period 400ms
    {0, 		0, 		0, 		0, 		0, 		0, 		0, 		0, 		0, 		0}
};

int g_calibration_tbl[2][MAX_LEVEL]=
{
    //1LV ,  2LV,		3LV,		4LV,		5LV,		6LV,		7LV,		8LV,		9LV		10LV
    {148, 	125, 		94, 		83, 		67, 		50, 		42, 		33, 		32, 		0},
    {0, 		0, 		0, 		0, 		0, 		0, 		0, 		0, 		0, 		0}	// -99 ~ 99
};

/****************************************************************************
 * Function Implementations
 ****************************************************************************/
void set_sys_param(int iIndex, int iValue)
{
	switch(iIndex)
	{
		
		case H_IDX_INJECT_TRIGGER_CNT:											// Injection - Trigger Count						
		case H_IDX_BACKLASH_DISTANCE:											// Injection - Backlash Distance					
		case H_IDX_AUTODOSE_INTERVAL:											// Injection - Auto Dose Interval			
		case H_IDX_INJECT_RESTART_TIME:										// Injection - Pump Restart Time        
		case H_IDX_RF_TRIGGER_CNT:												// RF - Trigger Count
		case H_IDX_RF_REST_TIME:													// RF - Rest Time			
		case H_IDX_RF_RESTART_TIME:												// RF - Restart Time
		case H_IDX_VACUUM_ADC:							
		case H_IDX_VACUUM_TIME:								
		case H_IDX_DUAL_ENABLE:														// Dual - Enable
		case H_IDX_DUAL_ORDER:														// Dual - order
		case H_IDX_DUAL_INTERVAL1:													// Dual - interval 0
		case H_IDX_DUAL_INTERVAL2:													// Dual - interval 1			//rf order
		case H_IDX_DUAL_RESTART1:													// Dual - Restart 0
		case H_IDX_DUAL_RESTART2:													// Dual - Restart 1
		case H_IDX_DUAL_RESTART3:													// Dual - Restart 2
		case H_IDX_HP_OVERCURRENT_ADC:										// HP - Overcurrent ADC
		case H_IDX_HP_OVERCURRENT_TIME:										// HP - Overcurrent Time
		case H_IDX_TEMP_OVERHEAT:												// TEMP - Overheat
			g_nParam[iIndex] = iValue;
			break;
		default:
			break;
	}
    
    //debugprintf("%d, %d\r\n",iIndex, iValue);
}

int get_sys_param(int H_Type)
{	
	switch(H_Type)
	{
		case H_TYPE_DUAL_INTERVAL:
			return g_nParam[H_IDX_DUAL_INTERVAL1 + g_nParam_temp[H_IDX_DUAL_ORDER]]; // dual_status.order 0 ~ 2 
			break;
			
		case H_TYPE_DUAL_RESTART:
			return g_nParam[H_IDX_DUAL_RESTART1 + g_nParam_temp[H_IDX_DUAL_ORDER]];
			break;
			
		case H_TYPE_HP_OVERCURRENT_ADC:
			return g_nParam[H_IDX_HP_OVERCURRENT_ADC];
			break;
		
		case H_TYPE_HP_OVERCURRENT_TIME:
			return g_nParam[H_IDX_HP_OVERCURRENT_TIME];
			break;

		case H_TYPE_TEMP_OVERHEAT:
			return g_nParam[H_IDX_TEMP_OVERHEAT];
			break;

		default:
			return g_nParam[H_Type];	// 0 ~ 10
			break;
	}
}

int get_sys_param_temp(int H_Type)
{	
	switch(H_Type)
	{
		case H_TYPE_DUAL_INTERVAL:
			return g_nParam_temp[H_IDX_DUAL_INTERVAL1 + g_nParam_temp[H_IDX_DUAL_ORDER]]; // dual_status.order 0 ~ 2 
			break;
			
		case H_TYPE_DUAL_RESTART:
			return g_nParam_temp[H_IDX_DUAL_RESTART1 + g_nParam_temp[H_IDX_DUAL_ORDER]];
			break;
			
		case H_TYPE_HP_OVERCURRENT_ADC:
			return g_nParam_temp[H_IDX_HP_OVERCURRENT_ADC];
			break;
		
		case H_TYPE_HP_OVERCURRENT_TIME:
			return g_nParam_temp[H_IDX_HP_OVERCURRENT_TIME];
			break;

		case H_TYPE_TEMP_OVERHEAT:
			return g_nParam_temp[H_IDX_TEMP_OVERHEAT];
			break;

		default:
			return g_nParam_temp[H_Type];	// 0 ~ 10
			break;
	}
}

int get_sys_paramAll(int H_Index)
{	
	return g_nParam[H_Index];
}



void reset_sys_param()
{
    memcpy(g_nParam, g_nParamDefault, sizeof(g_nParam));
}

void reset_calibration_tbl(int nCalMode)
{
    memcpy(&g_calibration_tbl[nCalMode], &g_calibration_default[nCalMode], sizeof(int) * MAX_LEVEL);
}

void set_calibration_tbl(int nCalMode, int nLv, int iValue)
{
    g_calibration_tbl[nCalMode][nLv] = iValue;
}

int get_calibration_tbl(int nCalMode, int nLv)
{
    return g_calibration_tbl[nCalMode][nLv];
}

