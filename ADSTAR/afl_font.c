/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_font.c
 * Date : 2020-01-22
 * Author :Beom-Seok Kim
 * Description :
 *
 ****************************************************************************/
 
 /****************************************************************************
 * Included Files
 ****************************************************************************/
#include "afl_font.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
 
/****************************************************************************
 * Global Variables
 ****************************************************************************/

/****************************************************************************
 * Function Implementations
 ****************************************************************************/	
//Draw text with font applie
void afl_draw_text(char* font_name , char* text, int x, int y, EGL_COLOR color)
{
	EGL_FONT* font ; 
	font = create_bmpfont(font_name);					//Load font file
	egl_font_set_color(font, color);							//Set font color 
	bmpfont_setautokerning(font, TRUE);				//Make letter spacing the same
	bmpfont_draw(font , x, y, text);							
}
//Draw font text to fit size
void afl_surfacefont_inframe(char* font_name  , char* text, EGL_COLOR color, int dx, int dy, int dw, int dh) 
{
	EGL_FONT* font ; 
	font = create_bmpfont(font_name);							//Load font file
	egl_font_set_color(font, color);									//Set font color
	SURFACE* img = bmpfont_makesurface(font, text);	//Make text into an image
	draw_surface_scale(img, dx, dy, dw, dh);				//draw it to size
	release_surface(img);
}
//Draw to center the range
void afl_draw_text_center(char* font_name , char* text , EGL_COLOR color, int dx, int dy, int dw, int dh)
{
	register int length_w;
	EGL_FONT* font ; 
	font = create_bmpfont(font_name);							//Load font file
	egl_font_set_color(font, color);									//Set font color
	bmpfont_setautokerning(font, TRUE);						//Make letter spacing the same
	length_w = text_width(font , text);								//Find the total length of a string
	if(dw <= length_w)
	{
		afl_surfacefont_inframe(font_name , text, color,  dx,  dy,  dw,  dh);		//If the length of the string is longer than the range
	}
	else
	{
		register int x;
		x = dx+(dw - length_w)/2 ;
		bmpfont_draw(font , x, dy, text);
	}
}
/****************************************************************************************************************************/
