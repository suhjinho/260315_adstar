#ifndef __AFL_MCLI_H__
#define __AFL_MCLI_H__

#include "adStar.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>
#include <stdarg.h>

#define MAX_CMD_LINE                    128     // modify this according to target memory usage
#define MAX_HISTORY_CMD_CNT             10      // modify this according to target memory usage
#define MAX_CLI_ARGC                    10      // max CLI argument count including command

#define FEATURE_USE_MSHELL_HISTORY      1

#if FEATURE_USE_MSHELL_HISTORY
#define MSHELL_HISTORY_BUF_CNT      5
#endif /* FEATURE_USE_MSHELL_HISTORY */

typedef struct _mshell_cmd
{
  char *cmd_str;
  char *cmd_desc;
  int (*func)(int cmd_depth, int argc, char **argv);
  struct _mshell_cmd* sub_cmds; // if (cmd_depth>1) 
} mshell_cmd;

#if 1 // for future develop
typedef struct
{
  char*         prompt_str;
  char          mshell_buf[MAX_CMD_LINE];
  char*         mshell_buf_ptr;
  int           mshell_buf_cnt;
#if FEATURE_USE_MSHELL_HISTORY
  char          mshell_history_buf[MSHELL_HISTORY_BUF_CNT][MAX_CMD_LINE];
  uint32_t      mshell_history_buf_sz[MSHELL_HISTORY_BUF_CNT];
  uint8_t       mshell_history_num[MSHELL_HISTORY_BUF_CNT];
  uint8_t       mshell_cmd_history_num;
#endif// FEATURE_USE_MSHELL_HISTORY
  mshell_cmd*   cmds;
} sAFLCLI;
#endif // 0 : 1 for future develop

int dbg_printf(const char* fmt, ...);
int afl_enter_cli(sAFLCLI* cmds);
int afl_run_single_cmd(int cmd_depth, int argc, char** argv, mshell_cmd* sub_cmds);
int mshell_parse_args(char *cmdline, char **argv);
int mshell_help(char* parent_cmd, mshell_cmd *cmds);
//int afl_run_single_cmd(int cmd_depth, int argc, char** argv, mshell_cmd* single_cmd);
#endif // __AFL_MCLI_H__
