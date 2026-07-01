/****************************************************************************
 * apps/examples/flipclock/settings/settings.h
 *
 * Settings Module for FlipClock
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_SETTINGS_SETTINGS_H
#define __APPS_EXAMPLES_FLIPCLOCK_SETTINGS_SETTINGS_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define SET_BUZ_MODE_OFF     0
#define SET_BUZ_MODE_CLICK   1
#define SET_BUZ_MODE_HOURLY  2

/****************************************************************************
 * Public Types
 ****************************************************************************/

typedef enum {
    SET_MODE_IDLE = 0,
    SET_MODE_TIME,
    SET_MODE_LIGHT,
    SET_MODE_BUZ,
} set_mode_t;

typedef enum {
    SET_FOCUS_HT = 0,
    SET_FOCUS_HO,
    SET_FOCUS_MT,
    SET_FOCUS_MO,
    SET_FOCUS_ST,
    SET_FOCUS_SO,
    SET_FOCUS_YEAR,
    SET_FOCUS_MONTH,
    SET_FOCUS_DAY,
    SET_FOCUS_COUNT,
} set_focus_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: settings_init
 *
 * Description:
 *   Initialize settings module and register button callbacks.
 *
 ****************************************************************************/

void settings_init(void);

/****************************************************************************
 * Name: settings_get_mode
 *
 * Description:
 *   Get current settings mode.
 *
 ****************************************************************************/

set_mode_t settings_get_mode(void);

/****************************************************************************
 * Name: settings_get_buz_mode
 *
 * Description:
 *   Get buzzer mode (0=off, 1=click, 2=click+hourly).
 *
 ****************************************************************************/

uint8_t settings_get_buz_mode(void);

/****************************************************************************
 * Name: settings_get_focus
 *
 * Description:
 *   Get current focus for time setting.
 *
 ****************************************************************************/

set_focus_t settings_get_focus(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_SETTINGS_SETTINGS_H */
