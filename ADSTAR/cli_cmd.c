/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : uart_link.c
 * Date : 2020-01-14
 * Author : U-Hyun Cho
 * Description : UART link layer implementation
 *                      This module is responsible for receiving uart data.
 *                      Identifies the frame from the received raw data
 *                      and ensures the data integrity.
 *                      Transfer the separated frames to the upper layer.
 ****************************************************************************/

/****************************************************************************
* Included Files
****************************************************************************/
#include "cli_cmd.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
//#define FEATURE_ECHO_TEST

/****************************************************************************
 * Global Variables
 ****************************************************************************/

/****************************************************************************
 * CLI CMD
 ****************************************************************************/
//add CLI CMD

void generate_error(int cmd_depth, int argc, char** argv)
{
    if(argc>1)
    {
        if (strcasecmp(argv[cmd_depth-2], "overcurrent") == 0)
        {

        }
    }
}

void debug_level_user(void)
{

}

int change_backlight(int cmd_depth, int argc, char** argv)
{
    int ret = 0;
    int num;
    num=atoi(argv[cmd_depth - 1]);
    if (argc>1)
    {

        if(num > 0 && num < 11)
        {
            debugprintf("%d\r\n", num);
            set_lcd_brightness(num);
        }
        else
            debugprintf("error of range\r\n");
    }
    return ret;
}

int afl_mute_buzzer(int cmd_depth, int argc, char** argv)
{
	int ret=0;
	if (argc>1)
	{
		if (strcasecmp(argv[cmd_depth-1], "on")==0)
		{
			afl_beep_mute(true);
		}
		else if (strcasecmp(argv[cmd_depth-1], "off")==0)
		{
			afl_beep_mute(false);
		}
		else
		{
			debugprintf("sound mute [on]/[off]\r\n");
		}
	}
	return ret;
}

int change_debug_level(int cmd_depth, int argc, char** argv)
{
    int ret = 0;
    int num;
    if (argc>1)
    {
        if (strcasecmp(argv[cmd_depth-1], "only") == 0)
        {
            num=atoi(argv[cmd_depth - 2]);
            g_d4_debug_level = num + 5;
            debugprintf("Debug Select Mode On, Level %d\r\n", num);
        }
        else
        {
            num=atoi(argv[cmd_depth - 2]);
            g_d4_debug_level = num + 5;
            debugprintf("Debug Mode On, Level %d\r\n", num);
        }
    }
    return ret;
}

mshell_cmd select_error[]=
{
    {"overcurrent", "generate overcurrent error", (void*)generate_error, NULL },	//add CMD
    {"B", "generate overcurrent error", NULL, NULL },	//add CMD
    {"C", "generate overcurrent error", NULL, NULL },	//add CMD
    {"D", "generate overcurrent error", NULL, NULL },	//add CMD
    {NULL}
};

mshell_cmd sound_test[]=
{
    {"button", "test button sound", (void*)afl_beep_d4, NULL },	//add CMD
    {"save", "test save sound", (void*)afl_beep_save, NULL },	//add CMD
    {"error", "test error sound", (void*)afl_beep_error_d4, NULL },	//add CMD
    {"complete", "test complete sound", (void*)afl_beep_complete, NULL },	//add CMD
	{"mute", "temporarily mute buzzer", (void*)afl_mute_buzzer, NULL }, //added CMD by Ken @ 20250820
    {NULL}
};

mshell_cmd set_debug_level[]=
{
    {"1", "level 1 is button log, 		option: [args] only", (void*)change_debug_level, NULL },	//add CMD
    {"2", "level 2 is protocol log,		option: [args] only", (void*)change_debug_level, NULL },	//add CMD
    {"3", "level 3 is fuction log, 		option: [args] only", (void*)change_debug_level, NULL },	//add CMD
    {"4", "level 4 is warning log, 		option: [args] only", (void*)change_debug_level, NULL },	//add CMD
    {"5", "level 5 is touch point log, 	option: [args] only", (void*)change_debug_level, NULL },	//add CMD
    {NULL}
};

mshell_cmd set_debug_type[]=
{
    {"off", "User mode non debug", (void*)debug_level_user, NULL},
    {"on", "Admin mode and select level", (void*)NULL, set_debug_level},
    {NULL}
};


mshell_cmd main_cmds[]=
{
    {"debug", "select debug mode", NULL, set_debug_type},	//add CMD
    {"error", "generate error", NULL, select_error},
    {"sound", "test sound", NULL, sound_test},
    {"flip", "flip test", (void*)flip, NULL},
    {"frame", "Capture Frame" , (void*)save_frame, NULL},
    {"Backlight", "Set Backlight Duty" , (void*)change_backlight, NULL},
    {NULL}
};

sAFLCLI my_cli=
{
    .prompt_str			=	"RFI>",
    .mshell_buf			=	{0},
    .mshell_buf_ptr		=	0,
    .mshell_buf_cnt		=	0,
    .cmds=main_cmds
};

int send_cli_cmd(char *cmdline, char** argv)
{
    int argc = 0;

    argc = mshell_parse_args(cmdline, argv);
    return afl_run_single_cmd(1, argc, argv, my_cli.cmds);
}
