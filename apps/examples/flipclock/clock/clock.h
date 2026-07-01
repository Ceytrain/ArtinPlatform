#ifndef __APPS_EXAMPLES_FLIPCLOCK_CLOCK_CLOCK_H
#define __APPS_EXAMPLES_FLIPCLOCK_CLOCK_CLOCK_H

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
  uint16_t year;
  uint8_t  month;
  uint8_t  day;
  uint8_t  hour;
  uint8_t  minute;
  uint8_t  second;
  uint64_t stamp;
} clock_time_t;

typedef struct
{
  clock_time_t time;
  bool         is_running;
  struct
  {
    uint8_t mask;
    bool    is_refresh;
  } refresh;
} clock_state_t;

extern clock_state_t g_clock;

void clock_init(void);
void clock_process(void);
void clock_set_time(uint64_t stamp);

#endif /* __APPS_EXAMPLES_FLIPCLOCK_CLOCK_CLOCK_H */
