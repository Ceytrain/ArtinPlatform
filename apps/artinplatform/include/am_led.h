/****************************************************************************
 * components/drivers/include/am_led.h
 *
 * ArtinMicro AM LED API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_LED_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_LED_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stdbool.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_LED_OFF              0
#define AM_LED_ON               1

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_led_set(uint8_t led, bool on);
int am_led_toggle(uint8_t led);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_LED_H */
