/****************************************************************************
 * apps/examples/flipclock/sensor/cht20.h
 *
 * CHT20 Temperature/Humidity Sensor Driver (I2C)
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_SENSOR_CHT20_H
#define __APPS_EXAMPLES_FLIPCLOCK_SENSOR_CHT20_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define CHT20_I2C_ADDR          0x38

#define CHT20_CMD_STATUS        0x71
#define CHT20_CMD_INIT          0xBE
#define CHT20_CMD_TRIGGER       0xAC
#define CHT20_CMD_TRIGGER_P1    0x33
#define CHT20_CMD_TRIGGER_P2    0x00

#define CHT20_STATUS_BUSY       0x80
#define CHT20_STATUS_CALIBRATED 0x18

#define CHT20_OK                0
#define CHT20_ERR_NACK          1
#define CHT20_ERR_BUSY          2
#define CHT20_ERR_CRC           3
#define CHT20_ERR_TIMEOUT       4

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

uint8_t cht20_init(void);
uint8_t cht20_read(float *temperature, float *humidity);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_SENSOR_CHT20_H */
