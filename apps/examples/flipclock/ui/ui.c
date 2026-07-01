/****************************************************************************
 * apps/examples/flipclock/ui/ui.c
 *
 * FlipClock UI - Main initialization and cleanup
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "ui.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

static lv_obj_t *g_ui_initial_actions;

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: ui_init
 ****************************************************************************/

void ui_init(void)
{
  lv_disp_t *dispp;
  lv_theme_t *theme;

  UI_LOG_INFO("ui_init: starting");

  dispp = lv_disp_get_default();
  theme = lv_theme_default_init(dispp,
                                lv_palette_main(LV_PALETTE_BLUE),
                                lv_palette_main(LV_PALETTE_RED),
                                false, LV_FONT_DEFAULT);
  lv_disp_set_theme(dispp, theme);

  ui_Startup_screen_init();
  ui_MainScreen_screen_init();

  g_ui_initial_actions = lv_obj_create(NULL);
  lv_disp_load_scr(ui_Startup);

  UI_LOG_INFO("ui_init: done");
}

/****************************************************************************
 * Name: ui_destroy
 ****************************************************************************/

void ui_destroy(void)
{
  UI_LOG_INFO("ui_destroy");

  ui_Startup_screen_destroy();
  ui_MainScreen_screen_destroy();

  if (g_ui_initial_actions)
    {
      lv_obj_del(g_ui_initial_actions);
      g_ui_initial_actions = NULL;
    }
}
