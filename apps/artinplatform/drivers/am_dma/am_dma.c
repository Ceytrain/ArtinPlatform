/****************************************************************************
 * components/drivers/am_dma/am_dma.c
 *
 * ArtinMicro AM DMA API Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdio.h>
#include <nuttx/dma/dma.h>

#include "am_dma.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_dma_open(am_dma_t *dma, int dev, uint8_t channel)
{
  char devpath[16];

  if (dma == NULL)
    {
      return -1;
    }

  snprintf(devpath, sizeof(devpath), "/dev/dma%d", dev);
  dma->fd = open(devpath, O_RDWR);
  if (dma->fd < 0)
    {
      return -1;
    }

  dma->channel = channel;

  return 0;
}

int am_dma_close(am_dma_t *dma)
{
  if (dma == NULL || dma->fd < 0)
    {
      return -1;
    }

  close(dma->fd);
  dma->fd = -1;

  return 0;
}

int am_dma_transfer(am_dma_t *dma, void *dst, const void *src, size_t len,
                    uint8_t dir, am_dma_callback_t cb, void *arg)
{
  /* TODO: Implement DMA transfer using NuttX DMA ioctl */
  return 0;
}
