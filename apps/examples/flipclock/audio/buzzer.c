#include "buzzer.h"
#include "am_mcu_apollo.h"
#include "segger_rtt.h"

#define BUZZER_GPIO          3   /* PA3 */
#define BUZZER_CLICK_MS      50
#define BUZZER_DING_MS       200
#define BUZZER_PROCESS_INTERVAL  10

static uint16_t g_buzzer_remaining_ms = 0;
static uint8_t  g_buzzer_active = 0;

static void buzzer_on(void)
{
    am_hal_gpio_output_set(BUZZER_GPIO);
}

static void buzzer_off(void)
{
    am_hal_gpio_output_clear(BUZZER_GPIO);
}

void buzzer_init(void)
{
    am_hal_gpio_pin_config(BUZZER_GPIO, AM_HAL_GPIO_OUTPUT);
    buzzer_off();
    g_buzzer_remaining_ms = 0;
    g_buzzer_active = 0;
    Segger_RTT_printf(0, "[BUZ] Initialized on PA%d\n", BUZZER_GPIO);
}

void buzzer_click(void)
{
    g_buzzer_remaining_ms = BUZZER_CLICK_MS;
    g_buzzer_active = 1;
    buzzer_on();
    Segger_RTT_printf(0, "[BUZ] click\n");
}

void buzzer_ding(void)
{
    g_buzzer_remaining_ms = BUZZER_DING_MS;
    g_buzzer_active = 1;
    buzzer_on();
    Segger_RTT_printf(0, "[BUZ] ding\n");
}

void buzzer_process(void)
{
    if (!g_buzzer_active) {
        return;
    }

    if (g_buzzer_remaining_ms > BUZZER_PROCESS_INTERVAL) {
        g_buzzer_remaining_ms -= BUZZER_PROCESS_INTERVAL;
    } else {
        g_buzzer_remaining_ms = 0;
        g_buzzer_active = 0;
        buzzer_off();
    }
}
