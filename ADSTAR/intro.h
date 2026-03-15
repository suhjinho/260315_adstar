/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_button.c
 * Date : 2020-01-22
 * Author :Beom-Seok Kim
 * Description : Create button layer
 *						 Button callback
 *						 Button function
 ****************************************************************************/
  #pragma once
/****************************************************************************
 * Included Files
 ****************************************************************************/
 #include "common.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define MAX_FRAME			(11)		// ++smlee 20210605 메모리 문제로 30->11로 변경		// base + Frame
#define MAX_INTRO_IMG     	(2)			// ++smlee 20210605 메모리 문제로 30->2로 변경	// 25 Frame		//23
#define MAX_FILE_NAME 		(70)
/****************************************************************************
 * Global Variables
 ****************************************************************************/

/****************************************************************************
 * Function Implementations
 ***************************************************************************/
void afl_intro_init(void);
void afl_intro_img(char* file_name, int x, int y, int startTime, int endTime );
void afl_intro_release(void);
void afl_intro_start(int time);

/*
void intro_init(void);
void intro_start(void);
void intro_release(void);
*/
