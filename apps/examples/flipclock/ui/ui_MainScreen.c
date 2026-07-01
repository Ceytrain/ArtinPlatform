/****************************************************************************
 * apps/examples/flipclock/ui/ui_MainScreen.c
 *
 * FlipClock UI - Main screen implementation
 *
 * Layout:
 *   - Top area: Logo
 *   - Center: 6 flip card digits (HH:MM:SS)
 *   - Below center: Date (YYYY-MM-DD)
 *   - Bottom: Temp/Humi and system info bar
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "ui.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Screen dimensions (240x280 LCD) */

#define SCREEN_W            240
#define SCREEN_H            280

/* Flip card dimensions */

#define FLIP_CARD_W         32
#define FLIP_CARD_H         60
#define FLIP_CARD_GAP       4
#define FLIP_COLON_W        12

/* Color scheme */

#define COLOR_BG            0x000000
#define COLOR_CARD_TENS     0x1a1a2e
#define COLOR_CARD_ONES     0x16213e
#define COLOR_TEXT_WHITE     0xFFFFFF
#define COLOR_TEXT_GRAY      0x9E9E9E
#define COLOR_TEXT_YELLOW    0xFFC400
#define COLOR_DATE_BG       0x153A44
#define COLOR_INDICATOR     0xFFC400

/****************************************************************************
 * Global Object Definitions
 ****************************************************************************/

lv_obj_t *ui_MainScreen    = NULL;
lv_obj_t *ui_VarTimeH1     = NULL;
lv_obj_t *ui_VarTimeH2     = NULL;
lv_obj_t *ui_VarTimeM1     = NULL;
lv_obj_t *ui_VarTimeM2     = NULL;
lv_obj_t *ui_VarTimeS1     = NULL;
lv_obj_t *ui_VarTimeS2     = NULL;
lv_obj_t *ui_VarDateYear   = NULL;
lv_obj_t *ui_VarDateMonth  = NULL;
lv_obj_t *ui_VarDateDay    = NULL;
lv_obj_t *ui_VarTemp1      = NULL;
lv_obj_t *ui_VarTemp2      = NULL;
lv_obj_t *ui_VarHumi1      = NULL;
lv_obj_t *ui_VarHumi2      = NULL;
lv_obj_t *ui_AreaTH        = NULL;
lv_obj_t *ui_indiTime      = NULL;
lv_obj_t *ui_AreaLightSet  = NULL;
lv_obj_t *ui_AreaBuzSet    = NULL;
lv_obj_t *ui_varLightSet   = NULL;
lv_obj_t *ui_varBuzSetBut  = NULL;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: create_flip_card
 *
 * Description:
 *   Create a single flip card digit container with a label inside.
 *   Returns the label object for later text updates.
 *
 ****************************************************************************/

static lv_obj_t *create_flip_card(lv_obj_t *parent, lv_color_t bg_color)
{
  lv_obj_t *card;
  lv_obj_t *label;

  card = lv_obj_create(parent);
  lv_obj_remove_style_all(card);
  lv_obj_set_size(card, FLIP_CARD_W, FLIP_CARD_H);
  lv_obj_clear_flag(card, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(card, lv_color_hex(bg_color),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(card, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(card, 6, LV_PART_MAIN | LV_STATE_DEFAULT);

  label = lv_label_create(card);
  lv_obj_set_align(label, LV_ALIGN_CENTER);
  lv_label_set_text(label, "0");
  lv_obj_set_style_text_color(label, lv_color_hex(COLOR_TEXT_WHITE),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(label, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_28,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  return label;
}

/****************************************************************************
 * Name: create_colon
 *
 * Description:
 *   Create a colon separator between digit groups.
 *
 ****************************************************************************/

static void create_colon(lv_obj_t *parent)
{
  lv_obj_t *colon;

  colon = lv_label_create(parent);
  lv_label_set_text(colon, ":");
  lv_obj_set_style_text_color(colon, lv_color_hex(COLOR_TEXT_YELLOW),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(colon, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(colon, &lv_font_montserrat_28,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: ui_MainScreen_screen_init
 ****************************************************************************/

void ui_MainScreen_screen_init(void)
{
  lv_obj_t *area_logo;
  lv_obj_t *lab_logo;
  lv_obj_t *area_flip;
  lv_obj_t *area_hh;
  lv_obj_t *area_mm;
  lv_obj_t *area_ss;
  lv_obj_t *area_date;
  lv_obj_t *area_info;
  lv_obj_t *lab_temp_icon;
  lv_obj_t *lab_humi_icon;

  UI_LOG_INFO("MainScreen init");

  /* --- Screen root --- */

  ui_MainScreen = lv_obj_create(NULL);
  lv_obj_clear_flag(ui_MainScreen, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_MainScreen, lv_color_hex(COLOR_BG),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui_MainScreen, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);

  /* --- Top: Logo area --- */

  area_logo = lv_obj_create(ui_MainScreen);
  lv_obj_remove_style_all(area_logo);
  lv_obj_set_size(area_logo, lv_pct(100), 30);
  lv_obj_set_align(area_logo, LV_ALIGN_TOP_MID);
  lv_obj_clear_flag(area_logo, LV_OBJ_FLAG_CLICKABLE |
                               LV_OBJ_FLAG_SCROLLABLE);

  lab_logo = lv_label_create(area_logo);
  lv_obj_set_align(lab_logo, LV_ALIGN_CENTER);
  lv_label_set_text(lab_logo, "FlipClock");
  lv_obj_set_style_text_color(lab_logo, lv_color_hex(COLOR_TEXT_GRAY),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(lab_logo, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(lab_logo, &lv_font_montserrat_16,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* --- Center: Flip clock area --- */

  area_flip = lv_obj_create(ui_MainScreen);
  lv_obj_remove_style_all(area_flip);
  lv_obj_set_size(area_flip, lv_pct(100), FLIP_CARD_H + 10);
  lv_obj_set_align(area_flip, LV_ALIGN_CENTER);
  lv_obj_set_flex_flow(area_flip, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(area_flip, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(area_flip, FLIP_CARD_GAP,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_clear_flag(area_flip, LV_OBJ_FLAG_CLICKABLE |
                                LV_OBJ_FLAG_SCROLLABLE);

  /* Hour digits */

  area_hh = lv_obj_create(area_flip);
  lv_obj_remove_style_all(area_hh);
  lv_obj_set_size(area_hh, FLIP_CARD_W * 2 + FLIP_CARD_GAP, FLIP_CARD_H);
  lv_obj_set_flex_flow(area_hh, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(area_hh, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(area_hh, FLIP_CARD_GAP,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_clear_flag(area_hh, LV_OBJ_FLAG_CLICKABLE |
                              LV_OBJ_FLAG_SCROLLABLE);

  ui_VarTimeH1 = create_flip_card(area_hh, COLOR_CARD_TENS);
  ui_VarTimeH2 = create_flip_card(area_hh, COLOR_CARD_ONES);

  /* Colon separator */

  create_colon(area_flip);

  /* Minute digits */

  area_mm = lv_obj_create(area_flip);
  lv_obj_remove_style_all(area_mm);
  lv_obj_set_size(area_mm, FLIP_CARD_W * 2 + FLIP_CARD_GAP, FLIP_CARD_H);
  lv_obj_set_flex_flow(area_mm, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(area_mm, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(area_mm, FLIP_CARD_GAP,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_clear_flag(area_mm, LV_OBJ_FLAG_CLICKABLE |
                              LV_OBJ_FLAG_SCROLLABLE);

  ui_VarTimeM1 = create_flip_card(area_mm, COLOR_CARD_TENS);
  ui_VarTimeM2 = create_flip_card(area_mm, COLOR_CARD_ONES);

  /* Colon separator */

  create_colon(area_flip);

  /* Second digits */

  area_ss = lv_obj_create(area_flip);
  lv_obj_remove_style_all(area_ss);
  lv_obj_set_size(area_ss, FLIP_CARD_W * 2 + FLIP_CARD_GAP, FLIP_CARD_H);
  lv_obj_set_flex_flow(area_ss, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(area_ss, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(area_ss, FLIP_CARD_GAP,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_clear_flag(area_ss, LV_OBJ_FLAG_CLICKABLE |
                              LV_OBJ_FLAG_SCROLLABLE);

  ui_VarTimeS1 = create_flip_card(area_ss, COLOR_CARD_TENS);
  ui_VarTimeS2 = create_flip_card(area_ss, COLOR_CARD_ONES);

  /* --- Below center: Date area (YYYY-MM-DD) --- */

  area_date = lv_obj_create(ui_MainScreen);
  lv_obj_remove_style_all(area_date);
  lv_obj_set_size(area_date, lv_pct(90), 24);
  lv_obj_set_align(area_date, LV_ALIGN_CENTER);
  lv_obj_set_y(area_date, 50);
  lv_obj_set_flex_flow(area_date, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(area_date, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(area_date, 4,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_clear_flag(area_date, LV_OBJ_FLAG_CLICKABLE |
                                LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_radius(area_date, 4,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(area_date, lv_color_hex(COLOR_DATE_BG),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(area_date, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);

  ui_VarDateYear = lv_label_create(area_date);
  lv_label_set_text(ui_VarDateYear, "2025");
  lv_obj_set_style_text_color(ui_VarDateYear,
                              lv_color_hex(COLOR_TEXT_WHITE),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_VarDateYear, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui_VarDateYear, &lv_font_montserrat_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Dash separator */

  lv_obj_t *dash1 = lv_label_create(area_date);
  lv_label_set_text(dash1, "-");
  lv_obj_set_style_text_color(dash1, lv_color_hex(COLOR_TEXT_GRAY),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(dash1, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);

  ui_VarDateMonth = lv_label_create(area_date);
  lv_label_set_text(ui_VarDateMonth, "01");
  lv_obj_set_style_text_color(ui_VarDateMonth,
                              lv_color_hex(COLOR_TEXT_WHITE),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_VarDateMonth, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui_VarDateMonth, &lv_font_montserrat_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Dash separator */

  lv_obj_t *dash2 = lv_label_create(area_date);
  lv_label_set_text(dash2, "-");
  lv_obj_set_style_text_color(dash2, lv_color_hex(COLOR_TEXT_GRAY),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(dash2, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);

  ui_VarDateDay = lv_label_create(area_date);
  lv_label_set_text(ui_VarDateDay, "01");
  lv_obj_set_style_text_color(ui_VarDateDay,
                              lv_color_hex(COLOR_TEXT_WHITE),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_VarDateDay, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui_VarDateDay, &lv_font_montserrat_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* --- Bottom: Temperature/Humidity area --- */

  area_info = lv_obj_create(ui_MainScreen);
  lv_obj_remove_style_all(area_info);
  lv_obj_set_size(area_info, lv_pct(90), 40);
  lv_obj_set_align(area_info, LV_ALIGN_BOTTOM_MID);
  lv_obj_set_flex_flow(area_info, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(area_info, LV_FLEX_ALIGN_SPACE_BETWEEN,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_clear_flag(area_info, LV_OBJ_FLAG_CLICKABLE |
                                LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_radius(area_info, 4,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(area_info, lv_color_hex(COLOR_DATE_BG),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(area_info, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Temperature section */

  ui_AreaTH = lv_obj_create(area_info);
  lv_obj_remove_style_all(ui_AreaTH);
  lv_obj_set_size(ui_AreaTH, LV_SIZE_CONTENT, lv_pct(100));
  lv_obj_set_flex_flow(ui_AreaTH, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(ui_AreaTH, LV_FLEX_ALIGN_START,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(ui_AreaTH, 2,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_clear_flag(ui_AreaTH, LV_OBJ_FLAG_CLICKABLE |
                                LV_OBJ_FLAG_SCROLLABLE);

  lab_temp_icon = lv_label_create(ui_AreaTH);
  lv_label_set_text(lab_temp_icon, LV_SYMBOL_HOME);
  lv_obj_set_style_text_color(lab_temp_icon, lv_color_hex(0xFF6B6B),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(lab_temp_icon, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);

  ui_VarTemp1 = lv_label_create(ui_AreaTH);
  lv_label_set_text(ui_VarTemp1, "25");
  lv_obj_set_style_text_color(ui_VarTemp1,
                              lv_color_hex(COLOR_TEXT_WHITE),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_VarTemp1, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui_VarTemp1, &lv_font_montserrat_16,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  ui_VarTemp2 = lv_label_create(ui_AreaTH);
  lv_label_set_text(ui_VarTemp2, ".0");
  lv_obj_set_style_text_color(ui_VarTemp2,
                              lv_color_hex(COLOR_TEXT_GRAY),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_VarTemp2, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui_VarTemp2, &lv_font_montserrat_12,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Humidity section */

  lab_humi_icon = lv_label_create(area_info);
  lv_label_set_text(lab_humi_icon, LV_SYMBOL_DROPLET);
  lv_obj_set_style_text_color(lab_humi_icon, lv_color_hex(0x4FC3F7),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(lab_humi_icon, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);

  ui_VarHumi1 = lv_label_create(area_info);
  lv_label_set_text(ui_VarHumi1, "60");
  lv_obj_set_style_text_color(ui_VarHumi1,
                              lv_color_hex(COLOR_TEXT_WHITE),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_VarHumi1, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui_VarHumi1, &lv_font_montserrat_16,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  ui_VarHumi2 = lv_label_create(area_info);
  lv_label_set_text(ui_VarHumi2, ".0");
  lv_obj_set_style_text_color(ui_VarHumi2,
                              lv_color_hex(COLOR_TEXT_GRAY),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_VarHumi2, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui_VarHumi2, &lv_font_montserrat_12,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Light setting area (hidden by default) */

  ui_AreaLightSet = lv_obj_create(area_info);
  lv_obj_remove_style_all(ui_AreaLightSet);
  lv_obj_set_size(ui_AreaLightSet, 100, lv_pct(100));
  lv_obj_add_flag(ui_AreaLightSet, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(ui_AreaLightSet, LV_OBJ_FLAG_CLICKABLE |
                                      LV_OBJ_FLAG_SCROLLABLE);

  ui_varLightSet = lv_bar_create(ui_AreaLightSet);
  lv_bar_set_range(ui_varLightSet, 0, 8);
  lv_bar_set_value(ui_varLightSet, 5, LV_ANIM_OFF);
  lv_bar_set_start_value(ui_varLightSet, 0, LV_ANIM_OFF);
  lv_obj_set_size(ui_varLightSet, 80, 16);
  lv_obj_set_align(ui_varLightSet, LV_ALIGN_CENTER);
  lv_obj_set_style_radius(ui_varLightSet, 4,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui_varLightSet,
                            lv_color_hex(0x333333),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui_varLightSet, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui_varLightSet, 4,
                          LV_PART_INDICATOR | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui_varLightSet,
                            lv_color_hex(COLOR_TEXT_YELLOW),
                            LV_PART_INDICATOR | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui_varLightSet, 255,
                          LV_PART_INDICATOR | LV_STATE_DEFAULT);

  /* Buzzer setting area (hidden by default) */

  ui_AreaBuzSet = lv_obj_create(area_info);
  lv_obj_remove_style_all(ui_AreaBuzSet);
  lv_obj_set_size(ui_AreaBuzSet, LV_SIZE_CONTENT, lv_pct(100));
  lv_obj_add_flag(ui_AreaBuzSet, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(ui_AreaBuzSet, LV_OBJ_FLAG_CLICKABLE |
                                    LV_OBJ_FLAG_SCROLLABLE);

  ui_varBuzSetBut = lv_label_create(ui_AreaBuzSet);
  lv_label_set_text(ui_varBuzSetBut, LV_SYMBOL_MUTE);
  lv_obj_set_align(ui_varBuzSetBut, LV_ALIGN_CENTER);
  lv_obj_set_style_text_color(ui_varBuzSetBut,
                              lv_color_hex(COLOR_TEXT_WHITE),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui_varBuzSetBut, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);

  /* Time setting indicator (hidden by default) */

  ui_indiTime = lv_obj_create(ui_MainScreen);
  lv_obj_remove_style_all(ui_indiTime);
  lv_obj_set_size(ui_indiTime, 50, 2);
  lv_obj_set_align(ui_indiTime, LV_ALIGN_BOTTOM_MID);
  lv_obj_set_y(ui_indiTime, -45);
  lv_obj_add_flag(ui_indiTime, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(ui_indiTime, LV_OBJ_FLAG_CLICKABLE |
                                  LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(ui_indiTime,
                            lv_color_hex(COLOR_INDICATOR),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui_indiTime, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);

  UI_LOG_INFO("MainScreen init done");
}

/****************************************************************************
 * Name: ui_MainScreen_screen_destroy
 ****************************************************************************/

void ui_MainScreen_screen_destroy(void)
{
  UI_LOG_INFO("MainScreen destroy");

  if (ui_MainScreen)
    {
      lv_obj_del(ui_MainScreen);
    }

  ui_MainScreen    = NULL;
  ui_VarTimeH1     = NULL;
  ui_VarTimeH2     = NULL;
  ui_VarTimeM1     = NULL;
  ui_VarTimeM2     = NULL;
  ui_VarTimeS1     = NULL;
  ui_VarTimeS2     = NULL;
  ui_VarDateYear   = NULL;
  ui_VarDateMonth  = NULL;
  ui_VarDateDay    = NULL;
  ui_VarTemp1      = NULL;
  ui_VarTemp2      = NULL;
  ui_VarHumi1      = NULL;
  ui_VarHumi2      = NULL;
  ui_AreaTH        = NULL;
  ui_indiTime      = NULL;
  ui_AreaLightSet  = NULL;
  ui_AreaBuzSet    = NULL;
  ui_varLightSet   = NULL;
  ui_varBuzSetBut  = NULL;
}
