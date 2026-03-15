/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : d3_textbitmap.h
 * Date : 2020-06-02
 * Author : Bo-Seop Kim
 * Description :
 ****************************************************************************/
#ifndef __BUTTON_H__
#define __BUTTON_H__

/****************************************************************************
* Included Files
****************************************************************************/
#include "adStar.h"
#include "common.h"


/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define SUB_BTN_NUM  				24  											//수정 예정
#define MAIN_BTN_NUM  				25
#define ALL_BTN_NUM  				100		// ++smlee 20210606 	D3 기능 추가로 버튼 개수 수정(   MAX_LAYOUT_OBJ 상수보다 같거나 작아야 하는 것을 확인함.)

#define MAX_GROUP					(32)		// ++smlee 20210606 	D3 기능 추가로 그룹 개수 수정.
#define MAX_GROUP_MEMBER 			(16)
#define MAX_TEXT 						50

#define MAX_BTN_CNT_ADMIN			(10)

// Button Style
#define	BS_NORMAL		0x00000001L
#define 	BS_LONG				0x00000002L
#define 	BS_3STATE			0x00000004L
#define 	BS_ANIMATION	0x00000008L
#define 	BS_CHECK			0x00000010L
#define 	BS_SLIDER			0x00000011L
#define 	BS_RADIO			0x00000012L
#define 	BS_LEVEL			0x00000014L



/* Type Definitions -------------------------------------------------------------------------*/
/*
 * Treatment State(Derma or Gyn)
 */
typedef enum
{
    MODE_INJECT_ONLY		= 0,
    MODE_INJECT_RF		= 1,
    MODE_RF_ONLY			= 2,
    TREAT_MODE_NONE		= 3,
} TREATMENT_MODE;
#define IS_TREATMENT_ALL_STATE(STATE) ( ((STATE) == MODE_INJECT_ONLY) || ((STATE) == MODE_INJECT_RF) || ((STATE) == MODE_RF_ONLY) || ((STATE) == TREAT_MODE_NONE) )


extern unsigned char g_NfcFuncState;
extern unsigned char g_DermaFuncState;


/* Extern Function -------------------------------------------------------------------------*/
extern void change_state (int nState);


/****************************************************************************
 * Global Definitions
 ****************************************************************************/
void afl_button_init(void);
void afl_button_create(int id, EGL_HANDLE hwin, EGL_RECT point, SURFACE* base_img, SURFACE* press_img, U16 btn_style);
void afl_press_image_setup(int window_id, SURFACE *press_img);
void btn_callback(EGL_HANDLE h , int event);
void afl_btn_object_draw(int member_id, int parameter);
void afl_button_image_set(int id, SURFACE* base_img, SURFACE* press_img, SURFACE* sub_img);
void afl_button_image_change(int id, SURFACE* base_img, SURFACE* press_img, SURFACE* sub_img);	// 20230901_AGAPAO
void afl_set_button_surface(int id, SURFACE* pNormalImg, SURFACE* pPressImg, SURFACE *pNormalText, SURFACE *pPressText, int dx, int dy);	// 20230904_AGAPAO
void afl_change_button_face(int id, char *normal_back_file, char *press_back_file, char *normal_face_file, char *press_face_file, int dx, int dy);		// 20230901_AGAPAO
int afl_button_grouping(EGL_HANDLE hwin, int button_arr[], int arr_count, int style, int parameter);
void btn_object_show(int button_id, bool flag);
void btn_all_enable(bool bEnabled);
void btn_object_enable(int button_id, bool flag);
bool btn_isShow(int button_id);
EGL_HANDLE get_button_handle(int id);
void SetTreatMode(const TREATMENT_MODE sInTreatMode );

extern TREATMENT_MODE 	GetTreatMode 			( void );		// ++smlee 20210715
void SetBtnHandler( const int nBtnIdx, const EGL_HANDLE tHandler );
int get_active_button(void);

#endif
