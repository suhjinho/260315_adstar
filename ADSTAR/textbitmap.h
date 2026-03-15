/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : d3_textbitmap.h
 * Date : 2020-06-02
 * Author : Bo-Seop Kim
 * Description :
 ****************************************************************************/
#ifndef __TEXTBITMAP_H____
#define __TEXTBITMAP_H____

  /****************************************************************************
 * Included Files
 ****************************************************************************/
#include "common.h"
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define NUM_TEXT				14
#define NUM_TEXT_SUB		10
 
#define TEXT_BIG			0
#define TEXT_SMALL			1
#define TEXT_SUB			2
#define TEXT_15pt			3

#define ALIGN_LEFT			0
#define ALIGN_CENTER		1
#define ALIGN_RIGHT			2
 
// ++smlee 20210608	Text Color
#define TXT_COLOR_VIOLET			(0)
#define TXT_COLOR_ORANGE			(1)

#define TXT_ARRAY_IDX_NUM_1			(1)
#define TXT_ARRAY_IDX_NUM_2			(2)
#define TXT_ARRAY_IDX_NUM_3			(3)
#define TXT_ARRAY_IDX_NUM_4			(4)
#define TXT_ARRAY_IDX_NUM_5			(5)
#define TXT_ARRAY_IDX_NUM_6			(6)
#define TXT_ARRAY_IDX_NUM_7			(7)
#define TXT_ARRAY_IDX_NUM_8			(8)
#define TXT_ARRAY_IDX_NUM_9			(9) 
#define TXT_ARRAY_IDX_DOT			(10) 
#define TXT_ARRAY_IDX_H				(11)
#define TXT_ARRAY_IDX_SLASH			(12)
#define TXT_ARRAY_IDX_SEMI			(13)
 
// for Main Manu
#define TXT_M_MANU_TITLE_IMG		("menu/jillsof_queen_logo.suf")	 
#define TXT_M_MANU_TITLE_POS_X		(230)	
#define TXT_M_MANU_TITLE_POS_Y		(45)	
#define TXT_M_MANU_TITLE_W			(336)	
#define TXT_M_MANU_TITLE_H			(41)	

#define TXT_M_MANU_DERMA_IMG		("menu/derma_btn_txt_select.suf")	 
#define TXT_M_MANU_DERMA_POS_X		(188)//(189)	
#define TXT_M_MANU_DERMA_POS_Y		(405)//(406)	
#define TXT_M_MANU_DERMA_W				(82)//(78)	
#define TXT_M_MANU_DERMA_H					(19)//(17)	

#define TXT_M_MANU_GYN_IMG			("menu/gyn_btn_txt_select.suf")	 
#define TXT_M_MANU_GYN_POS_X				(530)//(548)	
#define TXT_M_MANU_GYN_POS_Y				(405)//(406)	
#define TXT_M_MANU_GYN_W						(86)//(45)	
#define TXT_M_MANU_GYN_H						(19)//(17)	 
 
// for Derma Treatment
#define TXT_DERMA_DOSE_POS_X		(123)	
#define TXT_DERMA_DOSE_POS_Y		(307)	
#define TXT_DERMA_DOSE_W			(90)	
#define TXT_DERMA_DOSE_H			(17)	 
 
#define TXT_DERMA_SHOT_POS_X		(224)	
#define TXT_DERMA_SHOT_POS_Y		(305)	
#define TXT_DERMA_SHOT_W			(130)	
#define TXT_DERMA_SHOT_H			(21)	 
 
#define TXT_DERMA_SYRI_POS_X		(368)	
#define TXT_DERMA_SYRI_POS_Y		(307)	
#define TXT_DERMA_SYRI_W			(76)	
#define TXT_DERMA_SYRI_H			(17)	
  
#define TXT_DERMA_CONF_VACUUM_POS_X	(588)	
#define TXT_DERMA_CONF_VACUUM_POS_Y	(138)	
#define TXT_DERMA_CONF_VACUUM_W		(20)	
#define TXT_DERMA_CONF_VACUUM_H		(21)
 
 //++bskim 230314 vacuum box text
#define TXT_GYN_CONF_VACUUM_POS_X	(588)	
#define TXT_GYN_CONF_VACUUM_POS_Y	(138)	
#define TXT_GYN_CONF_VACUUM_W		(20)	
#define TXT_GYN_CONF_VACUUM_H		(21)	
/****************************************************************************
 * Global Definitions
 ****************************************************************************/
void d4_textbitmap_setup();
void d4_slider_text(int group_id, bool flag);
void d4_draw_text(int parameter);
void d4_animation_draw(int parameter, int value);
void d4_shot_count_callback(int count);
void show_nfc_timer(void);
void hide_nfc_timer(void);
void show_nfc_count(void);
int get_current_encoder(void);
void toggle_encoder(void);
void show_encoder(int nEncoder);
int get_shot_count(void);
int get_total_shot(void);
SURFACE* get_string_image(char *string, int size, int w, int h, int nAlign, const int n32TextColor);
bool IsContMode(int nIndex);
SURFACE* get_onedose_surface(char *string, BOOL bPress, BOOL bDisable);
SURFACE* get_totalshot_surface(char *string, BOOL bPress, BOOL bDisable);
SURFACE* get_param_surface(char *string);
SURFACE* get_version_surface(char *string, int count);

/* Public Function Prototype ----------------------------------------------------*/
void 		UpdateInjectParam		( const int n32InParam );


#endif
