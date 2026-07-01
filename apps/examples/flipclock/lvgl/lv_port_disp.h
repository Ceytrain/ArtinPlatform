/****************************************************************************
 * apps/examples/flipclock/lvgl/lv_port_disp.h
 *
 * LVGL Display Port for FlipClock (240x280, RGB565)
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_LVGL_LV_PORT_DISP_H
#define __APPS_EXAMPLES_FLIPCLOCK_LVGL_LV_PORT_DISP_H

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
 * Name: lv_port_disp_init
 *
 * Description:
 *   Initialize and register the LVGL display driver.
 *   Must be called after lcd_init().
 *
 ****************************************************************************/

void lv_port_disp_init(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_LVGL_LV_PORT_DISP_H */
