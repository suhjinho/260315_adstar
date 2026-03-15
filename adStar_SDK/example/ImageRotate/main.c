#include "adstar.h"
#include "etc_driver/misc.h"
extern void boardinit();
extern void lcdon();

extern const unsigned char Letter_B_blue_icon_bmp[];
extern const unsigned int Letter_B_blue_icon_bmp_len ;
int main()
{

	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR Image View.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	crtc_clock_init();
	lcdon();

	SURFACE* frame = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
	
	setframebuffer(frame);	
	set_draw_target(frame);
	draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(100,100,100));
	
	SURFACE* surf = loadbmpp((U8*)Letter_B_blue_icon_bmp);
	SURFACE* surf2 = createsurface_from(surf,PIVOT_LEFT);
	SURFACE* surf3 = createsurface_from(surf,PIVOT_RIGHT);
	SURFACE* surf4 = createsurface_from(surf,PIVOT_180);
	SURFACE* surf5 = createsurface_from(surf,PIVOT_HFLIP);
	SURFACE* surf6 = createsurface_from(surf,PIVOT_VFLIP);
	SURFACE* surf7 = createsurface_from(surf,PIVOT_LEFT|PIVOT_VFLIP);
	SURFACE* surf8 = createsurface_from(surf,PIVOT_LEFT|PIVOT_HFLIP);
	SURFACE* surf9 = createsurface_from(surf,PIVOT_RIGHT|PIVOT_VFLIP);
	SURFACE* surf10 = createsurface_from(surf,PIVOT_RIGHT|PIVOT_HFLIP);
	draw_surface(surf,0,0);
	draw_surface(surf2,128,0);
	draw_surface(surf3,128*2,0);
	draw_surface(surf4,128*3,0);
	draw_surface(surf5,128*4,0);
	draw_surface(surf6,0,128);
	draw_surface(surf7,128*1,128);
	draw_surface(surf8,128*2,128);
	draw_surface(surf9,128*3,128);
	draw_surface(surf10,128*4,128);
	release_surface(surf);
	release_surface(surf2);
	release_surface(surf3);
	release_surface(surf4);
	release_surface(surf5);
	release_surface(surf6);
	release_surface(surf7);
	release_surface(surf8);
	release_surface(surf9);
	release_surface(surf10);
	while(1);
	
	return (0);
}
