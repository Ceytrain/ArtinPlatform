/****************************************************************************
 * apps/examples/flipclock/ui/ui_Startup.h
 *
 * FlipClock UI - Startup splash screen declarations
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_UI_UI_STARTUP_H
#define __APPS_EXAMPLES_FLIPCLOCK_UI_UI_STARTUP_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

/****************************************************************************
 * Global Object Declarations
 ****************************************************************************/

extern lv_obj_t *ui_Startup;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: ui_Startup_screen_init
 *
 * Description:
 *   Create the startup splash screen with logo and branding.
 *   Automatically transitions to MainScreen after a delay.
 *
 ****************************************************************************/

void ui_Startup_screen_init(void);

/****************************************************************************
 * Name: ui_Startup_screen_destroy
 *
 * Description:
 *   Delete the startup screen and reset object pointers.
 *
 ****************************************************************************/

void ui_Startup_screen_destroy(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_UI_UI_STARTUP_H */
