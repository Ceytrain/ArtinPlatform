/****************************************************************************
 * components/frameworks/am_shell/am_shell.c
 *
 * ArtinMicro Shell Framework - Core Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <syslog.h>
#include <string.h>
#include <stdlib.h>

#include "am_shell.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

static am_shell_cmd_entry_t g_commands[32];
static int g_cmd_count = 0;

/* Built-in command forward declarations */

static int cmd_help(int argc, char *argv[]);
static int cmd_version(int argc, char *argv[]);

static const am_shell_cmd_entry_t g_builtin_cmds[] =
{
  {"help",    "Show available commands",   cmd_help},
  {"version", "Show framework version",    cmd_version},
};

#define NBUILTIN (sizeof(g_builtin_cmds) / sizeof(g_builtin_cmds[0]))

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static int cmd_help(int argc, char *argv[])
{
  int i;

  printf("Available commands:\n");

  for (i = 0; i < NBUILTIN; i++)
    {
      printf("  %-16s %s\n", g_builtin_cmds[i].name, g_builtin_cmds[i].help);
    }

  for (i = 0; i < g_cmd_count; i++)
    {
      printf("  %-16s %s\n", g_commands[i].name, g_commands[i].help);
    }

  return OK;
}

static int cmd_version(int argc, char *argv[])
{
  printf("ArtinMicro Shell v0.1.0\n");
  return OK;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: am_shell_init
 ****************************************************************************/

int am_shell_init(void)
{
  g_cmd_count = 0;

  syslog(LOG_INFO, "ArtinMicro Shell initialized\n");

  return OK;
}

/****************************************************************************
 * Name: am_shell_register_cmd
 ****************************************************************************/

int am_shell_register_cmd(const am_shell_cmd_entry_t *cmd)
{
  if (g_cmd_count >= 32)
    {
      return AM_ERR_NOMEM;
    }

  g_commands[g_cmd_count] = *cmd;
  g_cmd_count++;

  return OK;
}

/****************************************************************************
 * Name: am_shell_exec
 ****************************************************************************/

int am_shell_exec(const char *cmdline)
{
  char buf[AM_SHELL_MAX_LINE];
  char *argv[AM_SHELL_MAX_ARGS];
  int argc = 0;
  char *token;
  char *saveptr;
  int i;

  /* Parse command line */

  strncpy(buf, cmdline, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';

  token = strtok_r(buf, " \t", &saveptr);
  while (token != NULL && argc < AM_SHELL_MAX_ARGS)
    {
      argv[argc++] = token;
      token = strtok_r(NULL, " \t", &saveptr);
    }

  if (argc == 0)
    {
      return OK;
    }

  /* Search built-in commands */

  for (i = 0; i < NBUILTIN; i++)
    {
      if (strcmp(argv[0], g_builtin_cmds[i].name) == 0)
        {
          return g_builtin_cmds[i].handler(argc, argv);
        }
    }

  /* Search registered commands */

  for (i = 0; i < g_cmd_count; i++)
    {
      if (strcmp(argv[0], g_commands[i].name) == 0)
        {
          return g_commands[i].handler(argc, argv);
        }
    }

  printf("Unknown command: %s\n", argv[0]);
  return AM_ERR;
}
