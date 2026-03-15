/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : afl_surface.c
 * Date : 2020-03-16
 * Author : Bo-Seop Kim
 * Description : UI draw event processing
 *
 ****************************************************************************/

 /****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "afl_surface.h"
#include "derma_injector.h"
 
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
 
/****************************************************************************
 * Global Variables
 ****************************************************************************/
struct _UI_EV g_u_ev[MAX_QUEUE];
struct _UI_EV* Puev;
static int g_ev_front;
static int g_ev_rear;
static int g_ev_cnt;

/****************************************************************************
 * Function Implementations
 ****************************************************************************/

int afl_draw_surface(EGL_HANDLE Window, SURFACE* surf, int x, int y)			//Textbitmap이 깨지는 문제로 인하여 Baselevel 처리 보류
{
	if (Window == egl_window_get_active())
	{
		draw_surface(surf, x, y);
		
		return RET_OK;
	}
	else
		return RET_ERROR;
}

int afl_draw_rectfill(EGL_HANDLE window, int x, int y, int w, int h, EGL_COLOR color )	//차후 개선
{
	if (window == egl_window_get_active())
	{
		draw_rectfill(x, y, w, h, color); //background color
		
		return RET_OK;
	}
	else
		return RET_ERROR;
}
 
int afl_draw_surface_rect(EGL_HANDLE window, SURFACE* surf, EGL_RECT *point)
{
	if (window == egl_window_get_active())
	{
		draw_surface_rect(surf, point->x, point->y, point->x, point->y, point->w, point->h);
		return RET_OK;
	}
	else
		return RET_ERROR;
}
 
void afl_ui_draw(void)
{
	struct _UI_EV g_u_ev;
	if(afl_ui_check())
	{
		if(afl_ui_pop(&g_u_ev) == 0)
		{
			switch(g_u_ev.event)
			{
				case UI_DRAWRECT:
					// draw_surface_rect(g_u_ev.surf, g_u_ev.x, g_u_ev.y, g_u_ev.img_x, g_u_ev.img_y, g_u_ev.img_w, g_u_ev.img_h);
				break;
				case UI_DRAWSURFACE:
					if (g_u_ev.win == egl_window_get_active())
						{
							// draw_surface(g_u_ev.surf, g_u_ev.x, g_u_ev.y);
						}
				case UI_TEXTBITMAP:
					// draw_surface(g_u_ev.surf, g_u_ev.x, g_u_ev.y);
					release_surface(g_u_ev.surf);
					
				default:
				break;
			}
		}
	}
}

EGL_RECT afl_get_rect(int x, int y, int w, int h)
{
	EGL_RECT point;
	point.x 	= x;
	point.y 	= y;
	point.w = w;
	point.h	= h;
	
	return point;
}

// int afl_draw_surface_rect(SURFACE* surf, int x, int y,  int img_x, int img_y, int img_w, int img_h)
// {
	// if (g_ev_cnt < MAX_QUEUE)
	// {
		// Puev 				= &g_u_ev[g_ev_front++];
		// g_ev_front 		%= MAX_QUEUE;
		// Puev->surf		=	surf;
		// Puev->x			=	x;
		// Puev->y			=	y;
		// Puev->img_x	=	img_x;
		// Puev->img_y	=	img_y;
		// Puev->img_w	=	img_w;
		// Puev->img_h	=	img_h;
		// Puev->event	=	UI_DRAWRECT;
		// g_ev_cnt++;
		
		// return RET_OK;
	// }
	// else
		// return RET_ERROR;
// }

int afl_ui_pop(struct _UI_EV *pEV)
{
	struct _UI_EV* Puev;
	if (g_ev_cnt > 0)
	{
		Puev 						= &g_u_ev[g_ev_rear++];
		g_ev_rear 				%= MAX_QUEUE;
		pEV->win					=	Puev->win;
		pEV->surf				=	Puev->surf;
		pEV->x						=	Puev->x;
		pEV->y						=	Puev->y;
		pEV->img_x				=	Puev->img_x;
		pEV->img_y				=	Puev->img_y;
		pEV->img_w				=	Puev->img_w;
		pEV->img_h				=	Puev->img_h;
		pEV->event				=	Puev->event;
		pEV->win					= 	Puev->win;
		g_ev_cnt--;
		return RET_OK;
	}
	else
		return RET_ERROR;
}

void afl_ui_init()
{
	g_ev_front 	= 0;
	g_ev_rear 	= 0;
	g_ev_cnt 		= 0;
}

int afl_ui_check()
{
	return g_ev_cnt;
}


 /****************************************************************************
 * 이하 테스트 코드
 ****************************************************************************/

// int afl_draw_surface_base(EGL_HANDLE window, SURFACE* surf, int x, int y)
// {
	// if (g_ev_cnt < MAX_QUEUE)
	// {
		// Puev = &g_u_ev[g_ev_front++];
		// g_ev_front %= MAX_QUEUE;
		// Puev->surf		=surf;
		// Puev->x			=x;
		// Puev->y			=y;
		// Puev->event	=UI_DRAWSURFACE;
		// Puev->win		= window;
		// g_ev_cnt++;
		
		// return RET_OK;
	// }
	// else
		// return RET_ERROR;
// }
