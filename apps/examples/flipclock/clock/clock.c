#include "clock.h"
#include <nuttx/config.h>
#include <am_rtc.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include "segger_rtt.h"

#define CLOCK_TZ_OFFSET_S   28800  /* UTC+8 (CST) */
#define CLOCK_RTC_DEV       0

#define REFRESH_MASK_S_O    0x80
#define REFRESH_MASK_S_T    0x40
#define REFRESH_MASK_M_O    0x20
#define REFRESH_MASK_M_T    0x10
#define REFRESH_MASK_H_O    0x08
#define REFRESH_MASK_H_T    0x04

clock_state_t g_clock;

static am_rtc_t g_rtc;

static int is_leap_year(uint16_t year)
{
  return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

static void stamp_to_time(clock_time_t *t)
{
  uint64_t sec = t->stamp + CLOCK_TZ_OFFSET_S;
  uint32_t rem;
  uint16_t year = 1970;
  uint8_t month = 1;
  uint8_t day;
  uint16_t ydays;

  rem = (uint32_t)(sec % 86400);
  t->hour   = rem / 3600;
  rem      %= 3600;
  t->minute = rem / 60;
  t->second = rem % 60;

  uint32_t days = (uint32_t)(sec / 86400);

  while (1)
    {
      ydays = is_leap_year(year) ? 366 : 365;
      if (days < ydays)
        {
          break;
        }

      days -= ydays;
      year++;
    }

  t->year = year;

  static const uint16_t cum[2][13] =
  {
    { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 },
    { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366 }
  };

  int leap = is_leap_year(year);
  for (month = 1; month <= 12; month++)
    {
      if (days < cum[leap][month])
        {
          break;
        }
    }

  day = days - cum[leap][month - 1] + 1;

  t->month = month;
  t->day   = day;
}

static uint64_t time_to_stamp(uint16_t year, uint8_t month, uint8_t day,
                              uint8_t hour, uint8_t minute, uint8_t second)
{
  uint64_t days = 0;
  uint16_t y;

  for (y = 1970; y < year; y++)
    {
      days += is_leap_year(y) ? 366 : 365;
    }

  static const uint16_t cum[2][13] =
  {
    { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 },
    { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366 }
  };

  days += cum[is_leap_year(year)][month - 1];
  days += day - 1;

  return days * 86400 + hour * 3600 + minute * 60 + second - CLOCK_TZ_OFFSET_S;
}

void clock_init(void)
{
  int ret;

  ret = am_rtc_open(&g_rtc, CLOCK_RTC_DEV);
  if (ret < 0)
    {
      Segger_RTT_printf(0, "[CLK] RTC open failed: %d\n", ret);
    }

  g_clock.is_running       = false;
  g_clock.refresh.mask     = 0;
  g_clock.refresh.is_refresh = false;

  memset(&g_clock.time, 0, sizeof(g_clock.time));

  struct tm t;
  ret = am_rtc_get_time(&g_rtc, &t);
  if (ret == 0)
    {
      g_clock.time.year   = t.tm_year + 1900;
      g_clock.time.month  = t.tm_mon + 1;
      g_clock.time.day    = t.tm_mday;
      g_clock.time.hour   = t.tm_hour;
      g_clock.time.minute = t.tm_min;
      g_clock.time.second = t.tm_sec;
      g_clock.time.stamp  = time_to_stamp(g_clock.time.year,
                                          g_clock.time.month,
                                          g_clock.time.day,
                                          g_clock.time.hour,
                                          g_clock.time.minute,
                                          g_clock.time.second);
    }

  g_clock.is_running = true;

  Segger_RTT_printf(0,
                    "[CLK] init OK: %04u-%02u-%02u %02u:%02u:%02u stamp=%llu\n",
                    g_clock.time.year, g_clock.time.month, g_clock.time.day,
                    g_clock.time.hour, g_clock.time.minute, g_clock.time.second,
                    (unsigned long long)g_clock.time.stamp);
}

void clock_process(void)
{
  clock_state_t *clk = &g_clock;
  clock_time_t old;
  int ret;

  if (!clk->is_running)
    {
      return;
    }

  old = clk->time;

  struct tm t;
  ret = am_rtc_get_time(&g_rtc, &t);
  if (ret != 0)
    {
      return;
    }

  clk->time.year   = t.tm_year + 1900;
  clk->time.month  = t.tm_mon + 1;
  clk->time.day    = t.tm_mday;
  clk->time.hour   = t.tm_hour;
  clk->time.minute = t.tm_min;
  clk->time.second = t.tm_sec;
  clk->time.stamp  = time_to_stamp(clk->time.year, clk->time.month,
                                   clk->time.day, clk->time.hour,
                                   clk->time.minute, clk->time.second);

  if (clk->time.second != old.second)
    {
      clk->refresh.mask |= REFRESH_MASK_S_O;
      if (clk->time.second / 10 != old.second / 10)
        {
          clk->refresh.mask |= REFRESH_MASK_S_T;
        }

      clk->refresh.is_refresh = true;
    }

  if (clk->time.minute != old.minute)
    {
      clk->refresh.mask |= REFRESH_MASK_M_O;
      if (clk->time.minute / 10 != old.minute / 10)
        {
          clk->refresh.mask |= REFRESH_MASK_M_T;
        }

      clk->refresh.is_refresh = true;
    }

  if (clk->time.hour != old.hour)
    {
      clk->refresh.mask |= REFRESH_MASK_H_O;
      if (clk->time.hour / 10 != old.hour / 10)
        {
          clk->refresh.mask |= REFRESH_MASK_H_T;
        }

      clk->refresh.is_refresh = true;
    }
}

void clock_set_time(uint64_t stamp)
{
  clock_time_t *t = &g_clock.time;
  struct tm rtc_tm;
  int ret;

  t->stamp = stamp;
  stamp_to_time(t);

  memset(&rtc_tm, 0, sizeof(rtc_tm));
  rtc_tm.tm_year = t->year - 1900;
  rtc_tm.tm_mon  = t->month - 1;
  rtc_tm.tm_mday = t->day;
  rtc_tm.tm_hour = t->hour;
  rtc_tm.tm_min  = t->minute;
  rtc_tm.tm_sec  = t->second;

  ret = am_rtc_set_time(&g_rtc, &rtc_tm);
  if (ret < 0)
    {
      Segger_RTT_printf(0, "[CLK] set_time failed: %d\n", ret);
      return;
    }

  g_clock.refresh.mask       = 0xff;
  g_clock.refresh.is_refresh = true;

  Segger_RTT_printf(0,
                    "[CLK] set_time: %04u-%02u-%02u %02u:%02u:%02u stamp=%llu\n",
                    t->year, t->month, t->day,
                    t->hour, t->minute, t->second,
                    (unsigned long long)t->stamp);
}
