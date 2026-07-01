/****************************************************************************
 * apps/examples/flipclock/sensor/temp_humi.h
 *
 * Temperature/Humidity Module Wrapper for FlipClock
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_SENSOR_TEMP_HUMI_H
#define __APPS_EXAMPLES_FLIPCLOCK_SENSOR_TEMP_HUMI_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stdbool.h>

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void    temp_humi_init(void);
void    temp_humi_process(void);
float   temp_humi_get_temperature(void);
float   temp_humi_get_humidity(void);
bool    temp_humi_is_connected(void);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_SENSOR_TEMP_HUMI_H */
