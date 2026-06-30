/****************************************************************************
 * components/drivers/include/am_gpio.h
 *
 * ArtinMicro AM GPIO API
 *
 * Lightweight wrapper around NuttX GPIO interface.
 * Designed for MCU developers who prefer direct function calls.
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_GPIO_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_GPIO_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Pin encoding: (port << 4) | pin
 * PA0 = 0x00, PA5 = 0x05, PB0 = 0x10, etc.
 */

#define AM_GPIO_PIN(port, pin)  (((port) << 4) | (pin))
#define AM_GPIO_PORT(pin)       (((pin) >> 4) & 0x0f)
#define AM_GPIO_NUM(pin)        ((pin) & 0x0f)

/* GPIO mode definitions */

#define AM_GPIO_INPUT           0x00
#define AM_GPIO_OUTPUT_PP       0x01
#define AM_GPIO_OUTPUT_OD       0x02
#define AM_GPIO_AF_PP           0x03
#define AM_GPIO_AF_OD           0x04
#define AM_GPIO_ANALOG          0x05

/* GPIO pull definitions */

#define AM_GPIO_PULL_NONE       0x00
#define AM_GPIO_PULL_UP         0x01
#define AM_GPIO_PULL_DOWN       0x02

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: am_gpio_config
 *
 * Description:
 *   Configure a GPIO pin mode and pull.
 *
 ****************************************************************************/

int am_gpio_config(int pin, int mode, int pull);

/****************************************************************************
 * Name: am_gpio_write
 *
 * Description:
 *   Set a GPIO pin high (1) or low (0).
 *
 ****************************************************************************/

int am_gpio_write(int pin, int value);

/****************************************************************************
 * Name: am_gpio_read
 *
 * Description:
 *   Read a GPIO pin value (0 or 1).
 *
 ****************************************************************************/

int am_gpio_read(int pin);

/****************************************************************************
 * Name: am_gpio_toggle
 *
 * Description:
 *   Toggle a GPIO pin.
 *
 ****************************************************************************/

int am_gpio_toggle(int pin);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_GPIO_H */
