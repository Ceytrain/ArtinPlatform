/****************************************************************************
 * components/drivers/include/am_dma.h
 *
 * ArtinMicro AM DMA API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_DMA_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_DMA_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_DMA_DIR_PERIPH_TO_MEM  0x00
#define AM_DMA_DIR_MEM_TO_PERIPH  0x01
#define AM_DMA_DIR_MEM_TO_MEM     0x02

/****************************************************************************
 * Public Types ****************************************************************************/

typedef void (*am_dma_callback_t)(void *arg, int status);

typedef struct
{
  int      fd;         /* DMA device file descriptor */
  uint8_t  channel;    /* DMA channel */
} am_dma_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_dma_open(am_dma_t *dma, int dev, uint8_t channel);
int am_dma_close(am_dma_t *dma);
int am_dma_transfer(am_dma_t *dma, void *dst, const void *src, size_t len,
                    uint8_t dir, am_dma_callback_t cb, void *arg);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_DMA_H */
