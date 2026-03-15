/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : NULL
 * Date : 2020-06-10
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
#include "textbitmap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/****************************************************************************
 * Global Variables
 ****************************************************************************/
const float g_syringe_value_array[MAX_SYRINGE_INDEX] = {1, 1.5, 2, 2.5, 3, 1, 2, 2.5, 3, 4}; 		//++bskim 230303 Bug list No. 14 Derma :1/1h delete , GYN Index 0~ 10 , Derma 1~10
const float g_totalshot_value_array[MAX_TOTALSHOT_INDEX] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140};	// The actual value of the total index

const char* g_syringe_text_array[] =
{
    "1/h1",
    "1.5/h3",
    "2/h3",
    "2.5/h3",
    "3/h3",
    "1/1",
    "2/3",
    "2.5/3",
    "3/3",
    "4/5",
    "5/5"
};

int g_syringe_index = 0;
int g_totalshot_index = 0;
int g_shot_count = 0;
int g_inject_index = 0;
SURFACE* g_num_surface32[NUM_TEXT];
SURFACE* g_num_surface24[NUM_TEXT];
SURFACE* g_num_surface15[NUM_TEXT];
SURFACE* g_num_sub[NUM_TEXT_SUB];
SURFACE* g_surf_onedose;
SURFACE* g_surf_totalshot;
SURFACE* g_surf_syringe;
SURFACE* g_surf_syringe_full;
SURFACE* g_surf_syringe_empty;
SURFACE* g_surf_hyphen;

EGL_HANDLE g_hOneDose;
EGL_HANDLE g_hShot;
EGL_HANDLE g_hSyringe;
EGL_HANDLE g_hVacuum;
EGL_HANDLE g_hBlowing;
EGL_HANDLE g_hNFCTimer;
EGL_HANDLE g_hNFCCount;
EGL_HANDLE g_hHourglass;
EGL_HANDLE g_hSyringeIcon;
EGL_HANDLE g_hHyphen;

/* [START] for Derma Treatement 	++smlee 20210608 */
#if 0
static int m_n32SyriVal = 0;
static int m_n32ShotVal = 0;
static int m_n32InjectModeVal = 0;
#endif

static SURFACE* m_astNumImg32_Derma[NUM_TEXT];
static SURFACE* m_astNumImg24_Derma[NUM_TEXT];
static SURFACE* m_astNumImg15_Derma[NUM_TEXT];
static SURFACE* m_astNumImgConf_Derma[NUM_TEXT_SUB];
static SURFACE* m_stHyphenImg_Derma;

#if 0
static EGL_HANDLE m_hDose_Derma;
static EGL_HANDLE m_hShot_Derma;
static EGL_HANDLE m_hSyringe_Derma;
static EGL_HANDLE m_hVacuum_Derma;
#endif

/****************************************************************************
 * Function Prototypes
 ****************************************************************************/


/* Private Function Definitions ----------------------------------------------------*/
static SURFACE* get_bitmap_by_text(char text, int id, const int n32TextColor);


/****************************************************************************
 * Function Implementations
 ****************************************************************************/

static SURFACE* get_bitmap_by_text(char text, int id, const int n32TextColor)
{
    int num;
    SURFACE* Psurf = NULL;
    SURFACE** pTmpImg = NULL;

    if( id == TEXT_BIG )
    {
        if ( n32TextColor == TXT_COLOR_VIOLET )
            pTmpImg = g_num_surface32;
        else
            pTmpImg = m_astNumImg32_Derma;
    }
    else if ( id == TEXT_SMALL )
    {
        if ( n32TextColor == TXT_COLOR_VIOLET )
            pTmpImg = g_num_surface24;
        else
            pTmpImg = m_astNumImg24_Derma;
    }
    else if ( id == TEXT_SUB )
    {
        if ( n32TextColor == TXT_COLOR_VIOLET )
            pTmpImg = g_num_sub;
        else
            pTmpImg = m_astNumImgConf_Derma;
    }
    else if ( id == TEXT_15pt )
    {
        if ( n32TextColor == TXT_COLOR_VIOLET )
            pTmpImg = g_num_surface15;
        else
            pTmpImg = m_astNumImg15_Derma;
    }
    else
    {
        if ( n32TextColor == TXT_COLOR_VIOLET )
            pTmpImg = g_num_surface24;
        else
            pTmpImg = m_astNumImg24_Derma;
    }

    switch(text)
    {
        case '.':
            Psurf = pTmpImg[10];
            break;
        case 'h':
            Psurf = pTmpImg[11];
            break;
        case '/':
            Psurf = pTmpImg[12];
            break;
        case ':':
            Psurf = pTmpImg[13];
            break;
        case '-':
            if ( id == TEXT_15pt )
            {
                Psurf = pTmpImg[11];
            }
            else
            {
                (n32TextColor == TXT_COLOR_VIOLET) ? (Psurf = g_surf_hyphen) : (Psurf = m_stHyphenImg_Derma);
            }
            break;
        default:
            num = text - 0x30;
            if(num >= 0 && num <= 9)
            {
                Psurf = pTmpImg[num];
            }
            break;
    }

    return Psurf;
}

//bskim update 231024
int get_total_shot( void )
{
    TREATMENT_MODE sTreatMode = TREAT_MODE_NONE;					// ++smlee 20210710
    int total_shot_count = 0;
    int nTmpMemVal = 0;

    sTreatMode = GetTreatMode();

    nTmpMemVal = afl_get_idex_value( TOTALSHOT, sTreatMode );

    total_shot_count = ( nTmpMemVal + 1 ) * 10;

    return total_shot_count;
} // [END] get_total_shot()

int get_shot_count(void)
{
    return g_shot_count;
}

SURFACE* get_string_image(char *string, int id, int w, int h, int nAlign, const int n32TextColor )
{
    register int i 	= 0;
    register int x 	= 0;
    int len = strlen(string);

    SURFACE *Ptempsurf;
    SURFACE *Poldsurf = get_draw_target();
    SURFACE *Ptextsurf = create_surface(w, h, 32);

    set_draw_target(Ptextsurf);
    draw_rectfill(0, 0, w, h, (id == TEXT_SUB || id == TEXT_15pt) ? MAKE_RGB888(255, 255, 255) : MAKE_RGB888(245, 245, 244));

    // calculate extent
    for(i = 0; i < len; i++)
    {
        Ptempsurf = get_bitmap_by_text(string[i], id, n32TextColor);
        x += (Ptempsurf->w + 2);	// 20200706_AGAPAO add space
    }

    // start offset
    switch(nAlign)
    {
        case ALIGN_LEFT:
            x = 0;
            break;
        case ALIGN_CENTER:
            x = (w - x) / 2;	// center align
            break;
        case ALIGN_RIGHT:
            x = w - x;
            break;
    }

    // actual draw
    for(i = 0; i < len; i++)
    {
        Ptempsurf = get_bitmap_by_text(string[i], id, n32TextColor);
        x++;	// 20200706_AGAPAO add space
        draw_surface(Ptempsurf, x, 0);
        x += (Ptempsurf->w + 1);	// 20200706_AGAPAO add space
    }
    set_draw_target(Poldsurf);

    return Ptextsurf;
}

static SURFACE* g_pDigitMid[3][12] =
{
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL},
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL},
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL}
};

SURFACE* get_onedose_surface(char *string, BOOL bPress, BOOL bDisable)
{
    register int i 	= 0;
    register int x 	= 0;
    register int w = 13;
    register int h = 24;
    int len = strlen(string);
    int nIndex = bDisable ? 2 : bPress;

    SURFACE *pOldsurf = get_draw_target();
    SURFACE *pTextsurf = create_surface(len * w, h, 32);

    set_draw_target(pTextsurf);

    // actual draw
    for(i = 0; i < len; i++)
    {
        int nDigit;
        if(string[i] == '.') nDigit = 10;
        else if(string[i] == '-') nDigit = 11;
        else nDigit = string[i] - 0x30;
        if(nDigit >=0 && nDigit <= 11)
        {
            SURFACE **pTempSurf = &g_pDigitMid[nIndex][nDigit];
            if(*pTempSurf == NULL)
            {
                char bmp_file[MAX_FILE_NAME];
                if(nDigit == 10)
                    sprintf(bmp_file, "number/onedose_no_dot_%c.bmp", bDisable ? 'd' : (bPress ? 'p' : 'a'));
                else if(nDigit == 11)
                    sprintf(bmp_file, "number/onedose_hyphen_%c.bmp", bDisable ? 'd' : (bPress ? 'p' : 'a'));
                else
                    sprintf(bmp_file, "number/onedose_no_%c_%c.bmp", string[i], bDisable ? 'd' : (bPress ? 'p' : 'a'));
                *pTempSurf = loadbmp(bmp_file);
            }
            draw_surface(*pTempSurf, x, 0);
//			release_surface(pTempsurf);
        }
        x += w;
    }
    set_draw_target(pOldsurf);

    return pTextsurf;
}

static SURFACE* g_pDigitBig[3][12] =
{
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL},
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL},
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL}
};

SURFACE* get_totalshot_surface(char *string, BOOL bPress, BOOL bDisable)
{
    register int i 	= 0;
    register int x 	= 0;
    register int w = 18;
    register int h = 30;
    int len = strlen(string);
    int nIndex = bDisable ? 2 : bPress;

    SURFACE *pOldsurf = get_draw_target();
    SURFACE *pTextsurf = create_surface(7 * w, h, 32);

    set_draw_target(pTextsurf);

    draw_rectfill(0, 0, 7 * w, h, MAKE_RGB888(231, 234, 242));

    // actual draw
    x = ((7 * w) - (len * w)) / 2;
    for(i = 0; i < len; i++)
    {
        int nDigit;
        if(string[i] == '/') nDigit = 10;
        else if(string[i] == '-') nDigit = 11;
        else nDigit = string[i] - 0x30;
        if(nDigit >=0 && nDigit <= 11)
        {
            SURFACE **pTempSurf = &g_pDigitBig[nIndex][nDigit];
            if(*pTempSurf == NULL)
            {
                char bmp_file[MAX_FILE_NAME];
                if(nDigit == 10)
                    sprintf(bmp_file, "number/circle_slash_%c.bmp", bDisable ? 'd' : (bPress ? 'p' : 'a'));
                else if(nDigit == 11)
                    sprintf(bmp_file, "number/circle_hyphen_%c.bmp", bDisable ? 'd' : (bPress ? 'p' : 'a'));
                else
                    sprintf(bmp_file, "number/circle_no_%c_%c.bmp", string[i], bDisable ? 'd' : (bPress ? 'p' : 'a'));
                *pTempSurf = loadbmp(bmp_file);
            }
            draw_surface(*pTempSurf, x, 0);
//			release_surface(pTempsurf);
        }
        x += w;
    }
    set_draw_target(pOldsurf);

    return pTextsurf;
}

static SURFACE* g_pDigitSmall[10] = {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};
static SURFACE* g_pDotsmall;
static SURFACE* g_pSlashSmall;

SURFACE* get_param_surface(char *string)
{
    register int i = 0;
    register int x = 0;
    register int w = 8;
    register int h = 16;
    int len = strlen(string);

    SURFACE *pOldsurf = get_draw_target();
    SURFACE *pTextsurf = create_surface(4 * w, h, 32);

    set_draw_target(pTextsurf);

    draw_rectfill(0, 0, 4 * w, h, MAKE_RGB888(231, 234, 242));

    // actual draw
    x = ((4 * w) - (len * w)) / 2;
    for(i = 0; i < len; i++)
    {
        int nDigit = string[i] - 0x30;
        if(nDigit >= 0 && nDigit <= 9)
        {
            SURFACE** pTempSurf = &g_pDigitSmall[nDigit];
            if(*pTempSurf == NULL)
            {
                char bmp_file[MAX_FILE_NAME];
                sprintf(bmp_file, "hidden/hidden_no_%c.bmp", string[i]);
                *pTempSurf = loadbmp(bmp_file);
            }
            draw_surface(*pTempSurf, x, 0);
//			release_surface(pTempsurf);
        }
        x += w;
    }
    set_draw_target(pOldsurf);

    return pTextsurf;
}


SURFACE* get_version_surface(char *string, int count)
{
    register int i = 0;
    register int x = 0;
    register int w = 8;
    register int h = 16;
    int len = strlen(string);

    SURFACE *pOldsurf = get_draw_target();
    SURFACE *pTextsurf = create_surface(count * w, h, 32);

    set_draw_target(pTextsurf);

    draw_rectfill(0, 0, count * w, h, MAKE_RGB888(231, 234, 242));

    // actual draw
    x = ((count * w) - (len * w)) / 2;
    for(i = 0; i < len; i++)
    {
        int nDigit = string[i] - 0x30;
        if(nDigit >= 0 && nDigit <= 9)
        {
            SURFACE** pTempSurf = &g_pDigitSmall[nDigit];
            if(*pTempSurf == NULL)
            {
                char bmp_file[MAX_FILE_NAME];
                sprintf(bmp_file, "hidden/hidden_no_%c.bmp", string[i]);
                *pTempSurf = loadbmp(bmp_file);
            }
            draw_surface(*pTempSurf, x, 0);
			
//			release_surface(pTempsurf);
        }
		else if(string[i] == '.')
		{
			SURFACE** pTempSurf = &g_pDotsmall;
			*pTempSurf = loadbmp("hidden/hidden_dot.bmp");
			draw_surface(*pTempSurf, x, 0);
		}
		else if(string[i] == '/')
		{
			SURFACE** pTempSurf = &g_pSlashSmall;
			*pTempSurf = loadbmp("hidden/hidden_slash.bmp");
			draw_surface(*pTempSurf, x, 0);
		}
       x += w;
    }
    set_draw_target(pOldsurf);

    return pTextsurf;
}


#if 0
bool IsContMode(int nIndex)
{
    bool bResult = false;

    switch ( nIndex )
    {
        case MODE_AUTO_CONT :
        case MODE_MANUAL_CONT :
        case INJECT_MODE_CONTI :
            bResult = true;
            break;
        case MODE_AUTO_ONESHOT:
        case MODE_MANUAL_ONESHOT :
        case INJECT_MODE_AUTO_SEN :
        case INJECT_MODE_AUTO_DOSE :
        case INJECT_MODE_MAN_DOSE :
            bResult = false;
            break;
        default :
            bResult = false;
            break;
    }

    return bResult;
}

void UpdateInjectParam( const int n32InParam )
{
    EGL_HANDLE obj_handle;
    SURFACE* draw_surf;
    char buf[10];

    m_n32SyriVal = afl_get_idex_value( SYRINGE, MODE_INJECT_RF );
    m_n32ShotVal = afl_get_idex_value( TOTALSHOT, MODE_INJECT_RF );
    m_n32InjectModeVal = INJECT_MODE_AUTO_SEN + afl_get_idex_value( INJECTOR, MODE_INJECT_RF );

    switch( n32InParam )
    {
        case ONEDOSE:
            obj_handle = m_hDose_Derma;
            if(IsContMode(m_n32InjectModeVal))		// Continue Mode
            {
                sprintf(buf, "---");
                draw_surf = get_string_image(buf, TEXT_SMALL, 90, 17, ALIGN_CENTER, TXT_COLOR_ORANGE);
            }
            else												// One Shot Mode
            {
                sprintf(buf, "%.4f", g_syringe_value_array[m_n32SyriVal] / g_totalshot_value_array[m_n32ShotVal]);
                draw_surf = get_string_image(buf, TEXT_SMALL, 90, 17, ALIGN_CENTER, TXT_COLOR_ORANGE);
            }
            break;
        case TOTALSHOT:
            obj_handle = m_hShot_Derma;
            if(IsContMode(m_n32InjectModeVal))		// Continue Mode
            {
                sprintf(buf, "---");
                draw_surf = get_string_image(buf, TEXT_BIG, 130, 21, ALIGN_CENTER, TXT_COLOR_ORANGE);
            }
            else												// One Shot Mode
            {
                sprintf(buf, "%d/%d", g_shot_count, (int)g_totalshot_value_array[m_n32ShotVal]);
                draw_surf = get_string_image(buf, TEXT_BIG, 130, 21, ALIGN_CENTER, TXT_COLOR_ORANGE);
            }
            break;
        case SYRINGE:
            obj_handle = m_hSyringe_Derma;
            // 20200914_AGAPAO
            if(IsContMode(m_n32InjectModeVal))		// Continue Mode
            {
                sprintf(buf, "---");
                draw_surf = get_string_image(buf, TEXT_SMALL, 76, 17, ALIGN_CENTER, TXT_COLOR_ORANGE);
            }
            else
                draw_surf = get_string_image((char*)g_syringe_text_array[m_n32SyriVal], TEXT_SMALL, 76, 17, ALIGN_CENTER, TXT_COLOR_ORANGE);
            break;
        case VACUUM:
            obj_handle = m_hVacuum_Derma;
            sprintf(buf, "%d", afl_get_idex_value(VACUUM, MODE_INJECT_RF ) + 1);
            draw_surf = get_string_image(buf, TEXT_SUB, 20, 21, ALIGN_CENTER, TXT_COLOR_ORANGE);
            break;

        default :
            break;
    }

    release_surface(egl_picture_set(obj_handle, draw_surf));
}
#endif
