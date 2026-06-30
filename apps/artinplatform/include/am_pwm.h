/****************************************************************************
 * components/drivers/include/am_pwm.h
 *
 * ArtinMicro AM PWM API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_PWM_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_PWM_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int      fd;         /* PWM device file descriptor */
  uint32_t frequency;  /* PWM frequency in Hz */
  uint8_t  duty;       /* Duty cycle 0-100 (%) */
} am_pwm_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_pwm_open(am_pwm_t *pwm, int dev, int channel);
int am_pwm_close(am_pwm_t *pwm);
int am_pwm_set_frequency(am_pwm_t *pwm, uint32_t freq);
int am_pwm_set_duty(am_pwm_t *pwm, uint8_t duty);
int am_pwm_start(am_pwm_t *pwm);
int am_pwm_stop(am_pwm_t *pwm);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_PWM_H */
