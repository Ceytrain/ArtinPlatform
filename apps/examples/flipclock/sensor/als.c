/****************************************************************************
 * apps/examples/flipclock/sensor/als.c
 *
 * Ambient Light Sensor (ALS-PT19) Driver using am_adc
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stdbool.h>

#include "am_adc.h"
#include "als.h"
#include "lcd_driver.h"
#include "segger_rtt.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

static am_adc_t   g_als_adc;
static als_mode_t g_als_mode    = ALS_MODE_AUTO;
static uint8_t    g_als_level   = ALS_BRIGHTNESS_MAX;
static bool       g_als_inited  = false;

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void als_init(void)
{
  if (am_adc_open(&g_als_adc, 0, ALS_ADC_CHANNEL) != 0)
    {
      Segger_RTT_printf(0, "[ALS] ADC open failed\n");
      g_als_inited = false;
      return;
    }

  g_als_mode   = ALS_MODE_AUTO;
  g_als_level  = ALS_BRIGHTNESS_MAX;
  g_als_inited = true;

  Segger_RTT_printf(0, "[ALS] Init OK, mode=AUTO\n");
}

void als_set_mode(als_mode_t mode)
{
  if (!g_als_inited)
    {
      return;
    }

  g_als_mode = mode;
  Segger_RTT_printf(0, "[ALS] Mode=%s\n",
                    mode == ALS_MODE_AUTO ? "AUTO" : "MANUAL");
}

als_mode_t als_get_mode(void)
{
  return g_als_mode;
}

uint8_t als_get_level(void)
{
  return g_als_level;
}

void als_process(void)
{
  uint16_t raw;
  uint8_t  new_level;

  if (!g_als_inited)
    {
      return;
    }

  if (g_als_mode == ALS_MODE_MANUAL)
    {
      return;
    }

  if (am_adc_read(&g_als_adc, &raw) != 0)
    {
      return;
    }

  /* Map ADC 0-4095 to backlight 0-100% */

  if (raw == 0)
    {
      new_level = ALS_BRIGHTNESS_MIN;
    }
  else
    {
      new_level = (uint8_t)((uint32_t)raw * 100 / ALS_ADC_MAX);
    }

  if (new_level != g_als_level)
    {
      g_als_level = new_level;
      lcd_set_backlight(g_als_level);
      Segger_RTT_printf(0, "[ALS] raw=%d level=%d%%\n", raw, g_als_level);
    }
}
