/******************************************************************************
 Copyright (C) 2011      Advanced Digital Chips Inc. 
						http://www.adc.co.kr
 Author : Software Team.

******************************************************************************/
#include "main.h"
#define DEMO_VERSION "2.0" 
/*
history
2.0 : modified in SDK 2.0. 
1.1 : marquee added
1.0 : voice recorder added
*/

//#define DEMO_STK_v3  

extern void boardinit();
extern void lcdon();

extern void image_view();
extern void video_view();
extern void intro_main();
extern void AD1008_main();

extern bool get_touchxy(int* x, int* y);


static RECT mp3_rect={50,150,128,128};
static RECT control_rect={200,150,128,128};
static RECT exploer_rect={350,150,128,128};
static RECT paint_rect={500,150,128,128};
static RECT weather_rect={650,150,128,128};
static RECT mic_rect={50,150,128,128};

WAVE* wav_fail;
WAVE* wav_ok;
WAVE* wav_touch;
WAVE* wav_systemon;
WAVE* wav_key;         

static volatile bool bcontrol_mode=false;
static volatile int control_mode_frame=0;
static volatile int enabled_sub_item=0;

SURFACE* surf_home ;
EGL_FONT* g_pFont;
EGL_FONT* g_pFontHan;

void snd_key()
{
	sound_stop(wav_key);
	sound_play(wav_key);
}

void snd_fail()
{
	sound_stop(wav_fail);
	sound_play(wav_fail);
}
void snd_ok()
{
	sound_stop(wav_ok);
	sound_play(wav_ok);
}
void snd_touch()
{
	sound_stop(wav_touch);
	sound_play(wav_touch);
}
void snd_systemon()
{
	sound_stop(wav_systemon);
	sound_play(wav_systemon);
}


bool check_collision(int startx, int starty,int endx, int endy,int x, int y)
{
	if((startx < x) &&  (endx>x))
	{
		if((starty < y) &&  (endy>y))
		{
			return true;
		}
	}
	return false;
}
bool check_collisionrect(RECT* pRect,int x, int y)
{
	int endx = pRect->x + pRect->w;
	int endy = pRect->y + pRect->h;
	int startx = pRect->x;
	int starty = pRect->y;
	return check_collision(startx, starty,endx, endy,x, y);
}

static int proc_key()
{
	char ch;
	int x,y;
	if(get_touchxy(&x,&y))
	{
		debugprintf("X:%03d, Y:%03d \r\n",x,y);
		if(check_collisionrect(&mic_rect,x,y))	
		{
			snd_ok();
			soundrec_run();
		}
		else if(check_collisionrect(&mp3_rect,x,y))	
		{
			snd_ok();
			mp3run();
		}
		else if(check_collisionrect(&control_rect,x,y))	
		{
			snd_ok();
			if(bcontrol_mode)
			{
				if(control_mode_frame>40)
				{
					debugstring("closed\r\n");
					bcontrol_mode=false;
				}
			}
			else
			{
				debugstring("Opened\r\n");
				control_mode_frame=0;
				bcontrol_mode=true;
			}
		}
		else if(check_collisionrect(&exploer_rect,x,y))	
		{
			snd_ok();
			filebrowser();
		}
		else if(check_collisionrect(&paint_rect,x,y))	
		{
			snd_ok();
			paint_run();
		}
		else if(check_collisionrect(&weather_rect,x,y))	
		{
			snd_ok();
			weather_run();
		}
		if(bcontrol_mode)
		{
			if(check_collision(0,300,500,400,x,y))
			{
				snd_ok();
				enabled_sub_item=x/100;				
			}
		}
	}
	if(uart_getch(0,&ch))
	{
		if(ch=='1')
		{
			snd_ok();
			mp3run();
		}
		else if(ch=='2')
		{
			snd_ok();
			if(bcontrol_mode)
			{
				if(control_mode_frame>40)
				{
					debugstring("closed\r\n");
					bcontrol_mode=false;
				}
			}
			else
			{
				debugstring("Opened\r\n");
				control_mode_frame=0;
				bcontrol_mode=true;
			}
		}
		else if(ch=='3')
		{
			snd_ok();
			filebrowser();			
		}
		else if(ch=='4')
		{
			snd_ok();
			paint_run();			
		}
		else if(ch=='5')
		{
			snd_ok();
			//not yet
		}
	}
	return 0;
}

FRESULT print_files (char* path)
{
	FRESULT res;
	FILINFO fno;
	DIR dir;
	int i;
	char *fn;
#if _USE_LFN
	static char lfn[_MAX_LFN+1];
	fno.lfname = lfn;
	fno.lfsize = sizeof(lfn);
#endif

	res = f_opendir(&dir, path);
	if (res == FR_OK) {
		i = strlen(path);
		for (;;) {
			res = f_readdir(&dir, &fno);
			if (res != FR_OK || fno.fname[0] == 0) break;
#if _USE_LFN
			fn = *fno.lfname ? fno.lfname : fno.fname;
#else
			fn = fno.fname;
#endif
			if (fno.fattrib & AM_DIR) {
				debugprintf("%s/[D]%s\r\n",path,fn);
			} else {
				debugprintf("%s/%s\t%dbyte\r\n", path, fn,fno.fsize);
			}
		}
	}
	else{
		debugprintf("path(%s) not found\r\n",path);
	}
	return res;
}



int total_demo()
{
	f_chdir("font");	
	g_pFont = create_bmpfont("nanum_outline.fnt");
	bmpfont_setautokerning(g_pFont, true);
	if(!g_pFont)	
	{
		debugprintf("Error BitMap Font \r\n");
	}
	bmpfont_settextencoding(g_pFont, NONE);
	f_chdir("..");
	
	SURFACE* bg = loadbmp("bg.bmp");
	if(bg==0)
	{
		debugprintf("Load bg.jpg error\r\n");
		while(1);
	}

	drawsurface(bg,0,0);
	bmpfont_draw(g_pFont, 100, 100, "Loading...");
	bmpfont_draw(g_pFont, 100, 150, "Without Any OS, You can do it with adStar...");
	bmpfont_draw(g_pFont, 100, 400, "Advanced Digital Chips Inc. http://www.adc.co.kr");
	
	f_chdir("font");
	g_pFontHan = create_bmpfont("batang_20.fnt");
	bmpfont_setautokerning(g_pFontHan, true);
	egl_font_set_color(g_pFontHan, MAKE_COLORREF(255, 255, 255));	
	f_chdir("..");

	wav_systemon = sound_loadwav("wav/System_On.wav");
	wav_fail= sound_loadwav("wav/Fail.wav");
	wav_ok= sound_loadwav("wav/OK.wav");
	wav_touch= sound_loadwav("wav/Touch.wav");
	wav_key = sound_loadwav("weather/key.wav");

	if(getscreenbpp()!=16)
	{
		WAVE* mp3test = sound_loadmp3("mp3/1 Bubble Pop!.mp3");
		if(mp3test)
		{
			mp3test->bLoop=1;
			sound_play(mp3test);
		}
		bmpfont_draw(g_pFontHan, 100, 50, "RGB888 Mode 에서는 이 프로그램을 실행 할 수 없습니다. (메모리 부족)");		
		while(1);

	}
	
	SURFACE* surf_mp3 = loadtga("icon/ipod-64.tga");
	mp3_rect.w = surf_mp3->w;
	mp3_rect.h = surf_mp3->h;
	SURFACE* surf_mic= loadtga("icon/microphone-icon.tga");
	SURFACE* surf_control = loadtga("icon/Control-Panel-icon.tga");
	SURFACE* surf_exp = loadtga("icon/Explorer.tga");
	SURFACE* surf_paint = loadtga("icon/Paint-icon.tga");
	SURFACE* surf_weather = loadtga("icon/Snow-Occasional-icon.tga");
	surf_home = loadtga("icon/Button-Reload-icon.tga");
	SURFACE* surf_box = loadtga("icon/box-icon.tga");

	SURFACE* surf_con_sub[5];
	surf_con_sub[0]=loadtga("icon/con_1.tga");
	surf_con_sub[1]=loadtga("icon/con_2.tga");
	surf_con_sub[2]=loadtga("icon/con_3.tga");
	surf_con_sub[3]=loadtga("icon/con_4.tga");
	surf_con_sub[4]=loadtga("icon/con_5.tga");
	
	filebrowser_init();
	mp3run_init();
	paint_init();
	soundrec_init();
	weather_init();
	
	SURFACE* ver_surf = bmpfont_makesurface(g_pFontHan, "Version: "DEMO_VERSION);
	egl_font_set_color(g_pFontHan,MAKE_COLORREF(255,255,0));
	SURFACE* marquee_surf = bmpfont_makesurface(g_pFontHan,"adStar는 SDRAM, Flash, LCD Controller가 내장되어 정보를 LCD에 Display하고자 하는 Application에 최적화된 General MCU제품입니다.");

	snd_systemon();

	int x=0;
	int y=0;
#define DD 2
	int ix=DD;
	int iy=DD;
	int marqueex=800;
	
    CLIP_RECT rect;		
	
	while(1)
	{
		proc_key();
		set_draw_target(getbackframe());
		if(bcontrol_mode || (control_mode_frame>0)) //open mode
		{
			if(bcontrol_mode==false)
			{

				if(control_mode_frame>0)
				{
					control_mode_frame-=10;
					if(control_mode_frame<0)
						control_mode_frame=0;
				}
			}
			else
			{
				if(control_mode_frame<90)
					control_mode_frame+=10;
			}
			draw_surface_rect(bg,0,0,0,0,bg->w,300);;			
			draw_rectfill(0,300,800,control_mode_frame,MAKE_COLORREF(33,151,201));			
			rect.x = 0;	rect.y = 300; rect.endx = 800; rect.endy = rect.y+control_mode_frame;
			draw_set_clip_window(getbackframe(), &rect);			
			draw_surface(surf_box,enabled_sub_item*100,300);
			draw_surface(surf_con_sub[0],20,318);
			draw_surface(surf_con_sub[1],117,318);
			draw_surface(surf_con_sub[2],217,318);
			draw_surface(surf_con_sub[3],317,318);
			draw_surface(surf_con_sub[4],417,318);
			rect.x = 0;	rect.y = 0; rect.endx = getscreenwidth(); rect.endy = getscreenheight();
			draw_set_clip_window(getbackframe(), &rect);
			draw_set_clip_window(getfrontframe(), &rect);
			draw_surface_rect(bg,0,300+control_mode_frame,0,300,bg->w,180-control_mode_frame);;
			
		}
		else if(control_mode_frame>0) //closed mode
		{
			draw_surface_rect(bg,0,0,0,0,bg->w,300);;			
			draw_rectfill(0,300,800,control_mode_frame,MAKE_COLORREF(0,0,0));
			draw_surface_rect(bg,0,300+control_mode_frame,0,300,bg->w,180-control_mode_frame);;
			control_mode_frame-=10;
			if(control_mode_frame<0)
				control_mode_frame=0;
		}
		else
		{
			draw_surface(bg,0,0);
		}
		draw_surface(surf_mic,mic_rect.x,mic_rect.y);
		draw_surface(surf_control,control_rect.x,control_rect.y);
		draw_surface(surf_exp,exploer_rect.x,exploer_rect.y);
		draw_surface(surf_paint,paint_rect.x,paint_rect.y);
		draw_surface(surf_weather,weather_rect.x,weather_rect.y);

		bmpfont_draw(g_pFont,100,400,"Advanced Digital Chips Inc, http://www.adc.co.kr");

		char strtime[128];
		DS1307_Time curtime;
		DS1307_GetTime(&curtime);
		sprintf(strtime,"현재시간 %2d 시 %d 분 %d 초",curtime.hour,curtime.min, curtime.sec);
		
		egl_font_set_color(g_pFontHan,MAKE_COLORREF(255,255,255));
		bmpfont_draw(g_pFontHan, 500, 50, strtime);
	
		draw_surface(ver_surf,620,455);
		
		draw_surface(marquee_surf,marqueex,430);
		marqueex-=5;
		if(marqueex+marquee_surf->w  < 0)
		{
			marqueex=800;
		}
		
		mp3_rect.x=x;
		mp3_rect.y=y;
		draw_surface(surf_mp3,x,y);

		flip();
		x+=ix;
		y+=iy;
		if((x+surf_mp3->w)>=getscreenwidth())
		{
			x = getscreenwidth()-surf_mp3->w;
			ix=-DD;
		}
		else if(x<0)
		{
			ix=DD;
			x = 0;
		}
		if((y+surf_mp3->h)>=getscreenheight())
		{
			y = getscreenheight()-surf_mp3->h;
			iy=-DD;
		}
		else if(y<0)
		{
			y=0;
			iy=DD;
		}
	}
	return 0;
}


BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint)
{
	static BOOL mypushed=FALSE;
	static int oldx,oldy;
	if(get_touchxy(&pPoint->x,&pPoint->y))
	{
		mypushed = TRUE;
		oldx = pPoint->x;
		oldy = pPoint->y;
		*touchdown=TRUE;

		return TRUE;
	}
	else
	{
		if(mypushed)
		{
			mypushed=FALSE;
			pPoint->x = oldx ;
			pPoint->y = oldy ;
			*touchdown=FALSE;

			return TRUE;
		}
		return FALSE;
	}
}
BOOL my_touchinput( EGL_MSG* pMsg )
{
	BOOL touchdown;
	EGL_POINT touch_pt;
	if( process_touch( &touchdown, &touch_pt ) )
	{
		if( touchdown )
			pMsg->msgID = EGL_MSG_TOUCHED;
		else
			pMsg->msgID = EGL_MSG_UNTOUCHED;
		pMsg->param.point.x = touch_pt.x;
		pMsg->param.point.y = touch_pt.y;
		return TRUE;
	}
	return FALSE;
}

int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR Total Demo.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	crtc_clock_init();
	
	PRINTVAR(get_pll(0));
	PRINTVAR(get_pll(1));

	twi_set_freq (100000);

	touchinit();
	FATFS fs;
		
	f_mount(DRIVE_NAND,&fs);
	//f_mount(DRIVE_SDCARD,&fs);
	//f_chdrive(DRIVE_SDCARD);
		
	SURFACE* button1 = loadtga("total_demo.tga");
	SURFACE* button2 = loadtga("image_view.tga");	
	SURFACE* button3 = loadtga("moving_image.tga");	
	SURFACE* button4 = loadtga("egl.tga");	
	SURFACE* button5 = loadtga("touch.tga");	
	
	sound_init();

	SURFACE* frame ;
	SURFACE* frame2 ;
	
	frame = createframe(800,480,16);
	frame2 = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);

	setdoubleframebuffer(frame,frame2);
	set_draw_target(frame);
	
	draw_rectfill(0,0,800,480,MAKE_COLORREF(0,0,0));
	
#ifdef DEMO_STK_v3
	
	drawsurface(button1, 60,152);	
	drawsurface(button2, 200,152);	
	drawsurface(button3, 340,152);
	drawsurface(button4, 480,152);
	drawsurface(button5, 620,152);
	
	RECT b1_rect = {60,152,128,128};	
	RECT b2_rect = {200,152,128,128};	
	RECT b3_rect = {340,152,128,128};	
	RECT b4_rect = {480,152,128,128};	
	RECT b5_rect = {620,152,128,128};	
#else 
	
	drawsurface(button1, 124,152);	
	drawsurface(button2, 264,152);	
	drawsurface(button3, 404,152);
	drawsurface(button4, 544,152);	
	
	RECT b1_rect = {124,152,128,128};	
	RECT b2_rect = {264,152,128,128};	
	RECT b3_rect = {404,152,128,128};	
	RECT b4_rect = {544,152,128,128};		
	
#endif
	
	releasesurface(button1);
	releasesurface(button2);
	releasesurface(button3);
	releasesurface(button4);
	releasesurface(button5);
	
	lcdon();
	
	while(1)
	{		
		int x,y;
		if(get_touchxy(&x,&y))
		{
			debugprintf("X:%03d, Y:%03d \r\n",x,y);
			if(check_collisionrect(&b1_rect,x,y))	
			{
				total_demo();
			}
			else if(check_collisionrect(&b2_rect,x,y))	
			{
				image_view();				
			}			
			else if(check_collisionrect(&b3_rect,x,y))	
			{
				video_view();				
			}			
			else if(check_collisionrect(&b4_rect,x,y))	
			{		
				SURFACE* intro_bg = loadbmp("intro_bg.bmp");
				SURFACE* intro_load = loadbmp("load.bmp");				
				drawsurface(intro_bg,0,0);
				drawsurface(intro_load,325,250);				
				release_surface(intro_bg);
				release_surface(intro_load);
				
				intro_main();				
			}			
#ifdef DEMO_STK_v3
			else if(check_collisionrect(&b5_rect,x,y))	
			{				
				AD1008_main();
			}			
#endif
		}
	}
	
	return 0;
}


