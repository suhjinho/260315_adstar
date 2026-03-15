#include "adstar.h"


#define image320x240_x   118
#define image320x240_y   77

static U32 speed_x[4] = {610, 640, 670, 700};
static U32 speed_y = 131; 

static U32 check_x = 594;
static U32 check_y[5] = {278, 317, 354, 394, 433}; 

static U32 start_stop_x = 588;
static U32 start_stop_y = 14;

static RECT start_stop = {590,15,155,50};
static RECT left = {553,139, 55, 56};
static RECT right = {738,139, 55, 56};
static RECT option1 = {594, 278, 164, 33};
static RECT option2 = {594, 319, 164, 33};
static RECT option3 = {594, 355, 164, 33};
static RECT option4 = {594, 394, 164, 33};
static RECT option5 = {594, 433, 164, 33};

typedef enum {
                CHECK_800x480 = 0,
                CHECK_320x240, 
                CHECK_LOADJPG,
                CHECK_LOADBMP,
                CHECK_MOVE
               }check_value;

static U32 speed = 2; // speed 1~4
static U32 option = CHECK_800x480;
static U32 current_image = 0; // current 0~8

void start_800x480();
void start_320x240();
void start_loadbmp();
void start_loadjpg();
void start_move();
void TIMER0ISR();     //320x240 image
void TIMER1ISR();     //800x480 image

extern bool get_touchxy(int* x, int* y);
extern bool check_collisionrect(RECT* pRect,int x, int y);

SURFACE* image_320x240[9];
SURFACE* image_800x480[9];

int image_view()
{	
	int i=0;
	char filename_320x240[100];
	char filename_800x480[100];
	
	SURFACE* image_main = loadjpg("image_view/image_view_main.jpg");
	SURFACE* image_speed = loadbmp("image_view/speed.bmp");
	SURFACE* image_check = loadbmp("image_view/check.bmp");
	SURFACE* image_stop = loadbmp("image_view/stop.bmp");	
	
	draw_surface(image_main,0,0);		
	
	draw_rect(128,187,296,20,MAKE_COLORREF(0,0,0));
	
	for(i=0;i<9;i++)
	{
		draw_rectfill(128,187,37*i,20,MAKE_COLORREF(255,255,0));
		sprintf(filename_320x240,"image_view/320x240image_%d.bmp",i+1);
		sprintf(filename_800x480,"image_view/800x480image_%d.bmp",i+1);
		image_320x240[i] = loadbmp(filename_320x240);
		image_800x480[i] = loadbmp(filename_800x480);		
	}
	
	draw_surface(image_320x240[current_image],image320x240_x,image320x240_y);
	
	set_interrupt(INTNUM_TIMER0,TIMER0ISR);
	set_interrupt(INTNUM_TIMER1,TIMER1ISR);
	
	while(1)
	{		
		int x,y;
		if(get_touchxy(&x,&y))
		{
			debugprintf("X:%03d, Y:%03d \r\n",x,y);
			
			if(check_collisionrect(&start_stop,x,y))	
			{
				switch(option)
				{
					case CHECK_800x480:												
						set_draw_target(getfrontframe());
						draw_surface(image_stop,start_stop_x,start_stop_y);
						delayms(100);
						start_800x480();
						break;
					case CHECK_320x240:						
						set_draw_target(getfrontframe());
						draw_surface(image_stop,start_stop_x,start_stop_y);
						delayms(100);
						start_320x240();	
						break;
					case CHECK_LOADBMP:
						set_draw_target(getfrontframe());
						draw_surface(image_stop,start_stop_x,start_stop_y);						
						start_loadbmp();	
						break;
					case CHECK_LOADJPG:					
						set_draw_target(getfrontframe());
						draw_surface(image_stop,start_stop_x,start_stop_y);						
						start_loadjpg();
						break;						
					case CHECK_MOVE:					
						set_draw_target(getfrontframe());
						draw_surface(image_stop,start_stop_x,start_stop_y);						
						start_move();
						break;						
					default:						
						break;			
				}
			}
			else if(check_collisionrect(&right,x,y))	
			{	
				if(speed<4)
					speed++;				
			}			
			else if(check_collisionrect(&left,x,y))	
			{
				if(speed>0)
					speed--;			
			}			
			else if(check_collisionrect(&option1,x,y))	
			{
				option = CHECK_800x480;
			}			
			else if(check_collisionrect(&option2,x,y))	
			{
				option = CHECK_320x240;
			}			
			else if(check_collisionrect(&option3,x,y))	
			{
				option = CHECK_LOADJPG;
			}			
			else if(check_collisionrect(&option4,x,y))	
			{
				option = CHECK_LOADBMP;
			}			
			else if(check_collisionrect(&option5,x,y))	
			{
				option = CHECK_MOVE;
			}			
		}		
		set_draw_target(getbackframe());
		draw_surface(image_main,0,0);		
		for(i=0;i<speed;i++)
		{
			draw_surface(image_speed,speed_x[i],speed_y);
		}		
		draw_surface(image_check,check_x,check_y[option]);
		draw_surface(image_320x240[current_image],image320x240_x,image320x240_y);
		flip();
	}
	
	while(1);
	return 0;
}

int drawimage = 0;

void TIMER0ISR()
{
	drawimage = 1;
}

void start_320x240()
{		
	int x,y;
	set_timer(0,10+200*(4-speed));		
	while(1)
	{			
		if(drawimage)
		{
			draw_surface(image_320x240[current_image],image320x240_x,image320x240_y);	
			current_image++;
			if(current_image>8)
				current_image = 0;
			drawimage = 0;
		}
		if(get_touchxy(&x,&y))
		{
			if(check_collisionrect(&start_stop,x,y))
			{
				stop_timer(0);
				delayms(100);
				break;
			}
		}
	}			
}

void TIMER1ISR()
{	
	drawimage = 1;	
}

void start_800x480()
{			
	int x,y;		
	set_timer(1,10+200*(4-speed));		
	while(1)
	{			
		if(drawimage)
		{
			set_draw_target(getbackframe());
			draw_surface(image_800x480[current_image],0,0);		
			flip();
			
			current_image++;
			if(current_image>8)
				current_image = 0;
			drawimage=0;
		}
		
		if(get_touchxy(&x,&y))
		{
			stop_timer(1);			
			break;
		}		
	}			
}

void start_loadjpg()
{	
	char filename[100];
	int i=0;
	int x,y;
	SURFACE* image_jpg;
		
	while(1)
	{		
		sprintf(filename,"image_view/800x480image_%d.jpg",i+1);		
		image_jpg = loadjpg(filename);
		set_draw_target(getbackframe());
		draw_surface(image_jpg,0,0);
		flip();
		i++;
		if(i>8)
			i=0;
		
		release_surface(image_jpg);		
		
		if(get_touchxy(&x,&y))
		{						
			break;
		}				
	}		
}

void start_loadbmp()
{	
	char filename[100];
	int i=0;
	int x,y;
	SURFACE* image_bmp;
	while(1)
	{			
		sprintf(filename,"image_view/800x480image_%d.bmp",i+1);
		set_draw_target(getbackframe());
		image_bmp = loadbmp(filename);
		draw_surface(image_bmp,0,0);
		flip();
		i++;
		if(i>8)
			i=0;
		
		release_surface(image_bmp);		
		
		if(get_touchxy(&x,&y))
		{				
			break;
		}				
	}		
}

void start_move()
{	
	char filename[100];
	int i=0;
	int x,y;
	SURFACE* image_bmp;
	while(1)
	{	
		sprintf(filename,"image_view/i%02d.bmp",i+1);		
		image_bmp = loadbmp(filename);
		draw_surface(image_bmp,image320x240_x,image320x240_y);		
		i++;
		if(i>59)
			i=0;
		release_surface(image_bmp);		
		
		if(get_touchxy(&x,&y))
		{
			if(check_collisionrect(&start_stop,x,y))
			{				
				delayms(100);
				break;
			}		
		}		
	}			
}
