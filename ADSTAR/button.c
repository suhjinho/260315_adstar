/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : NULL
 * Date : 2020-06-05
 * Author : Bo-Seop Kim
 * Description :
 *
 *
 *
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "button.h"
#include "WndRFConfig.h"

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

/****************************************************************************
 * Type Definitions
 ****************************************************************************/
typedef struct
{
    U16 style;
    int member_id[MAX_GROUP_MEMBER];
    unsigned char member_cnt; 
    unsigned char slider_id;
    unsigned char check_id;
    int parameter;
} _group;

typedef struct
{
    U16 group_style;
    unsigned char group_id;
    U32 timer_handle;
} _option;

typedef struct
{
    SURFACE *base_img;
    SURFACE *press_img;
    SURFACE *sub_img;
    int x;
    int y;
    int w;
    int h;
} _bt_img;

typedef struct  // button infomation
{
    EGL_HANDLE window;
    EGL_RECT point;
    EGL_HANDLE handle;
    _option option;
    _bt_img image;
    bool bShow;
} _button;

/****************************************************************************
 * Global Variables
 ****************************************************************************/
_button g_btn[ALL_BTN_NUM];
_group g_group[MAX_GROUP];
extern sErrorStatus _g_Error_status;
extern _dual_status dual_status;
int g_group_cnt = 1;
/* Private Variable Definitions ----------------------------------------------------*/
static TREATMENT_MODE	m_stTreatMode = TREAT_MODE_NONE;
extern int g_nParam_temp[MAX_PARAM];
extern int g_nParam[MAX_PARAM];
extern int g_nTipID;
int nCal_V_level = 0;
int nCal_RF_level = 0;

/****************************************************************************
 * Function Prototypes
 ****************************************************************************/
static void normal_callback(int button_id, int event);
static void level_callback(int group_id, int button_id, int event);
static void long_callback(int group_id, int button_id, int event);
static void long_button_event(int member_index);
static void toggle_callback(int group_id, int button_id, int event);
extern int get_full_count(void);


/****************************************************************************
 * Function Implementations
 ****************************************************************************/

void afl_button_init(void)
{
    register int button_id;
    register int group_id;
    register int member_index;

    for(button_id = 0; button_id < ALL_BTN_NUM; button_id++)
    {
        _button *Pbutton = &g_btn[button_id];
        Pbutton->window = 0;
        Pbutton->handle = 0;
        Pbutton->point.x    = 0;
        Pbutton->point.y    = 0;
        Pbutton->point.w    = 0;
        Pbutton->point.h    = 0;


        Pbutton->option.group_style = BS_NORMAL;
        Pbutton->option.group_id        = 0;                                //option init

        Pbutton->image.base_img     =   NULL;                           //button image init
        Pbutton->image.press_img    =   NULL;
        Pbutton->image.sub_img      =   NULL;

        Pbutton->bShow = true;
    }
    for(group_id = 0; group_id < MAX_GROUP; group_id++)
    {
        _group *Pgroup = &g_group[group_id];

        Pgroup->style = 0;
        Pgroup->member_cnt = 0;
        Pgroup->slider_id = 0;
        Pgroup->parameter = 0;
        Pgroup->check_id = 0;

        for(member_index = 0; member_index < MAX_GROUP_MEMBER; member_index++)
        {
            Pgroup->member_id[member_index] = -1;			// ++smlee 20210610 [????] 0 => -1, Memory Button 1 ???? Index?? 0????? ?????? 0???? ?? ??? ???? ???.
        }
    }
}

void afl_button_create(int id, EGL_HANDLE hwin, EGL_RECT point, SURFACE* base_img, SURFACE* press_img, U16 btn_style)
{
    register _button *Pbutton = NULL;


    // ++smlee 20210522 	add to Exception code
    if ( id >= ALL_BTN_NUM )
    {
        DEBUGPRINTF("[afl_button_create()] Bad button index.\r\n");
        return;
    }

    Pbutton = &g_btn[id];

    Pbutton->window 	= hwin;
    Pbutton->point.x    = point.x;
    Pbutton->point.y    = point.y;
    Pbutton->point.w    = point.w;
    Pbutton->point.h    = point.h;

    if(Pbutton->image.base_img == NULL)
    {
        Pbutton->image.base_img = base_img;
    }

    switch(btn_style)
    {
    case BS_NORMAL:
    case BS_SLIDER:
    case BS_LONG:
        Pbutton->option.group_style = btn_style;
        Pbutton->handle = egl_create_image_button(Pbutton->image.base_img, press_img, point.x, point.y, point.w, point.h);
        egl_button_callback(Pbutton->handle, btn_callback);
        break;

    case BS_3STATE:
        Pbutton->option.group_style = btn_style;
        Pbutton->handle = egl_create_image_button_3state(Pbutton->image.base_img, Pbutton->image.press_img, Pbutton->image.sub_img, point.x, point.y, point.w, point.h);
        egl_picture_callback(Pbutton->handle, btn_callback);
        break;

    default :
        Pbutton->option.group_style = btn_style;
        Pbutton->handle = egl_create_checkbutton_img(point.x, point.y, point.w, point.h, base_img, press_img);

        egl_checkbutton_callback(Pbutton->handle, btn_callback);
        break;
    }

    egl_window_add_object(hwin, Pbutton->handle);
}


void afl_btn_object_draw(int member_id, int parameter)
{
    register int group_index;
    int member_index;
    int button_id;
    _button *Pbutton;

    for(group_index = 0; group_index < MAX_GROUP_MEMBER; group_index++)
    {
        _group *Pgroup =& g_group[group_index];

        if(Pgroup->parameter == parameter)
        {
            switch(parameter)
            {
            case INJECTOR:
            case FLOWRATE:
                for(member_index = 0; member_index < Pgroup->member_cnt; member_index++)
                {
                    button_id = Pgroup->member_id[member_index];
                    _button *Pbutton = &g_btn[button_id];

                    if(member_index == member_id)
                    {
                        egl_checkbutton_set_check(Pbutton->handle, TRUE);
                    }
                    else
                    {
                        egl_checkbutton_set_check(Pbutton->handle, FALSE);
                    }
                }
                break;

            case VACUUM:
                for(member_index = 0; member_index < Pgroup->member_cnt; member_index++)
                {

                    button_id = Pgroup->member_id[member_index];

                    if(member_index <= member_id)
                    {
                        _button *Pbutton = &g_btn[button_id];
                        egl_checkbutton_set_check(Pbutton->handle, TRUE);
                    }
                    else
                    {
                        _button *Pbutton = &g_btn[button_id];
                        egl_checkbutton_set_check(Pbutton->handle, FALSE);
                    }
                }
                break;
            case SOUND:
                button_id = Pgroup->member_id[member_id];
                Pbutton= &g_btn[button_id];
                egl_image_button_3state_set_selimage(Pbutton->handle, !afl_get_idex_value(SOUND, MODE_INJECT_ONLY));
                afl_beep_mute( !afl_get_idex_value(SOUND, MODE_INJECT_ONLY) );
                break;
            }
        }
    }
}

int afl_button_grouping(EGL_HANDLE hwin, int button_arr[], int arr_count, int style, int parameter)
{
    register int arr_index;
    register int btn_index;
    _group *Pgroup =& g_group[g_group_cnt];

    for(arr_index = 0; arr_index < arr_count; arr_index++)
    {
        btn_index = button_arr[arr_index];
        _button *Pbutton = &g_btn[btn_index];
        Pbutton->option.group_id = g_group_cnt;
        Pbutton->option.group_style = style;
        Pgroup->member_id[arr_index] = btn_index;
        Pgroup->parameter = parameter;
    }

    Pgroup->member_cnt = arr_count;

    return g_group_cnt++;
}

void afl_button_image_set(int id, SURFACE* base_img, SURFACE* press_img, SURFACE* sub_img)
{
    _button *Pbutton = &g_btn[id];
    Pbutton->image.base_img     =   base_img;
    Pbutton->image.press_img    =   press_img;
    Pbutton->image.sub_img      =   sub_img;
}

// 20230901_AGAPAO
void afl_button_image_change(int id, SURFACE* base_img, SURFACE* press_img, SURFACE* sub_img)
{
    afl_button_image_set(id, base_img, press_img, sub_img);
    egl_image_button_change_image(get_button_handle(id), base_img, press_img);
}

// 20230901_AGAPAO
void afl_set_button_surface(int id, SURFACE* pNormalImg, SURFACE* pPressImg, SURFACE *pNormalText, SURFACE *pPressText, int dx, int dy)
{
    _button *Pbutton = &g_btn[id];

    SURFACE *pNormal = create_surface(Pbutton->point.w, Pbutton->point.h, 32);
    SURFACE *pPress = create_surface(Pbutton->point.w, Pbutton->point.h, 32);

    SURFACE *pOldTarget = get_draw_target();
    set_draw_target(pNormal);
    if(pNormalImg)
        draw_surface(pNormalImg, 0, 0);
    if(pNormalText)
        draw_surface(pNormalText, dx, dy);
    set_draw_target(pPress);
    if(pPressImg)
        draw_surface(pPressImg, 0, 0);
    if(pPressText)
        draw_surface(pPressText, dx, dy);
    set_draw_target(pOldTarget);
    if(pNormalImg)
        release_surface(pNormalImg);
    if(pPressImg)
        release_surface(pPressImg);
    if(pNormalText)
        release_surface(pNormalText);
    if(pPressText)
        release_surface(pPressText);

    afl_button_image_change(id, pNormal, pPress, NULL);
}

// 20230901_AGAPAO
void afl_change_button_face(int id, char *normal_back_file, char *press_back_file, char *normal_face_file, char *press_face_file, int dx, int dy)
{
    SURFACE *pNormalImg = normal_back_file ? loadbmp(normal_back_file) : NULL;
    SURFACE *pPressImg = press_back_file ? loadbmp(press_back_file) : NULL;

    SURFACE *pNormalText = normal_face_file ? loadbmp(normal_face_file) : NULL;
    SURFACE *pPressText = press_face_file ? loadbmp(press_face_file) : NULL;

    afl_set_button_surface(id, pNormalImg, pPressImg, pNormalText, pPressText, dx, dy);
}


/*FUNCTION*-------------------------------------------------------------------------------*//**
*
* @fn		extern TREATMENT_MODE GetTreatMode ( void )
* @return     none.
* @brief       .
* @author     smlee
*
*//*----------------------------------------------------------------------------------Doxygen*/
extern TREATMENT_MODE GetTreatMode ( void )
{
    return m_stTreatMode;
} /* [END] GetTreatMode() */

// get button handle
EGL_HANDLE get_button_handle(int id)
{
    _button *pButton = &g_btn[id];
    return pButton->handle;
}

int get_btn_index(EGL_HANDLE h)     //find maked handle
{
    register int button_id;
    for( button_id = 0; button_id < ALL_BTN_NUM; button_id++)
    {
        if(g_btn[button_id].handle == h)
            return button_id;
    }
    return -1;
}
void btn_object_enable(int button_id, bool flag)
{
    _button *Pbutton = &g_btn[button_id];
    egl_enable_object(Pbutton->handle, flag);
    egl_draw();
}

bool btn_isShow(int button_id)
{
    return(g_btn[button_id].bShow);
}

void btn_object_show(int button_id, bool flag)
{
    _button *Pbutton = &g_btn[button_id];
    egl_show_object(Pbutton->handle, flag);
    Pbutton->bShow = flag;
    egl_draw();
}

void btn_all_enable(bool bEnabled)
{
    register int button_id;
    for(button_id =0; button_id < ALL_BTN_NUM; button_id++)
    {
        _button *Pbutton = &g_btn[button_id];
        Pbutton->bShow = bEnabled;
        if(Pbutton->handle !=0)
        {
            egl_show_object(Pbutton->handle, bEnabled);
        }
    }
}

void SetBtnHandler( const int nBtnIdx, const EGL_HANDLE tHandler )
{
    g_btn[nBtnIdx].handle = tHandler;
}

int g_last_press_bt = 0;

int get_active_button(void)
{
	return g_last_press_bt;
}

void btn_callback(EGL_HANDLE h , int event)
{
	
    int button_id;
    unsigned char group_id;

    button_id = get_btn_index(h);
    if(button_id >= 0 && button_id < ALL_BTN_NUM)
    {
	    _button *Pbutton = &g_btn[button_id];
		g_last_press_bt = button_id;
	    DEBUGPRINTF("[BTN_CALLBACK] BTN_STYLE : %d, BTN_ID : %d, GRP_ID : %d \r\n", Pbutton->option.group_style, button_id, Pbutton->option.group_id );
	    group_id = Pbutton->option.group_id;

	    switch(Pbutton->option.group_style)
	    {
	    case BS_NORMAL:
	        normal_callback(button_id, event);
	        break;
	    case BS_LONG:
	        long_callback(group_id, button_id, event);
	        break;
	    case BS_LEVEL:
	        level_callback(group_id, button_id, event);
	        break;
	    case BS_3STATE:
			toggle_callback(group_id, button_id, event);
			break;
	    }
     }
}



/*FUNCTION*-------------------------------------------------------------------------------*//**
*
* @fn		static void SetTreatMode( const TREATMENT_MODE sInTreatMode )
* @return     none.
* @brief       .
* @author     smlee
*
*//*----------------------------------------------------------------------------------Doxygen*/
void SetTreatMode(const TREATMENT_MODE sInTreatMode )
{
    m_stTreatMode = sInTreatMode;
} /* [END] SetTreatMode() */

static int g_timer_param_repeat = -1;
static int g_accel_count = 0;

static void param_repeat(int nParamId, int nDirection)
{
    if(g_timer_param_repeat >= 0)
    {
        static int repeat_amount = 1;
		int *pParam;
		int nMinMaxVal;
		switch(nParamId)
		{
			case H_TYPE_INJECT_TRIGGER_CNT:
			case H_TYPE_BACKLASH_DISTANCE:		
			case H_TYPE_AUTODOSE_INTERVAL:	
			case H_TYPE_INJECT_RESTART_TIME: 	
			case H_TYPE_RF_TRIGGER_CNT:			
			case H_TYPE_RF_REST_TIME:			
			case H_TYPE_RF_RESTART_TIME: 		
			case H_TYPE_VACUUM_ADC:				
			case H_TYPE_VACUUM_TIME:
				pParam = &g_nParam_temp[nParamId];
				nMinMaxVal = g_nParamMinMax[nDirection][nParamId];
					
				break;
			
			case H_TYPE_DUAL_INTERVAL:
				pParam = &g_nParam_temp[H_IDX_DUAL_INTERVAL1+g_nParam_temp[H_IDX_DUAL_ORDER]];
				nMinMaxVal = g_nParamMinMax[nDirection][H_IDX_DUAL_INTERVAL1+g_nParam_temp[H_IDX_DUAL_ORDER]];
				break;
			case H_TYPE_DUAL_RESTART:			
				pParam = &g_nParam_temp[H_IDX_DUAL_RESTART1+g_nParam_temp[H_IDX_DUAL_ORDER]];
				nMinMaxVal = g_nParamMinMax[nDirection][H_IDX_DUAL_RESTART1+g_nParam_temp[H_IDX_DUAL_ORDER]];
				break;
			case H_TYPE_HP_OVERCURRENT_ADC:
				pParam = &g_nParam_temp[H_IDX_HP_OVERCURRENT_ADC];
				nMinMaxVal = g_nParamMinMax[nDirection][H_IDX_HP_OVERCURRENT_ADC];
				break;
				case H_TYPE_HP_OVERCURRENT_TIME:
				pParam = &g_nParam_temp[H_IDX_HP_OVERCURRENT_TIME];
				nMinMaxVal = g_nParamMinMax[nDirection][H_IDX_HP_OVERCURRENT_TIME];
				break;
			case H_TYPE_TEMP_OVERHEAT:
				pParam = &g_nParam_temp[H_IDX_TEMP_OVERHEAT];
				nMinMaxVal = g_nParamMinMax[nDirection][H_IDX_TEMP_OVERHEAT];
				break;
			break;
		}
		
        printf("nParmID : %d, %d\r\n", nParamId, nMinMaxVal);
        repeat_amount = (g_accel_count ? repeat_amount + MIN(10, g_accel_count / 50) : 1);	// acceleration

		
        if((nDirection ? *pParam < nMinMaxVal : * pParam > nMinMaxVal))
        {
            *pParam = *pParam + (nDirection ? repeat_amount : -repeat_amount);
            if((nDirection ? *pParam > nMinMaxVal : * pParam < nMinMaxVal))
                *pParam = nMinMaxVal;
            else
                g_timer_param_repeat = afl_timer_set(50, TIMER_ONCE, (void*)param_repeat, (void*) nParamId, (void*)nDirection);
            ShowParam_temp(nParamId, 0, 0);	// Update Param
            g_accel_count++;
        }
    }
}

static void cal_repeat(int nButtonId, int nDirection)
{
    if(g_timer_param_repeat >= 0)
    {
        static int repeat_amount = 1;
		
		int nLevel = g_nCalMode ? nCal_RF_level : nCal_V_level;
		int nCalVal = get_calibration_tbl(g_nCalMode, nLevel);
		int nMinMaxVal = g_nCalMode == MODE_VAC_CAL ? (nDirection ? MAX_VACCAL : MIN_VACCAL) : (nDirection ? MAX_RFCAL : MIN_RFCAL);
//		int nMinVal = g_nCalMode == MODE_VAC_CAL ? MIN_VACCAL : MIN_RFCAL;
//		int nMaxVal = g_nCalMode == MODE_VAC_CAL ? MAX_VACCAL : MAX_RFCAL;

        repeat_amount = (g_accel_count ? repeat_amount + MIN(5, g_accel_count / 40) : 1);	// acceleration
	
		if(repeat_amount > 10)
			repeat_amount = 10;

        if((nDirection ? nCalVal < nMinMaxVal : nCalVal > nMinMaxVal))
        {
            nCalVal = nCalVal + (nDirection ? repeat_amount : -repeat_amount);
            if((nDirection ? nCalVal > nMinMaxVal : nCalVal < nMinMaxVal))
				nCalVal = nMinMaxVal;
            else
                g_timer_param_repeat = afl_timer_set(80, TIMER_ONCE, (void*)cal_repeat, (void *)nButtonId, (void*)nDirection);
			set_calibration_tbl(g_nCalMode, nLevel, nCalVal);
			ShowCalVal(nCalVal);
            g_accel_count++;
			if(g_accel_count > 500)
				g_accel_count = 500;
        }
    }
}

// Long press repeat for VACUUM button
static void vacuum_repeat(int dummy1, int dummy2)
{
    if(g_timer_param_repeat >= 0)
    {
        int i = afl_get_idex_value(VACUUM, GetTreatMode());
        i = (i + 1) % MAX_VACUUM_INDEX;
        afl_set_idex_value(VACUUM, i);
        ShowVacuum();
        SendParamCmd(VACUUM, GetTreatMode());
        g_accel_count++;
        g_timer_param_repeat = afl_timer_set(200, TIMER_ONCE, (void*)vacuum_repeat, (void*)0, (void*)0);
    }
}

// Long press repeat for RFTIME button
static void rftime_repeat(int dummy1, int dummy2)
{
    if(g_timer_param_repeat >= 0)
    {
        int nRFTime = afl_get_idex_value(RFTIME, GetTreatMode());
        nRFTime = (nRFTime + 1) % MAX_RFTIME_INDEX;
        afl_set_idex_value(RFTIME, nRFTime);
        ShowRFTime();
        SendParamCmd(RFTIME, GetTreatMode());
        g_accel_count++;
        g_timer_param_repeat = afl_timer_set(200, TIMER_ONCE, (void*)rftime_repeat, (void*)0, (void*)0);
    }
}

static void normal_callback(int button_id, int event)
{

    if ( event >= BTN_MAX)
    {
        DEBUGPRINTF("<ERROR> Bad event : %d\r\n", event);
        return;
    }

    if ( event == BTN_PRESSED )
    {
        afl_beep_d4();
        switch(button_id)
        {
        // 20250429 Begin
        case BTN_MENU_INJECTION_ONLY:
        case BTN_MENU_RFONLY:
            if(GetTreatMode() != button_id)
	            afl_event_push(EV_MENU_SELECTED, button_id, NULL);
	     break;
	// 20250429 End
	
        case BTN_SYRINGE_FORWARD:	// syringe move
            sendMotorMoveCmd(CMD_MOTOR_UP);
            break;

        case BTN_SYRINGE_REVERSE:	// syringe move
            sendMotorMoveCmd(CMD_MOTOR_DOWN);
            break;

		// button repeat for calibration
        case BTN_CALVAL_DN:	// Calibration -
        case BTN_CALVAL_UP:	// Calibration +
			g_accel_count = 0;
			g_timer_param_repeat = afl_timer_set(600, TIMER_ONCE, (void*)cal_repeat, (void*)button_id, (void*)(button_id == BTN_CALVAL_DN ? 0 : 1));
			break;

        // Long press repeat for VACUUM and RFTIME
        case BTN_VACUUM:
            g_accel_count = 0;
            g_timer_param_repeat = afl_timer_set(600, TIMER_ONCE, (void*)vacuum_repeat, (void*)0, (void*)0);
            break;

        case BTN_RFTIME:
            /* [TO-BE] 팝업 모드 - 롱프레스 반복 제거 */
            break;

        /* RF Config Popup Buttons (신규) */
        case BTN_RFCFG_ONTIME_DN:
        case BTN_RFCFG_ONTIME_UP:
        case BTN_RFCFG_OFFTIME_DN:
        case BTN_RFCFG_OFFTIME_UP:
        case BTN_RFCFG_PULSE_DN:
        case BTN_RFCFG_PULSE_UP:
        case BTN_RFCFG_OK:
            RFConfig_ButtonHandler(button_id, event);
            break;
		
            // Parameter Window
        case BTN_PARAM_FIRST:
        case (BTN_PARAM_FIRST+2):
        case (BTN_PARAM_FIRST+4):
        case (BTN_PARAM_FIRST+6):
        case (BTN_PARAM_FIRST+8):
        case (BTN_PARAM_FIRST+10):
        case (BTN_PARAM_FIRST+12):
        case (BTN_PARAM_FIRST+14):
        case (BTN_PARAM_FIRST+16):
        case (BTN_PARAM_FIRST+18):
        case (BTN_PARAM_FIRST+20):
        case (BTN_PARAM_FIRST+22):
        case (BTN_PARAM_FIRST+24):
        case (BTN_PARAM_FIRST+26):
        {
            int nParamId = (button_id -BTN_PARAM_FIRST) / 2;
			g_accel_count = 0;
			g_timer_param_repeat = afl_timer_set(1000, TIMER_ONCE, (void*)param_repeat, (void*) nParamId, (void*)0);
        }
        break;

        case (BTN_PARAM_FIRST+1):
        case (BTN_PARAM_FIRST+3):
        case (BTN_PARAM_FIRST+5):
        case (BTN_PARAM_FIRST+7):
        case (BTN_PARAM_FIRST+9):
        case (BTN_PARAM_FIRST+11):
        case (BTN_PARAM_FIRST+13):
        case (BTN_PARAM_FIRST+15):
        case (BTN_PARAM_FIRST+17):
        case (BTN_PARAM_FIRST+19):
        case (BTN_PARAM_FIRST+21):
        case (BTN_PARAM_FIRST+23):
        case (BTN_PARAM_FIRST+25):
        case (BTN_PARAM_FIRST+27):
        {
            int nParamId = (button_id -(BTN_PARAM_FIRST+1)) / 2;
            g_accel_count = 0;
			g_timer_param_repeat = afl_timer_set(1000, TIMER_ONCE, (void*)param_repeat, (void*) nParamId, (void*)1);
        }
        break;

        }
    }
    else if ( event == BTN_CLICKED )
    {
        switch(button_id)
        {
#if 0	// 20250429 Block Begin 			
        case BTN_MENU_INJECTION_ONLY:
        case BTN_MENU_INJECTION_RF:
        case BTN_MENU_RFONLY:
            SetTreatMode(button_id);
            load_last_profile(button_id);
            ShowTreatMode(button_id);
            sendTreatModeCmd(button_id);
            sendInitValueCmd(button_id);
            UpdateScreen();
            afl_event_push(EV_MENU_SELECTED, button_id, NULL);
            break;
#endif	// 20250429 Block End

        case BTN_MODE:	// Mode
        {
            int i = afl_get_idex_value(INJECTOR, GetTreatMode());
            if(GetTreatMode() == MODE_INJECT_ONLY)
            {
                i++;
            }
            else
            {
                if( !(i == MODE_AUTO_CONT || i == MODE_MANUAL_ONESHOT))	// if not autosensing or dose
                    i = MODE_AUTO_CONT;
                i+=2;
            }
            i%=MAX_INJECTOR_INDEX;
            afl_set_idex_value(INJECTOR, i);
            ShowMode();
            i = afl_get_idex_value(INJECTOR, GetTreatMode());	// get mode again
            if(i == MODE_AUTO_CONT || i == MODE_MANUAL_CONT)
            {
                ShowTotalShot();
                ShowOneDose();
            }
            SendParamCmd(INJECTOR, GetTreatMode());
        }
        break;

        case BTN_ONEDOSE:	// One Dose
        {
            int nTotalShot = afl_get_idex_value(TOTALSHOT, GetTreatMode());
            nTotalShot++;
            nTotalShot%=MAX_TOTALSHOT_INDEX;
            afl_set_idex_value(TOTALSHOT, nTotalShot);
            ShowTotalShot();
            ShowOneDose();
            SendParamCmd(TOTALSHOT, GetTreatMode());
        }
        break;

        case BTN_FLOWRATE:	// Flow Rate
        {
            int i = afl_get_idex_value(FLOWRATE, GetTreatMode());
            i++;
            i%=MAX_FLOWRATE_INDEX;
            afl_set_idex_value(FLOWRATE, i);
            ShowFlowRate();
            SendParamCmd(FLOWRATE, GetTreatMode());
        }
        break;

        case BTN_VACUUM:	// Vacuum
        {
            if(g_timer_param_repeat >= 0)
            {
                afl_timer_stop(g_timer_param_repeat);
                g_timer_param_repeat = -1;
            }
            if(g_accel_count == 0)	// short press only
            {
                int i = afl_get_idex_value(VACUUM, GetTreatMode());
                i++;
                i%=MAX_VACUUM_INDEX;
                afl_set_idex_value(VACUUM, i);
                ShowVacuum();
                SendParamCmd(VACUUM, GetTreatMode());
            }
        }
        break;

        case BTN_RFTIME:	// [TO-BE] RF Config 팝업 열기
        {
            if(g_timer_param_repeat >= 0)
            {
                afl_timer_stop(g_timer_param_repeat);
                g_timer_param_repeat = -1;
            }
            /* RF 모드일 때만 팝업 열기 */
            if(GetTreatMode() != MODE_INJECT_ONLY)
            {
                ShowRFConfigPopup();
            }
        }
        break;

        /* RF Config Popup Buttons (신규) */
        case BTN_RFCFG_ONTIME_DN:
        case BTN_RFCFG_ONTIME_UP:
        case BTN_RFCFG_OFFTIME_DN:
        case BTN_RFCFG_OFFTIME_UP:
        case BTN_RFCFG_PULSE_DN:
        case BTN_RFCFG_PULSE_UP:
        case BTN_RFCFG_OK:
            RFConfig_ButtonHandler(button_id, event);
            break;

        case BTN_SHOT_READY:	// Shot Ready
        {
#if 0	// 20231116 Set pump state when the message received only			
            bool bShot = SetPumpState(PUMP_TOGGLE);
            ShowShotReady();
#endif
            sendSuctionCmd(!GetPumpState());
        }
        break;

        case BTN_SYRINGE_DN:	// Syringe -
        case BTN_SYRINGE_UP:	// Syringe +
        {
            int nSyringe = afl_get_idex_value(SYRINGE, GetTreatMode());
            if(button_id == BTN_SYRINGE_DN)
            {
                if(nSyringe > 0)
                    nSyringe--;
                else
                    nSyringe = MAX_SYRINGE_INDEX - 1;
            }
            else
            {
                nSyringe++;
                nSyringe%=MAX_SYRINGE_INDEX;
            }
            afl_set_idex_value(SYRINGE, nSyringe);
            ShowSyringe();
            ShowOneDose();	
	     // 20250526
	     int nInjector = afl_get_idex_value(INJECTOR, GetTreatMode());
            btn_object_enable(BTN_ONEDOSE, (GetTreatMode() == MODE_RF_ONLY || nInjector == MODE_MANUAL_CONT) ? false : true);
            btn_object_enable(BTN_TOTALSHOT_DN, nInjector == MODE_MANUAL_CONT ? false : true);		// TotalShot -
            btn_object_enable(BTN_TOTALSHOT_UP, nInjector == MODE_MANUAL_CONT ? false : true);		// TotalShot +
            SendParamCmd(SYRINGE, GetTreatMode());
        }
        break;

        case BTN_TOTALSHOT_DN:	// TotalShot -
        case BTN_TOTALSHOT_UP:	// TotalShot +
        {
            int nTotalShot = afl_get_idex_value(TOTALSHOT, GetTreatMode());
            if(button_id == BTN_TOTALSHOT_DN)
            {
                if(nTotalShot > 0)
                    nTotalShot--;
                else
                    nTotalShot = MAX_TOTALSHOT_INDEX - 1;
            }
            else
            {
                nTotalShot++;
                nTotalShot%=MAX_TOTALSHOT_INDEX;
            }
            afl_set_idex_value(TOTALSHOT, nTotalShot);
            ShowTotalShot();
            ShowOneDose();
            SendParamCmd(TOTALSHOT, GetTreatMode());
        }
        break;

        case BTN_RFLEVEL_DN:	// RFLevel -
        case BTN_RFLEVEL_UP:	// RFLevel +
        {
            int nRFLevel = afl_get_idex_value(RFLEVEL, GetTreatMode());
            if(GetTreatMode() == MODE_INJECT_ONLY && g_nTipID == 1)	// 20250430 M9R 
            {
                afl_event_push(EV_MENU_SELECTED, BTN_MENU_INJECTION_RF, NULL);	// INJECT ONLY => INJECT+RF
                break;
	     }

            if(button_id == BTN_RFLEVEL_DN)
            {
                if(nRFLevel > 0)
                    nRFLevel--;
                else
                {
                    if(GetTreatMode() == MODE_INJECT_RF && g_nTipID == 1)	// 20250430 M9R
	            {
	                afl_event_push(EV_MENU_SELECTED, BTN_MENU_INJECTION_ONLY, NULL);	// INJECT+RF => INJECT ONLY
	                break;
		     }
		     else
	                    nRFLevel = MAX_LEVEL - 1;
                }
            }
            else
            {
                nRFLevel++;
                nRFLevel%=MAX_LEVEL;
            }
            afl_set_idex_value(RFLEVEL, nRFLevel);
            ShowRFLevel();
            SendParamCmd(RFLEVEL, GetTreatMode());
        }
        break;

        case BTN_BACK_MAIN:	// Back
            afl_event_push(EV_MENU_RETURN, 0, NULL);
            break;

        case BTN_SYRINGE_FORWARD:	// syringe move
        case BTN_SYRINGE_REVERSE:
            sendMotorMoveCmd(CMD_MOTOR_RELEASE);
            break;

        case BTN_TEST_WIN:	// Test Window
            sendStateCmd(STATE_VACUUM_CAL);
            //rfi_window_show(WIN_IDX_TEST);
#if 0
            // Show Error Popup - Test
            ShowError(ERROR_OVERCURRENT);
#endif
#if 1			// Calibration Test
            g_nCalMode = MODE_VAC_CAL;
            UpdateCalScreen();
            UpdateParam();
            rfi_window_show(WIN_IDX_CALIBRATION);
#endif
            break;

        case BTN_BACK_TEST:	// Back Button on Test Window

            /* Calibration Window */

        case BTN_BACK_CAL:	// Back Button on Calibration Window
        case BTN_BACK_PARAM:	// Back Button on Parameter Window
            afl_event_push(EV_OPERATION_RETURN, 0, NULL);
            sendStateCmd(STATE_OPERATION);
            break;

        case BTN_VACCAL_CAL:	// Go Vacuum Calibration on Calibration Window
        case BTN_VACCAL_PARAM:	// Go Vacuum Calibration on Param Window
            sendStateCmd(STATE_VACUUM_CAL);
            g_nCalMode = MODE_VAC_CAL;
            UpdateCalScreen();
            rfi_window_show(WIN_IDX_CALIBRATION);
            break;

        case BTN_RFCAL_CAL:		// Go RF Calibration on Calibration Window

        case BTN_RFCAL_PARAM:	// Go RF Calibration on Param Window
            sendStateCmd(STATE_RF_CAL);
            g_nCalMode = MODE_RF_CAL;
            UpdateCalScreen();
            rfi_window_show(WIN_IDX_CALIBRATION);
            break;

        case BTN_PARAM_CAL:		// Go Param Window on Calibration Window

        case BTN_PARAM_PARAM:	// Go Param Window on Param Window
            sendStateCmd(STATE_PARAM);
            rfi_window_show(WIN_IDX_PARAMETER);
            break;

        case BTN_CALLEV_DN:	// Power Level -
        case BTN_CALLEV_UP:	// Power Level +
        {
            int nLevel = g_nCalMode ? nCal_RF_level : nCal_V_level;

            if(button_id == BTN_CALLEV_DN)
            {
                nLevel--;

                if(nLevel < 0)
                    nLevel = MAX_LEVEL-1;
            }
            else
            {
                nLevel++;
                if(nLevel > MAX_LEVEL-1)
                    nLevel%=MAX_LEVEL;
            }
            if(g_nCalMode)
                nCal_RF_level = nLevel;
            else
                nCal_V_level = nLevel;

            ShowCalLevel(nLevel+1);
            ShowCalVal( get_calibration_tbl(g_nCalMode, nLevel));	//Update bskim 231027 Zero Base
            sendLiveCalCmd(nLevel);
        }
        break;

        case BTN_CALVAL_DN:	// Calibration -
        case BTN_CALVAL_UP:	// Calibration +
        {
            int nLevel = g_nCalMode ? nCal_RF_level : nCal_V_level;
            int nCalVal = get_calibration_tbl(g_nCalMode, nLevel);
            int nMin = g_nCalMode == MODE_VAC_CAL ? MIN_VACCAL: MIN_RFCAL;
            int nMax = g_nCalMode == MODE_VAC_CAL? MAX_VACCAL: MAX_RFCAL;
			if(g_accel_count == 0)
			{
				if(button_id == BTN_CALVAL_DN)
				{
					nCalVal--;
					if(nCalVal < nMin)
						nCalVal = nMax;
				}
				else
				{
					nCalVal++;
					if(nCalVal > nMax)	//To do Macro
						nCalVal = nMin;
				}
			}
			if(g_timer_param_repeat >= 0)
			{
				afl_timer_stop(g_timer_param_repeat);
				g_timer_param_repeat = -1;
			}
            set_calibration_tbl(g_nCalMode, nLevel, nCalVal);
            ShowCalVal(nCalVal);
            //if(g_nCalMode == MODE_VAC_CAL)
            sendLiveCalCmd(nLevel);
        }
        break;

        case BTN_CAL_RESET:
        {
            int nLevel;
            int nCalVal;

            reset_calibration_tbl(g_nCalMode);
            nLevel = g_nCalMode ? nCal_RF_level : nCal_V_level;
            nCalVal = get_calibration_tbl(g_nCalMode, nLevel);

            ShowCalLevel(nLevel+1);
            ShowCalVal( get_calibration_tbl(g_nCalMode, nLevel));	//Update bskim 231027 Zero Base
            //if(g_nCalMode == MODE_VAC_CAL)
            sendLiveCalCmd(nLevel);
        }
        break;

        case BTN_CAL_SAVE:
//            sendCalibration_table();
			sendCalSave();
            break;

        case BTN_CAL_SHOT:
            send_test_shot(nCal_RF_level);
            break;

            // Parameter Window
        case BTN_PARAM_FIRST:
        case (BTN_PARAM_FIRST+2):
        case (BTN_PARAM_FIRST+4):
        case (BTN_PARAM_FIRST+6):
        case (BTN_PARAM_FIRST+8):
        case (BTN_PARAM_FIRST+10):
        case (BTN_PARAM_FIRST+12):
        case (BTN_PARAM_FIRST+14):
        case (BTN_PARAM_FIRST+16):
        case (BTN_PARAM_FIRST+18):
        case (BTN_PARAM_FIRST+20):
        case (BTN_PARAM_FIRST+22):
        case (BTN_PARAM_FIRST+24):
        case (BTN_PARAM_FIRST+26):
        {
            if(g_timer_param_repeat >= 0)
            {
                afl_timer_stop(g_timer_param_repeat);
                g_timer_param_repeat = -1;
            }
            int nParamId = (button_id - BTN_PARAM_FIRST) / 2;
            int *pParam;

			switch(nParamId)
			{
				case H_TYPE_INJECT_TRIGGER_CNT:
				case H_TYPE_BACKLASH_DISTANCE:		
				case H_TYPE_AUTODOSE_INTERVAL:	
				case H_TYPE_INJECT_RESTART_TIME: 	
				case H_TYPE_RF_TRIGGER_CNT:			
				case H_TYPE_RF_REST_TIME:			
				case H_TYPE_RF_RESTART_TIME: 		
				case H_TYPE_VACUUM_ADC:				
				case H_TYPE_VACUUM_TIME:
					
					pParam = &g_nParam_temp[nParamId];
					if(*pParam > g_nParamMinMax[0][nParamId])
               			*pParam = *pParam - 1;
					ShowParam_temp(nParamId, 0, 0);
					break;
				
				case H_TYPE_DUAL_INTERVAL:
					pParam = &g_nParam_temp[H_IDX_DUAL_INTERVAL1+g_nParam_temp[H_IDX_DUAL_ORDER]];
					if(*pParam > g_nParamMinMax[0][H_IDX_DUAL_INTERVAL1+g_nParam_temp[H_IDX_DUAL_ORDER]])
               			*pParam = *pParam - 1;
					ShowParam_temp(H_TYPE_DUAL_INTERVAL, 0, 0);
					break;
				case H_TYPE_DUAL_RESTART:			
					pParam = &g_nParam_temp[H_IDX_DUAL_RESTART1+g_nParam_temp[H_IDX_DUAL_ORDER]];
					if(*pParam > g_nParamMinMax[0][H_IDX_DUAL_RESTART1+g_nParam_temp[H_IDX_DUAL_ORDER]])
               			*pParam = *pParam - 1;
					ShowParam_temp(H_TYPE_DUAL_RESTART, 0, 0);
					break;
				case H_TYPE_HP_OVERCURRENT_ADC:
					pParam = &g_nParam_temp[H_IDX_HP_OVERCURRENT_ADC];
					if(*pParam > g_nParamMinMax[0][H_IDX_HP_OVERCURRENT_ADC])
               			*pParam = *pParam - 1;
					ShowParam_temp(H_TYPE_HP_OVERCURRENT_ADC, 0, 0);
					break;
 				case H_TYPE_HP_OVERCURRENT_TIME:
					pParam = &g_nParam_temp[H_IDX_HP_OVERCURRENT_TIME];
					if(*pParam > g_nParamMinMax[0][H_IDX_HP_OVERCURRENT_TIME])
               			*pParam = *pParam - 1;
					ShowParam_temp(H_TYPE_HP_OVERCURRENT_TIME, 0, 0);
					break;
				case H_TYPE_TEMP_OVERHEAT:
					pParam = &g_nParam_temp[H_IDX_TEMP_OVERHEAT];
					if(*pParam > g_nParamMinMax[0][H_IDX_TEMP_OVERHEAT])
               			*pParam = *pParam - 1;
					ShowParam_temp(H_TYPE_TEMP_OVERHEAT, 0, 0);
					break;
				break;
				}

			printf("nParmID : %d, %d\r\n", nParamId, BTN_PARAM_FIRST);
        }
        break;

        case (BTN_PARAM_FIRST+1):
        case (BTN_PARAM_FIRST+3):
        case (BTN_PARAM_FIRST+5):
        case (BTN_PARAM_FIRST+7):
        case (BTN_PARAM_FIRST+9):
        case (BTN_PARAM_FIRST+11):
        case (BTN_PARAM_FIRST+13):
        case (BTN_PARAM_FIRST+15):
        case (BTN_PARAM_FIRST+17):
        case (BTN_PARAM_FIRST+19):
        case (BTN_PARAM_FIRST+21):
        case (BTN_PARAM_FIRST+23):
        case (BTN_PARAM_FIRST+25):
        case (BTN_PARAM_FIRST+27):
        {
       		
            if(g_timer_param_repeat >= 0)
            {
                afl_timer_stop(g_timer_param_repeat);
                g_timer_param_repeat = -1;
            }
		
			
            int nParamId = (button_id -(BTN_PARAM_FIRST+1)) / 2;
			int *pParam;
				
			switch(nParamId)
			{
				case H_TYPE_INJECT_TRIGGER_CNT:
				case H_TYPE_BACKLASH_DISTANCE:		
				case H_TYPE_AUTODOSE_INTERVAL:	
				case H_TYPE_INJECT_RESTART_TIME: 	
				case H_TYPE_RF_TRIGGER_CNT:			
				case H_TYPE_RF_REST_TIME:			
				case H_TYPE_RF_RESTART_TIME: 		
				case H_TYPE_VACUUM_ADC:				
				case H_TYPE_VACUUM_TIME:
					
					pParam = &g_nParam_temp[nParamId];
					if(*pParam < g_nParamMinMax[1][nParamId])
               			*pParam = *pParam + 1;
					ShowParam_temp(nParamId, 0, 0);
					break;
				
				case H_TYPE_DUAL_INTERVAL:
					pParam = &g_nParam_temp[H_IDX_DUAL_INTERVAL1+g_nParam_temp[H_IDX_DUAL_ORDER]];
					if(*pParam < g_nParamMinMax[1][H_IDX_DUAL_INTERVAL1+g_nParam_temp[H_IDX_DUAL_ORDER]])
               			*pParam = *pParam + 1;
					ShowParam_temp(H_TYPE_DUAL_INTERVAL, 0, 0);
					break;
				case H_TYPE_DUAL_RESTART:			
					pParam = &g_nParam_temp[H_IDX_DUAL_RESTART1+g_nParam_temp[H_IDX_DUAL_ORDER]];
					if(*pParam < g_nParamMinMax[1][H_IDX_DUAL_RESTART1+g_nParam_temp[H_IDX_DUAL_ORDER]])
               			*pParam = *pParam + 1;
					ShowParam_temp(H_TYPE_DUAL_RESTART, 0, 0);
					break;
				case H_TYPE_HP_OVERCURRENT_ADC:
					pParam = &g_nParam_temp[H_IDX_HP_OVERCURRENT_ADC];
					if(*pParam < g_nParamMinMax[1][H_IDX_HP_OVERCURRENT_ADC])
               			*pParam = *pParam + 1;
					ShowParam_temp(H_TYPE_HP_OVERCURRENT_ADC, 0, 0);
					break;
 				case H_TYPE_HP_OVERCURRENT_TIME:
					pParam = &g_nParam_temp[H_IDX_HP_OVERCURRENT_TIME];
					if(*pParam < g_nParamMinMax[1][H_IDX_HP_OVERCURRENT_TIME])
               			*pParam = *pParam + 1;
					ShowParam_temp(H_TYPE_HP_OVERCURRENT_TIME, 0, 0);
					break;
				case H_TYPE_TEMP_OVERHEAT:
					pParam = &g_nParam_temp[H_IDX_TEMP_OVERHEAT];
					if(*pParam < g_nParamMinMax[1][H_IDX_TEMP_OVERHEAT])
               			*pParam = *pParam + 1;
					ShowParam_temp(H_TYPE_TEMP_OVERHEAT, 0, 0);
					break;
				break;
			}
			
			printf("nParmID : %d, %d\r\n", nParamId, BTN_PARAM_FIRST);
			
            
        }
        break;

        case BTN_PARAM_RESET:
            reset_sys_param();		//temp reset bskim update 240811
            memcpy(g_nParam_temp, g_nParam, sizeof(g_nParam));
			set_dual_enable(g_nParam_temp[H_IDX_DUAL_ENABLE]);
			set_dual_order(g_nParam_temp[H_IDX_DUAL_ORDER]);
            UpdateParam();
			
			//
            break;

        case BTN_PARAM_SAVE:
            sendHiddenParam_table();
            break;

        case BTN_ERROR_CLOSE:
			if(_g_Error_status.bit.Encoder == 1)
			{
				afl_event_push(EV_MENU_RETURN, 0, NULL);
			}
			rfi_window_close();
			send_error_check(); 	
            
            break;

		case BTN_DUAL_ENABLE:
			set_dual_enable(1);
			//ShowParam_temp(H_TYPE_DUAL_INTERVAL, 0, 0);
			set_dual_order(g_nParam_temp[H_IDX_DUAL_ORDER]);
			UpdateParam();
			break;
		case BTN_DUAL_DISABLE:
			set_dual_enable(0);
			UpdateParam();
			break;

		case BTN_DUAL_ORDER_RF:
			set_dual_order(0);
			UpdateParam();
			break;

/*		// 20250428 - Always RF First
		case BTN_DUAL_ORDER_INJECT:
			set_dual_order(1);
			UpdateParam();
			break;

		case BTN_DUAL_ORDER_SAME:
			set_dual_order(2);
			UpdateParam();
			break;	
*/
			
        } // switch(button_id)

    } // end else if ()

}

static void long_button_event(int member_index)
{
    TREATMENT_MODE sTreatMode = TREAT_MODE_NONE;

    sTreatMode = GetTreatMode();

    afl_beep_save();

    if ( sTreatMode == MODE_INJECT_ONLY)
        save_memory( member_index + MEM_IDX_MODE0_M1 );
    else if ( sTreatMode == MODE_INJECT_RF )
//        save_memory( member_index + MEM_IDX_MODE1_M1 );
        save_memory( member_index + MEM_IDX_MODE0_M1 );		// 20250501 - M9R
    else if ( sTreatMode == MODE_RF_ONLY)
        save_memory( member_index + MEM_IDX_MODE2_M1 );
}

static void long_callback(int group_id, int button_id, int event)
{
    if(group_id >= 0 && group_id < MAX_GROUP && button_id >= 0 && button_id < ALL_BTN_NUM)
    {
	    int member_index;
	    _group *Pgroup = &g_group[group_id];
	    TREATMENT_MODE sTreatMode = TREAT_MODE_NONE;

	    for(member_index = 0; member_index < MAX_GROUP_MEMBER; member_index++)
	    {
	        _button *Pbutton = &g_btn[button_id];

	        if(Pgroup->member_id[member_index] == button_id)
	        {
	            switch(event)
	            {
	            case BTN_PRESSED:
	                afl_beep_d4();
	                Pbutton->option.timer_handle = afl_timer_set(1000, TIMER_ONCE, (void*)long_button_event, (void*) member_index, NULL);
	                break;

	            case BTN_CLICKED:
	                if(afl_check_timer(Pbutton->option.timer_handle) == ON)
	                {
	                    wait_for_buzzer_to_finish();
	                    afl_timer_stop(Pbutton->option.timer_handle);

	                    sTreatMode = GetTreatMode();

	                    if ( sTreatMode == MODE_INJECT_ONLY )
	                        load_memory(member_index + MEM_IDX_MODE0_M1);
	                    else if ( sTreatMode == MODE_INJECT_RF )
//	                        load_memory(member_index + MEM_IDX_MODE1_M1);
	                        load_memory(member_index + MEM_IDX_MODE0_M1);	// 20250501 - M9R
	                    else if ( sTreatMode == MODE_RF_ONLY )
	                        load_memory(member_index + MEM_IDX_MODE2_M1);
	                    UpdateScreen();
	                    save_current_profile( sTreatMode );
	                    sendInitValueCmd( sTreatMode );
	                }
	                break;
	            }
	        }
	    }
    	}
}

static void toggle_callback(int group_id, int button_id, int event)
{
    if(group_id >= 0 && group_id < MAX_GROUP && button_id >= 0 && button_id < ALL_BTN_NUM)
    {
	    _button *Pbutton = &g_btn[button_id];
	    _group *Pgroup = &g_group[group_id];
	    switch(Pgroup->parameter)
	    {
	        case SOUND:
	            if(event == BTN_CLICKED)
	            {
	                if(afl_check_mute())	//mute 
	                {
	                    egl_image_button_3state_set_selimage(Pbutton->handle, false);
	                    afl_beep_mute(false);
	                    
	                }
	                else
	                {
	                    egl_image_button_3state_set_selimage(Pbutton->handle, true);
						//afl_beep_d4();
	                    afl_beep_mute(true);
	                }
					afl_set_idex_value(SOUND, !afl_check_mute());
	            }
				else if(event == BTN_PRESSED)
				{
					if(afl_check_mute())	//mute 
	                {
						
	                }
	                else
	                {
						afl_beep_d4();
	                }
				}
	            break;
	        default:
	            break;
	    }
    	}
}
static void level_callback(int group_id, int button_id, int event)
{
    if(group_id >= 0 && group_id < MAX_GROUP && button_id >= 0 && button_id < ALL_BTN_NUM)
    {
	    TREATMENT_MODE sTreatMode = TREAT_MODE_NONE;
	    int member_id;
	    _group *Pgroup =& g_group[group_id];
	    unsigned char member_index;

	    sTreatMode = GetTreatMode();

	    afl_beep_d4();

	    for(member_index = 0; member_index < Pgroup->member_cnt; member_index++)
	    {
	        if(Pgroup->member_id[member_index] <= button_id)
	        {
	            member_id = Pgroup->member_id[member_index];
	            _button *Pbutton = &g_btn[member_id];
	            egl_checkbutton_set_check(Pbutton->handle, true);

	            if(member_id == button_id)
	            {
	                afl_set_idex_value(Pgroup->parameter, member_index);
	                SendParamCmd(Pgroup->parameter, sTreatMode);

	                if ( sTreatMode == MODE_INJECT_ONLY )
	                {
	//					d4_draw_text( Pgroup->parameter );
	                }
	                else /* MODE_INJECT_RF */
	                {
	//					UpdateInjectParam( Pgroup->parameter );
	                }
	            }
	        }
	        else
	        {
	            member_id = Pgroup->member_id[member_index];
	            _button *Pbutton = &g_btn[member_id];
	            egl_checkbutton_set_check(Pbutton->handle, false);
	        }
	    }
    	}
}