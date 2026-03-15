/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : d4_picture.c
 * Date : 2020-01-14
 * Author : Bo-Seop Kim
 * Description : Picture objact function
 *
 ****************************************************************************/

 /****************************************************************************
 * Included Files
 ****************************************************************************/
#include "picture.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

 
/****************************************************************************
 * Global Variables
 ****************************************************************************/
SURFACE* g_version_suf;
EGL_HANDLE g_version_win =NULL;
SURFACE* g_rev_suf;
EGL_HANDLE g_rev_win =NULL;

/*
void version_font()
{
	int index = 0;
	char file[MAX_FILE_NAME];
	
	for(index = 0; index < 10; index++)
	{
		sprintf(file, "txt_30pt_%d.suf", index);
		g_num_surface32[index] = loadsurf(file);
		sprintf(file, "txt_24pt_%d.suf", index);
		g_num_surface24[index] = loadsurf(file);
		sprintf(file, "txt_15pt_%d.suf", index);
		g_num_surface15[index] = loadsurf(file);
		sprintf(file, "txt_30pt_%d_sub.suf", index);
		g_num_sub[index] = loadsurf(file);
	}
}
*/
	
void ShowVersion(int x, int y, char * text)
{
    int count = 15;
    SURFACE *pNormalText = get_version_surface(text, count);

    if(g_version_win == NULL)
    {
        g_version_win = egl_create_picture(pNormalText, x, y, count*8, 16);
        egl_window_add_object(get_window_handle(WIN_IDX_PARAMETER), g_version_win);
    }
    else
        release_surface(egl_picture_set(g_version_win, pNormalText));
}

void ShowRev(int x, int y, char * text)
{
    int count = 15;
    SURFACE *pNormalText = get_version_surface(text, count);

    if(g_rev_win == NULL)
    {
        g_rev_win = egl_create_picture(pNormalText, x, y, count*8, 16);
        egl_window_add_object(get_window_handle(WIN_IDX_PARAMETER), g_rev_win);
    }
    else
        release_surface(egl_picture_set(g_rev_win, pNormalText));
}


