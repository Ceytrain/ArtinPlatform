/****************************************************************************
 * components/frameworks/am_core/include/am.h
 *
 * ArtinMicro Core Framework - Main Header
 *
 ****************************************************************************/

#ifndef __COMPONENTS_FRAMEWORKS_AM_CORE_INCLUDE_AM_H
#define __COMPONENTS_FRAMEWORKS_AM_CORE_INCLUDE_AM_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stdbool.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Version information */

#define AM_VERSION_MAJOR    0
#define AM_VERSION_MINOR    1
#define AM_VERSION_PATCH    0

/* Pin definitions (example for MH22xx) */

#define AM_PIN_PA0          0x00
#define AM_PIN_PA1          0x01
#define AM_PIN_PA2          0x02
#define AM_PIN_PA3          0x03
#define AM_PIN_PA4          0x04
#define AM_PIN_PA5          0x05
#define AM_PIN_PA6          0x06
#define AM_PIN_PA7          0x07
#define AM_PIN_PA8          0x08
#define AM_PIN_PA9          0x09
#define AM_PIN_PA10         0x0A
#define AM_PIN_PA11         0x0B
#define AM_PIN_PA12         0x0C
#define AM_PIN_PA13         0x0D
#define AM_PIN_PA14         0x0E
#define AM_PIN_PA15         0x0F

#define AM_PIN_PB0          0x10
#define AM_PIN_PB1          0x11
/* ... additional pins ... */

/****************************************************************************
 * Public Types
 ****************************************************************************/

/* Return codes */

typedef enum
{
  AM_OK           = 0,
  AM_ERR          = -1,
  AM_ERR_PARAM    = -2,
  AM_ERR_BUSY     = -3,
  AM_ERR_TIMEOUT  = -4,
  AM_ERR_NOMEM    = -5,
  AM_ERR_NODEV    = -6,
} am_result_t;

/* Device handle (opaque) */

typedef struct am_dev_s *am_dev_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: am_init
 *
 * Description:
 *   Initialize the ArtinMicro framework. Must be called before any
 *   other am_* functions.
 *
 ****************************************************************************/

int am_init(void);

/****************************************************************************
 * Name: am_version
 *
 * Description:
 *   Get framework version string.
 *
 ****************************************************************************/

const char *am_version(void);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_FRAMEWORKS_AM_CORE_INCLUDE_AM_H */
