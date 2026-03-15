#ifndef __UIschedul_H__
#define __UIschedul_H__

#include "adStar.h"
/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_surface.h
 * Date : 2020-03-16
 * Author : Bo-Seop Kim
 * Description :
 ****************************************************************************/

#define UI_DRAWRECT  		0x01
#define UI_DRAWSURFACE 	0x02
#define UI_TEXTBITMAP 		0x03
	 
#define AFL_DRAW_SURFACE_RECT		afl_ui_push

struct _UI_EV
{
	SURFACE* surf;
	int x;
	int y;
	int img_x;
	int img_y;
	int img_w;
	int img_h;
	int event;
	EGL_HANDLE win;
};
void afl_ui_init(void);
void afl_ui_draw(void);
int afl_ui_check(void);
int afl_draw_surface_rect(EGL_HANDLE Window, SURFACE* surf, EGL_RECT *point );
int afl_draw_surface(EGL_HANDLE Window, SURFACE* surf, int x, int y);
int afl_draw_rectfill(EGL_HANDLE Window, int x, int y, int w, int h, EGL_COLOR color );
int afl_ui_pop(struct _UI_EV *pEV);
EGL_RECT afl_get_rect(int x, int y, int w, int h);
#endif
