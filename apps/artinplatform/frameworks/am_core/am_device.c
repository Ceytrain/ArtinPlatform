/****************************************************************************
 * components/frameworks/am_core/am_device.c
 *
 * ArtinMicro Core Framework - Device Manager
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/mutex.h>
#include <syslog.h>
#include <string.h>
#include <stdlib.h>

#include "am.h"

/****************************************************************************
 * Private Types
 ****************************************************************************/

struct am_dev_s
{
  char name[16];
  void *priv;
  int refcount;
};

/****************************************************************************
 * Private Data
 ****************************************************************************/

static mutex_t g_dev_lock = NXMUTEX_INITIALIZER;
static struct am_dev_s g_devices[16];
static int g_dev_count = 0;

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: am_device_init
 ****************************************************************************/

int am_device_init(void)
{
  memset(g_devices, 0, sizeof(g_devices));
  g_dev_count = 0;
  return OK;
}

/****************************************************************************
 * Name: am_dev_open
 ****************************************************************************/

am_dev_t am_dev_open(const char *name)
{
  int i;
  am_dev_t dev;

  nxmutex_lock(&g_dev_lock);

  /* Search for existing device */

  for (i = 0; i < g_dev_count; i++)
    {
      if (strcmp(g_devices[i].name, name) == 0)
        {
          g_devices[i].refcount++;
          nxmutex_unlock(&g_dev_lock);
          return &g_devices[i];
        }
    }

  /* Allocate new device slot */

  if (g_dev_count >= 16)
    {
      nxmutex_unlock(&g_dev_lock);
      return NULL;
    }

  dev = &g_devices[g_dev_count];
  strncpy(dev->name, name, sizeof(dev->name) - 1);
  dev->refcount = 1;
  g_dev_count++;

  nxmutex_unlock(&g_dev_lock);

  syslog(LOG_DEBUG, "Device opened: %s\n", name);

  return dev;
}

/****************************************************************************
 * Name: am_dev_close
 ****************************************************************************/

int am_dev_close(am_dev_t dev)
{
  if (dev == NULL)
    {
      return AM_ERR_PARAM;
    }

  nxmutex_lock(&g_dev_lock);

  dev->refcount--;
  if (dev->refcount <= 0)
    {
      syslog(LOG_DEBUG, "Device closed: %s\n", dev->name);
      memset(dev, 0, sizeof(*dev));
    }

  nxmutex_unlock(&g_dev_lock);

  return OK;
}
