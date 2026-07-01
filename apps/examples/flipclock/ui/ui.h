/****************************************************************************
 * apps/examples/flipclock/ui/ui.h
 *
 * FlipClock UI - Global definitions and declarations
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_UI_UI_H
#define __APPS_EXAMPLES_FLIPCLOCK_UI_UI_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#if defined __has_include
#  if __has_include("lvgl.h")
#    include "lvgl.h"
#  elif __has_include("lvgl/lvgl.h")
#    include "lvgl/lvgl.h"
#  else
#    include "lvgl.h"
#  endif
#else
#  include "lvgl.h"
#endif

#include "ui_MainScreen.h"
#include "ui_Startup.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define UI_LOG_TAG  "flip_ui"

#ifdef CONFIG_DEBUG_FLIPCLOCK
#  define UI_LOG_INFO(fmt, ...)  syslog(LOG_INFO, UI_LOG_TAG fmt "\n", ##__VA_ARGS__)
#  define UI_LOG_ERR(fmt, ...)   syslog(LOG_ERR, UI_LOG_TAG fmt "\n", ##__VA_ARGS__)
#else
#  define UI_LOG_INFO(fmt, ...)
#  define UI_LOG_ERR(fmt, ...)
#endif

/****************************************************************************
 * Global Object Declarations
 ****************************************************************************/

/* Main screen objects */

extern lv_obj_t *ui_MainScreen;
extern lv_obj_t *ui_VarTimeH1;    /* Hour tens digit */
extern lv_obj_t *ui_VarTimeH2;    /* Hour ones digit */
extern lv_obj_t *ui_VarTimeM1;    /* Minute tens */
extern lv_obj_t *ui_VarTimeM2;    /* Minute ones */
extern lv_obj_t *ui_VarTimeS1;    /* Second tens */
extern lv_obj_t *ui_VarTimeS2;    /* Second ones */
extern lv_obj_t *ui_VarDateYear;
extern lv_obj_t *ui_VarDateMonth;
extern lv_obj_t *ui_VarDateDay;
extern lv_obj_t *ui_VarTemp1;     /* Temperature integer */
extern lv_obj_t *ui_VarTemp2;     /* Temperature decimal */
extern lv_obj_t *ui_VarHumi1;     /* Humidity integer */
extern lv_obj_t *ui_VarHumi2;     /* Humidity decimal */
extern lv_obj_t *ui_AreaTH;       /* Temp/Humi area */
extern lv_obj_t *ui_indiTime;     /* Time setting indicator */
extern lv_obj_t *ui_AreaLightSet; /* Light setting area */
extern lv_obj_t *ui_AreaBuzSet;   /* Buzzer setting area */
extern lv_obj_t *ui_varLightSet;  /* Light bar */
extern lv_obj_t *ui_varBuzSetBut; /* Buzzer button indicator */

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: ui_init
 *
 * Description:
 *   Initialize all UI screens and load the startup screen.
 *
 ****************************************************************************/

void ui_init(void);

/****************************************************************************
 * Name: ui_destroy
 *
 * Description:
 *   Cleanup and delete all UI screens.
 *
 ****************************************************************************/

void ui_destroy(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_UI_UI_H */
