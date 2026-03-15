#include "adstar.h"

extern bool get_touchxy(int* x, int* y);
extern bool check_collisionrect(RECT* pRect,int x, int y);


#define video_image_x   118
#define video_image_y   77

#define erath1_x    video_image_x + 40
#define erath1_y	video_image_y + 10

#define erath2_x    video_image_x + 180
#define erath2_y	video_image_y + 10

#define erath3_x    video_image_x + 40
#define erath3_y	video_image_y + 125

#define erath4_x    video_image_x + 180
#define erath4_y	video_image_y + 125

static U32 speed_x[4] = {614, 644, 675, 705};
static U32 speed_y = 154; 

static U32 check_x = 594;
static U32 check_y[2] = {327, 368}; 

static U32 start_stop_x = 586;
static U32 start_stop_y = 20;

static RECT start_stop = {590,20,155,50};

static RECT left = {546,153, 64, 68};
static RECT right = {740,158, 60, 68};

static RECT option1 = {589, 320, 164, 40};
static RECT option2 = {589, 365, 164, 40};

SURFACE* video_image[75];
SURFACE* earth_image[60];

typedef enum {
                CHECK_VIDEO = 0,
                CHECK_EARTH                
               }check_data;

		   
static U32 option = CHECK_VIDEO;
		   
void start_video();
void start_earth();

static U32 speed = 2; // speed 1~4

int video_view()
{
	int i=0;
	char filename[100];		
	
	SURFACE* video_main = loadjpg("moving_image/moving_main.jpg");	
	SURFACE* video_speed = loadbmp("image_view/speed.bmp");
	SURFACE* video_check = loadbmp("image_view/check.bmp");	
	SURFACE* video_stop = loadbmp("image_view/stop.bmp");	
	
	draw_surface(video_main,0,0);		
	
	draw_rect(138,187,280,20,MAKE_COLORREF(0,0,0));		
	
	for(i=0;i<70;i++)
	{
		draw_rectfill(138,187,4*i,20,MAKE_COLORREF(255,255,0));
		sprintf(filename,"moving_image/%02d.jpg",i+1);		
		video_image[i] = loadjpg(filename);		
		if(i<60)
		{
			sprintf(filename,"moving_image/earth_%02d.jpg",i+1);		
			earth_image[i] = loadjpg(filename);		
		}		
	}	
	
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
					case CHECK_VIDEO:
						draw_surface(video_stop,start_stop_x,start_stop_y);
						delayms(100);
						start_video();
						break;
					case CHECK_EARTH:						
						draw_surface(video_stop,start_stop_x,start_stop_y);
						delayms(100);
						start_earth();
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
				option = CHECK_VIDEO;
			}			
			else if(check_collisionrect(&option2,x,y))	
			{
				option = CHECK_EARTH;
			}						
		}		
		set_draw_target(getbackframe());
		draw_surface(video_main,0,0);	
		for(i=0;i<speed;i++)
		{
			draw_surface(video_speed,speed_x[i],speed_y);
		}		
		draw_surface(video_check,check_x,check_y[option]);	
		if(option==CHECK_VIDEO)
		{
			draw_surface(video_image[0],video_image_x,video_image_y);
		}
		else
		{			
			draw_rectfill(video_image_x,video_image_y,320,240,MAKE_COLORREF(0,0,0));
			draw_surface(earth_image[0],erath1_x,erath1_y);
			draw_surface(earth_image[0],erath2_x,erath2_y);
			draw_surface(earth_image[0],erath3_x,erath3_y);
			draw_surface(earth_image[0],erath4_x,erath4_y);
		}
		flip();
	}
	
	while(1);
	return 0;	
}


void start_video()
{	
	int i=0;
	int x,y;
		
	while(1)
	{			
		draw_surface(video_image[i],video_image_x,video_image_y);
		delayms(20*(4-speed));
		i++;
		if(i>69)
		{
			i=0;			
		}
		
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

void start_earth()
{	
	int i=0;
	int x,y;
	
	while(1)
	{			
		draw_surface(earth_image[i],erath1_x,erath1_y);
		draw_surface(earth_image[i],erath2_x,erath2_y);
		draw_surface(earth_image[i],erath3_x,erath3_y);
		draw_surface(earth_image[i],erath4_x,erath4_y);
		delayms(20*(4-speed));
		i++;
		if(i>59)
		{
			i=0;
		}
		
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
