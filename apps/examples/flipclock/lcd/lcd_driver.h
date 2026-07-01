/****************************************************************************
 * apps/examples/flipclock/lcd/lcd_driver.h
 *
 * LCD Driver Interface for FlipClock
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_LCD_LCD_DRIVER_H
#define __APPS_EXAMPLES_FLIPCLOCK_LCD_LCD_DRIVER_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define LCD_WIDTH       240
#define LCD_HEIGHT      280

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: lcd_init
 *
 * Description:
 *   Initialize the LCD hardware (SPI, GPIO, NV3007 controller).
 *
 ****************************************************************************/

void lcd_init(void);

/****************************************************************************
 * Name: lcd_flush
 *
 * Description:
 *   Flush a rectangular region of the framebuffer to the LCD.
 *   (x1,y1) is the top-left corner, (x2,y2) is the bottom-right corner
 *   (inclusive). color points to an array of RGB565 pixels in row-major
 *   order covering the region.
 *
 ****************************************************************************/

void lcd_flush(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2,
               const uint16_t *color);

/****************************************************************************
 * Name: lcd_set_backlight
 *
 * Description:
 *   Set backlight brightness. percent: 0 (off) to 100 (full).
 *
 ****************************************************************************/

void lcd_set_backlight(uint8_t percent);

/****************************************************************************
 * Name: lcd_set_window
 *
 * Description:
 *   Set the LCD drawing window. Subsequent pixel writes go to this region.
 *
 ****************************************************************************/

void lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_LCD_LCD_DRIVER_H */
