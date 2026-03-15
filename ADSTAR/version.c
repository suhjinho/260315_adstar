/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : version.c
 * Date : 2020-09-11
 * Author : U-Hyun Cho
 * Description : Version setting and display
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "version.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define MAX_VERSION_STRING	5

/****************************************************************************
 * Global Variables
 ****************************************************************************/
static EGL_HANDLE g_hVersionPane;
static EGL_HANDLE g_hBuildPane;

static char g_sVersionSTM32[MAX_VERSION_STRING] = "-.--";
static char g_sVersionNFC[MAX_VERSION_STRING] = "-.--";
static char g_sVersionBAT[MAX_VERSION_STRING] = "1.02";
static char g_sBuildSTM32[MAX_VERSION_STRING] = "----";
static char g_sBuildNFC[MAX_VERSION_STRING] = "----";
static char g_sBuildBAT[MAX_VERSION_STRING] = "1001";

/****************************************************************************
* Function Implementations
 ****************************************************************************/

void create_versionpane(void)
{
    //g_hVersionPane = egl_create_picture(loadsurf("version_pane.suf"), 660, 62, 116, 108);
    g_hVersionPane = egl_create_picture(loadsurf("version_pane.suf"), 660, BOX_G_CONF_VACC_POS_Y-3, 116, 108);	//++bskim 230314 aline vacuum box
    egl_window_add_object(get_window_handle(WIN_IDX_TEST), g_hVersionPane);
}


void create_buildpane(void)
{
    //g_hBuildPane = egl_create_picture(loadsurf("build_pane.suf"), 660, 182, 116, 108);
    g_hBuildPane = egl_create_picture(loadsurf("build_pane.suf"), 660, BOX_G_CONF_TEST_POS_Y-3, 116, 108);
    egl_window_add_object(get_window_handle(WIN_IDX_TEST), g_hBuildPane);
}

void setup_versionpane(void)
{
    SURFACE *pTempSurf;
    SURFACE *pOldSurf = get_draw_target();
    SURFACE *pPaneSurf = loadsurf("version_pane.suf");

    set_draw_target(pPaneSurf);

    int y = 28;
    int m = 18;

    // GUI Version
    pTempSurf = get_string_image(VERSION_STRING, TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, y);
    release_surface(pTempSurf);
    y += m;
    // STM32 Version
    pTempSurf = get_string_image(get_version_STM32(), TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, y);
    release_surface(pTempSurf);
    y += m;
#if 1
    // NFC Version
    pTempSurf = get_string_image(get_version_NFC(), TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, y);
    release_surface(pTempSurf);
    y += m;
#endif
    // BAT Version
    pTempSurf = get_string_image(get_version_BAT(), TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, y);
    release_surface(pTempSurf);

    set_draw_target(pOldSurf);

    release_surface(egl_picture_set(g_hVersionPane, pPaneSurf));
    egl_show_object(g_hVersionPane, TRUE);
}

void setup_buildpane(void)
{
    SURFACE *pTempSurf;
    SURFACE *pOldSurf = get_draw_target();
    SURFACE *pPaneSurf = loadsurf("build_pane.suf");

    set_draw_target(pPaneSurf);

    // GUI Build No.
    pTempSurf = get_string_image(BUILD_STRING, TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, 28);
    release_surface(pTempSurf);
    // STM32 Version
    pTempSurf = get_string_image(get_build_STM32(), TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, 46);
    release_surface(pTempSurf);
    // NFC Version
    pTempSurf = get_string_image(get_build_NFC(), TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, 64);
    release_surface(pTempSurf);
    // BAT Version
    pTempSurf = get_string_image(get_build_BAT(), TEXT_15pt, 50, 12, ALIGN_RIGHT, TXT_COLOR_VIOLET);
    draw_surface(pTempSurf, 50, 82);
    release_surface(pTempSurf);

    set_draw_target(pOldSurf);

    release_surface(egl_picture_set(g_hBuildPane, pPaneSurf));
    egl_show_object(g_hBuildPane, FALSE);
}

void show_buildpane(BOOL bShow)
{
    egl_show_object(g_hBuildPane, bShow);
    egl_draw();
}

void set_version_STM32(char *version)
{
    memcpy(g_sVersionSTM32, version, 4);
    g_sVersionSTM32[4] = 0x00;
    debugprintf("STM32 Version : %s\r\n", g_sVersionSTM32);
}

void set_version_NFC(char *version)
{
    memcpy(g_sVersionNFC, version, 4);
    g_sVersionNFC[4] = 0x00;
}

char *get_version_STM32(void)
{
    return(g_sVersionSTM32);
}

char *get_version_NFC(void)
{
    return(g_sVersionNFC);
}

char *get_version_BAT(void)
{
    return(g_sVersionBAT);
}

void set_build_STM32(char *build)
{
    memcpy(g_sBuildSTM32, build, 4);
    g_sBuildSTM32[4] = 0x00;
}

void set_build_NFC(char *build)
{
    memcpy(g_sBuildNFC, build, 4);
    g_sBuildNFC[4] = 0x00;
}

char *get_build_STM32(void)
{
    return(g_sBuildSTM32);
}

char *get_build_NFC(void)
{
    return(g_sBuildNFC);
}

char *get_build_BAT(void)
{
    return(g_sBuildBAT);
}



