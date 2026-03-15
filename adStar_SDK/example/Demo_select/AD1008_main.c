/******************************************************************************
 Copyright (C) 2012      Advanced Digital Chips Inc. 
						http://www.adc.co.kr
 Author : Software Team.

******************************************************************************/
#include "main.h"

#define DEMO_VERSION "1.0"

//#define USE_RING_BUF

extern void boardinit();	
extern void lcdon();

static RECT set_rect={180,15,64,64};

extern WAVE* wav_fail;
extern WAVE* wav_ok;
extern WAVE* wav_touch;
extern WAVE* wav_systemon;

static WAVE* wav_01_do;
static WAVE* wav_02_re;
static WAVE* wav_03_mi;
static WAVE* wav_04_pa;
static WAVE* wav_05_so;
static WAVE* wav_06_ra;
static WAVE* wav_07_si;
static WAVE* wav_08_do;

EGL_FONT* g_pFont;

SURFACE* adcLogo;
SURFACE* prog_off;
SURFACE* prog_on;
SURFACE* button_on;
SURFACE* button_off;
SURFACE* setSurf;
SURFACE* set_back;
SURFACE* set_radio;
SURFACE* set_slide;

static U8 val = 0;

int SingleMulti_x, SingleMulti_y;
int Sensitivity_x, Sensitivity_y;
int LedDimming_x, LedDimming_y;
int LedDispType_x, LedDispType_y;
int LedDispDelay_x, LedDispDelay_y;

U32 sel_SingleMulti;
U32 sel_LedDispType;
U32 sel_LedDimming;
U32 sel_LedDispDelay;
U32 sel_Sensitivity;

int sel_Exit = 0;

#ifdef USE_RING_BUF
#else
static U8 int_flag = 0;
#endif

void print_bin(unsigned char input)
{
	int i;

	for(i = 7; i>=0; i--)
		debugprintf(" %d", (input & (1<<i)) ? 1 :0);
	debugstring("\r\n");
}

extern void snd_ok();
extern void snd_fail();
extern void snd_touch();
extern void snd_systemon();


void snd_stop_all()
{
	sound_stop(wav_01_do);
	sound_stop(wav_02_re);
	sound_stop(wav_03_mi);
	sound_stop(wav_04_pa);
	sound_stop(wav_05_so);
	sound_stop(wav_06_ra);
	sound_stop(wav_07_si);
	sound_stop(wav_08_do);
}

static void snd_01()
{
	snd_stop_all();
	sound_play(wav_01_do);
}

static void snd_02()
{
	snd_stop_all();
	sound_play(wav_02_re);
}

static void snd_03()
{
	snd_stop_all();
	sound_play(wav_03_mi);
}

static void snd_04()
{
	snd_stop_all();
	sound_play(wav_04_pa);
}

static void snd_05()
{
	snd_stop_all();
	sound_play(wav_05_so);
}

static void snd_06()
{
	snd_stop_all();
	sound_play(wav_06_ra);
}

static void snd_07()
{
	snd_stop_all();
	sound_play(wav_07_si);
}

static void snd_08()
{
	snd_stop_all();
	sound_play(wav_08_do);
}

extern bool check_collision(int startx, int starty,int endx, int endy,int x, int y);
extern bool check_collisionrect(RECT* pRect,int x, int y);

#ifdef USE_RING_BUF

#define AD1008_BUF_SIZE 512

typedef struct _AD1008_RING_BUF
{
	U8    *RingBufRxInPtr;  // Pointer to where next character will be inserted
	U8    *RingBufRxOutPtr; // Pointer from where next character will be extracted
	U8    RingBufRx[AD1008_BUF_SIZE]; // Ring buffer character storage (Rx)
	U16   RingBufRxCtr;     // Number of characters in the Rx ring buffer
} AD1008_RING_BUF;

static AD1008_RING_BUF *ad1008_buf = 0;

static void InitAD1008Buf(void)
{
	if ( ad1008_buf == 0 )
	{
		ad1008_buf = malloc ( sizeof ( AD1008_RING_BUF ) );
	}

	AD1008_RING_BUF *pRing = ad1008_buf;

	pRing->RingBufRxCtr    = 0;
	pRing->RingBufRxInPtr  = &pRing->RingBufRx[0];
	pRing->RingBufRxOutPtr = &pRing->RingBufRx[0];
}

static void getad1008fifo (AD1008_RING_BUF *pbuf )
{
	U8 val = 0;
	
	if(AD1008_DetectRead(&val) < 0) {
		PRINTLINE;
		debugprintf("##Error : AD1008 DetectRead Error! \r\n");
	}
	else {
		if ( pbuf->RingBufRxCtr < AD1008_BUF_SIZE )
		{
			pbuf->RingBufRxCtr++;
			*pbuf->RingBufRxInPtr = val;
			pbuf->RingBufRxInPtr++;
			if ( pbuf->RingBufRxInPtr == &pbuf->RingBufRx[AD1008_BUF_SIZE] )
			{
				pbuf->RingBufRxInPtr = &pbuf->RingBufRx[0];
			}
		} else {
			debugstring("#ERROR : AD1008 BUFFER Overflow\r\n");
		}
	}
}

BOOL ad1008_getch(U8 *val)
{
	AD1008_RING_BUF *pbuf = ad1008_buf;
	
	if(pbuf == 0)
		return FALSE;
	
	CRITICAL_ENTER();
	
	if(pbuf->RingBufRxCtr > 0)
	{
		pbuf->RingBufRxCtr--;			/* No, decrement character count */
		*val = *pbuf->RingBufRxOutPtr++; /* Get character from buffer */
		
		/* Wrap OUT pointer     */
		if ( pbuf->RingBufRxOutPtr == &pbuf->RingBufRx[UART_BUF_SIZE] )
		{
			pbuf->RingBufRxOutPtr = &pbuf->RingBufRx[0];
		}
		
		CRITICAL_EXIT();
		return TRUE;
	} else {
		CRITICAL_EXIT();
		return FALSE;
	}
}

#endif // USE_RING_BUF

void EIRQ1ISR()
{
#ifdef USE_RING_BUF
	getad1008fifo(ad1008_buf);
#else	
	if(AD1008_DetectRead(&val) < 0) {
		PRINTLINE;
		debugprintf("##Error : AD1008 DetectRead Error! \r\n");
	}
	else {
		int_flag = 1;
	}
#endif	
}

static void proc_key_set(void)
{
	int x, y;
	
	if(get_touchxy(&x, &y))
	{
		if(check_collision(45, 85, 175, 115, x,y)) {
			SingleMulti_x = 46;
			SingleMulti_y = 93;
			snd_touch();			
			sel_SingleMulti = AD1008_SINGLE;
			goto Result_Disp;
		} else if(check_collision(45, 130, 175, 160, x,y)) {
			SingleMulti_x = 46;
			SingleMulti_y = 137;
			snd_touch();
			sel_SingleMulti = AD1008_MULTI;
			goto Result_Disp;
		}
		//////////////////////////////////////////////////////////////////

		if(check_collision(45, 240, 170, 270, x,y)) {
			LedDimming_x = 46;
			LedDimming_y = 249;
			snd_touch();			
			sel_LedDimming = LED_Dimming_0;
			goto Result_Disp;
		}
		else if(check_collision(45, 282, 170, 312, x,y)) {
			LedDimming_x = 46;
			LedDimming_y = 291;
			snd_touch();			
			sel_LedDimming = LED_Dimming_1;
			goto Result_Disp;
		}
		else if(check_collision(45, 325, 170, 355, x,y)) {
			LedDimming_x = 46;
			LedDimming_y = 333;
			snd_touch();			
			sel_LedDimming = LED_Dimming_2;
			goto Result_Disp;
		}
		else if(check_collision(45, 367, 170, 397, x,y)) {
			LedDimming_x = 46;
			LedDimming_y = 375;
			snd_touch();			
			sel_LedDimming = LED_Dimming_3;
			goto Result_Disp;
		}
		//////////////////////////////////////////////////////////////////

		if(check_collision(235, 240, 530, 270, x,y)) {
			LedDispType_x = 237;
			LedDispType_y = 249;
			snd_touch();			
			sel_LedDispType = LED_Select_ON;
			goto Result_Disp;
		}
		else if(check_collision(235, 282, 530, 312, x,y)) {
			LedDispType_x = 237;
			LedDispType_y = 291;
			snd_touch();			
			sel_LedDispType = LED_Select_OFF;
			goto Result_Disp;
		}
		else if(check_collision(235, 325, 530, 355, x,y)) {
			LedDispType_x = 237;
			LedDispType_y = 333;
			snd_touch();			
			sel_LedDispType = LED_Select_ON_Delay;
			goto Result_Disp;
		}
		else if(check_collision(235, 367, 530, 397, x,y)) {
			LedDispType_x = 237;
			LedDispType_y = 375;
			snd_touch();			
			sel_LedDispType = LED_Select_OFF_DelayOFF;
			goto Result_Disp;
		}
		//////////////////////////////////////////////////////////////////

		if(check_collision(582, 240, 755, 270, x,y)) {
			LedDispDelay_x = 584;
			LedDispDelay_y = 249;
			snd_touch();			
			sel_LedDispDelay = LED_Disp_1Sec;
			goto Result_Disp;
		}
		else if(check_collision(582, 282, 755, 312, x,y)) {
			LedDispDelay_x = 584;
			LedDispDelay_y = 291;
			snd_touch();			
			sel_LedDispDelay = LED_Disp_2Sec;
			goto Result_Disp;
		}
		else if(check_collision(582, 325, 755, 355, x,y)) {
			LedDispDelay_x = 584;
			LedDispDelay_y = 333;
			snd_touch();			
			sel_LedDispDelay = LED_Disp_3Sec;
			goto Result_Disp;
		}
		else if(check_collision(582, 367, 755, 397, x,y)) {
			LedDispDelay_x = 584;
			LedDispDelay_y = 375;
			snd_touch();			
			sel_LedDispDelay = LED_Disp_4Sec;
			goto Result_Disp;
		}
		//////////////////////////////////////////////////////////////////
		
		if(check_collision(255, 90, 295, 140, x,y)) {
			Sensitivity_x = 270;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev1;
			goto Result_Disp;
		}
		else if(check_collision(322, 90, 362, 140, x,y)) {
			Sensitivity_x = 337;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev2;
			goto Result_Disp;
		}
		else if(check_collision(389, 90, 429, 140, x,y)) {
			Sensitivity_x = 404;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev3;
			goto Result_Disp;
		}
		else if(check_collision(455, 90, 495, 140, x,y)) {
			Sensitivity_x = 470;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev4;
			goto Result_Disp;
		}
		else if(check_collision(523, 90, 563, 140, x,y)) {
			Sensitivity_x = 538;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev5;
			goto Result_Disp;
		}
		else if(check_collision(589, 90, 629, 140, x,y)) {
			Sensitivity_x = 604;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev6;
			goto Result_Disp;
		}
		else if(check_collision(656, 90, 696, 140, x,y)) {
			Sensitivity_x = 671;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev7;
			goto Result_Disp;
		}
		else if(check_collision(724, 90, 764, 140, x,y)) {
			Sensitivity_x = 739;
			Sensitivity_y = 98;
			snd_touch();
			sel_Sensitivity = Sensitivity_Lev8;
		}
		
		//////////////////////////////////////////////////////////////////
		
		if(check_collision(580, 430, 670, 468, x, y)) {
			if(AD1008_SingleMulti(sel_SingleMulti)<0) {
				debugprintf("##Error : AD1008_SingleMulti Error!\r\n");
				return;
			}
			if(AD1008_LedDisplayType(sel_LedDispType)<0) {
				debugprintf("##Error : AD1008_LedDisplayType Error!\r\n");
				return;
			}
			if(AD1008_LedDimming(sel_LedDimming)<0) {
				debugprintf("##Error : AD1008_LedDimming Error!\r\n");
				return;
			}
			if(AD1008_LedDisplayDelay(sel_LedDispDelay)<0) {
				debugprintf("##Error : AD1008_DetectMode Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH1_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH1 Sensitivity Setting Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH2_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH2 Sensitivity Setting Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH3_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH3 Sensitivity Setting Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH4_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH4 Sensitivity Setting Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH5_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH5 Sensitivity Setting Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH6_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH6 Sensitivity Setting Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH7_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH7 Sensitivity Setting Error!\r\n");
				return;
			}
			if(AD1008_SensitivitySet(AD1008_CH8_Mask, sel_Sensitivity)<0) {
				debugprintf("##Error : CH8 Sensitivity Setting Error!\r\n");
				return;
			}
			
			snd_ok();
			
			sel_Exit = 1;
			return;
		}
		
		if(check_collision(695, 430, 785, 468, x, y)) {
			snd_fail();
			sel_Exit = 1;
			return;
		}

Result_Disp:
	
		set_draw_target(getbackframe());
		draw_surface(set_back, 0, 0);
		draw_surface(set_radio, SingleMulti_x, SingleMulti_y);
		draw_surface(set_radio, LedDimming_x, LedDimming_y);
		draw_surface(set_radio, LedDispType_x, LedDispType_y);
		draw_surface(set_radio, LedDispDelay_x, LedDispDelay_y);
		draw_surface(set_slide, Sensitivity_x, Sensitivity_y);
		flip();		
		
	}
	
	return;
}

void ad1008_setting(void)
{
	int i;
	U8 reg = 0;
	U8 ad1008_reg[8] = {0, };
	
	for(i = 0; i <= 0x08; i++) {
		if(AD1008_Read(i,&reg) < 0) {
			debugprintf("##Error : AD1008_Read REG %d\r\n", i);
		} else {
			ad1008_reg[i] = reg;
		}
	}
	
	switch(ad1008_reg[0] & (1<<3)) {
		case AD1008_SINGLE :
			sel_SingleMulti = AD1008_SINGLE;
			SingleMulti_x = 46;
			SingleMulti_y = 93;
			break;
		case AD1008_MULTI :
			sel_SingleMulti = AD1008_MULTI;
			SingleMulti_x = 46;
			SingleMulti_y = 137;
			break;
		default :
			debugstring("Single or Multi option Error\r\n");
			break;
	}
	
	switch(ad1008_reg[1] & (3<<3)) {
		case LED_Select_ON:
			sel_LedDispType = LED_Select_ON;
			LedDispType_x = 237;
			LedDispType_y = 249;
			break;
		case LED_Select_OFF:
			sel_LedDispType = LED_Select_OFF;
			LedDispType_x = 237;
			LedDispType_y = 291;
			break;
		case LED_Select_ON_Delay:
			sel_LedDispType = LED_Select_ON_Delay;
			LedDispType_x = 237;
			LedDispType_y = 333;
			break;
		case LED_Select_OFF_DelayOFF:
			sel_LedDispType = LED_Select_OFF_DelayOFF;
			LedDispType_x = 237;
			LedDispType_y = 375;
			break;
		default:
			debugstring("LED Display type Read Value Error!\r\n");
			break;
	}
	
	switch(ad1008_reg[1] & 0x7) {
		case LED_Dimming_0:
			sel_LedDimming = LED_Dimming_0;
			LedDimming_x = 46;
			LedDimming_y = 249;
			break;
		case LED_Dimming_1:
			sel_LedDimming = LED_Dimming_1;
			LedDimming_x = 46;
			LedDimming_y = 291;
			break;
		case LED_Dimming_2:
			sel_LedDimming = LED_Dimming_2;
			LedDimming_x = 46;
			LedDimming_y = 333;
			break;
		case LED_Dimming_3:
			sel_LedDimming = LED_Dimming_3;
			LedDimming_x = 46;
			LedDimming_y = 375;
			break;
		default:
			debugstring("LED Dimming Level Value Error!\r\n");
			break;
	}
	
	switch(ad1008_reg[2] & 0x3) {
		case LED_Disp_1Sec:
			sel_LedDispDelay = LED_Disp_1Sec;
			LedDispDelay_x = 584;
			LedDispDelay_y = 249;
			break;
		case LED_Disp_2Sec:
			sel_LedDispDelay = LED_Disp_2Sec;
			LedDispDelay_x = 584;
			LedDispDelay_y = 291;
			break;
		case LED_Disp_3Sec:
			sel_LedDispDelay = LED_Disp_3Sec;
			LedDispDelay_x = 584;
			LedDispDelay_y = 333;
			break;
		case LED_Disp_4Sec:
			sel_LedDispDelay = LED_Disp_4Sec;
			LedDispDelay_x = 584;
			LedDispDelay_y = 375;
			break;
		default:
			debugstring("LED Display Delay Time Value Error!\r\n");
			break;
	}
	
	switch(ad1008_reg[3] & 0x7) {
		case Sensitivity_Lev1:
			sel_Sensitivity = Sensitivity_Lev1;
			Sensitivity_x = 270;
			Sensitivity_y = 98;
			break;
		case Sensitivity_Lev2:
			sel_Sensitivity = Sensitivity_Lev2;
			Sensitivity_x = 337;
			Sensitivity_y = 98;
			break;
		case Sensitivity_Lev3:
			sel_Sensitivity = Sensitivity_Lev3;
			Sensitivity_x = 404;
			Sensitivity_y = 98;
			break;
		case Sensitivity_Lev4:
			sel_Sensitivity = Sensitivity_Lev4;
			Sensitivity_x = 470;
			Sensitivity_y = 98;
			break;
		case Sensitivity_Lev5:
			sel_Sensitivity = Sensitivity_Lev5;
			Sensitivity_x = 538;
			Sensitivity_y = 98;
			break;
		case Sensitivity_Lev6:
			sel_Sensitivity = Sensitivity_Lev6;
			Sensitivity_x = 604;
			Sensitivity_y = 98;
			break;
		case Sensitivity_Lev7:
			sel_Sensitivity = Sensitivity_Lev7;
			Sensitivity_x = 671;
			Sensitivity_y = 98;
			break;
		case Sensitivity_Lev8:
			sel_Sensitivity = Sensitivity_Lev8;
			Sensitivity_x = 739;
			Sensitivity_y = 98;
			break;
		default:
			debugstring("Sensitivity Value Error!\r\n");
			break;
	}
	
	set_draw_target(getbackframe());
	draw_surface(set_back, 0, 0);
	draw_surface(set_radio, SingleMulti_x, SingleMulti_y);
	draw_surface(set_radio, LedDimming_x, LedDimming_y);
	draw_surface(set_radio, LedDispType_x, LedDispType_y);
	draw_surface(set_radio, LedDispDelay_x, LedDispDelay_y);
	draw_surface(set_slide, Sensitivity_x, Sensitivity_y);	
	flip();
	
	sel_Exit = 0;
	
	while(1) {
		proc_key_set();
		if(sel_Exit)
			break;
	}
}

void draw_error(void)
{
	setdrawtarget(getbackframe());
	drawsetrgb(255,255,255);
	drawrectfill(0,0,800,480);
	drawsurface(adcLogo, 15, 3);
	drawsurface(setSurf, 180, 15);
	
	bmpfont_draw(g_pFont,100,150,"AD1008 Error!");
	bmpfont_draw(g_pFont,50,190,"Please check AD1008 connection!");
	
	drawsurface(button_on, 700, 50);
	drawsurface(button_on, 700, 100);
	drawsurface(button_on, 700, 150);
	drawsurface(button_on, 700, 200);
	drawsurface(prog_on, 700, 250);
	drawsurface(prog_on, 700, 300);
	drawsurface(prog_on, 700, 350);
	drawsurface(prog_on, 700, 400);
	flip();
}

void draw_init(void)
{
	int i;
	U8 reg = 0;
	U8 ad1008_reg[8] = {0, };
	
	for(i = 0; i <= 0x08; i++) {
		if(AD1008_Read(i,&reg) < 0) {
			debugprintf("##Error : AD1008_Read REG %d\r\n", i);
		} else {
			debugprintf("REG %d : ", i);
			ad1008_reg[i] = reg;
			print_bin(ad1008_reg[i]);
		}
	}
	
	for(i = 0; i < 2; i++) {
		set_draw_target(getbackframe());				
		draw_rectfill(0,0,800,480,MAKE_COLORREF(255,255,255));
		draw_surface(adcLogo, 15, 3);
		draw_surface(setSurf, 180, 15);
		
		bmpfont_draw(g_pFont,100,150,"AD1008 customer parameter");
		bmpfont_draw(g_pFont,50,190,"- Single or Multi option : ");
		bmpfont_draw(g_pFont,50,220,"- Operating mode : ");
		bmpfont_draw(g_pFont,50,250,"- LED Display setting : ");
		bmpfont_draw(g_pFont,50,310,"- LED Dimming : ");
		bmpfont_draw(g_pFont,50,340,"- Detect mode (Frequency) setting : ");
		bmpfont_draw(g_pFont,50,370,"- Display Delay time setting : ");
		bmpfont_draw(g_pFont,50,400,"- Channel sensitivity setting : ");
		
		if((ad1008_reg[0] & (1<<3)) == AD1008_SINGLE)
			bmpfont_draw(g_pFont,330,190,"Single mode");
		else if((ad1008_reg[0] & (1<<3)) == AD1008_MULTI)
			bmpfont_draw(g_pFont,330,190,"Multi mode");
		
		if((ad1008_reg[0] & 7) == BF_Mode)
			bmpfont_draw(g_pFont,260,220,"BF Mode always");
		else if((ad1008_reg[0] & 7) == FS_Mode)
			bmpfont_draw(g_pFont,260,220,"FS Mode");
		else if((ad1008_reg[0] & 7) == SL_Mode)
			bmpfont_draw(g_pFont,260,220,"SL Mode");
		else if((ad1008_reg[0] & 7) == BF_Mode_always)
			bmpfont_draw(g_pFont,260,220,"BF Mode always");
		else if((ad1008_reg[0] & 7) == BS_Mode_always)
			bmpfont_draw(g_pFont,260,220,"BS Mode always");
		else if((ad1008_reg[0] & 7) == Sleep_Mode_always)
			bmpfont_draw(g_pFont,260,220,"Sleep Mode always");		

		if((ad1008_reg[1] & (3<<3)) == LED_Select_ON)
			bmpfont_draw(g_pFont,70,280,"Select key on mode");
		else if((ad1008_reg[1] & (3<<3)) == LED_Select_OFF)
			bmpfont_draw(g_pFont,70,280,"All on and select key off mode");
		else if((ad1008_reg[1] & (3<<3)) == LED_Select_ON_Delay)
			bmpfont_draw(g_pFont,70,280,"Select key on and delayed off mode");
		else if((ad1008_reg[1] & (3<<3)) == LED_Select_OFF_DelayOFF)
			bmpfont_draw(g_pFont,70,280,"Select key off & other keys all on and delayed all off mode");
		
		if((ad1008_reg[1] & 7) == LED_Dimming_0)
			bmpfont_draw(g_pFont,230,310,"ILED = Level 0");
		if((ad1008_reg[1] & 7) == LED_Dimming_1)
			bmpfont_draw(g_pFont,230,310,"ILED = Level 1");
		if((ad1008_reg[1] & 7) == LED_Dimming_2)
			bmpfont_draw(g_pFont,230,310,"ILED = Level 2");
		if((ad1008_reg[1] & 7) == LED_Dimming_3)
			bmpfont_draw(g_pFont,230,310,"ILED = Level 3");		
		
		if((ad1008_reg[2] & (3<<2)) == Detect_Mode_F3)
			bmpfont_draw(g_pFont,440,340,"about fixed f3");
		else if((ad1008_reg[2] & (3<<2)) == Detect_Mode_F4)
			bmpfont_draw(g_pFont,440,340,"about fixed f4");
		else if((ad1008_reg[2] & (3<<2)) == Detect_Mode_F3F4)
			bmpfont_draw(g_pFont,440,340,"f3 and f4 rotation");
		else if((ad1008_reg[2] & (3<<2)) == Detect_Mode_Full)
			bmpfont_draw(g_pFont,440,340,"Full rotation");		
		
		if((ad1008_reg[2] & 3) == LED_Disp_1Sec)
			bmpfont_draw(g_pFont,370,370,"about 1 sec");
		else if((ad1008_reg[2] & 3) == LED_Disp_2Sec)
			bmpfont_draw(g_pFont,370,370,"about 2 sec");
		else if((ad1008_reg[2] & 3) == LED_Disp_3Sec)
			bmpfont_draw(g_pFont,370,370,"about 3 sec");
		else if((ad1008_reg[2] & 3) == LED_Disp_4Sec)
			bmpfont_draw(g_pFont,370,370,"about 4 sec");
		
		if((ad1008_reg[3] & 7) == Sensitivity_Lev1)
			bmpfont_draw(g_pFont,380,400,"Level 1");
		else if((ad1008_reg[3] & 7) == Sensitivity_Lev2)
			bmpfont_draw(g_pFont,380,400,"Level 2");
		else if((ad1008_reg[3] & 7) == Sensitivity_Lev3)
			bmpfont_draw(g_pFont,380,400,"Level 3");
		else if((ad1008_reg[3] & 7) == Sensitivity_Lev4)
			bmpfont_draw(g_pFont,380,400,"Level 4");
		else if((ad1008_reg[3] & 7) == Sensitivity_Lev5)
			bmpfont_draw(g_pFont,380,400,"Level 5");
		else if((ad1008_reg[3] & 7) == Sensitivity_Lev6)
			bmpfont_draw(g_pFont,380,400,"Level 6");
		else if((ad1008_reg[3] & 7) == Sensitivity_Lev7)
			bmpfont_draw(g_pFont,380,400,"Level 7");
		else if((ad1008_reg[3] & 7) == Sensitivity_Lev8)
			bmpfont_draw(g_pFont,380,400,"Level 8");

		draw_surface(button_off, 700, 50);
		draw_surface(button_off, 700, 100);
		draw_surface(button_off, 700, 150);
		draw_surface(button_off, 700, 200);
		draw_surface(prog_off, 700, 250);
		draw_surface(prog_off, 700, 300);
		draw_surface(prog_off, 700, 350);
		draw_surface(prog_off, 700, 400);
		flip();
	}
}

static void proc_key_touch(void)
{
	int x, y;
	if(get_touchxy(&x, &y))
	{
		if(check_collisionrect(&set_rect, x, y)) {
			snd_ok();
			ad1008_setting();
			draw_init();
		}
	}
}

int touchswitch()
{
	U8 detect_data = 0;
	
	adcLogo = loadtga("touch/adc_logo.tga");
	prog_off = loadpng("touch/prog_off.png");
	prog_on = loadpng("touch/prog_on.png");
	button_on = loadpng("touch/button_on.png");
	button_off = loadpng("touch/button_off.png");
	setSurf = loadpng("touch/setting.png");
	set_back = loadpng("touch/setting_back.png");
	set_radio = loadpng("touch/radioSel.png");
	set_slide = loadpng("touch/slide.png");

	wav_systemon = sound_loadwav("wav/System_On.wav");
	wav_ok= sound_loadwav("wav/OK.wav");
	wav_fail = sound_loadwav("wav/Fail.wav");
	wav_touch= sound_loadwav("wav/Touch.wav");

	wav_01_do = sound_loadwav("wav/01_do.wav");
	wav_02_re = sound_loadwav("wav/02_re.wav");
	wav_03_mi = sound_loadwav("wav/03_mi.wav");
	wav_04_pa = sound_loadwav("wav/04_pa.wav");
	wav_05_so = sound_loadwav("wav/05_so.wav");
	wav_06_ra = sound_loadwav("wav/06_ra.wav");
	wav_07_si = sound_loadwav("wav/07_si.wav");
	wav_08_do = sound_loadwav("wav/08_do.wav");

	if(AD1008_Init() == FALSE) {
		debugprintf("##Error : AD1008 Init Error \r\n");
		draw_error();
		while(1);
	}
	snd_systemon();
	
	draw_init();

#ifdef USE_RING_BUF		
	InitAD1008Buf();
#endif	
	
	// EIRQ1 
	set_interrupt(INTNUM_EIRQ1, EIRQ1ISR);
	enable_interrupt(INTNUM_EIRQ1, TRUE);
	
#ifdef USE_RING_BUF	
	while(1) {
		if(ad1008_getch(&val)) {
			detect_data = val;
#else	
	while(1) {
		if(int_flag) {
			CRITICAL_ENTER();
			int_flag = 0;
			CRITICAL_EXIT();
			
			detect_data = val;
#endif			
			set_draw_target(getbackframe());
			
			if(detect_data == 0) {
				draw_surface(button_off, 700, 50);
				draw_surface(button_off, 700, 100);
				draw_surface(button_off, 700, 150);
				draw_surface(button_off, 700, 200);
				draw_surface(prog_off, 700, 250);
				draw_surface(prog_off, 700, 300);
				draw_surface(prog_off, 700, 350);
				draw_surface(prog_off, 700, 400);
				flip();
			} else {
				if(detect_data & 0x01) {
					draw_surface(button_on, 700, 50);
					sound_play(wav_01_do);
					snd_01();
				} else {
					draw_surface(button_off, 700, 50);
				}
				
				if(detect_data & 0x02) {
					draw_surface(button_on, 700, 100);
					snd_02();
				} else {
					draw_surface(button_off, 700, 100);
				}
				
				if(detect_data & 0x04) {
					draw_surface(button_on, 700, 150);
					snd_03();
				} else {
					draw_surface(button_off, 700, 150);
				}
				
				if(detect_data & 0x08) {
					draw_surface(button_on, 700, 200);
					snd_04();
				} else {
					draw_surface(button_off, 700, 200);
				}
				
				if(detect_data & 0x10)	{
					draw_surface(prog_on, 700, 250);
					snd_05();
				} else	{
					draw_surface(prog_off, 700, 250);
				}
				
				if(detect_data & 0x20)	{
					draw_surface(prog_on, 700, 300);
					snd_06();
				} else 	{
					draw_surface(prog_off, 700, 300);
				}
				
				if(detect_data & 0x40)	{
					draw_surface(prog_on, 700, 350);
					snd_07();
				} else	{
					draw_surface(prog_off, 700, 350);
				}
				
				if(detect_data & 0x80)	{
					draw_surface(prog_on, 700, 400);
					snd_08();
				} else	{
					draw_surface(prog_off, 700, 400);
				}
				flip();
			}
		}
		
		proc_key_touch();
	}
			
	while(1);
}

void AD1008_main()
{	
	debugstring("================================================\r\n");
	debugprintf("ADSTAR AD1008 Demo.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	f_chdir("font");
	g_pFont = create_bmpfont("nanum_outline.fnt");
	bmpfont_setautokerning(g_pFont, true);
	if(!g_pFont)		
	{
		debugprintf("Error BitMap Font \r\n");
	}
	bmpfont_settextencoding(g_pFont, NONE);
	f_chdir("..");
	
	sound_init();

	SURFACE* bg = loadbmp("bg.bmp");
	
	if(bg==0)
	{
		debugprintf("Load bg.jpg error\r\n");
		while(1);
	}

	draw_surface(bg,0,0);
	bmpfont_draw(g_pFont,100,100,"Loading....");
	bmpfont_draw(g_pFont,100,150,"Without Any OS, You can do it with adStar...");
	bmpfont_draw(g_pFont,100,400,"Advanced Digital Chips Inc. http://www.adc.co.kr");
	
	touchswitch();	
	
	while(1);
}

