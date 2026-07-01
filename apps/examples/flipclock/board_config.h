/****************************************************************************
 * apps/examples/flipclock/board_config.h
 *
 * Board: MH22D3CSU6-FlipClock
 * No serial port — all logging/CLI via SEGGER-RTT.
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_BOARD_CONFIG_H
#define __APPS_EXAMPLES_FLIPCLOCK_BOARD_CONFIG_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <am_gpio.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Board name */

#define BOARD_NAME              "MH22D3CSU6-FlipClock"

/* ---- LCD: NV3007 via SPI ---- */

#define BOARD_LCD_SPI_BUS       1
#define BOARD_LCD_SPI_SPEED     20000000  /* 20 MHz */
#define BOARD_LCD_SPI_MODE      AM_SPI_MODE0
#define BOARD_LCD_CS            AM_GPIO_PIN(0, 4)   /* PA4 */
#define BOARD_LCD_DC            AM_GPIO_PIN(0, 5)   /* PA5 */
#define BOARD_LCD_RST           AM_GPIO_PIN(0, 6)   /* PA6 */
#define BOARD_LCD_BL            AM_GPIO_PIN(0, 7)   /* PA7 */

/* ---- I2C: Software I2C for CHT20 sensor ---- */

#define BOARD_I2C_BUS           0           /* Software I2C bus 0 */
#define BOARD_I2C_SCL           AM_GPIO_PIN(1, 6)   /* PB6 */
#define BOARD_I2C_SDA           AM_GPIO_PIN(1, 7)   /* PB7 */

/* ---- ADC: ALS-PT19 ambient light sensor ---- */

#define BOARD_ALS_ADC_CHANNEL   0           /* ADC Channel 0 */

/* ---- Buttons ---- */

#define BOARD_BTN_SETTINGS      AM_GPIO_PIN(0, 0)   /* PA0 - KEY1 */
#define BOARD_BTN_UP            AM_GPIO_PIN(0, 1)   /* PA1 - KEY2 */
#define BOARD_BTN_DOWN          AM_GPIO_PIN(0, 2)   /* PA2 - KEY3 */

/* ---- Buzzer ---- */

#define BOARD_BUZZER            AM_GPIO_PIN(0, 3)   /* PA3 */

/* ---- RTT Logging (no serial port) ---- */

#include <segger/segger_rtt.h>

#define RTT_LOGI(fmt, ...)     Segger_RTT_printf(0, fmt, ##__VA_ARGS__)
#define RTT_LOGE(fmt, ...)     Segger_RTT_printf(0, "[ERROR] " fmt, ##__VA_ARGS__)

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: board_init_pins
 *
 * Description:
 *   Configure all GPIO pins for the FlipClock board.
 *   Called once during board initialization, before any peripheral driver.
 *
 ****************************************************************************/

int board_init_pins(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_BOARD_CONFIG_H */
