/****************************************************************************
 * components/drivers/include/am_dac.h
 *
 * ArtinMicro AM DAC API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_DAC_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_DAC_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int      fd;        /* DAC device file descriptor */
  uint8_t  channel;   /* DAC channel */
} am_dac_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_dac_open(am_dac_t *dac, int dev, uint8_t channel);
int am_dac_close(am_dac_t *dac);
int am_dac_write(am_dac_t *dac, uint16_t value);
int am_dac_write_voltage(am_dac_t *dac, uint32_t mv);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_DAC_H */
