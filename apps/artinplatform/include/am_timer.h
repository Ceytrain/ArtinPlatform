/****************************************************************************
 * components/drivers/include/am_timer.h
 *
 * ArtinMicro AM Timer API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_TIMER_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_TIMER_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_TIMER_ONESHOT        0
#define AM_TIMER_PERIODIC       1

/****************************************************************************
 * Public Types ****************************************************************************/

typedef void (*am_timer_callback_t)(void *arg);

typedef struct
{
  int      fd;         /* Timer device file descriptor */
  uint32_t period_us;  /* Period in microseconds */
  uint8_t  mode;       /* AM_TIMER_ONESHOT or AM_TIMER_PERIODIC */
  am_timer_callback_t callback;
  void    *arg;
} am_timer_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_timer_open(am_timer_t *timer, int dev);
int am_timer_close(am_timer_t *timer);
int am_timer_start(am_timer_t *timer, uint32_t period_us, uint8_t mode, am_timer_callback_t cb, void *arg);
int am_timer_stop(am_timer_t *timer);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_TIMER_H */
