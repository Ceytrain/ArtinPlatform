/****************************************************************************
 * components/frameworks/am_core/am_init.c
 *
 * ArtinMicro Core Framework - Initialization
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <syslog.h>
#include <string.h>

#include "am.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

static bool g_am_initialized = false;

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: am_init
 ****************************************************************************/

int am_init(void)
{
  if (g_am_initialized)
    {
      return OK;
    }

  syslog(LOG_INFO, "ArtinMicro Framework v%s\n", am_version());

#ifdef CONFIG_AM_CORE_DEVICE_MANAGER
  /* Initialize device manager */

  am_device_init();
#endif

#ifdef CONFIG_AM_CORE_PINMUX
  /* Initialize pin multiplexing manager */

  am_pinmux_init();
#endif

  g_am_initialized = true;

  return OK;
}

/****************************************************************************
 * Name: am_version
 ****************************************************************************/

const char *am_version(void)
{
  static char version[16];
  snprintf(version, sizeof(version), "%d.%d.%d",
           AM_VERSION_MAJOR, AM_VERSION_MINOR, AM_VERSION_PATCH);
  return version;
}
