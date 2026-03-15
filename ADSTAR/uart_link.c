/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : uart_link.c
 * Date : 2020-01-14
 * Author : U-Hyun Cho
 * Description : UART link layer implementation
 *                      This module is responsible for receiving uart data.
 *                      Identifies the frame from the received raw data
 *                      and ensures the data integrity.
 *                      Transfer the separated frames to the upper layer.
 ****************************************************************************/

/****************************************************************************
* Included Files
****************************************************************************/
#include "uart_link.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
//#define FEATURE_ECHO_TEST

/****************************************************************************
 * Global Variables
 ****************************************************************************/
sUART gUART[MAX_COMPORT];
//extern _suction_data d4_pressure_offset; //++bskim delete

/****************************************************************************
 * Function Implementations
 ****************************************************************************/
// Implmentation of UART link layer
void init_link_layer(void)
{
    int i;

    for(i = 0; i < MAX_COMPORT; i++)
    {
        gUART[i].nReceived 	= 0;
        gUART[i].nLLState 		= ST_LL_INITIAL;
    }
}

void uart_link_layer(void)
{
    int nPort ;

    for(nPort = 0 ; nPort < MAX_COMPORT; nPort++)
    {
        sUART *pUART = &gUART[nPort];

        int nRx_Len = uart_getdata(nPort, pUART->bRxBuf, MAX_UART_BUF);	// get data from UART and hold it to raw buffer

        if(nRx_Len > 0)	// if data received, find frame and deliver to higher layer
        {
            int i;

            for(i = 0; i < nRx_Len; i++)
            {
                BYTE bBuf = pUART->bRxBuf[i];

                if(nPort == CONSOLE_PORT)		// CONSOLE_PORT link layer for CLI
                {
                    switch(pUART->nLLState)
                    {
                        case ST_LL_INITIAL:	// find STX
                            if(bBuf == 0x1A)
                            {
                                // enter CLI mode
                                pUART->nLLState = ST_LL_FRAME;		// begin to receive frame
                                pUART->nReceived = 0;
                                uart_putdata(nPort, "CLI>", 4);

                            }
                            else if(bBuf == 0x18)
                            {
                                save_frame();
                                pUART->nReceived = 0;
                            }
                            break;

                        case ST_LL_FRAME:	// accumulate data until meet CR
                            if(bBuf == 0x0D)	// when CR, end of frame
                            {
                                char *argv[MAX_CLI_ARGC] = {0, };
                                pUART->bFrame[pUART->nReceived] = 0x00;	// NULL
                                //debugprintf("CLI Link Layer>>Command Received %s\r\n", pUART->bFrame);
                                //uart_putdata(CONSOLE_PORT, "\r\n", 2);
                                if(send_cli_cmd(pUART->bFrame, argv) == -100)
                                    pUART->nLLState = ST_LL_INITIAL;	// go to receive next command
                                else
                                {
                                    pUART->nReceived = 0;
                                    uart_putdata(nPort, "CLI>", 4);
                                }
                            }
                            else if(bBuf == '\b')	// processing backspace
                            {
                                if(pUART->nReceived > 0)
                                {
                                    pUART->nReceived--;
                                    uart_putdata(CONSOLE_PORT, "\b \b", 3);
                                }
                            }
                            else
                            {
                                if(pUART->nReceived < MAX_UART_FRAME)
                                {
                                    uart_putdata(CONSOLE_PORT, &bBuf, 1);
                                    pUART->bFrame[pUART->nReceived++] = bBuf;	// accumulate received data, caution : frame buffer type is char
                                }
                            }
                            break;
                    }
                }	// CONSOLE_PORT link layer
                else
                {
                    // COMM_PORT link layer
                    // link layer state machine
                    switch(pUART->nLLState)
                    {
                        case ST_LL_INITIAL:	// find STX
                            if(bBuf == STX)
                            {
                                pUART->nLLState = ST_LL_FRAME;		// begin to receive frame
                                pUART->nReceived = 0;
                            }
                            break;

                        case ST_LL_FRAME:	// accumulate data until meet ETX
                            if(bBuf == STX)
                            {
                                pUART->nReceived = 0;
                            }
                            else if(bBuf == ETX)	// when ETX, frame end
                            {
//                                debug_console(2, "Link Layer>>Frame Received %d Bytes\r\n", pUART->nReceived);
                               	// debugprintf("Link Layer>>Frame Received %d Bytes\r\n", pUART->nReceived);
								 debugprintf("Link Layer>>Frame Received %d Bytes\r\n", pUART->nReceived);
                                // send to higer layer using callabck or event to analyze packet
                                frame_layer(pUART->bFrame, pUART->nReceived);

#ifdef FEATURE_ECHO_TEST
                                uart_putdata(nPort, pUART->bFrame, pUART->nReceived);		// test echo
#endif
                                pUART->nLLState = ST_LL_INITIAL;	// go to receive next frame
                            }
                            else
                            {
                                pUART->bFrame[pUART->nReceived++] = bBuf;	// accumulate received data, caution : frame buffer type is char

                                // process overflow error
                                if(pUART->nReceived >= MAX_UART_FRAME)
                                {
                                    //debug_console(4, "warning: Link Layer>>Frame Length Error!\r\n");
                                    pUART->nLLState = ST_LL_INITIAL;
                                }
                            }
                            break;
                    }
                }	// COMM_PORT link layer
            }
        }
    }
}

// link layer data send routine
BOOL sendUartCmd(char *pCmd, int nLen)
{
    BOOL bRet;
    int i;
    int len = 0;

    U8 buf[MAX_UART_FRAME];

    buf[len++] = STX;
	
    for(i = 0; i < nLen; i++)
        buf[len++] = pCmd[i];
    buf[len++] = ETX;
	debugprintf("%s, %d\r\n", pCmd, len);
    bRet = uart_putdata(COMM_PORT, buf,  len);
	
	
	
    if(g_d4_debug_level > 1 && g_d4_debug_level < 6)
    {
        debugprintf("AdStar---> STM415\r\n Data:");
        uart_putdata(CONSOLE_PORT, buf,  len);
        debugprintf("\r\n");
    }
    else if(g_d4_debug_level == 7)
    {
        debugprintf("AdStar---> STM415\r\n Data:");
        uart_putdata(CONSOLE_PORT, buf,  len);
        debugprintf("\r\n");
    }
    return bRet;
}
