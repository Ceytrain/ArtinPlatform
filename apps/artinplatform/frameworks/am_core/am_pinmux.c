/****************************************************************************
 * components/frameworks/am_core/am_pinmux.c
 *
 * ArtinMicro Core Framework - Pin Multiplexing Manager
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/mutex.h>
#include <syslog.h>

#include "am.h"

/****************************************************************************
 * Private Types
 ****************************************************************************/

typedef struct
{
  int pin;
  const char *owner;
} am_pin_entry_t;

/****************************************************************************
 * Private Data
 ****************************************************************************/

static mutex_t g_pinmux_lock = NXMUTEX_INITIALIZER;
static am_pin_entry_t g_pin_table[64];
static int g_pin_count = 0;

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: am_pinmux_init
 ****************************************************************************/

int am_pinmux_init(void)
{
  g_pin_count = 0;
  return OK;
}

/****************************************************************************
 * Name: am_pinmux_request
 ****************************************************************************/

int am_pinmux_request(int pin, const char *owner)
{
  int i;

  nxmutex_lock(&g_pinmux_lock);

  /* Check if pin is already assigned */

  for (i = 0; i < g_pin_count; i++)
    {
      if (g_pin_table[i].pin == pin)
        {
          syslog(LOG_ERR, "Pin %d already used by %s\n",
                 pin, g_pin_table[i].owner);
          nxmutex_unlock(&g_pinmux_lock);
          return AM_ERR_BUSY;
        }
    }

  /* Allocate pin */

  if (g_pin_count >= 64)
    {
      nxmutex_unlock(&g_pinmux_lock);
      return AM_ERR_NOMEM;
    }

  g_pin_table[g_pin_count].pin = pin;
  g_pin_table[g_pin_count].owner = owner;
  g_pin_count++;

  nxmutex_unlock(&g_pinmux_lock);

  syslog(LOG_DEBUG, "Pin %d assigned to %s\n", pin, owner);

  return OK;
}

/****************************************************************************
 * Name: am_pinmux_release
 ****************************************************************************/

int am_pinmux_release(int pin)
{
  int i;

  nxmutex_lock(&g_pinmux_lock);

  for (i = 0; i < g_pin_count; i++)
    {
      if (g_pin_table[i].pin == pin)
        {
          /* Remove by shifting remaining entries */

          for (; i < g_pin_count - 1; i++)
            {
              g_pin_table[i] = g_pin_table[i + 1];
            }

          g_pin_count--;
          nxmutex_unlock(&g_pinmux_lock);
          return OK;
        }
    }

  nxmutex_unlock(&g_pinmux_lock);

  return AM_ERR;
}
