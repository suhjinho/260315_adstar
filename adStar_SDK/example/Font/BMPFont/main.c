#include "adstar.h"

void boardinit();
void lcdon();

int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR BMP Font View.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	FATFS fs;
	f_mount(DRIVE_NAND,&fs);
	f_chdrive(DRIVE_NAND);
	
	crtc_clock_init();
	
	SURFACE* frame = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
	lcdon();
	PRINTVAR(*R_PAF6);
	PRINTVAR(*R_PAF7);
	
	setframebuffer(frame);
	set_draw_target(frame);	
	draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(255,255,255));
	
	f_chdir("font");
	
	EGL_FONT* font = create_bmpfont("nanum_8bit_16px_han.fnt");
	egl_font_set_color(font, MAKE_COLORREF(100, 100, 100));
	bmpfont_settextencoding(font, NONE);
	bmpfont_setautokerning(font, true);
	
	EGL_FONT* font2 = create_bmpfont("batang_24.fnt");
	egl_font_set_color(font2, MAKE_COLORREF(255, 0, 0));
	bmpfont_settextencoding(font2, NONE);
	bmpfont_setautokerning(font2, true);
	
	bmpfont_draw(font, 50, 50, "0123ABCDabcdhig가나다라. 나눔체");
	egl_font_set_color(font, MAKE_COLORREF(0, 255, 0));
	bmpfont_draw(font, 50, 80, "0123ABCDabcdhig가나다라. 나눔체");
	
	bmpfont_draw(font2, 50, 120, "가나다라. 바탕체");
	bmpfont_draw_vleft(font2, 50,310,"가로쓰기(왼쪽)");
	bmpfont_draw_vright(font2, 100,150,"가로쓰기(오른쪽)");
	
	bmpfont_draw(font2, 150, 150, "Auto(true)Kerning:www");
	bmpfont_draw(font2, 150, 180, "Auto(true)Kerning:iii");
	bmpfont_setautokerning(font2, false);
	bmpfont_draw(font2, 150, 210, "Auto(true)Kerning:www");
	bmpfont_draw(font2, 150, 240, "Auto(true)Kerning:iii");
	bmpfont_setkerning(font2,-4);
	bmpfont_draw(font2, 150, 270, "Auto(false)+User Kerning(-4):iii");
		
	bmpfont_setkerning(font2,0);
	bmpfont_setautokerning(font2, true);
		
	SURFACE* fontsf = bmpfont_makesurface(font2,"bmfont_makesurface 로 만든 surface");

	int x=800;
	int x2=800;
	while(1)
	{
		draw_surface(fontsf,x2,350);
		int len_pix = bmpfont_draw(font2, x,400,"안녕하세요! 반갑습니다.");
		delayms(100);
		draw_rectfill(x2,350,fontsf->w,fontsf->h,MAKE_COLORREF(255,255,255));
		draw_rectfill(x,400,len_pix,24,MAKE_COLORREF(255,255,255));
		x-=10;
		if(x+len_pix < 0)
			x=800;
		x2-=20;
		if(x2+fontsf->w<0)
			x2=800;
		
	}
	while(1);
	return 0;
}
