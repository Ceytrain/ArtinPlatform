/****************************************************************************
 * board/mh22d3mru-evb/src/mh22xx_bringup.c
 *
 * MH22D3MRU EVB Board Bring-Up
 *
 * This file registers device drivers and mounts filesystems after
 * the OS has started.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/serial/serial.h>
#include <syslog.h>

#include "chip.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_app_initialize
 *
 * Description:
 *   This function is called from the NSH startup to initialize the
 *   board. It registers the serial console and any other devices.
 *
 ****************************************************************************/

int board_app_initialize(uint32_t arg)
{
#ifdef CONFIG_UART_SERIAL_CONSOLE
  /* Register the console UART */

  syslog(LOG_INFO, "MH22D3MRU EVB: Initializing console on USART1\n");
#endif

#ifdef CONFIG_FS_PROCFS
  /* Mount procfs */

  mount(NULL, "/proc", "procfs", 0, NULL);
#endif

  return OK;
}
