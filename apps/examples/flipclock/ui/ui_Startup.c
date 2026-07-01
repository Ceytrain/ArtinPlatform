/****************************************************************************
 * apps/examples/flipclock/ui/ui_Startup.c
 *
 * FlipClock UI - Startup splash screen implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "ui.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define SPLASH_BG_COLOR     0x000000
#define SPLASH_TEXT_COLOR    0xFFFFFF
#define SPLASH_SUB_COLOR     0x9E9E9E
#define SPLASH_DELAY_MS      2000

/****************************************************************************
 * Global Object Definitions
 ****************************************************************************/

lv_obj_t *ui_Startup = NULL;

/****************************************************************************
 * Private Data
 ****************************************************************************/

static lv_timer_t *g_splash_timer;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: splash_timer_cb
 *
 * Description:
 *   Timer callback to transition from splash to main screen.
 *
 ****************************************************************************/

static void splash_timer_cb(lv_timer_t *timer)
{
  UI_LOG_INFO("Splash -> MainScreen");

  lv_timer_del(g_splash_timer);
  g_splash_timer = NULL;

  lv_scr_load(ui_MainScreen);
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: ui_Startup_screen_init
 ****************************************************************************/

void ui_Startup_screen_init(void)
{
  lv_obj_t *lab_title;
  lv_obj_t *lab_subtitle;
  lv_obj_t *lab_version;

  UI_LOG_INFO("Startup init");

  ui_Startup = lv_obj_create(NULL);
  lv_obj_clear_flag(ui_Startup, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_Startup, lv_color_hex(SPLASH_BG_COLOR),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui_Startup, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Title label */

  lab_title = lv_label_create(ui_Startup);
  lv_obj_set_align(lab_title, LV_ALIGN_CENTER);
  lv_obj_set_y(lab_title, -20);
  lv_label_set_text(lab_title, "FlipClock");
  lv_obj_set_style_text_color(lab_title,
                              lv_color_hex(SPLASH_TEXT_COLOR),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(lab_title, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(lab_title, &lv_font_montserrat_28,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Subtitle label */

  lab_subtitle = lv_label_create(ui_Startup);
  lv_obj_set_align(lab_subtitle, LV_ALIGN_CENTER);
  lv_obj_set_y(lab_subtitle, 15);
  lv_label_set_text(lab_subtitle, "Desktop Clock Monitor");
  lv_obj_set_style_text_color(lab_subtitle,
                              lv_color_hex(SPLASH_SUB_COLOR),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(lab_subtitle, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(lab_subtitle, &lv_font_montserrat_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Version label */

  lab_version = lv_label_create(ui_Startup);
  lv_obj_set_align(lab_version, LV_ALIGN_BOTTOM_MID);
  lv_obj_set_y(lab_version, -10);
  lv_label_set_text(lab_version, "v1.0.0");
  lv_obj_set_style_text_color(lab_version,
                              lv_color_hex(SPLASH_SUB_COLOR),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(lab_version, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(lab_version, &lv_font_montserrat_12,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Start timer for auto-transition */

  g_splash_timer = lv_timer_create(splash_timer_cb,
                                   SPLASH_DELAY_MS, NULL);
  lv_timer_set_repeat_count(g_splash_timer, 1);

  UI_LOG_INFO("Startup init done");
}

/****************************************************************************
 * Name: ui_Startup_screen_destroy
 ****************************************************************************/

void ui_Startup_screen_destroy(void)
{
  UI_LOG_INFO("Startup destroy");

  if (g_splash_timer)
    {
      lv_timer_del(g_splash_timer);
      g_splash_timer = NULL;
    }

  if (ui_Startup)
    {
      lv_obj_del(ui_Startup);
    }

  ui_Startup = NULL;
}
