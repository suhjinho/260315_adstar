#include "adstar.h"
#include "etc_driver/misc.h"
#include "resource.h"  
	
extern void boardinit();
extern void lcdon();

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
	draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(255,255,255));
	
	/*
		resource.h
		
		INCBIN(image1,"image1.bmp")    // image1.bmp ==> image1_data[], 
	                                                      //                           image1 size = image1_end - image1_data;

        INCBIN(image2,"image2.png")     // image2.png ==> image2_data[],
	                                                       //                          image2_size = image2_end - image2_data;		
	*/
	
	int image2_size = image2_end - image2_data;
	
	SURFACE* image1 = loadbmpp(image1_data);
	SURFACE* image2 = loadpngp(image2_data,image2_size);
	
	draw_surface(image1,100,100);
	draw_surface(image2,250,100);
	
	while(1);
	
	return (0);
}
