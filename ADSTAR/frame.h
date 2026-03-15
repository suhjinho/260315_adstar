/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : frame.h
 * Date : 2020-01-15
 * Author : U-Hyun Cho
 * Description : frame layer implementation
 *                      This module is responsible for analyzing frame
 *                      perform commnucation protocol by analyzed packet
****************************************************************************/

/****************************************************************************
* Pre-processor Definitions
****************************************************************************/
#define MAX_CODE						3			// max size of code
#define CALIBRATION_ACK			'Z'		// header for init ack
#define HD_ACK					'C'		// header for ack
#define HD_ERROR				'B'		// header for error
#define NFC_ACK					'D'		// header for nfc
#define FOOT_SWITCH				'U'		// header for foot switch
#define PUMP_STATE				'Q'		// header for PUMP
#define SYSTEM_ERROR			'E'
#define PRESSURE_ADC			'P'		// header for Pressure Calibration ADC
#define ANIMATION_STATUS		'A'
#define SYRINGE_STATUS			'M'		// header for SYRINGE
#define ENCODER_VALUE			'S'		// header for encoder value
#define TEST_MODE_ACK			'T'
#define VERSION_NOTIFY			'V'		// header for version notification
/****************************************************************************
* Function Prototypes
****************************************************************************/
void frame_layer(char *pFrame, int nLen);
