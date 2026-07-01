/****************************************************************************
 * apps/examples/flipclock/ui/ui_MainScreen.h
 *
 * FlipClock UI - Main screen declarations
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_UI_UI_MAINSCREEN_H
#define __APPS_EXAMPLES_FLIPCLOCK_UI_UI_MAINSCREEN_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

/****************************************************************************
 * Global Object Declarations
 ****************************************************************************/

extern lv_obj_t *ui_MainScreen;
extern lv_obj_t *ui_VarTimeH1;
extern lv_obj_t *ui_VarTimeH2;
extern lv_obj_t *ui_VarTimeM1;
extern lv_obj_t *ui_VarTimeM2;
extern lv_obj_t *ui_VarTimeS1;
extern lv_obj_t *ui_VarTimeS2;
extern lv_obj_t *ui_VarDateYear;
extern lv_obj_t *ui_VarDateMonth;
extern lv_obj_t *ui_VarDateDay;
extern lv_obj_t *ui_VarTemp1;
extern lv_obj_t *ui_VarTemp2;
extern lv_obj_t *ui_VarHumi1;
extern lv_obj_t *ui_VarHumi2;
extern lv_obj_t *ui_AreaTH;
extern lv_obj_t *ui_indiTime;
extern lv_obj_t *ui_AreaLightSet;
extern lv_obj_t *ui_AreaBuzSet;
extern lv_obj_t *ui_varLightSet;
extern lv_obj_t *ui_varBuzSetBut;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: ui_MainScreen_screen_init
 *
 * Description:
 *   Create the main flip clock screen with time digits, date, and
 *   temperature/humidity display areas.
 *
 ****************************************************************************/

void ui_MainScreen_screen_init(void);

/****************************************************************************
 * Name: ui_MainScreen_screen_destroy
 *
 * Description:
 *   Delete the main screen and reset all object pointers.
 *
 ****************************************************************************/

void ui_MainScreen_screen_destroy(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_UI_UI_MAINSCREEN_H */
