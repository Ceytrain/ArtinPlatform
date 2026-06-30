/****************************************************************************
 * board/mh22d3mru-evb/src/mh22xx_bringup.c
 *
 * MH22D3MRU EVB Board Bring-Up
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
 * External Function Prototypes
 ****************************************************************************/

extern int mh22xx_drivers_init(void);

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_app_initialize
 ****************************************************************************/

int board_app_initialize(uint32_t arg)
{
  int ret;

#ifdef CONFIG_UART_SERIAL_CONSOLE
  syslog(LOG_INFO, "MH22D3MRU EVB: Initializing console on USART1\n");
#endif

  /* Register chip-specific driver implementations */

  ret = mh22xx_drivers_init();
  if (ret < 0)
    {
      syslog(LOG_ERR, "Failed to initialize MH22xx drivers\n");
      return ret;
    }

#ifdef CONFIG_FS_PROCFS
  /* Mount procfs */

  mount(NULL, "/proc", "procfs", 0, NULL);
#endif

  return OK;
}
