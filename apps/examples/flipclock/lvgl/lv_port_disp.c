/****************************************************************************
 * apps/examples/flipclock/lvgl/lv_port_disp.c
 *
 * LVGL Display Port for FlipClock (240x280, RGB565)
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "lv_port_disp.h"
#include "../lcd/lcd_driver.h"

#include <lvgl.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define DISP_BUF_LINES  10
#define DISP_BUF_SIZE   (LCD_WIDTH * DISP_BUF_LINES)

/****************************************************************************
 * Private Data
 ****************************************************************************/

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[DISP_BUF_SIZE];
static lv_color_t buf2[DISP_BUF_SIZE];
static lv_disp_drv_t disp_drv;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static void disp_flush(lv_disp_drv_t *drv, const lv_area_t *area,
                       lv_color_t *color_p)
{
    lcd_flush(area->x1, area->y1, area->x2, area->y2,
              (const uint16_t *)color_p);
    lv_disp_flush_ready(drv);
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void lv_port_disp_init(void)
{
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, DISP_BUF_SIZE);

    lv_disp_drv_init(&disp_drv);

    disp_drv.draw_buf   = &draw_buf;
    disp_drv.flush_cb   = disp_flush;
    disp_drv.hor_res    = LCD_WIDTH;
    disp_drv.ver_res    = LCD_HEIGHT;

    /* RGB565 matches LV_COLOR_FORMAT_NATIVE_16 */

    lv_disp_drv_register(&disp_drv);
}
