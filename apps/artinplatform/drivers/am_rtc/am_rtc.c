/****************************************************************************
 * components/drivers/am_rtc/am_rtc.c
 *
 * ArtinMicro AM RTC API Implementation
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
#include <time.h>
#include <nuttx/timers/rtc.h>

#include "am_rtc.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_rtc_open(am_rtc_t *rtc, int dev)
{
  char devpath[16];

  if (rtc == NULL)
    {
      return -1;
    }

  snprintf(devpath, sizeof(devpath), "/dev/rtc%d", dev);
  rtc->fd = open(devpath, O_RDWR);
  if (rtc->fd < 0)
    {
      return -1;
    }

  return 0;
}

int am_rtc_close(am_rtc_t *rtc)
{
  if (rtc == NULL || rtc->fd < 0)
    {
      return -1;
    }

  close(rtc->fd);
  rtc->fd = -1;

  return 0;
}

int am_rtc_get_time(am_rtc_t *rtc, struct tm *time)
{
  if (rtc == NULL || rtc->fd < 0 || time == NULL)
    {
      return -1;
    }

  return ioctl(rtc->fd, RTC_RD_TIME, (unsigned long)(uintptr_t)time);
}

int am_rtc_set_time(am_rtc_t *rtc, const struct tm *time)
{
  if (rtc == NULL || rtc->fd < 0 || time == NULL)
    {
      return -1;
    }

  return ioctl(rtc->fd, RTC_SET_TIME, (unsigned long)(uintptr_t)time);
}

int am_rtc_set_alarm(am_rtc_t *rtc, const struct tm *alarm_time, void (*callback)(void *), void *arg)
{
  struct rtc_setalarm_s alarm;

  if (rtc == NULL || rtc->fd < 0 || alarm_time == NULL)
    {
      return -1;
    }

  alarm.id = 0;
  alarm.pid = getpid();
  alarm.time = *alarm_time;
  alarm.event.sigev_notify = SIGEV_SIGNAL;
  alarm.event.sigev_signo = SIGALRM;

  return ioctl(rtc->fd, RTC_SET_ALARM, (unsigned long)(uintptr_t)&alarm);
}
