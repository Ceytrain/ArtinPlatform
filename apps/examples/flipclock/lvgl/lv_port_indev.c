/****************************************************************************
 * apps/examples/flipclock/lvgl/lv_port_indev.c
 *
 * LVGL Input Device Port for FlipClock (3-button keypad)
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "lv_port_indev.h"
#include "am_gpio.h"

#include <lvgl.h>
#include <segger_rtt.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define BTN_ENTER_PIN   AM_GPIO_PIN(0, 0)   /* PA0 */
#define BTN_UP_PIN      AM_GPIO_PIN(0, 1)   /* PA1 */
#define BTN_DOWN_PIN    AM_GPIO_PIN(0, 2)   /* PA2 */

/****************************************************************************
 * Private Data
 ****************************************************************************/

static lv_indev_drv_t indev_drv;
static uint32_t last_key = 0;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static void keypad_init(void)
{
    am_gpio_config(BTN_ENTER_PIN, AM_GPIO_INPUT, AM_GPIO_PULL_UP);
    am_gpio_config(BTN_UP_PIN,    AM_GPIO_INPUT, AM_GPIO_PULL_UP);
    am_gpio_config(BTN_DOWN_PIN,  AM_GPIO_INPUT, AM_GPIO_PULL_UP);

    Segger_RTT_printf(0, "[INDEV] Keypad initialized: PA0=ENTER PA1=UP "
                         "PA2=DOWN\n");
}

static bool keypad_read(lv_indev_drv_t *drv, lv_indev_data_t *data)
{
    (void)drv;

    /* Active-low buttons: pressed = 0 */

    if (am_gpio_read(BTN_ENTER_PIN) == 0) {
        data->key = LV_KEY_ENTER;
        data->state = LV_INDEV_STATE_PRESSED;
        last_key = LV_KEY_ENTER;
    } else if (am_gpio_read(BTN_UP_PIN) == 0) {
        data->key = LV_KEY_UP;
        data->state = LV_INDEV_STATE_PRESSED;
        last_key = LV_KEY_UP;
    } else if (am_gpio_read(BTN_DOWN_PIN) == 0) {
        data->key = LV_KEY_DOWN;
        data->state = LV_INDEV_STATE_PRESSED;
        last_key = LV_KEY_DOWN;
    } else {
        data->key = last_key;
        data->state = LV_INDEV_STATE_RELEASED;
    }

    return false;  /* No buffering */
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void lv_port_indev_init(void)
{
    keypad_init();

    lv_indev_drv_init(&indev_drv);

    indev_drv.type    = LV_INDEV_TYPE_KEYPAD;
    indev_drv.read_cb = keypad_read;

    lv_indev_drv_register(&indev_drv);
}
