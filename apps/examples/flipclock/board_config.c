/****************************************************************************
 * apps/examples/flipclock/board_config.c
 *
 * Board: MH22D3CSU6-FlipClock
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include "board_config.h"
#include <am_gpio.h>

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_init_pins
 *
 * Description:
 *   Configure all GPIO pins for the FlipClock board.
 *
 *   Pin map:
 *     PA0  KEY1/Settings   (input, pull-up)
 *     PA1  KEY2/Up         (input, pull-up)
 *     PA2  KEY3/Down       (input, pull-up)
 *     PA3  Buzzer          (output push-pull, initially low)
 *     PA4  LCD SPI CS      (output push-pull, initially high)
 *     PA5  LCD SPI DC      (output push-pull, initially low)
 *     PA6  LCD SPI RST     (output push-pull, initially high)
 *     PA7  LCD BL          (output push-pull, initially low)
 *     PB6  I2C SCL         (output open-drain, pull-up)
 *     PB7  I2C SDA         (output open-drain, pull-up)
 *     ADC Ch0  ALS-PT19    (analog, no GPIO config needed)
 *
 ****************************************************************************/

int board_init_pins(void)
{
  /* --- Buttons: inputs with pull-up (active low) --- */

  am_gpio_config(BOARD_BTN_SETTINGS, AM_GPIO_INPUT, AM_GPIO_PULL_UP);
  am_gpio_config(BOARD_BTN_UP,       AM_GPIO_INPUT, AM_GPIO_PULL_UP);
  am_gpio_config(BOARD_BTN_DOWN,     AM_GPIO_INPUT, AM_GPIO_PULL_UP);

  /* --- Buzzer: output, initially silent --- */

  am_gpio_config(BOARD_BUZZER, AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_write(BOARD_BUZZER, 0);

  /* --- LCD NV3007 SPI pins --- */

  /* CS: output, high (deselected) */

  am_gpio_config(BOARD_LCD_CS, AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_write(BOARD_LCD_CS, 1);

  /* DC: output, low (command mode default) */

  am_gpio_config(BOARD_LCD_DC, AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_write(BOARD_LCD_DC, 0);

  /* RST: output, high (not reset) */

  am_gpio_config(BOARD_LCD_RST, AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_write(BOARD_LCD_RST, 1);

  /* BL: output, low (backlight off until UI enables it) */

  am_gpio_config(BOARD_LCD_BL, AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_write(BOARD_LCD_BL, 0);

  /* --- Software I2C: open-drain with pull-up --- */

  am_gpio_config(BOARD_I2C_SCL, AM_GPIO_OUTPUT_OD, AM_GPIO_PULL_UP);
  am_gpio_config(BOARD_I2C_SDA, AM_GPIO_OUTPUT_OD, AM_GPIO_PULL_UP);

  /* ADC Channel 0 (ALS-PT19): analog mode — no GPIO config needed;
   * the ADC driver handles the pin mux internally.
   */

  RTT_LOGI("[BOARD] %s pins initialized\n", BOARD_NAME);

  return 0;
}
