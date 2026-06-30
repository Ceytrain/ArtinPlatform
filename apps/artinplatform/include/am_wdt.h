/****************************************************************************
 * components/drivers/include/am_wdt.h
 *
 * ArtinMicro AM Watchdog Timer API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_WDT_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_WDT_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Public Types ****************************************************************************/

typedef void (*am_wdt_callback_t)(void *arg);

typedef struct
{
  int      fd;         /* Watchdog device file descriptor */
  uint32_t timeout_s;  /* Watchdog timeout in seconds */
} am_wdt_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_wdt_open(am_wdt_t *wdt, int dev);
int am_wdt_close(am_wdt_t *wdt);
int am_wdt_start(am_wdt_t *wdt, uint32_t timeout_s, am_wdt_callback_t cb, void *arg);
int am_wdt_stop(am_wdt_t *wdt);
int am_wdt_keepalive(am_wdt_t *wdt);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_WDT_H */
