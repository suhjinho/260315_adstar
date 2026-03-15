/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : uart_link.h
 * Date : 2020-01-14
 * Author : U-Hyun Cho
 * Description : UART link layer implementation
 *                      This module is responsible for receiving uart data.
 *                      Identifies the frame from the received raw data
 *                      and ensures the data integrity.
 *                      Transfer the separated frames to the upper layer.
 ****************************************************************************/

#pragma once

/****************************************************************************
* Pre-processor Definitions
****************************************************************************/
#include "Adstar.h"
#include "common.h"

#define MAX_COMPORT			2					// number of comport
#define CONSOLE_PORT			0					// UART port for console
#define COMM_PORT				1					// UART port for communication (EVM=3, D3=1)

#define MAX_UART_BUF			256				// max UART raw buffer bytes
#define MAX_UART_FRAME		256				// max data frame size
#define STX								0x02				// Start of TeXt
#define ETX								0x03				// End of TeXt
#define ST_LL_INITIAL				0					// LL initial state 
#define ST_LL_FRAME				1					// LL frame state

typedef struct
{
    BYTE	bRxBuf[MAX_UART_BUF];			// UART raw buffer
    char		bFrame[MAX_UART_FRAME + 1];	// one frame buffer to hold it temporarily
    int		nReceived ;									// current received buffer count
    int		nLLState;										// link layer state
} sUART;

/****************************************************************************
* Function Prototypes
****************************************************************************/
void init_link_layer(void);
void uart_link_layer(void);
BOOL sendUartCmd(char *pCmd, int nLen);
void enter_cli(char* str);

