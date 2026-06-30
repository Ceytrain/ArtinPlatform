/****************************************************************************
 * components/frameworks/am_log/include/am_log.h
 *
 * ArtinMicro Log System
 *
 ****************************************************************************/

#ifndef __COMPONENTS_FRAMEWORKS_AM_LOG_INCLUDE_AM_LOG_H
#define __COMPONENTS_FRAMEWORKS_AM_LOG_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <syslog.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Log level definitions */

#define AM_LOG_LEVEL_ERROR  1
#define AM_LOG_LEVEL_WARN   2
#define AM_LOG_LEVEL_INFO   3
#define AM_LOG_LEVEL_DEBUG  4

/* Compile-time log level filter */

#ifdef CONFIG_AM_LOG_LEVEL_DEBUG
#  define AM_LOG_MAX_LEVEL  AM_LOG_LEVEL_DEBUG
#elif defined(CONFIG_AM_LOG_LEVEL_INFO)
#  define AM_LOG_MAX_LEVEL  AM_LOG_LEVEL_INFO
#elif defined(CONFIG_AM_LOG_LEVEL_WARN)
#  define AM_LOG_MAX_LEVEL  AM_LOG_LEVEL_WARN
#else
#  define AM_LOG_MAX_LEVEL  AM_LOG_LEVEL_ERROR
#endif

/* Log macros */

#define AM_LOGE(tag, fmt, ...) \
  do { \
    if (AM_LOG_MAX_LEVEL >= AM_LOG_LEVEL_ERROR) \
      am_log_write(AM_LOG_LEVEL_ERROR, tag, fmt, ##__VA_ARGS__); \
  } while (0)

#define AM_LOGW(tag, fmt, ...) \
  do { \
    if (AM_LOG_MAX_LEVEL >= AM_LOG_LEVEL_WARN) \
      am_log_write(AM_LOG_LEVEL_WARN, tag, fmt, ##__VA_ARGS__); \
  } while (0)

#define AM_LOGI(tag, fmt, ...) \
  do { \
    if (AM_LOG_MAX_LEVEL >= AM_LOG_LEVEL_INFO) \
      am_log_write(AM_LOG_LEVEL_INFO, tag, fmt, ##__VA_ARGS__); \
  } while (0)

#define AM_LOGD(tag, fmt, ...) \
  do { \
    if (AM_LOG_MAX_LEVEL >= AM_LOG_LEVEL_DEBUG) \
      am_log_write(AM_LOG_LEVEL_DEBUG, tag, fmt, ##__VA_ARGS__); \
  } while (0)

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: am_log_write
 *
 * Description:
 *   Write a log message with specified level and tag.
 *
 ****************************************************************************/

void am_log_write(int level, const char *tag, const char *fmt, ...);

/****************************************************************************
 * Name: am_log_set_level
 *
 * Description:
 *   Set runtime log level filter.
 *
 ****************************************************************************/

void am_log_set_level(int level);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_FRAMEWORKS_AM_LOG_INCLUDE_AM_LOG_H */
