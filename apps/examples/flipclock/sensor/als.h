/****************************************************************************
 * apps/examples/flipclock/sensor/als.h
 *
 * Ambient Light Sensor (ALS-PT19) Driver
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_SENSOR_ALS_H
#define __APPS_EXAMPLES_FLIPCLOCK_SENSOR_ALS_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stdbool.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define ALS_ADC_CHANNEL         0
#define ALS_ADC_MAX             4095

#define ALS_BRIGHTNESS_MIN      0
#define ALS_BRIGHTNESS_MAX      100

/****************************************************************************
 * Public Types
 ****************************************************************************/

typedef enum
{
  ALS_MODE_MANUAL = 0,
  ALS_MODE_AUTO,
} als_mode_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void      als_init(void);
void      als_process(void);
void      als_set_mode(als_mode_t mode);
als_mode_t als_get_mode(void);
uint8_t   als_get_level(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_SENSOR_ALS_H */
