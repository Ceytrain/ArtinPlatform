/****************************************************************************
 * components/drivers/am_wdt/am_wdt.c
 *
 * ArtinMicro AM Watchdog Timer API Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdio.h>
#include <nuttx/timers/watchdog.h>

#include "am_wdt.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_wdt_open(am_wdt_t *wdt, int dev)
{
  char devpath[16];

  if (wdt == NULL)
    {
      return -1;
    }

  snprintf(devpath, sizeof(devpath), "/dev/watchdog%d", dev);
  wdt->fd = open(devpath, O_RDWR);
  if (wdt->fd < 0)
    {
      return -1;
    }

  return 0;
}

int am_wdt_close(am_wdt_t *wdt)
{
  if (wdt == NULL || wdt->fd < 0)
    {
      return -1;
    }

  close(wdt->fd);
  wdt->fd = -1;

  return 0;
}

int am_wdt_start(am_wdt_t *wdt, uint32_t timeout_s, am_wdt_callback_t cb, void *arg)
{
  if (wdt == NULL || wdt->fd < 0)
    {
      return -1;
    }

  wdt->timeout_s = timeout_s;
  ioctl(wdt->fd, WDIOC_SETTIMEOUT, timeout_s);
  ioctl(wdt->fd, WDIOC_START, 0);

  return 0;
}

int am_wdt_stop(am_wdt_t *wdt)
{
  if (wdt == NULL || wdt->fd < 0)
    {
      return -1;
    }

  return ioctl(wdt->fd, WDIOC_STOP, 0);
}

int am_wdt_keepalive(am_wdt_t *wdt)
{
  if (wdt == NULL || wdt->fd < 0)
    {
      return -1;
    }

  return ioctl(wdt->fd, WDIOC_KEEPALIVE, 0);
}
