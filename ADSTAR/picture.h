/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : d3_textbitmap.h
 * Date : 2020-06-02
 * Author : Bo-Seop Kim
 * Description :
 ****************************************************************************/
#ifndef __PICTURE_H____
#define __PICTURE_H____

  /****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "common.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
void create_versionpane(void);
void show_version(BOOL bShow);
void setup_versionpane(void);
void verstion_test(void);
void ShowVersion(int x, int y, char * text);
void ShowRev(int x, int y, char * text);
#endif
