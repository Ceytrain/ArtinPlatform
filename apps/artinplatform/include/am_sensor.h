/****************************************************************************
 * components/drivers/include/am_sensor.h
 *
 * ArtinMicro AM Sensor API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_SENSOR_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_SENSOR_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stdbool.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_SENSOR_TYPE_ACCEL    0x01
#define AM_SENSOR_TYPE_GYRO     0x02
#define AM_SENSOR_TYPE_MAG      0x03
#define AM_SENSOR_TYPE_TEMP     0x04
#define AM_SENSOR_TYPE_HUMIDITY 0x05
#define AM_SENSOR_TYPE_PRESSURE 0x06
#define AM_SENSOR_TYPE_LIGHT    0x07
#define AM_SENSOR_TYPE_PROXIMITY 0x08

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  uint8_t  type;       /* AM_SENSOR_TYPE_* */
  float    value[3];   /* Sensor data (x, y, z or single value) */
  uint64_t timestamp;  /* Timestamp in microseconds */
} am_sensor_data_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_sensor_open(const char *devpath);
int am_sensor_close(int fd);
int am_sensor_read(int fd, am_sensor_data_t *data);
int am_sensor_set_interval(int fd, uint32_t interval_ms);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_SENSOR_H */
