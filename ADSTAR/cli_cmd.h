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

 


 /****************************************************************************
 * Function Prototypes
 ****************************************************************************/
int send_cli_cmd(char *cmdline, char** argv);
