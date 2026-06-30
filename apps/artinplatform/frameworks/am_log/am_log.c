/****************************************************************************
 * components/frameworks/am_log/am_log.c
 *
 * ArtinMicro Log System - Core Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/mutex.h>
#include <syslog.h>
#include <stdarg.h>
#include <stdio.h>

#include "am_log.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

static int g_runtime_level = AM_LOG_MAX_LEVEL;
static mutex_t g_log_lock = NXMUTEX_INITIALIZER;

static const char *g_level_str[] =
{
  [AM_LOG_LEVEL_ERROR] = "E",
  [AM_LOG_LEVEL_WARN]  = "W",
  [AM_LOG_LEVEL_INFO]  = "I",
  [AM_LOG_LEVEL_DEBUG] = "D",
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: am_log_write
 ****************************************************************************/

void am_log_write(int level, const char *tag, const char *fmt, ...)
{
  va_list ap;
  char buf[128];

  /* Check runtime level filter */

  if (level > g_runtime_level)
    {
      return;
    }

  /* Format message */

  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);

  /* Output with prefix */

  nxmutex_lock(&g_log_lock);
  syslog(LOG_INFO, "[%s][%s] %s", g_level_str[level], tag, buf);
  nxmutex_unlock(&g_log_lock);

#ifdef CONFIG_AM_LOG_RAM_BUFFER
  /* Store to RAM buffer */

  am_log_ram_write(level, tag, buf);
#endif
}

/****************************************************************************
 * Name: am_log_set_level
 ****************************************************************************/

void am_log_set_level(int level)
{
  if (level >= AM_LOG_LEVEL_ERROR && level <= AM_LOG_LEVEL_DEBUG)
    {
      g_runtime_level = level;
    }
}
