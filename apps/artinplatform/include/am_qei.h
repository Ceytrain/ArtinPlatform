/****************************************************************************
 * components/drivers/include/am_qei.h
 *
 * ArtinMicro AM Quadrature Encoder API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_QEI_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_QEI_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int fd;  /* QEI device file descriptor */
} am_qei_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_qei_open(am_qei_t *qei, int dev);
int am_qei_close(am_qei_t *qei);
int am_qei_read(am_qei_t *qei, int32_t *position);
int am_qei_reset(am_qei_t *qei);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_QEI_H */
