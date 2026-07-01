/****************************************************************************
 * apps/examples/flipclock/lcd/lcd_driver.c
 *
 * LCD Driver for FlipClock (NV3007, 240x280, SPI)
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

#include "am_gpio.h"
#include "am_spi.h"
#include "lcd_driver.h"
#include "nv3007.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define LCD_BL_PIN      AM_GPIO_PIN(0, 7)   /* PA7 */

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void lcd_init(void)
{
  /* Initialize NV3007 controller (SPI + GPIO configured inside) */

  nv3007_init();

  /* Turn on backlight to full brightness */

  lcd_set_backlight(100);
}

void lcd_flush(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2,
               const uint16_t *color)
{
  uint16_t w = x2 - x1 + 1;
  uint16_t h = y2 - y1 + 1;
  uint32_t count = (uint32_t)w * (uint32_t)h;

  nv3007_set_window(x1, y1, x2, y2);
  nv3007_write_pixels(color, count);
}

void lcd_set_backlight(uint8_t percent)
{
  if (percent > 100)
    {
      percent = 100;
    }

  /* Simple on/off control via GPIO.
   * For PWM-based dimming, integrate with a timer PWM channel.
   */

  am_gpio_write(LCD_BL_PIN, percent > 0 ? 1 : 0);
}

void lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  nv3007_set_window(x0, y0, x1, y1);
}
