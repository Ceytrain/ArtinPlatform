#include "button.h"
#include "am_mcu_apollo.h"
#include "segger_rtt.h"

#define BTN_DEBOUNCE_MS       50
#define BTN_LONG_PRESS_MS     500
#define BTN_PROCESS_INTERVAL  10

#define BTN_GPIO_KEY1         0   /* PA0 */
#define BTN_GPIO_KEY2         1   /* PA1 */
#define BTN_GPIO_KEY3         2   /* PA2 */

#define BTN_ACTIVE_LOW        1

typedef enum {
    BTN_STATE_IDLE = 0,
    BTN_STATE_PRESSED,
    BTN_STATE_LONG_PRESS,
} btn_state_e;

typedef struct {
    uint8_t       gpio;
    btn_state_e   state;
    uint8_t       debounce_cnt;
    uint16_t      press_time;
    uint8_t       reported;
} btn_info_t;

static btn_info_t g_buttons[BTN_COUNT] = {
    { BTN_GPIO_KEY1, BTN_STATE_IDLE, 0, 0, 0 },
    { BTN_GPIO_KEY2, BTN_STATE_IDLE, 0, 0, 0 },
    { BTN_GPIO_KEY3, BTN_STATE_IDLE, 0, 0, 0 },
};

static button_cb_t g_btn_callback = NULL;

static uint8_t btn_read_pin(uint8_t gpio)
{
    uint32_t val = am_hal_gpio_input_read(gpio);
#if BTN_ACTIVE_LOW
    return (val == 0) ? 1 : 0;
#else
    return (val != 0) ? 1 : 0;
#endif
}

void button_init(void)
{
    for (int i = 0; i < BTN_COUNT; i++) {
        am_hal_gpio_pin_config(g_buttons[i].gpio, AM_HAL_GPIO_INPUT | AM_HAL_GPIO_PULLUP);
        g_buttons[i].state = BTN_STATE_IDLE;
        g_buttons[i].debounce_cnt = 0;
        g_buttons[i].press_time = 0;
        g_buttons[i].reported = 0;
    }
    Segger_RTT_printf(0, "[BTN] Initialized %d buttons\n", BTN_COUNT);
}

void button_register_callback(button_cb_t cb)
{
    g_btn_callback = cb;
}

void button_process(void)
{
    for (int i = 0; i < BTN_COUNT; i++) {
        btn_info_t *btn = &g_buttons[i];
        uint8_t pressed = btn_read_pin(btn->gpio);

        switch (btn->state) {
        case BTN_STATE_IDLE:
            if (pressed) {
                btn->debounce_cnt++;
                if (btn->debounce_cnt >= (BTN_DEBOUNCE_MS / BTN_PROCESS_INTERVAL)) {
                    btn->state = BTN_STATE_PRESSED;
                    btn->press_time = 0;
                    btn->reported = 0;
                    Segger_RTT_printf(0, "[BTN] KEY%d pressed\n", i + 1);
                }
            } else {
                btn->debounce_cnt = 0;
            }
            break;

        case BTN_STATE_PRESSED:
            if (pressed) {
                btn->press_time += BTN_PROCESS_INTERVAL;
                if (btn->press_time >= BTN_LONG_PRESS_MS && !btn->reported) {
                    btn->state = BTN_STATE_LONG_PRESS;
                    btn->reported = 1;
                    if (g_btn_callback) {
                        g_btn_callback(i, BTN_EVENT_LONG_PRESS);
                    }
                    Segger_RTT_printf(0, "[BTN] KEY%d long press\n", i + 1);
                }
            } else {
                if (!btn->reported) {
                    if (g_btn_callback) {
                        g_btn_callback(i, BTN_EVENT_CLICK);
                    }
                    Segger_RTT_printf(0, "[BTN] KEY%d click\n", i + 1);
                }
                btn->state = BTN_STATE_IDLE;
                btn->debounce_cnt = 0;
                btn->press_time = 0;
                btn->reported = 0;
            }
            break;

        case BTN_STATE_LONG_PRESS:
            if (!pressed) {
                btn->state = BTN_STATE_IDLE;
                btn->debounce_cnt = 0;
                btn->press_time = 0;
                btn->reported = 0;
            }
            break;
        }
    }
}
