#ifndef __FONT_H__
#define __FONT_H__

#include "adStar.h"

#define YELLOW 	MAKE_COLORREF(255,228,0)
#define RED 		MAKE_COLORREF(255,0,0)
#define GREEN 	MAKE_COLORREF(47,157,39)
#define BLUE		MAKE_COLORREF(0,84,255)
#define BLACK		MAKE_COLORREF(0,0,0)
#define WHITE		MAKE_COLORREF(255,255,255)
#define GRAY		MAKE_COLORREF(140,140,140)

//void afl_font_intit(void);
//void afl_draw_text(EGL_FONT* font , char* text, int x, int y, EGL_COLOR color);
void afl_draw_text(char* font_name , char* text, int x, int y, EGL_COLOR color);
void afl_surfacefont_inframe(char* font_name  , char* text, EGL_COLOR color, int dx, int dy, int dw, int dh);
void afl_draw_text_center(char* font_name , char* text , EGL_COLOR color, int dx, int dy, int dw, int dh);
#endif
