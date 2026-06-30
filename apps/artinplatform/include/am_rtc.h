/****************************************************************************
 * components/drivers/include/am_rtc.h
 *
 * ArtinMicro AM RTC API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_RTC_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_RTC_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <time.h>

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int fd;  /* RTC device file descriptor */
} am_rtc_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_rtc_open(am_rtc_t *rtc, int dev);
int am_rtc_close(am_rtc_t *rtc);
int am_rtc_get_time(am_rtc_t *rtc, struct tm *time);
int am_rtc_set_time(am_rtc_t *rtc, const struct tm *time);
int am_rtc_set_alarm(am_rtc_t *rtc, const struct tm *alarm_time, void (*callback)(void *), void *arg);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_RTC_H */
