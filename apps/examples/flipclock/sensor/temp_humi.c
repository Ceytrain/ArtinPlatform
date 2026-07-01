/****************************************************************************
 * apps/examples/flipclock/sensor/temp_humi.c
 *
 * Temperature/Humidity Module Wrapper for FlipClock
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stdbool.h>

#include "cht20.h"
#include "temp_humi.h"
#include "segger_rtt.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

static bool  g_connected   = false;
static float g_temperature = 0.0f;
static float g_humidity    = 0.0f;

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void temp_humi_init(void)
{
  uint8_t res = cht20_init();
  if (res == CHT20_OK)
    {
      g_connected = true;
      Segger_RTT_printf(0, "[TH] Sensor connected\n");
    }
  else
    {
      g_connected = false;
      Segger_RTT_printf(0, "[TH] Sensor not found\n");
    }
}

void temp_humi_process(void)
{
  float temperature;
  float humidity;
  uint8_t res;

  if (!g_connected)
    {
      /* Try to re-detect */

      res = cht20_init();
      if (res != CHT20_OK)
        {
          return;
        }

      g_connected = true;
      Segger_RTT_printf(0, "[TH] Sensor re-detected\n");
    }

  res = cht20_read(&temperature, &humidity);
  if (res != CHT20_OK)
    {
      g_connected = false;
      Segger_RTT_printf(0, "[TH] Read failed, disconnected\n");
      return;
    }

  g_temperature = temperature;
  g_humidity    = humidity;
}

float temp_humi_get_temperature(void)
{
  return g_temperature;
}

float temp_humi_get_humidity(void)
{
  return g_humidity;
}

bool temp_humi_is_connected(void)
{
  return g_connected;
}
