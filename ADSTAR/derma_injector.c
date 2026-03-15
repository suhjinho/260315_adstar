/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : d3_textbitmap.c
 * Date : 2020-06-02
 * Author : Bo-Seop Kim
 * Description : Create and draw a bitmap image for d3.
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "derma_injector.h"
#include "common.h"	// added by Ken@ 20241218

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define MAIN_ALIVE_INTERVAL        3		//2      // (sec) = 1000ms
 
#define WD_INTERVAL_MARGIN      15 	//50      // (%) alive signal should be handled in (WD_ALIVE_INTERVAL+MARGIN) ex: INTERVAL=1000ms, MARGIN=15%, WD counts 1150ms.

#define DEFAULT_MAIN_ALIVE_INTERVAL_COUNTER  2700  // ((MAIN_ALIVE_INTERVAL*1000)+(MAIN_ALIVE_INTERVAL*1000*WD_INTERVAL_MARGIN/100))
/****************************************************************************
 * Global Variables
 ****************************************************************************/
U32 g_main_color_layout[] =
{
    /*M1        	M2             	M3               M4                M5					*/
    0xFEE3B0, 	0xFFC962, 	0xF9A80C, 	0xCF8902, 	0x8B5C01,
    /*Cont-A     	Fast             	NFC FINISH  	A-Dose							*/
    0xB1FEFD, 	0xB4DBF4, 	0xC0FF53, 	0x62E8E6,
    /*Normal		M-Dose		Cont-M		Slow			1DOSE-UP		*/
    0x7FC7F5, 	0x26B6B4, 	0x0E7C7B, 	0x34A8F1, 	0xDEC3F7,
    /*SHOT-UP	SYRIN-UP	1DOSE-DN	SHOT-DN	SYRIN-DN			*/
    0x5E1F98,  	0xCC56A4, 	0xBA86EA, 	0x290C43, 	0xA22377,
    /*CONF		Front			Rear			Start				Stop					*/
    0xFDCFCF, 	0xFE9292, 	0xFC0000, 	0x3F5618, 	0x2A2F21
};

extern void boardinit();
extern void lcdon();

/* Private Variable Definitions ----------------------------------------------------*/
static int g_syringe_state = 0;
static int g_pedal_status = 0;
static bool g_injection_state = false;
extern sErrorStatus _g_Error_status;
/****************************************************************************
 * Function Implementations
 ****************************************************************************/
static const INTERRUPT_TYPE timerintnum[] = {INTNUM_TIMER0,INTNUM_TIMER1,INTNUM_TIMER2,INTNUM_TIMER3};

typedef void (*int_vector)(void);

/* by Ken
	LCD Brightness changing purpose
	*/
#define MAX_LCD_BRIGHTNESS	10	// 0~10 for LCD brightness

static int brightness_config=10;
static int brightness_tick=0;

static void lcd_brightness_tmr_isr(void)
{
    if (brightness_tick==0)
    {
        *R_GP3OHIGH |= 1;
    }
    if (brightness_tick==brightness_config)
    {
        *R_GP3OLOW |=1;
    }
    brightness_tick++;
    brightness_tick%=MAX_LCD_BRIGHTNESS;
}

typedef enum
{
    HW_TMRIDX_TIMER0=0,
    HW_TMRIDX_TIMER1,
    HW_TMRIDX_TIMER2,
    HW_TMRIDX_TIMER3,
    HW_TMRIDX_TIMER_MAX
} eHWTMR_IDX;

BOOL set_timer_us(eHWTMR_IDX nCh,U32 us, int_vector isr_callback)
{
    if(nCh >= HW_TMRIDX_TIMER_MAX)
        return FALSE;
    U32 r_tpcon = TPCTRL_ADDR(nCh);
    U32 r_tmcon = TMCTRL_ADDR(nCh);
    U32 r_tmcnt = TMCNT_ADDR(nCh);
    int conval;
    int i;

    U32 nanosecpertick;
    U32 cnt;
    U32 pres;

    U32 scaler[] = {2,8,32,128,512,2048,8192,32768,0};

    U64 usec = (U64)us;
    i=0;
    while(1)
    {
        pres = scaler[i];
        if(pres == 0)
            return FALSE;
        nanosecpertick = 1000000000/(get_apb_clock()/pres);
        cnt = (usec*1000) / nanosecpertick;

        if(cnt < 0xffff) // ms is too big to set, adjust PRESACLE.
            break;
        i++;
    }

    //reset
    *(volatile U32*)r_tpcon = 1<<1;
    *(volatile U32*)r_tpcon = 0;

    conval = i<<1;
    *(volatile U32*)r_tmcnt = cnt;
    *(volatile U32*)r_tmcon = conval|1;

    set_interrupt(timerintnum[nCh], isr_callback);
    enable_interrupt(timerintnum[nCh],TRUE);
    return TRUE;
}

// lcd brightness controling API
// param : level=0~10 (0~100%, 10%unit)
void  set_lcd_brightness(int level)
{
    brightness_tick=0;
    if (level>=MAX_LCD_BRIGHTNESS)
    {
        stop_timer(HW_TMRIDX_TIMER1);
        *R_GP3OHIGH |= 1;
    }
    else
    {
        stop_timer(HW_TMRIDX_TIMER1);
        brightness_config=level;
        set_timer_us(HW_TMRIDX_TIMER1, 100 /*us*/, lcd_brightness_tmr_isr);
    }
}

void lcd_init(void)
{
    setscreen(SCREEN_800x480,SCREENMODE_RGB888);    // D4V

    //*R_CRTCON |= 0x01;    // AGAPAO - test pattern

    SURFACE * frame1 = createframe(SCREEN_W, SCREEN_H, 32);
    SURFACE * frame2 = createframe(SCREEN_W, SCREEN_H, 32);

    setdoubleframebuffer(frame1, frame2);

    set_draw_target(frame1);

    draw_rectfill(0, 0, getscreenwidth(), getscreenheight(), MAKE_COLORREF(245, 245, 244)); // clear screen

    //lcdon(); //bksim 230328 bskim test8
//  lcd_brightness_max();
}

void system_init(void)
{
    init_interrupt();
    boardinit();
    // afl_init_pins();
    crtc_clock_init();
    egl_init();
}

void derma_init()
{
	afl_timer_init();                                      //timer init
	afl_watchdog_init();								// watchdog_init
	afl_init_buzzer();                                  //buzzer init
	afl_event_init();                                       //event init
	init_link_layer();                                  // 06.02 수정예정
	afl_button_init();
	// added by Ken @ 20241218 starts
	int i;
	memset(g_version_info, 0, sizeof(g_version_info));
	g_version_info[BDTYPE_UI].fw_version=FW_MAJOR_VERSION*100+FW_MINOR_VERSION;	
	g_version_info[BDTYPE_UI].fw_buildnum=FW_BUILD_NUMBER;
	for (i=BDTYPE_MAIN; i<BDTYPE_MAX; i++)
	{
		g_version_info[i].fw_version=0;
		g_version_info[i].fw_buildnum=0;
	}
	if (g_version_info[BDTYPE_UI].fw_version==900) // means EMC version
	{
		sprintf(g_version_info[BDTYPE_UI].szVer, "EMC ");
	}
	else
	{
		sprintf(g_version_info[BDTYPE_UI].szVer, "%d.%d", FW_MAJOR_VERSION, FW_MINOR_VERSION);
	}
	sprintf(g_version_info[BDTYPE_UI].szBuild, "%03d", FW_BUILD_NUMBER);
	// added by Ken @ 20241218 ends
}


int g_alive_state= 0;
int g_alive_handle = -1;

void alive_time_reset(void)
{
	g_alive_state = 0;
	if(_g_Error_status.bit.Main_CommErr == 1)
	{
		//debugprintf("error clear \r\n");
		//_g_Error_status.bit.Main_CommErr = 0;
		//afl_event_push(EV_ERROR, 0, 0);
	}
	
	if(!afl_check_timer(g_alive_handle) || g_alive_handle == -1)
	{
		g_alive_handle = afl_timer_set(DEFAULT_MAIN_ALIVE_INTERVAL_COUNTER, TIMER_REPEAT, (void*)alive_check_callback, (void*)NULL, (void*)NULL);
	}
}

void alive_check_callback(int param1, int param2)
{
	if(g_alive_state == 0)
	{
		g_alive_state = 1;
		send_alive_req();
	}
	else
	{
		send_alive_req();
		_g_Error_status.bit.Main_CommErr = 1;
		afl_event_push(EV_ERROR, 0 , 0);
		
	}
}

void play_intro(void)   // intro img set
{
    sendStateCmd(STATE_BOOT);	// Boot
	
    afl_intro_init();
    rfi_window_create(WIN_IDX_INTRO, NULL);
    rfi_window_show(WIN_IDX_INTRO);
    draw_rectfill(0, 0, getscreenwidth(), getscreenheight(), MAKE_COLORREF(245, 245, 244)); // clear screen
    afl_intro_img("intro/intro-", 275, 115, 1, 10 );
    afl_intro_start(100);
}

void main_bt_state(int nState)
{
    //int iMain_id[20] = {0};
#if 0
    int nIndex = 0;
    int iMain_id[] =
    {
        3, 	4, 	5, 	6, 	7,
        8,		9,		10,	11,	12,
        13,	14,	15, 	16, 	17,
        18,	19, 	20, 	21, 	22
    };

    if(GetTreatMode() == MODE_INJECT_ONLY)
    {

    }



    switch(nState)
    {
        case 0: //all enable
            for(nIndex = 0; nIndex < 20; nIndex++)
                btn_object_enable(iMain_id[nIndex],  1);
            break;

        case 1: //start bt enable, last disable
            break;

        case 2:	//all disable
            for(nIndex = 0; nIndex < 20; nIndex++)
                btn_object_enable(iMain_id[nIndex],  0);
            break;
    }
#endif
}

/*FUNCTION*-------------------------------------------------------------------------------*//**
*
* @fn		void InitWnd_MainMenu( void )
* @return     none.
* @brief      Main manu Window.
* @author     smlee
*
*//*----------------------------------------------------------------------------------Doxygen*/
void InitWnd_MainMenu( void )
{
    rfi_window_create( WIN_IDX_MAIN_MENU, NULL );

    Init_MainMenu();	// RFI

} /* [END] InitWnd_MainMenu() */

// syringe status
void set_syringe_status(int state)
{
    g_syringe_state = state;
}

int get_syringe_status(void)
{
    return g_syringe_state;
}
/*
//SYRINGE STATUS
SYRINGE_INIT_POSITION		0			//ST -> ADSTAR  	M0
SYRINGE_FORWARD			1			//ST -> ADSTAR  	M1
SYRINGE_BACK_START		2			//ST -> ADSTAR  	M2
SYRINGE_BACK_END			3			//ST -> ADSTAR  	M3
SYRINGE_INIT_START			4			//ST -> ADSTAR  	M4
SYRINGE_USED					5			//ST -> ADSTAR  	M5 ,  NFC count decrease
SYRINGE_ERROR					6			//Syringe Error : Under suction, Over suction, Overcurrent
// injection state
*/
void set_injection_state(int nSyringeStatus)
{
    if(nSyringeStatus == SYRINGE_USED)
        g_injection_state = true;
    else if(nSyringeStatus == SYRINGE_INIT_START)	// init start
        g_injection_state = false;
}

bool get_injection_state(void)
{
    return g_injection_state;
}

// pedal status
void set_pedal_status(int push)
{
    debugprintf("set pdeal state %d\r\n", push);
    g_pedal_status = push;
}

int get_pedal_status(void)
{
    return g_pedal_status;
}
