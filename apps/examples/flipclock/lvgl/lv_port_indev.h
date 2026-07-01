/****************************************************************************
 * apps/examples/flipclock/lvgl/lv_port_indev.h
 *
 * LVGL Input Device Port for FlipClock (3-button keypad)
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_LVGL_LV_PORT_INDEV_H
#define __APPS_EXAMPLES_FLIPCLOCK_LVGL_LV_PORT_INDEV_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: lv_port_indev_init
 *
 * Description:
 *   Initialize and register the LVGL keypad input device.
 *   Buttons: PA0 = ENTER, PA1 = UP, PA2 = DOWN.
 *
 ****************************************************************************/

void lv_port_indev_init(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_LVGL_LV_PORT_INDEV_H */
