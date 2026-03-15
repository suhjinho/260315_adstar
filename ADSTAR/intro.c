/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : intro.h
 * Date : 2020-01-22
 * Author :Beom-Seok Kim
 * Description : Create button layer
 *						 Button callback
 *						 Button function
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "intro.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

typedef struct
{
    SURFACE* intro_img[MAX_FRAME];
    int x;
    int y;
    int start;
    int end;
} _IMG;

/****************************************************************************
 * Global Variables
 ****************************************************************************/
static _IMG g_intro[MAX_INTRO_IMG];
static int g_image_count = 0;					// List of selected images
static int g_cur_frame = 0;						// current frame
FILINFO g_fileInfo;										// File Infomation

/****************************************************************************
 * Function Implementations
 ****************************************************************************/

static bool intro_process(void);

// TO DO : function description
void afl_intro_init(void)
{
    register int i, j;



    _IMG *intro_ptr = NULL;

    for(i = 0; i < MAX_INTRO_IMG ; i++)
    {
        intro_ptr = &g_intro[i];
        for(j = 0; j < MAX_FRAME; j++)
            intro_ptr->intro_img[j] = NULL;
        intro_ptr->x = 0;							//image x coordinate
        intro_ptr->y = 0;							//image y coordinate
        intro_ptr->start	= 0;						//start draw
        intro_ptr->end 	= 0;						//stop draw
    }
}

// TO DO : function description
void afl_intro_img(char* file_name, int x, int y, int startTime, int endTime)
{
    register int frame;
    _IMG *intro_ptr = NULL;
    char fname[MAX_FILE_NAME];

    if(g_image_count >= 0 && g_image_count < MAX_INTRO_IMG)
    {
	    intro_ptr = &g_intro[g_image_count];
	    intro_ptr->x = x;
	    intro_ptr->y = y;
	    intro_ptr->start 	= startTime;
	    intro_ptr->end		= endTime;

	    for(frame = startTime; frame <= endTime; frame++)
	    {
	        if(startTime == endTime)
	        {
	            sprintf(fname, "%s.suf", file_name);
	        }
	        else
	        {
	            sprintf(fname, "%s%d.suf", file_name, frame);
	        }

	        if(f_stat(fname, &g_fileInfo) == FR_OK)
	        {
	            if(frame >= 0 && frame < MAX_FRAME)
	            {
		            intro_ptr->intro_img[frame] = loadsurf(fname);
		            debug_console(3, "%02d, %s\r\n", g_image_count, fname);;
	            }
	        }
	    }

	    g_image_count++;
    }
}

// TO DO : function description
void afl_intro_start(int time)
{
    int i;

    for(i = 0; i < (MAX_FRAME + 1); i++)
    {
        if( intro_process() )
        {
            delayms(time);
        }

    }
    debugprintf("Run afl_intro_release()\r\n");
    afl_intro_release();
    debugprintf("Run afl_event_push()\r\n");
    afl_event_push(EV_INTRO_FINISH, 0, NULL);
}

// TO DO : function description
static bool intro_process(void)
{
    int i;
    _IMG *intro_ptr = NULL;
    bool bIsExist = FALSE;

    if(g_cur_frame < MAX_FRAME)
    {
        for(i = 0; i < g_image_count; i++)
        {
            intro_ptr = &g_intro[i];
            if(intro_ptr->intro_img[g_cur_frame] != NULL)
            {
                set_draw_target(getbackframe());
                afl_draw_surface(get_window_handle(WIN_IDX_INTRO), intro_ptr->intro_img[g_cur_frame], intro_ptr->x, intro_ptr->y);
                flip();
                bIsExist = TRUE;
            }
        }
        g_cur_frame++;
    }

    return bIsExist;
}

// TO DO : function description
void afl_intro_release(void)
{
    register int i, j;

    for(i = 0; i < MAX_INTRO_IMG; i++)
    {
        for(j = 0; j < MAX_FRAME; j++)
        {
            if(g_intro[i].intro_img[j] != NULL)
            {
                release_surface(g_intro[i].intro_img[j]);
            }
        }

    }
}
