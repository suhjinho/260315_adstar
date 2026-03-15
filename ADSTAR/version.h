/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : version.h
 * Date : 2020-09-11
 * Author : U-Hyun Cho
 * Description : Version setting and display
 *
 ****************************************************************************/

#ifndef __VERSION_H____
#define __VERSION_H____

#pragma once
 
/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "common.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#ifdef EMC_TEST_MODE
 #define VERSION_STRING	"EMC"
 #define BUILD_STRING	"402"	// EMC build number 
#define FW_MAJOR_VERSION	9
#define FW_MINOR_VERSION	00
#define FW_BUILD_NUMBER	413
#else 
 #define VERSION_STRING	"2.1"
 #define BUILD_STRING	"453"	// starts from svn revision 401.
#define FW_MAJOR_VERSION	2
#define FW_MINOR_VERSION	1
#define FW_BUILD_NUMBER	453
#endif /* end EMC_TEST_MODE */	
 
/****************************************************************************
 * Global Definitions
 ****************************************************************************/

/****************************************************************************
  * Funtion Prototypes
 ****************************************************************************/
 

void create_buildpane(void);

void setup_buildpane(void);
void show_buildpane(BOOL bShow);
void set_version_STM32(char *version);
void set_version_NFC(char *version);
char *get_version_STM32(void);
char *get_version_NFC(void);
char *get_version_BAT(void);
void set_build_STM32(char *build);
void set_build_NFC(char *build);
char *get_build_STM32(void);
char *get_build_NFC(void);
char *get_build_BAT(void);

#endif
