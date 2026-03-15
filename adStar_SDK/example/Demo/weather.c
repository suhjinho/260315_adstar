#include "main.h"
#include <time.h>
extern void snd_key();

//#define ADC171_SETTING

//#define WEATHER_DEBUG

#ifdef WEATHER_DEBUG
	#define WDEBUGPRINTF	debugprintf	
	#define WUART_PUTCH		uart_putch
#else
	#define WDEBUGPRINTF(...)			
	#define WUART_PUTCH(...)
#endif

extern EGL_FONT* g_pFontHan;

#define font_x  400
#define font_y  150

#define weather_x 110
#define weather_y 110

#define pw_start 50
#define pw_width 16	

SURFACE* weather_bg;
SURFACE* weather_home;
SURFACE* weather_refresh;
SURFACE* weather_acess[4];
SURFACE* weather_signal[3];
SURFACE* weather_icon;

static RECT rect_home={660,0,128,128};
static RECT rect_refresh={660,148,128,128};
static RECT rect_acess={660,296,128,128};
	
U8 select_APs = 0;
U8 select_ssid[6][25];
const char* select_security[6];
U8 select_pw[20];
U8 select_pw_count;

U8 Aps_Num=0;
char Scan_ssid[10][25];
U8 Scan_rssi[10];
char* Scan_security[10];
	
int acess_count = 3;	

int proc_key_scan();
int proc_key_key();
int EnterCmdMode();
void weather_Info_Init();
void weather();



void TIMER3ISR()
{	
	set_draw_target(getfrontframe());
	acess_count++;
	
	if(acess_count>3)
		acess_count=0;	
	
	draw_surface(weather_acess[acess_count],rect_acess.x,rect_acess.y);	
}
	
U8 UartGetC(int channel)
{
	int count=0xffffff;
	U8 tmp;

	while(!uart_getch(channel, &tmp)) {
		count--;
		if(count<=0) {
			return 0;
		}
	}

	return tmp;
}


void wait_flush()
{
	U8 rdat=0;
	int timeout=0xffff;
	while(timeout)
	{		
		if(uart_getch(1,&rdat))
		{					
			timeout=0xffff;
			WUART_PUTCH(0,rdat);			
		}					
		timeout--;
	}
}

bool wait_aok()
{
	U8 rdat;
	U8 temp[255];
	int i=0;
	
	while(1)
	{
		if(uart_getch(1,&rdat))
		{				
			WUART_PUTCH(0,rdat);
			if(rdat==0xa)
			{
				if(strncmp(temp,"AOK",3)==0)
					break;
				
				i=0;
			}
			else
			{
				temp[i] = rdat;			
				i++;
			}		
		}		
	}
	return 0;
}

void wait_connect()
{
	U8 rdat=0;
	U8 temp[255];
	int i=0;
	int timeout = 0x3ffff;
	while(timeout)
	{		
		if(uart_getch(1, &rdat)) 
		{		
			timeout=0x3ffff;
			WUART_PUTCH(0, rdat);
			
			if(rdat == 0x0a) 
			{
				if(temp[0] == 'G')
					break;
				i=0;
			}
			else
			{			
				temp[i] = rdat;
				i++;
			}				
		}
		
		if(strstr(temp,"Disconn"))
		{
			uart_putch(1,'\r');
			break;
		}
		
		if(strstr(temp,"Unrecoverable"))
		{			
			wait_flush();
			uart_putch(1,'\r');
			uart_putstring(1,"reboot\r");			
			while(EnterCmdMode()!=1);					
			weather_Info_Init();
			break;
		}
		
		
		timeout--;
	}
}

void connect_failed()
{
	draw_surface(weather_bg,0,0);
	draw_surface(weather_home,rect_home.x,rect_home.y);
	draw_surface(weather_refresh,rect_refresh.x,rect_refresh.y);
	draw_surface(weather_acess[3],rect_acess.x,rect_acess.y);
	WDEBUGPRINTF("Connect Fail!!\r\n");	
	egl_font_set_color(g_pFontHan,MAKE_COLORREF(255,255,0));
	bmpfont_draw(g_pFontHan, 180, 220, "ø¨∞·ø° Ω«∆– «ﬂΩ¿¥œ¥Ÿ...");	
	bmpfont_draw(g_pFontHan, 180, 250, "¿Á¡¢º” ∂«¥¬ ");	
	bmpfont_draw(g_pFontHan, 180, 280, "AP∏¶ ¥ŸΩ√ º±≈√«ÿ ¡÷ººø‰...");		
	wait_flush();	
}

int EnterCmdMode(void)
{
	int i=0, j;
	U8 rdat;
	U8 temp[65];
	int cnt=0xfffff;
	int cmd_in=0;
        wait_flush();	
	for(j=0; j<5; j++) {		
		uart_putstring(1,"$$$");
		//delayms(500);
		while(cnt>0) {
			if(uart_getch(1, &rdat)) 
			{
				WUART_PUTCH(0, rdat);
				//uart_putch(0,rdat);
				if(rdat == 'C') 
				{
					temp[i]=rdat;
					i++;
					goto Nnext;
				}
				else if(rdat == '$') 
				{
					WDEBUGPRINTF("Already came into CMD mode!\r\n");												
					return 1;
				}
			}
			cnt--;		
		}
		cnt = 0xfffff;
		
		WDEBUGPRINTF("\r\n\t => reEnter WiFly Command Mode!\r\n");		
	}
	if(j==5) 
	{
		WDEBUGPRINTF("\t CMD Mode => Fail!\r\n");
		return 0;
	}

Nnext:
	while(1) {
		if(uart_getch(1, &rdat)) {
			WUART_PUTCH(0, rdat);
			if(rdat == 0x0d) break;
			temp[i]=rdat;
			i++;
		}
	}
	
	if(strncmp(temp, "CMD", 3) == 0) {
		WDEBUGPRINTF("\t CMD Mode => OK!\r\n");	
		cmd_in = 1;
	}	
	else 
	{
		WDEBUGPRINTF("\t CMD Mode => Fail!!\r\n");		
		cmd_in = 0;
	}
	
	uart_putch(1,'\r');	
	return cmd_in;	
}

int GetAP_ConnectStatus(U8 *ssid)
{
	int i=0;
	char rdat;
	int ret;
	U8 tmp[256];
	
	delayms(1000);
	wait_flush();	
	
	uart_putstring(1, "show connection\r");	
	i=0;
	
	while(1) {
		if(uart_getch(1, &rdat)) {
			WUART_PUTCH(0,rdat);
			if(rdat == 0x0a) break;
		}
	}	
	
	while(1) {
		if(uart_getch(1, &rdat)) {
			WUART_PUTCH(0,rdat);
			if(rdat == 0x0d) {
				tmp[i] = 0;
				break;
			}
			else tmp[i] = rdat;
			i++;
		}
	}	
	
	if(tmp[2]=='3' && tmp[3]!='3') ret=1;
	else ret=0;

	i=0;	
	uart_putstring(1, "\rshow net\r");

	while(1) 
	{
		if(uart_getch(1, &rdat)) 
		{		
			if(rdat == 0x0a)
			{
				tmp[i] = 0;
				if(strncmp(tmp,"SSid=",5)==0)
					break;
				else
					i=0;
			}
			else 
			{
				tmp[i] = rdat;
				i++;
			}
		}
	}	
	
	strcpy(ssid, &tmp[5]);			
	
	return ret;
}


static RECT rect_signal[6] = {{143,20,64,64},{453,20,64,64},{143,170,64,64},{453,170,64,64},{143,320,64,64},{453,320,64,64}};

void Scan_APs()
{
	int ver;
	int i,j,k,m,n,p;
	
	U8 rdat;
	U8 tmp[200];	
	char *pt=NULL;
	
	SURFACE* weather_acess_bg = loadbmp("weather/weather_acess_bg.bmp");	
	
	set_draw_target(getbackframe());
	draw_surface(weather_acess_bg,0,0);	
	
	egl_font_set_color(g_pFontHan, MAKE_COLORREF(255,255,0));
	bmpfont_draw(g_pFontHan, 200,200,"AP ∞Àªˆ ¡ﬂ ¿‘¥œ¥Ÿ...");	
	flip();	
	set_draw_target(getfrontframe());
	uart_putstring(1, "get sys\r");	
	while(1) 
	{
		if(uart_getch(1, &rdat)) {			
			if(rdat == 0x0a) break;
		}
	}
	i=0;
	while(1) {
		rdat = UartGetC(1);
		tmp[i++] = rdat;
		if(rdat==0x0a) {			
			if(strncmp(tmp, "PrintLvl=", 9)==0) {
				k = strtoul(&tmp[9], &pt, 16);				
				break;
			}
			i=0;
		}
	}	
	if(k!=0x4000) {	
		uart_putstring(1, "set sys printlvl 0x4000\r");
		while(1) {
			if(uart_getch(1, &rdat)) {				
				if(rdat == 0x0a) break;
			}
		}		
	}	
	
	wait_flush();
	
	uart_putstring(1, "scan\r");
	
	while(1) {
		if(uart_getch(1, &rdat)) {
			WUART_PUTCH(0, rdat);
			if(rdat == 0x0a) break;
		}
	}
	
	i=0;	
	while(1) {
		if(uart_getch(1, &rdat)) {
			WUART_PUTCH(0, rdat);
			if(rdat == 0x0a) break;
			tmp[i] = rdat;
			i++;
		}
	}
	tmp[5]=0;
	ver=atoi(&tmp[3]);
	
	i=0;
	while(1) {
		if(uart_getch(1, &rdat)) {
			WUART_PUTCH(0, rdat);
			if(rdat == 0x0a) break;
			tmp[i] = rdat;
			i++;
		}
		
	}
	tmp[12]=0;
	j=atoi(&tmp[11]);
	Aps_Num=j;
	
	for(i=0; i<j; i++) {		
		m=0;
		while(1) {
			rdat = UartGetC(1);			
			tmp[m++] = rdat;
			
			if(rdat==0x0a) {				
				tmp[m-2] = 0;
				if(ver>23) p=42;
				else p=36;
					
				sprintf(Scan_ssid[i], "%s", &tmp[p]);
				
				tmp[9]=0;
				n=strtoul(&tmp[7], &pt, 10);
				Scan_rssi[i] = n;				

				tmp[12]=0;
				n=strtoul(&tmp[10], &pt, 10);
				
				switch(n) {
					case 0: Scan_security[i] = "Open";  break;
					case 1: Scan_security[i] = "WEP";  break;
					case 2: Scan_security[i] = "WPA-PSK";  break;
					case 3: Scan_security[i] = "WPA-Mixed";  break;
					case 4: Scan_security[i] = "WPA2-PSK";  break;
					case 6: Scan_security[i] = "WPA-Enterprise";  break;
					case 8: Scan_security[i] = "WPA2-Enterprise";  break;
					default: 
						break;
				}
				
				break;
			}
		}
	}

	sprintf(tmp, "set sys printlvl 0x%x\r", k);
	uart_putstring(1, tmp);
	while(1) {
		if(uart_getch(1, &rdat)) {			
			if(rdat == 0x0a) break;
		}
	}	
	
	int count=0;
	int ssid_len=0;
	int security_len=0;
	
	draw_surface(weather_acess_bg,0,0);
	draw_surface(weather_home,rect_home.x,rect_home.y);
	draw_surface(weather_refresh,rect_refresh.x,rect_refresh.y);
	
	for(i=0;i<Aps_Num;i++)
	{
		if(Scan_rssi[i]<70)
		{			
			if(Scan_rssi[i]<30)
			{
				draw_surface(weather_signal[2],rect_signal[count].x,rect_signal[count].y);
			}
			else if(Scan_rssi[i]<50)
			{
				draw_surface(weather_signal[1],rect_signal[count].x,rect_signal[count].y);
			}
			else 
			{
				draw_surface(weather_signal[0],rect_signal[count].x,rect_signal[count].y);
			}					
			
			ssid_len = strlen(Scan_ssid[i]);
			security_len = strlen(Scan_security[i]);			
			
			egl_font_set_color(g_pFontHan,MAKE_COLORREF(255,255,0));
			bmpfont_setautokerning(g_pFontHan,false);
			bmpfont_setkerning(g_pFontHan, -4);
			bmpfont_draw(g_pFontHan,rect_signal[count].x+32-(ssid_len/2*18),rect_signal[count].y+75,Scan_ssid[i]);
			bmpfont_draw(g_pFontHan,rect_signal[count].x+32-(security_len/2*18),rect_signal[count].y+105,Scan_security[i]);			
			bmpfont_setkerning(g_pFontHan, 0);
			bmpfont_setautokerning(g_pFontHan,true);
			memset(select_ssid[count],0,25);
			memcpy(select_ssid[count],Scan_ssid[i],ssid_len);
			select_security[count] = Scan_security[i];
			
			count++;			
		}		
	}		
	
	if(!count)
	{
		bmpfont_draw(g_pFontHan,60,220,"Ω≈»£ ∞≠µµ∞° æ‡«œ∞≈≥™, AP∏¶ √£¡ˆ ∏¯«ﬂΩ¿¥œ¥Ÿ.");				
	}
	
	select_APs = count;
	
	release_surface(weather_acess_bg);
}

#define KEY_REFRESH 0x10
#define KEY_ACESS 0x20
#define KEY_RETURN 0x40

#define KEY_AP1 0
#define KEY_AP2 1
#define KEY_AP3 2
#define KEY_AP4 3
#define KEY_AP5 4
#define KEY_AP6 5

static int keyproc_main(int key)
{
	int status;
	switch(key)
	{
	case KEY_REFRESH:
		weather();
		break;
	case KEY_ACESS:
re_scan2:		
		Scan_APs();
		while(1)
		{	
			status = proc_key_scan();	
			
			if(status==KEY_RETURN)
				break;
			else if(status==0x10)
				goto re_scan2;				
		}
		weather();
		break;	
	case KEY_RETURN:
		return KEY_RETURN;
		break;
	}
	return 0;
}

void connect_ssid(U8 num)
{
	U8 command[50];					
		
	if(strcmp(select_security[num],"WEP")==0)
	{
		uart_putstring(1,"set w a 8\r");					
	}					
	else
	{
		uart_putstring(1,"set w a 0\r");					
	}	
					
	sprintf(command,"set w p %s\r",select_pw);
	uart_putstring(1,command);									
			
	sprintf(command,"join %s\r",select_ssid[num]);					
	uart_putstring(1,command);				
			
	set_draw_target(getfrontframe());	
	draw_surface(weather_bg,0,0);			
	egl_font_set_color(g_pFontHan, MAKE_COLORREF(255,255,0));
	bmpfont_draw(g_pFontHan,180,220,"¡¢º” ¡ﬂ ¿‘¥œ¥Ÿ...");	
	
	wait_connect();
	wait_flush();
	select_pw_count = 0;
	memset(select_pw,0,20);
}

void keyboard()
{
	SURFACE* keyboard = loadbmp("weather/keyboard.bmp");	
	
	int i=0;	
	for(i=1;i<41;i++)
	{
		draw_surface(keyboard,0,800-(i*20));		
	}
	
	draw_rectfill(30,30,740,40,MAKE_COLORREF(255,255,255));		
	
	release_surface(keyboard);	
}

static int keyproc_scan(int key)
{
	int status = 0;	
	
	wait_flush();
	
	switch(key)
	{
	case KEY_AP1:
	case KEY_AP2:
	case KEY_AP3:
	case KEY_AP4:
	case KEY_AP5:
	case KEY_AP6:
		if(select_APs>key)
		{
			keyboard();		
			while(1)
			{	
				status = proc_key_key();				
				
				if(status == KEY_REFRESH)
					return KEY_REFRESH;
				else if(status == KEY_RETURN)
				{							
					connect_ssid(key);		
					return KEY_RETURN;
				}
			}		
		}
		break;		
	case KEY_REFRESH:
		return KEY_REFRESH;
		break;
	case KEY_RETURN:		
		return KEY_RETURN;		
		break;
	}
	return 1;
}


int proc_key_main()
{
	char ch;
	int x,y;
	if(get_touchxy(&x,&y))
	{
		bool valid = true;
		debugprintf("X:%03d, Y:%03d \r\n",x,y);
		if(check_collisionrect(&rect_refresh,x,y))	
		{
			stop_timer(3);
			return keyproc_main(KEY_REFRESH);
		}
		else if(check_collisionrect(&rect_acess,x,y))	
		{
			stop_timer(3);
			return keyproc_main(KEY_ACESS);		
		}
		else if(check_collisionrect(&rect_home,x,y))	
		{
			stop_timer(3);
			return keyproc_main(KEY_RETURN);
		}
		else
		{
			valid = false;
		}
		if(valid)
			snd_ok();
		else
			snd_fail();
	}
	if(uart_getch(0,&ch))
	{
		if(ch=='1')
		{
			return keyproc_main(KEY_REFRESH);
		}
		else if(ch=='2')
		{
			return keyproc_main(KEY_ACESS);
		}		
		else if(ch=='0')
		{
			return keyproc_main(KEY_RETURN);
		}
			
	}
	else 
		return 0;
	return 1;
}



int proc_key_scan()
{
	int x,y;
	if(get_touchxy(&x,&y))
	{
		bool valid = true;
		debugprintf("X:%03d, Y:%03d \r\n",x,y);
		
		if(check_collisionrect(&rect_home,x,y))	
		{
			return keyproc_scan(KEY_RETURN);
		}
		else if(check_collisionrect(&rect_refresh,x,y))	
		{
			return keyproc_scan(KEY_REFRESH);
		}
		else if(check_collisionrect(&rect_signal[0],x,y))
		{
			return keyproc_scan(KEY_AP1);
		}
		else if(check_collisionrect(&rect_signal[1],x,y))
		{
			return keyproc_scan(KEY_AP2);
		}
		else if(check_collisionrect(&rect_signal[2],x,y))
		{
			return keyproc_scan(KEY_AP3);
		}
		else if(check_collisionrect(&rect_signal[3],x,y))
		{
			return keyproc_scan(KEY_AP4);
		}
		else if(check_collisionrect(&rect_signal[4],x,y))
		{
			return keyproc_scan(KEY_AP5);
		}
		else if(check_collisionrect(&rect_signal[5],x,y))
		{
			return keyproc_scan(KEY_AP6);
		}
		else
		{
			valid = false;
		}
		if(valid)
			snd_ok();
		else
			snd_fail();
	}
	
	return 1;
}



void input_key(U8 ch)
{
	if(select_pw_count<20)
	{
		select_pw[select_pw_count] = ch;		
		draw_rectfill(pw_start,40,400,24,MAKE_COLORREF(255,255,255));		
		egl_font_set_color(g_pFontHan, MAKE_COLORREF(0,0,0));
		bmpfont_setautokerning(g_pFontHan,false);
		bmpfont_setkerning(g_pFontHan,-4);
		bmpfont_draw(g_pFontHan,pw_start,40,select_pw);				
		bmpfont_setkerning(g_pFontHan,0);
		bmpfont_setautokerning(g_pFontHan,true);
		select_pw_count++;		
	}	
}

void delete_key()
{
	if(select_pw_count>0)
	{
		select_pw_count--;
		select_pw[select_pw_count] = 0;				
		draw_rectfill(pw_start+(select_pw_count*pw_width),40,16,24,MAKE_COLORREF(255,255,255));
	}
}

/* 1   2   3   4   5   6   7   8   9   0
   q   w   e   r   t   y   u   i   o   p
   a   s   d   f   g   h   j   k   l
   z   x   c   v   b   n   m   <-
   -   _   spacebar    .  <=  enter      */

RECT rect_key[43] = {  {7,136,70,56},   {86,136,70,56},  {165,136,70,56},  {243,136,70,56},  {322,136,70,56},  {400,136,70,56},  {478,136,70,56},  {560,136,70,56},  {639,136,70,56},  {717,136,70,56},
	                   {7,204,70,56},   {86,204,70,56},  {165,204,70,56},  {243,204,70,56},  {322,204,70,56},  {400,204,70,56},  {478,204,70,56},  {560,204,70,56},  {639,204,70,56},  {717,204,70,56},
	                  {50,275,70,56},  {128,275,70,56},  {210,275,70,56},  {286,275,70,56},  {365,275,70,56},  {444,275,70,56},  {523,275,70,56},  {602,275,70,56},  {680,275,70,56},  
					  {128,347,70,56},  {210,347,70,56},  {286,347,70,56},  {365,347,70,56},  {444,347,70,56},  {523,347,70,56},  {602,347,70,56},  {684,347,110,56}, 
					 {128,419,70,56},  {210,419,70,56},  {286,419,230,56}, {523,419,70,56},  {602,419,70,56},  {681,419,110,56}  
					};

int proc_key_key()
{
	int x,y;
	if(get_touchxy(&x,&y))
	{
		bool valid = true;
		debugprintf("X:%03d, Y:%03d \r\n",x,y);
		
		if(y>136 && y< 192)
		{
			if(check_collisionrect(&rect_key[0],x,y))	
			{
				input_key('1');				
			}
			else if(check_collisionrect(&rect_key[1],x,y))	
			{
				input_key('2');
			}
			else if(check_collisionrect(&rect_key[2],x,y))	
			{
				input_key('3');
			}
			else if(check_collisionrect(&rect_key[3],x,y))	
			{
				input_key('4');
			}
			else if(check_collisionrect(&rect_key[4],x,y))	
			{
				input_key('5');
			}
			else if(check_collisionrect(&rect_key[5],x,y))	
			{
				input_key('6');
			}
			else if(check_collisionrect(&rect_key[6],x,y))					
			{
				input_key('7');
			}
			else if(check_collisionrect(&rect_key[7],x,y))	
			{
				input_key('8');
			}
			else if(check_collisionrect(&rect_key[8],x,y))	
			{
				input_key('9');
			}
			else if(check_collisionrect(&rect_key[9],x,y))	
			{
				input_key('0');
			}
			else
			{
				valid = false;
			}			
		}
		else if(y>204 && y<260)
		{
			if(check_collisionrect(&rect_key[10],x,y))	
			{
				input_key('q');
			}
			else if(check_collisionrect(&rect_key[11],x,y))	
			{
				input_key('w');
			}
			else if(check_collisionrect(&rect_key[12],x,y))	
			{
				input_key('e');
			}
			else if(check_collisionrect(&rect_key[13],x,y))	
			{
				input_key('r');
			}
			else if(check_collisionrect(&rect_key[14],x,y))	
			{
				input_key('t');
			}
			else if(check_collisionrect(&rect_key[15],x,y))	
			{
				input_key('y');
			}
			else if(check_collisionrect(&rect_key[16],x,y))	
			{
				input_key('u');
			}
			else if(check_collisionrect(&rect_key[17],x,y))	
			{
				input_key('i');
			}
			else if(check_collisionrect(&rect_key[18],x,y))	
			{
				input_key('o');
			}
			else if(check_collisionrect(&rect_key[19],x,y))	
			{
				input_key('p');
			}
			else
			{
				valid = false;
			}						
		}
		else if(y>275 && y<331)
		{
			if(check_collisionrect(&rect_key[20],x,y))	
			{
				input_key('a');
			}
			else if(check_collisionrect(&rect_key[21],x,y))	
			{
				input_key('s');
			}
			else if(check_collisionrect(&rect_key[22],x,y))	
			{
				input_key('d');
			}
			else if(check_collisionrect(&rect_key[23],x,y))	
			{
				input_key('f');
			}
			else if(check_collisionrect(&rect_key[24],x,y))	
			{
				input_key('g');
			}
			else if(check_collisionrect(&rect_key[25],x,y))	
			{
				input_key('h');
			}
			else if(check_collisionrect(&rect_key[26],x,y))	
			{
				input_key('j');
			}
			else if(check_collisionrect(&rect_key[27],x,y))	
			{
				input_key('k');
			}
			else if(check_collisionrect(&rect_key[28],x,y))	
			{
				input_key('l');
			}			
			else
			{
				valid = false;
			}
			
		}
		else if(y>347 && y<403)
		{
			if(check_collisionrect(&rect_key[29],x,y))	
			{
				input_key('z');
			}
			else if(check_collisionrect(&rect_key[30],x,y))	
			{
				input_key('x');
			}
			else if(check_collisionrect(&rect_key[31],x,y))	
			{
				input_key('c');
			}
			else if(check_collisionrect(&rect_key[32],x,y))	
			{
				input_key('v');
			}
			else if(check_collisionrect(&rect_key[33],x,y))	
			{
				input_key('b');
			}
			else if(check_collisionrect(&rect_key[34],x,y))	
			{
				input_key('n');
			}
			else if(check_collisionrect(&rect_key[35],x,y))	
			{
				input_key('m');
			}
			else if(check_collisionrect(&rect_key[36],x,y))	
			{
				delete_key();
			}			
			else
			{
				valid = false;
			}
			
		}
		else if(y>419 && y<475)
		{
			if(check_collisionrect(&rect_key[37],x,y))	
			{
				input_key('-');
			}
			else if(check_collisionrect(&rect_key[38],x,y))	
			{
				input_key('_');
			}
			else if(check_collisionrect(&rect_key[39],x,y))	
			{
				input_key(' ');
			}
			else if(check_collisionrect(&rect_key[40],x,y))	
			{
				input_key('.');
			}
			else if(check_collisionrect(&rect_key[41],x,y))	
			{
				select_pw_count = 0;
				memset(select_pw,0,20);
				snd_touch();
				return KEY_REFRESH;
			}
			else if(check_collisionrect(&rect_key[42],x,y))	
			{				
				snd_ok();
				return KEY_RETURN;			
			}			
			else
			{
				valid = false;
			}			
		}
		else
		{
			valid = false;
		}		
		if(valid)
			snd_key();
		else
			snd_fail();
		
		delayms(500);
	}
	
	
	return 1;
}


void weather_Info_Init()
{
	U8 rdat;	
	
	uart_putstring(1, "set dns name weather.yahooapis.com\r");
	WDEBUGPRINTF("\t => Set DNS Site!\r\n");
	while(1) {
		if(uart_getch(1, &rdat)) {
			if(rdat=='<') break;
			WUART_PUTCH(0, rdat);
		}
	}
		
	wait_flush();
	
	uart_putstring(1, "set com remote GET$/forecastrss?w=1132599&u=c\r");  //area : seoul
	WDEBUGPRINTF("\t => Set Com Remote!\r\n");
	while(1) {
		if(uart_getch(1, &rdat)) {
			if(rdat=='<') break;
			WUART_PUTCH(0, rdat);
		}
	}
	
	wait_flush();
	
	uart_putstring(1, "set ip proto 18\r");
	WDEBUGPRINTF("\t => Set IP Proto!\r\n");
	while(1) {
		if(uart_getch(1, &rdat)) {
			if(rdat=='<') break;
			WUART_PUTCH(0, rdat);
		}
	}
	
	wait_flush();
	
	uart_putstring(1, "set ip host 0\r");
	WDEBUGPRINTF("\t => Set IP Host!\r\n");
	while(1) {
		if(uart_getch(1, &rdat)) {
			if(rdat=='<') break;
			WUART_PUTCH(0, rdat);
		}
	}
	
	wait_flush();
	
	uart_putstring(1, "set ip remote 80\r");
	WDEBUGPRINTF("\t => Set IP Remote!\r\n");
	while(1) {
		if(uart_getch(1, &rdat)) {
			if(rdat=='<') break;
			WUART_PUTCH(0, rdat);
		}
	}
	
	wait_flush();
	
}

bool adc171_init=0;

static struct _tagWeather
		{
			char* status;			
			char* kor_satus;
			char* imagename;
		} Weather_status[] = {								
							  {"Sunny"                  ,"≥Øææ : ∏º¿Ω"                ,"weather/sunny.tga"},			
							  {"Clear"                  ,"≥Øææ : ∏º¿Ω"                ,"weather/sunny.tga"},			
							  {"Cloudy"                 ,"≥Øææ : »Â∏≤"                ,"weather/cloudy.tga"},			
							  {"Mostly Cloudy"          ,"≥Øææ : ¥Î√º∑Œ »Â∏≤"         ,"weather/mostly_cloudy.tga"},			
							  {"Partly Cloudy"          ,"≥Øææ : ∫Œ∫–¿˚¿∏∑Œ »Â∏≤"     ,"weather/partly_cloudy.tga"},			
							  {"Drizzle"                ,"≥Øææ : ¿ÃΩΩ∫Ò"              ,"weather/mist.tga"},			
							  {"Freezing Drizzle"       ,"≥Øææ : º≠∏Æ"                ,"weather/sleet.tga"},			
					  		  {"Foggy"                  ,"≥Øææ : æ»∞≥"                ,"weather/fog.tga"},			
							  {"Smoky"                  ,"≥Øææ : ¬£¿∫ æ»∞≥"           ,"weather/fog.tga"},			
							  {"Sleet"                  ,"≥Øææ : ¡¯¥´±˙∫Ò"            ,"weather/sleet.tga"},			
							  {"Haze"                   ,"≥Øææ : øØ¿∫ æ»∞≥"           ,"weather/fog.tga"},			 
							  {"Hail"                   ,"≥Øææ : ∆¯º≥"                ,"weather/snow.tga"},								  
							  {"Dust"                   ,"≥Øææ : »≤ªÁ"                ,"weather/dust.tga"},			
							  {"Snow"                   ,"≥Øææ : ¥´"                  ,"weather/sleet.tga"},			
							  {"Thunderstorms"          ,"≥Øææ : ∞≠øÏ(√µµ’,π¯∞≥ µøπ›)","weather/thunderstorm.tga"},							  
							  {"Snow Showers"           ,"≥Øææ : «‘π⁄¥´"              ,"weather/snow.tga"},										  							  
							  {"Mostly Sunny"           ,"≥Øææ : ∏º¿Ω"                ,"weather/sunny.tga"},										  
							  {"Partly Sunny"           ,"≥Øææ : ¥Î√º∑Œ ∏º¿Ω"         ,"weather/partly_cloudy.tga"},						                  
							  {"Overcast"               ,"≥Øææ : ∏≈øÏ »Â∏≤"           ,"weather/cloudy.tga"},			
							  {"Mist"                   ,"≥Øææ : ¿ÃΩΩ∫Ò"              ,"weather/mist.tga"},										  
							  {"Light Rain"             ,"≥Øææ : ¿ÃΩΩ∫Ò"              ,"weather/mist.tga"},			
							  {"Rain"                   ,"≥Øææ : ∫Ò"                  ,"weather/rain.tga"},			
							  {"Showers"                ,"≥Øææ : º“≥™±‚"              ,"weather/rain.tga"},			
							  {"Scattered Showers"      ,"≥Øææ : º“≥™±‚"              ,"weather/rain.tga"},			
							  {"Scattered Thunderstorms","≥Øææ : ±§ø™º∫ ≥˙øÏ"         ,"weather/thunderstorm.tga"},			
							  {"Isolated Thunderstorms" ,"≥Øææ : ±π¡ˆº∫ ≥˙øÏ"         ,"weather/thunderstorm.tga"},			
							  {"Flurries"               ,"≥Øææ : ¿˚¿∫æÁ¿« ¥´"         ,"weather/sleet.tga"},			
							  {"Light Snow"             ,"≥Øææ : ¥´"                  ,"weather/sleet.tga"},										   
							  {"Storm"                  ,"≥Øææ : ≈¬«≥"                ,"weather/thunderstorm.tga"},			
							  {"Rain and Snow"          ,"≥Øææ : ∫Ò øÕ ¥´"            ,"weather/rainnsnow.tga"},			
							  {"Chance of Rain"         ,"≥Øææ : ∫Ò øπªÛ"             ,"weather/chanceofrain.tga"},			
							  {"Chance of Storm"        ,"≥Øææ : ≈¬«≥ øπªÛ"           ,"weather/chanceoftstorm.tga"},			
							  {"Chance of TStorm"       ,"≥Øææ : ∞≠øÏ øπªÛ"           ,"weather/chanceoftstorm.tga"},			
							  {"Icy"                    ,"≥Øææ : æÛ¿Ω"                ,"weather/icy.tga"},			
							  {"Tornado"                ,"≥Øææ : ≈¬«≥"                ,"weather/thunderstorm.tga"},			
							  {"Tropical Storm"         ,"≥Øææ : ≈¬«≥"                ,"weather/thunderstorm.tga"},			
							  {"Hurricane"              ,"≥Øææ : ≈¬«≥"                ,"weather/thunderstorm.tga"},			
							  {"Severe Thunderstorms"   ,"≥Øææ : ±§ø™º∫ ≥˙øÏ"         ,"weather/thunderstorm.tga"},			
							  {"Mixed Rain and Snow"    ,"≥Øææ : ∫Ò øÕ ¥´"            ,"weather/rainnsnow.tga"},			
							  {"Mixed Rain and Sleet"   ,"≥Øææ : ∫Ò øÕ ¥´"            ,"weather/rainnsnow.tga"},			
							  {"Freezing Rain"          ,"≥Øææ : º≠∏Æ"                ,"weather/sleet.tga"},			
							  {"Snow Flurries"          ,"≥Øææ : ¥´"                  ,"weather/sleet.tga"},			
							  {"Light Snow Showers"     ,"≥Øææ : ¥´"                  ,"weather/sleet.tga"},			
							  {"Blowing Snow"           ,"≥Øææ : ¥´"                  ,"weather/sleet.tga"},			
							  {"Blustery"               ,"≥Øææ : ≈¬«≥"                ,"weather/thunderstorm.tga"},			
							  {"Windy"                  ,"≥Øææ : ¥Î√º∑Œ »Â∏≤"         ,"weather/mostly_cloudy.tga"},			
							  {"Cold"                   ,"≥Øææ : æÛ¿Ω"                ,"weather/icy.tga"},			
							  {"Fair"                   ,"≥Øææ : ∏º¿Ω"                ,"weather/sunny.tga"},		
							  {"Mixed Rain and Hail"    ,"≥Øææ : ∫Ò øÕ ¥´"            ,"weather/rainnsnow.tga"},			
							  {"Hot"                    ,"≥Øææ : ∏º¿Ω"                ,"weather/sunny.tga"},			
							  {"Heavy Snow"             ,"≥Øææ : «‘π⁄¥´"              ,"weather/snow.tga"},		
							  {"Thundershowers		"   ,"≥Øææ : ±§ø™º∫ ≥˙øÏ"         ,"weather/thunderstorm.tga"},			
			                  {0,} 
		};		

	
		
		
		
void weather_init()
{	
	uart_config(1,9600,DATABITS_8,STOPBITS_1,UART_PARNONE);
	//adc-171 reset
	*R_GP0DIR = 1<<7;
	*R_GP0OLOW = 1<<7;		
	delayms(100);
	*R_GP0OHIGH = 1<<7;				
	delayms(500);
	f_chdir("..");	
	weather_bg = loadbmp("weather/weather_bg.bmp");		
	
	weather_home = loadtga("icon/Button-Reload-icon.tga");
	weather_refresh = loadtga("weather/refresh.tga");	
	weather_acess[0] = loadtga("weather/acess-point1.tga");	
	weather_acess[1] = loadtga("weather/acess-point2.tga");	
	weather_acess[2] = loadtga("weather/acess-point3.tga");		
	weather_acess[3] = loadtga("weather/acess-point4.tga");		
	
	weather_signal[0] = loadtga("weather/signal_low.tga");		
	weather_signal[1] = loadtga("weather/signal_mid.tga");	
	weather_signal[2] = loadtga("weather/signal_high.tga");	
	
	int i = 0;	
	
	for(i=0;i<3;i++)
	{
		if(EnterCmdMode()==1)
		{
			delayms(500);
			uart_putch(1,'\r');	
			uart_putstring(1,"set w j 0\r");		
			wait_aok();		
			weather_Info_Init();
			
			set_interrupt(INTNUM_TIMER3,TIMER3ISR);	
			adc171_init = 1;
			break;
		}
	}
	if(i==3)
	{
		debugprintf("ADC-171 Init Fail..\r\n");
		adc171_init = 0;
	}		
}


void weather()
{
	int i=0;
	U8 rdat;
	U8 temp[1024];	
	U8 tmp_city[10];	
	U8 tmp_cond[30];
	U8 tmp_temp[4];
	U8 tmp_humi[4];		
	U8 tmp_wind[30];		
	U8 buf[30];
	U8 tmp_wind_speed[10];
	U8 tmp_time[10];
	U8 ssid[30];
	
	time_t rtc_epoch;
	struct tm ts;
	
	int year;
	int month;
	int date;
	int hour;
	int min;
	int sec;	
	
	set_draw_target(getbackframe());
	
	draw_surface(weather_bg,0,0);	
	
	egl_font_set_color(g_pFontHan, MAKE_COLORREF(255,255,0));
	bmpfont_draw(g_pFontHan, 180,220,"ø¨∞· »Æ¿Œ ¡ﬂ ¿‘¥œ¥Ÿ...");	
	flip();
	set_draw_target(getfrontframe());
	wait_flush();	
	
	if(GetAP_ConnectStatus(ssid)==0)
	{
		connect_failed();
		return;
	}	
	
	wait_flush();
	
	uart_putstring(1,"\rset time zone 15\r");
	wait_aok();
	
	uart_putstring(1,"\rtime\r");
	
	int time_count = 0;
	
retime:		
	i=0;		
	uart_putstring(1,"show t\r");
	
	while(1) 
	{
		if(uart_getch(1,&rdat))
		{			
			WUART_PUTCH(0, rdat);
			temp[i]=rdat;
			if(rdat == 0x0a) 
			{					
				if(strncmp(temp,"Time NOT SET",12)==0)
				{		
					uart_putstring(1,"\rtime\r");
					delayms(1000);
					i=0;
					time_count++;
					if(time_count>10)
					{
						connect_failed();
						return;
					}
					goto retime;									
				}									
				else
				{
					if(strncmp(temp,"Time=", 5)==0) 				
					break;
				}
				
				i=0;				
			}
			else
			{
				i++;
			}			
		}		
	}	
	
	i=0;
	uart_putstring(1,"show t t\r");
	
	while(1) 
	{
		if(uart_getch(1,&rdat))
		{
			temp[i]=rdat;
			WUART_PUTCH(0, rdat);
			if(rdat == 0x0a) 
			{	
				if(strncmp(temp, "RTC=",4)==0) 
				{	
					rtc_epoch = strtoul(&temp[4],NULL,10);					
					i=0;
					break;				
				}	
			i=0;
			}
			else
			{
				i++;
			}			
		}
	}	
	
	rtc_epoch += 32400; // GMT+9
	ts = *gmtime(&rtc_epoch);
	
	sec = ts.tm_sec;
	hour = ts.tm_hour;
	min = ts.tm_min;
	year = ts.tm_year;
	year+=1900;
	month = ts.tm_mon+1;
	date = ts.tm_mday;		
	
	uart_putstring(1,"open\r");
	while(1) {
			if((rdat=UartGetC(1)) == 0x0a) {
				WUART_PUTCH(0, rdat);
				break;
			}
			WUART_PUTCH(0, rdat);
	}
	
	
	i=0;
	char *pt=NULL;	
	int timeout = 0x4fffff;
	reParsing1:
		rdat=UartGetC(1);
		WUART_PUTCH(0, rdat);
		
		while(1) {
			if(rdat == '*') {
				if((rdat=UartGetC(1)) == 'O') {
					WUART_PUTCH(0, rdat);
					if((rdat=UartGetC(1)) == 'P') {
						WUART_PUTCH(0, rdat);
						if((rdat=UartGetC(1)) == 'E') {
							WUART_PUTCH(0, rdat);
							if((rdat=UartGetC(1)) == 'N') {
								WUART_PUTCH(0, rdat);
								if((rdat=UartGetC(1)) == '*') {
									WUART_PUTCH(0, rdat);
									break;
								}
							}
						}
					}
				}
			}
			else {
				temp[i] = rdat;
				if(rdat == '>')
				{					
					i=0;
				}
				pt=strstr(temp, "Connect FAILED");				
				if(pt>0) {
					WDEBUGPRINTF("\r\n\tConnect Failed!!!\r\n");					
					uart_putstring(1, "\r\n\r\n");						
					connect_failed();
					return;
				}
				
				pt=strstr(temp, "ERR");				
				if(pt>0) {
					WDEBUGPRINTF("\r\n\tConnect Failed!!!\r\n");					
					uart_putstring(1, "\r\n\r\n");						
					connect_failed();
					return;
				}				
				i++;
				
				goto reParsing1;
			}
			timeout--;
			if(timeout==0)
			{
				WDEBUGPRINTF("\r\n\tConnect Failed!!!\r\n");				
				uart_putstring(1, "\r\n\r\n");						
				connect_failed();
				return;
			}
		}

		WDEBUGPRINTF("\r\nRX START!!!\r\n");
		delayms(500);
		
		draw_surface(weather_bg,0,0);		
		egl_font_set_color(g_pFontHan, MAKE_COLORREF(255,255,0));
		bmpfont_draw(g_pFontHan, 180,220,"±‚ªÛ ¡§∫∏ ºˆ¡˝ ¡ﬂ ¿‘¥œ¥Ÿ...");
		
		uart_putstring(1, "\r");
		i=0;
	
		U8 *tmp;
		int m;
		int n;
		while(1) 
		{
			rdat=UartGetC(1);
			temp[i]=rdat;
			WUART_PUTCH(0, rdat);						
			pt=strstr(temp, "Disconn");				
			if(pt>0) {
				WDEBUGPRINTF("\r\n\tConnect Failed!!!\r\n");				
				uart_putstring(1, "\r\n\r\n");						
				connect_failed();
				return;
			}			
			if((rdat == 0x0a) || (rdat == 0x0d)) {
				if((pt = strstr(temp, "<title>Conditions for "))>0) {
					m = (int)((int)pt - (int)temp);
					n=0;
					while(1) {
						if(temp[m+22+n] == '<') {
							temp[m+22+n] = 0;
							break;
						}
						n++;
					}
					strcpy(tmp_city, &temp[m+22]);					
				}
				else if((pt = strstr(temp, "<lastBuildDate>"))>0) {
					m = (int)((int)pt - (int)temp);
					n=0;
					while(1) {
						if(temp[m+15+n] == '<') {
							temp[m+15+n] = 0;
							break;
						}
						n++;
					}
					strcpy(tmp_time, &temp[m+15]);					
				}
				else if((pt = strstr(temp, "condition  text=\""))>0) {
					m = (int)((int)pt - (int)temp);
					n=0;
					while(1) {
						if(temp[m+17+n] == '"') {
							temp[m+17+n] = 0;
							break;
						}
						n++;
					}
					strcpy(tmp_cond, &temp[m+17]);
					
					tmp = &temp[m+17+n+1];

					if((pt = strstr(tmp, "temp=\""))>0) {
						m = (int)((int)pt - (int)tmp);
						n=0;
						while(1) {
							if(tmp[m+6+n] == '"') {
								tmp[m+6+n] = 0;
								break;
							}
							n++;
						}
						strcpy(tmp_temp, &tmp[m+6]);						
					}
				}
				else if((pt = strstr(temp, "atmosphere humidity=\""))>0) {
					m = (int)((int)pt - (int)temp);
					n=0;
					while(1) {
						if(temp[m+21+n] == '"') {
							temp[m+21+n] = 0;
							break;
						}
						n++;
					}
					strcpy(tmp_humi, &temp[m+21]);					
				}
				else if((pt = strstr(temp, "direction=\""))>0) {
					m = (int)((int)pt - (int)temp);
					n=0;
					while(1) {
						if(temp[m+11+n] == '"') {
							temp[m+11+n] = 0;
							break;
						}
						n++;
					}
					strcpy(tmp_wind, &temp[m+11]);					

					tmp = &temp[m+11+n+1];

					if((pt = strstr(tmp, "speed=\""))>0) {
						m = (int)((int)pt - (int)tmp);
						n=0;
						while(1) {
							if(tmp[m+7+n] == '"') {
								tmp[m+7+n] = 0;
								break;
							}
							n++;
						}
						strcpy(tmp_wind_speed, &tmp[m+7]);						
					}
				}
				else if((pt = strstr(temp, "</rss>"))>0) {
					break;
				}
				
				i=0;
			}
			else {
				i++;
			}		
		}
	/*
		while(1) {
			rdat=UartGetC(1);
			WUART_PUTCH(0, rdat);
			if(rdat == '*') {
				if((rdat=UartGetC(1)) == 'C') {
					WUART_PUTCH(0, rdat);
					if((rdat=UartGetC(1)) == 'L') {
						WUART_PUTCH(0, rdat);
						if((rdat=UartGetC(1)) == 'O') {
							WUART_PUTCH(0, rdat);
							if((rdat=UartGetC(1)) == 'S') {
								WUART_PUTCH(0, rdat);
								if((rdat=UartGetC(1)) == '*') {
									WUART_PUTCH(0, rdat);
									break;
								}
							}
						}
					}
				}
			}
		}		*/
	
		draw_surface(weather_bg,0,0);
		draw_surface(weather_home,rect_home.x,rect_home.y);
		draw_surface(weather_refresh,rect_refresh.x,rect_refresh.y);
		draw_surface(weather_acess[3],rect_acess.x,rect_acess.y);
		set_timer(3,1000);
		
		i=0;
		while(1) // weather status
		{
			if(Weather_status[i].status==0)
				break;
			
			if(strcmp(tmp_cond, Weather_status[i].status)==0) {
				bmpfont_draw(g_pFontHan,font_x,font_y,Weather_status[i].kor_satus);										
				weather_icon = loadtga(Weather_status[i].imagename);
				draw_surface(weather_icon,weather_x,weather_y);
				release_surface(weather_icon);
			}
			i++;
		}				
		
		i = strtoul(tmp_wind, &pt, 10);
		if((i>=0) && (i<20)) strcpy(temp, "∫œ«≥");
		else if((i>=20) && (i<70)) strcpy(temp, "∫œµø«≥");
		else if((i>=70) && (i<110)) strcpy(temp, "µø«≥");
		else if((i>=110) && (i<160)) strcpy(temp, "≥≤µø«≥");
		else if((i>=160) && (i<200)) strcpy(temp, "≥≤«≥");
		else if((i>=200) && (i<250)) strcpy(temp, "≥≤º≠«≥");
		else if((i>=250) && (i<290)) strcpy(temp, "º≠«≥");
		else if((i>=290) && (i<340)) strcpy(temp, "∫œº≠«≥");
		else if(i>=340) strcpy(temp, "∫œ«≥");
		
		sprintf(buf,"ø¬µµ : %s µµ",tmp_temp);		
		bmpfont_draw(g_pFontHan,font_x,font_y+40,buf);
		
		sprintf(buf,"Ω¿µµ : %s %%",tmp_humi);		
		bmpfont_draw(g_pFontHan,font_x,font_y+80,buf);
		
		sprintf(buf,"«≥«‚ : %s", temp);		
		bmpfont_draw(g_pFontHan,font_x,font_y+120,buf);		
		
		sprintf(buf,"«≥º” : %s km/h", tmp_wind_speed);		
		bmpfont_draw(g_pFontHan,font_x,font_y+160,buf);
		
		sprintf(buf,"æ˜µ•¿Ã∆Æ : %04d≥‚ %02dø˘ %02d¿œ  %02dΩ√ %02d∫– %02d√ ",year,month,date,hour,min,sec);		
		bmpfont_draw(g_pFontHan,130,font_y+210,buf);

		sprintf(buf,"< SSID : %s >",ssid);
		bmpfont_draw(g_pFontHan,110,110,buf);					
		
		while(EnterCmdMode()!=1);				
		wait_flush();				
}

bool first_connect = 1;

void weather_run()
{		
	U32 status = 0;
		
	egl_font_set_color(g_pFontHan,MAKE_COLORREF(0,0,0));
	
	if(adc171_init)
	{
	
#ifdef ADC171_SETTING
			char rdat;
			char temp[255];
			int i=0;
			
			set_draw_target(getfrontframe());	
			draw_surface(weather_bg,0,0);			
			bmpfont_draw(g_pFont,180,220,"ADC 171 Setting Mode...");				
			
			while(1)
			{
				if(uart_getch(0,&rdat)) 
				{				
					if(rdat==0x03) break;
					uart_putch(1, rdat);
				}
				
				if((i=uart_getdata(1, temp, 255))>0) 
				{
					temp[i]=0;
					uart_putstring(0,temp);
				}
			}
#endif
			if(first_connect)
			{
re_scan:
				Scan_APs();
				while(1)
				{	
					status = proc_key_scan();
					
					if(status==KEY_RETURN)
						break;
					else if(status==KEY_REFRESH)
						goto re_scan;	
				}			
				first_connect=0;
			}		
			
			weather();
			while(1)
			{
				if(proc_key_main()==KEY_RETURN)
					break;										
			}
	}
	else
	{		
		draw_surface(weather_bg,0,0);
		draw_surface(weather_home,rect_home.x,rect_home.y);		
		egl_font_set_color(g_pFontHan,MAKE_COLORREF(255,255,0));
		bmpfont_draw(g_pFontHan,115,220,"ADC-171 √ ±‚»≠ø° Ω«∆–«ﬂΩ¿¥œ¥Ÿ.");
		bmpfont_draw(g_pFontHan,115,250,"ADC-171 ø¨∞· ªÛ≈¬∏¶ »Æ¿Œ«ÿ ¡÷ººø‰.");			
				
		int x,y;		
		
		while(1)
		{
			if(get_touchxy(&x,&y))
			{
				if(check_collisionrect(&rect_home,x,y))	
				{
					break;
				}
			}
		}
	}
	
	egl_font_set_color(g_pFontHan,MAKE_COLORREF(255,255,255));	
}
