#include "afl_cli.h"

#if 0
char    mshell_buf[MAX_CMD_LINE] = {0,};
char    *mshell_buf_ptr = NULL;
int     mshell_buf_cnt = 0;
#endif

static  const char *delim = " \f\n\r\t\v";

/////////////////////////////////////////////////////////////////////////
// define following functions in hw_dependant.c or other proper place
/////////////////////////////////////////////////////////////////////////
__attribute__((weak)) int hw_console_getc(uint8_t* keyin)
{
    return -1;
}

__attribute__((weak)) int hw_console_putc(uint8_t ch)
{
    return -1;
}

__attribute__((weak)) int hw_console_puts(char* str)
{
    return -1;
}

static void log_printf(const char* Format, ...)
{
    char log_dump[MAX_CMD_LINE]= {0};
    va_list ap;
    va_start(ap, Format);
    vsprintf(log_dump, Format, ap);
    va_end(ap);
    debugprintf(log_dump);
//  return strlen(log_dump);
}

#if 0
#define FEATURE_USE_MSHELL_HISTORY 1
#if FEATURE_USE_MSHELL_HISTORY
#define MSHELL_HISTORY_BUF_CNT      5
#endif /* FEATURE_USE_MSHELL_HISTORY */

#if FEATURE_USE_MSHELL_HISTORY
/* for history function */
static char mshell_history_buf[MSHELL_HISTORY_BUF_CNT][MAX_CMD_LINE] = {0,};
static uint32_t mshell_history_buf_sz[MSHELL_HISTORY_BUF_CNT] = {0,};
static uint8_t mshell_history_num[MSHELL_HISTORY_BUF_CNT] = {0,};
static uint8_t mshell_cmd_history_num = 0;
#endif /* FEATURE_USE_MSHELL_HISTORY */
#endif

#if FEATURE_USE_MSHELL_HISTORY
static int mshell_get_cmd_history(sAFLCLI* cur_menu, uint8_t num, char **data, uint32_t *data_sz)
{
    int result = 0;
    uint32_t cnt = 0;

    /* check parameters */
    if((num <= 0) || (num > MSHELL_HISTORY_BUF_CNT) || (data == NULL))
    {
        //log_printf((char*)"error: please check parameters\r\n");
        return -1;
    }

    for(cnt = 0; cnt < MSHELL_HISTORY_BUF_CNT; cnt++)
    {
        if(cur_menu->mshell_history_num[cnt] == num)
        {
            break;
        }
    }

    if(cnt == 5)
    {
        return 1;
    }

    (*data) = (char*)(cur_menu->mshell_history_buf[cnt]);
    (*data_sz) = cur_menu->mshell_history_buf_sz[cnt];

    return result;
}

//static int mshell_set_cmd_history(sAFLCLI* cur_menu, char *data, uint32_t data_sz)
static int mshell_set_cmd_history(sAFLCLI* cur_menu)
{
    int result = 0;
    uint32_t cnt = 0;
    uint32_t curr_pt = 0;
    char *data =&(cur_menu->mshell_buf[0]);
    uint32_t data_sz = (uint32_t)cur_menu->mshell_buf_cnt;

    /* check parameters */
    if(data == NULL)
    {
        log_printf("error: please check parameters\r\n");
        return -1;
    }

    /* get pointer */
    for(cnt = 0; cnt < MSHELL_HISTORY_BUF_CNT; cnt++)
    {
        if((cur_menu->mshell_history_num[cnt] == 0) ||
                (cur_menu->mshell_history_num[cnt] == MSHELL_HISTORY_BUF_CNT))
        {
            break;
        }
    }

    curr_pt = cnt;

    /* save data */
    memcpy(cur_menu->mshell_history_buf[curr_pt], data, 60);
    cur_menu->mshell_history_buf_sz[curr_pt] = data_sz;
    cur_menu->mshell_history_num[curr_pt] = 1;

    /* update history number */
    for(cnt = 0; cnt < MSHELL_HISTORY_BUF_CNT; cnt++)
    {
        if((cur_menu->mshell_history_num[cnt] != 0) && (cnt != curr_pt))
        {
            (cur_menu->mshell_history_num[cnt])++;
            if(cur_menu->mshell_history_num[cnt] > MSHELL_HISTORY_BUF_CNT)
            {
                cur_menu->mshell_history_num[cnt] = 1;
            }
        }
    }

    return result;
}

// handle escape sequences
static int mshell_process_cmd_history(sAFLCLI* cur_menu)
{
    int result = 0;
    char *cmd_history = NULL;
    uint32_t cmd_history_sz = 0;
    uint8_t key[3] = {0,};
    uint8_t key_pt = 0;
    uint32_t cnt = 0;

    /* get up and down key value */
    // 0x1B, 0x5B([), 0x41(A) : up key
    // 0x1B, 0x5B([), 0x42(B) : down key
    do
    {
        uint8_t key_in;
        if (hw_console_getc(&key_in) < 0)
            continue;
        key[key_pt]= key_in;
        key_pt++;
    }
    while(key_pt != 2);

    if((key[0] != 0x5B) && ((key[1] != 0x41) || (key[1] != 0x42)))
    {
        cur_menu->mshell_cmd_history_num = 0;
        return 0;
    }
    else if(key[1] == 0x41)
    {
        /* up key pressed */
        cur_menu->mshell_cmd_history_num++;
        if(cur_menu->mshell_cmd_history_num > MSHELL_HISTORY_BUF_CNT)
        {
            cur_menu->mshell_cmd_history_num = 1;
        }
    }
    else if(key[1] == 0x42)
    {
        /* down key pressed */
        cur_menu->mshell_cmd_history_num--;
        if(cur_menu->mshell_cmd_history_num <= 1)
        {
            cur_menu->mshell_cmd_history_num = MSHELL_HISTORY_BUF_CNT;
        }
    }

    /* get command history */
    mshell_get_cmd_history(cur_menu, cur_menu->mshell_cmd_history_num, &cmd_history, &cmd_history_sz);

    /* update command string */
    for(cnt = 0; cnt < cur_menu->mshell_buf_cnt; cnt++)
    {
        *(cur_menu->mshell_buf_ptr)-- = ' ';
        log_printf("\b \b");
    }
    cur_menu->mshell_buf_cnt = 0;

    for(cnt = 0; cnt < cmd_history_sz; cnt++)
    {
        cur_menu->mshell_buf_cnt++;
        *(cur_menu->mshell_buf_ptr)++ = cmd_history[cnt];
        log_printf("%c", cmd_history[cnt]);
    }

    return result;
}
#endif /* FEATURE_USE_MSHELL_HISTORY */

/* Function ProtoType -----------------------------------------------*/
//int afl_enter_cli(void);

#ifdef USE_PRIVATE_UPPERSTR
void mshell_upper_str(char *str);
#define _strcmp  strcmp
#else
#define mshell_upper_str(a)
#define _strcmp  strcasecmp
#endif //USE_PRIVATE_UPPERSTR
//int console_getc(uint8_t* keyin);

/* Extern Function Prototype & Value -----------------------------------*/


int mshell_parse_args(char *cmdline, char **argv)
{
    char *tok = NULL;
    int argc = 0;

    argv[argc] = NULL;

    for (tok = (char*)strtok((char*)cmdline, (char*)delim); tok; tok = (char*)strtok(NULL, (char*)delim))
    {
        argv[argc++] = tok;
    }
    return argc;
}

#ifdef USE_PRIVATE_UPPERSTR
void mshell_upper_str(char *str)
{
    while(*str)
    {
        *str = toupper(*str);
        str++;
    }
}
#endif // USE_PRIVATE_UPPERSTR

static int mshell_gets(sAFLCLI* cur_menu)
{
    int result = 0;
    unsigned char ch = 0;
    //unsigned char data_ready = 0;
    unsigned char endless_loop = 1;

    do
    {
        if (hw_console_getc(&ch)<0)
        {
            continue;
        }

        switch(ch)
        {
            case '\r' :
#if FEATURE_USE_MSHELL_HISTORY
                /* save cmd history */
//        mshell_set_cmd_history(cur_menu, &mshell_buf[0], (uint32_t)mshell_buf_cnt);
                mshell_set_cmd_history(cur_menu);
#endif /* FEATURE_USE_MSHELL_HISTORY */
                cur_menu->mshell_buf_cnt = 0;
                *(cur_menu->mshell_buf_ptr) = '\0';
                return 1;

            case '\b':
                if(cur_menu->mshell_buf_cnt > 0)
                {
                    cur_menu->mshell_buf_cnt--;
                    *(cur_menu->mshell_buf_ptr)-- = ' ';
                    log_printf("\b \b");
                }
                break;

#if FEATURE_USE_MSHELL_HISTORY
            case 0x1B:
                mshell_process_cmd_history(cur_menu);
                break;
#endif /* FEATURE_USE_MSHELL_HISTORY */

            default	:
                if(cur_menu->mshell_buf_cnt < 60)
                {
                    cur_menu->mshell_buf_cnt++;
                    *(cur_menu->mshell_buf_ptr)++ = ch;
                    log_printf("%c", ch);
                    ch = 0;
                    break;
                }
        }
    }
    while(endless_loop);

    return result;
}

/* --- * --- * --- * --- * --- * --- * --- * --- * --- * --- * --- * --- * --- * --- */
/*
static void mshell_help_battery(void)
{
	log_printf("  batt [subcmd]      - battery level test\r\n");
	log_printf("      read [cnt=1]    - read addr cnt\r\n");
	log_printf("      write data0 [data1 .. data199] - write addr data \r\n");
}
*/
int mshell_help(char* parent_cmd, mshell_cmd *cmds)
{
    int cmdlp = 0;
    if (parent_cmd==NULL)
    {
        // print this only when top menu
        log_printf("\r\n+----------------------------------------------+\r\n");
        log_printf("| Help message                                 |\r\n");
        log_printf("+----------------------------------------------+\r\n");
        log_printf("  help            - print this message\r\n");
    }
    else
    {
        log_printf("\r\nUsage> %s <args>\r\n", parent_cmd);
    }

    while(cmds[cmdlp].cmd_str)
    {
        log_printf("  %-15s - %s\r\n", cmds[cmdlp].cmd_str, cmds[cmdlp].cmd_desc);
        cmdlp++;
    }

    if (parent_cmd == NULL)
    {
        log_printf("  quit            - quit from CLI\r\n\r\n");
    }

    return 0;
}

int afl_run_single_cmd(int cmd_depth, int argc, char** argv, mshell_cmd* sub_cmds)
{
//  int found=0;
    int ret=0, i=0;

    mshell_upper_str(argv[cmd_depth-1]);
    if (_strcmp((char*)argv[0], "HELP") == 0 || argv[0] == NULL)
    {
        mshell_help(NULL, sub_cmds);
    }
    else if (_strcmp((char*)argv[0], "QUIT") == 0)
    {
        return -100;	// 20200427_AGAPAO TEMP
    }

    while(sub_cmds[i].cmd_str)
    {
        if (_strcmp(argv[cmd_depth-1], sub_cmds[i].cmd_str) == 0)
        {
            if (sub_cmds[i].sub_cmds)
            {
                ret = afl_run_single_cmd(cmd_depth+1, argc, argv, sub_cmds[i].sub_cmds);
                if (ret<0)
                {
                    int error = -ret, ii;
                    char* title, title_array[MAX_CMD_LINE]= {0};
                    if (error<2)
                    {
                        title = NULL;
                    }
                    else
                    {
                        char *tmp;
                        tmp = title = title_array;
                        for (ii = 0; ii < (error-1); ii++)
                        {
                            sprintf(tmp, "%s ", argv[ii]);
                            tmp += strlen(argv[ii])+1;
                        }
                    }
                    mshell_help(title, sub_cmds[i].sub_cmds);
                }
            }
            else
            {
                if (sub_cmds[i].func)
                {
                    ret=sub_cmds[i].func(cmd_depth + 1, argc, argv);
                }
                else
                {
                    ret = -cmd_depth;
                }
            }
            break;
        }
        i++;
    }
    if (sub_cmds[i].cmd_str==NULL)
    {
//    log_printf("\r\ninvalid command\n\r");
        ret = -cmd_depth;
//    log_printf("\r\n");
    }
    return ret;
}

int afl_enter_cli(sAFLCLI* cur_menu)
{
    //int result = 0;
    char* mshell_prompt=cur_menu->prompt_str;
    mshell_cmd* cmds=cur_menu->cmds;

    int argc = 0;
    int ret=0;
    char *argv[MAX_CLI_ARGC] = {0,};
    unsigned char endless_loop = 1;

    cur_menu->mshell_buf_ptr = &(cur_menu->mshell_buf[0]);
    cur_menu->mshell_buf_cnt = 0;

    log_printf("\r\n%s", (char*)mshell_prompt);

    do
    {
        /* wait for data */
        int result = 0;

        result = mshell_gets(cur_menu);
        if(result)
        {
            argc = mshell_parse_args(cur_menu->mshell_buf, argv);
            if(argc)
            {
                mshell_upper_str(argv[0]);

                if (_strcmp((char*)argv[0], "HELP")==0)
                {
                    log_printf("\r\n");
                    mshell_help(NULL, cmds);
                }
                else if (_strcmp((char*)argv[0], "QUIT")==0)
                {
                    log_printf("\r\n\r\nquit from CLI..\r\n\r\n");
                    endless_loop=0;
                }
                else
                {
                    log_printf("\r\n");
                    ret=afl_run_single_cmd(1, argc, argv, cur_menu->cmds);
                    log_printf("\r\n");
                    if (ret==-1)
                    {
                        mshell_help(NULL, cur_menu->cmds);
                    }
                }
            }
            else
            {
                log_printf("\r\n\r\n");
            }

            /* clear the mgmt shell variables */
            memset(cur_menu->mshell_buf, 0 , sizeof(cur_menu->mshell_buf));
            cur_menu->mshell_buf_cnt = 0;
            cur_menu->mshell_buf_ptr = &(cur_menu->mshell_buf[0]);

            /* display prompt */
            if (endless_loop) log_printf(mshell_prompt);
        } // end of if

    }
    while(endless_loop);

    return 0;
}

/* End Of File */
