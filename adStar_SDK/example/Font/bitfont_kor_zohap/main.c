#include "adstar.h"

extern void boardinit();
extern void lcdon();
int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR BMP Font View.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	crtc_clock_init();
	
	SURFACE* frame = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
	//*R_CRTCON |=1;
	lcdon();
	
	setframebuffer(frame);
	set_draw_target(frame);
	draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(100,100,100));
	
	EGL_FONT* font = create_bitfont ();
	egl_font_set_color(font, MAKE_COLORREF(255, 0, 0));
	bitfont_draw(font, 50, 10, "1234ABCDabcd가나다라마바사아차, 조합형 한글입니다.");
	bitfont_draw(font, 50, 40, "조합형 한글은 완성형 한글보다 적은 메모리를 사용합니다.");
	egl_font_set_color(font, MAKE_COLORREF(255, 255, 255));
	bitfont_draw(font, 50, 70, "1234ABCDabcd가나다라마바사아차");
	egl_font_set_color(font, MAKE_COLORREF(255, 255, 0));
	SURFACE* font_surf = bitfont_makesurface(font, "bf_makesurface 로 만들어진 문자열 이미지");
	draw_surface(font_surf, 50, 100);
	release_surface(font_surf);
	egl_font_set_color(font, MAKE_COLORREF(0, 255, 0));
	bitfont_draw_vleft(font, 50,300,"가로쓰기(왼쪽)");
	egl_font_set_color(font, MAKE_COLORREF(0, 255, 255));
	bitfont_draw_vright(font, 80,130,"가로쓰기(오른쪽)");
	int x=800;
	int x2=800;
	egl_font_set_color(font, MAKE_COLORREF(255, 255, 255));		
		

	while(1)
	{
		int len_pix = bitfont_draw(font, x,400,"안녕하세요! 반갑습니다.");
		int len_pix2 = bitfont_draw(font, x2,440,"안녕하세요! 반갑습니다.");
		delayms(100);
		draw_rectfill(x,400,len_pix*16,30,MAKE_COLORREF(100,100,100));
		draw_rectfill(0,440,len_pix2*16+x2,30,MAKE_COLORREF(100,100,100));

		x-=10;
		x2-=10;
		if(x+len_pix*16 < 0)
		{
			x=800;
		}
		
		if(x2+len_pix2*16 < 0)
		{
			x2=800;
		}
	}

	return 0;
}
