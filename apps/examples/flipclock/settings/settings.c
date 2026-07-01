/****************************************************************************
 * apps/examples/flipclock/settings/settings.c
 *
 * Settings Module for FlipClock
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "settings.h"
#include "button.h"
#include "clock.h"
#include "buzzer.h"
#include "lcd_driver.h"
#include "segger_rtt.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

static set_mode_t  g_set_mode  = SET_MODE_IDLE;
static set_focus_t g_set_focus = SET_FOCUS_HT;
static uint8_t     g_buz_mode  = SET_BUZ_MODE_OFF;

/* Light brightness levels for cycling */
static const uint8_t g_light_levels[] = { 0, 25, 50, 75, 100 };
#define LIGHT_LEVEL_COUNT  (sizeof(g_light_levels) / sizeof(g_light_levels[0]))
static uint8_t g_light_index = 2; /* Default 50% */

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static void settings_handle_key1_click(void)
{
    if (g_set_mode == SET_MODE_IDLE) {
        /* Cycle info area in idle mode - not implemented yet */
        Segger_RTT_printf(0, "[SET] KEY1 click: cycle info\n");
    } else if (g_set_mode == SET_MODE_TIME) {
        /* Move to next focus */
        g_set_focus = (set_focus_t)((g_set_focus + 1) % SET_FOCUS_COUNT);
        Segger_RTT_printf(0, "[SET] Focus -> %d\n", g_set_focus);
    }
}

static void settings_handle_key1_long(void)
{
    if (g_set_mode == SET_MODE_IDLE) {
        g_set_mode  = SET_MODE_TIME;
        g_set_focus = SET_FOCUS_HT;
        Segger_RTT_printf(0, "[SET] Enter TIME mode\n");
    } else if (g_set_mode == SET_MODE_TIME) {
        g_set_mode = SET_MODE_IDLE;
        Segger_RTT_printf(0, "[SET] Exit TIME mode\n");
    }
}

static void settings_handle_key2_click(void)
{
    if (g_set_mode == SET_MODE_TIME) {
        /* Increment current focus value */
        switch (g_set_focus) {
        case SET_FOCUS_HT:
            g_clock.time.hour = (g_clock.time.hour + 10) % 24;
            if (g_clock.time.hour >= 24) {
                g_clock.time.hour -= 10;
            }
            break;
        case SET_FOCUS_HO:
            g_clock.time.hour = (g_clock.time.hour / 10) * 10 +
                                ((g_clock.time.hour % 10) + 1) % 10;
            break;
        case SET_FOCUS_MT:
            g_clock.time.minute = (g_clock.time.minute + 10) % 60;
            break;
        case SET_FOCUS_MO:
            g_clock.time.minute = (g_clock.time.minute / 10) * 10 +
                                  ((g_clock.time.minute % 10) + 1) % 10;
            break;
        case SET_FOCUS_ST:
            g_clock.time.second = (g_clock.time.second + 10) % 60;
            break;
        case SET_FOCUS_SO:
            g_clock.time.second = (g_clock.time.second / 10) * 10 +
                                  ((g_clock.time.second % 10) + 1) % 10;
            break;
        case SET_FOCUS_YEAR:
            g_clock.time.year++;
            if (g_clock.time.year > 2099) {
                g_clock.time.year = 2000;
            }
            break;
        case SET_FOCUS_MONTH:
            g_clock.time.month = (g_clock.time.month % 12) + 1;
            break;
        case SET_FOCUS_DAY:
            g_clock.time.day = (g_clock.time.day % 31) + 1;
            break;
        default:
            break;
        }
        Segger_RTT_printf(0, "[SET] Value UP, focus=%d\n", g_set_focus);
    } else if (g_set_mode == SET_MODE_LIGHT) {
        /* Cycle light brightness up */
        g_light_index = (g_light_index + 1) % LIGHT_LEVEL_COUNT;
        lcd_set_backlight(g_light_levels[g_light_index]);
        Segger_RTT_printf(0, "[SET] Light -> %d%%\n",
                          g_light_levels[g_light_index]);
    }
}

static void settings_handle_key2_long(void)
{
    if (g_set_mode == SET_MODE_IDLE) {
        g_set_mode = SET_MODE_LIGHT;
        Segger_RTT_printf(0, "[SET] Enter LIGHT mode\n");
    } else if (g_set_mode == SET_MODE_LIGHT) {
        g_set_mode = SET_MODE_IDLE;
        Segger_RTT_printf(0, "[SET] Exit LIGHT mode\n");
    }
}

static void settings_handle_key3_click(void)
{
    if (g_set_mode == SET_MODE_TIME) {
        /* Decrement current focus value */
        switch (g_set_focus) {
        case SET_FOCUS_HT:
            if (g_clock.time.hour >= 10) {
                g_clock.time.hour -= 10;
            } else {
                g_clock.time.hour += 20;
            }
            break;
        case SET_FOCUS_HO:
            if ((g_clock.time.hour % 10) > 0) {
                g_clock.time.hour--;
            } else {
                g_clock.time.hour += 9;
            }
            break;
        case SET_FOCUS_MT:
            if (g_clock.time.minute >= 10) {
                g_clock.time.minute -= 10;
            } else {
                g_clock.time.minute += 50;
            }
            break;
        case SET_FOCUS_MO:
            if ((g_clock.time.minute % 10) > 0) {
                g_clock.time.minute--;
            } else {
                g_clock.time.minute += 9;
            }
            break;
        case SET_FOCUS_ST:
            if (g_clock.time.second >= 10) {
                g_clock.time.second -= 10;
            } else {
                g_clock.time.second += 50;
            }
            break;
        case SET_FOCUS_SO:
            if ((g_clock.time.second % 10) > 0) {
                g_clock.time.second--;
            } else {
                g_clock.time.second += 9;
            }
            break;
        case SET_FOCUS_YEAR:
            if (g_clock.time.year > 2000) {
                g_clock.time.year--;
            } else {
                g_clock.time.year = 2099;
            }
            break;
        case SET_FOCUS_MONTH:
            if (g_clock.time.month > 1) {
                g_clock.time.month--;
            } else {
                g_clock.time.month = 12;
            }
            break;
        case SET_FOCUS_DAY:
            if (g_clock.time.day > 1) {
                g_clock.time.day--;
            } else {
                g_clock.time.day = 31;
            }
            break;
        default:
            break;
        }
        Segger_RTT_printf(0, "[SET] Value DOWN, focus=%d\n", g_set_focus);
    } else if (g_set_mode == SET_MODE_IDLE) {
        /* Cycle buzzer mode */
        g_buz_mode = (g_buz_mode + 1) % 3;
        Segger_RTT_printf(0, "[SET] Buz mode -> %d\n", g_buz_mode);
        buzzer_click();
    }
}

static void settings_handle_key3_long(void)
{
    if (g_set_mode == SET_MODE_IDLE) {
        g_set_mode = SET_MODE_BUZ;
        Segger_RTT_printf(0, "[SET] Enter BUZ mode\n");
    } else if (g_set_mode == SET_MODE_BUZ) {
        g_set_mode = SET_MODE_IDLE;
        Segger_RTT_printf(0, "[SET] Exit BUZ mode\n");
    }
}

static void settings_button_cb(uint8_t btn_id, uint8_t event)
{
    if (event == BTN_EVENT_CLICK) {
        switch (btn_id) {
        case BTN_ID_KEY1:
            settings_handle_key1_click();
            break;
        case BTN_ID_KEY2:
            settings_handle_key2_click();
            break;
        case BTN_ID_KEY3:
            settings_handle_key3_click();
            break;
        }
    } else if (event == BTN_EVENT_LONG_PRESS) {
        switch (btn_id) {
        case BTN_ID_KEY1:
            settings_handle_key1_long();
            break;
        case BTN_ID_KEY2:
            settings_handle_key2_long();
            break;
        case BTN_ID_KEY3:
            settings_handle_key3_long();
            break;
        }
    }
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void settings_init(void)
{
    g_set_mode  = SET_MODE_IDLE;
    g_set_focus = SET_FOCUS_HT;
    g_buz_mode  = SET_BUZ_MODE_OFF;
    g_light_index = 2;

    button_register_callback(settings_button_cb);
    Segger_RTT_printf(0, "[SET] Settings initialized\n");
}

set_mode_t settings_get_mode(void)
{
    return g_set_mode;
}

uint8_t settings_get_buz_mode(void)
{
    return g_buz_mode;
}

set_focus_t settings_get_focus(void)
{
    return g_set_focus;
}
