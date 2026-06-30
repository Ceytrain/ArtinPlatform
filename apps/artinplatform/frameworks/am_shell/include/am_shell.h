/****************************************************************************
 * components/frameworks/am_shell/include/am_shell.h
 *
 * ArtinMicro Shell Framework
 *
 ****************************************************************************/

#ifndef __COMPONENTS_FRAMEWORKS_AM_SHELL_INCLUDE_AM_SHELL_H
#define __COMPONENTS_FRAMEWORKS_AM_SHELL_INCLUDE_AM_SHELL_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdio.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_SHELL_MAX_ARGS    16
#define AM_SHELL_MAX_LINE    128

/****************************************************************************
 * Public Types
 ****************************************************************************/

/* Shell command handler */

typedef int (*am_shell_cmd_t)(int argc, char *argv[]);

/* Shell command registration structure */

typedef struct
{
  const char *name;
  const char *help;
  am_shell_cmd_t handler;
} am_shell_cmd_entry_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: am_shell_init
 *
 * Description:
 *   Initialize the shell framework and register built-in commands.
 *
 ****************************************************************************/

int am_shell_init(void);

/****************************************************************************
 * Name: am_shell_register_cmd
 *
 * Description:
 *   Register a custom shell command.
 *
 ****************************************************************************/

int am_shell_register_cmd(const am_shell_cmd_entry_t *cmd);

/****************************************************************************
 * Name: am_shell_exec
 *
 * Description:
 *   Execute a command string.
 *
 ****************************************************************************/

int am_shell_exec(const char *cmdline);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_FRAMEWORKS_AM_SHELL_INCLUDE_AM_SHELL_H */
