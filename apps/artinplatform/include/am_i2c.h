/****************************************************************************
 * components/drivers/include/am_i2c.h
 *
 * ArtinMicro AM I2C API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_I2C_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_I2C_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int      fd;      /* I2C device file descriptor */
  uint32_t speed;   /* Clock speed in Hz */
} am_i2c_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_i2c_open(am_i2c_t *i2c, int bus, uint32_t speed);
int am_i2c_close(am_i2c_t *i2c);
int am_i2c_write(am_i2c_t *i2c, uint8_t addr, const uint8_t *data, size_t len);
int am_i2c_read(am_i2c_t *i2c, uint8_t addr, uint8_t *data, size_t len);
int am_i2c_write_reg(am_i2c_t *i2c, uint8_t addr, uint8_t reg, const uint8_t *data, size_t len);
int am_i2c_read_reg(am_i2c_t *i2c, uint8_t addr, uint8_t reg, uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_I2C_H */
