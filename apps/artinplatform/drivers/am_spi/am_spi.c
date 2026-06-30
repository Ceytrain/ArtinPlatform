/****************************************************************************
 * components/drivers/am_spi/am_spi.c
 *
 * ArtinMicro AM SPI API Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>
#include <stdio.h>
#include <nuttx/spi/spi.h>

#include "am_spi.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_spi_open(am_spi_t *spi, int bus, uint32_t speed, int mode, int bits)
{
  char devpath[16];

  if (spi == NULL)
    {
      return -1;
    }

  snprintf(devpath, sizeof(devpath), "/dev/spi%d", bus);
  spi->fd = open(devpath, O_RDWR);
  if (spi->fd < 0)
    {
      return -1;
    }

  spi->speed = speed;
  spi->mode  = mode;
  spi->bits  = bits;

  ioctl(spi->fd, SPIIOC_SETFREQUENCY, speed);
  ioctl(spi->fd, SPIIOC_SETMODE, mode);
  ioctl(spi->fd, SPIIOC_SETBITS, bits);

  return 0;
}

int am_spi_close(am_spi_t *spi)
{
  if (spi == NULL || spi->fd < 0)
    {
      return -1;
    }

  close(spi->fd);
  spi->fd = -1;

  return 0;
}

int am_spi_transfer(am_spi_t *spi, const uint8_t *tx, uint8_t *rx, size_t len)
{
  struct spi_trans_s trans;

  if (spi == NULL || spi->fd < 0)
    {
      return -1;
    }

  memset(&trans, 0, sizeof(trans));
  trans.deselect = true;
  trans.nwords   = len;
  trans.txbuf    = (FAR const void *)tx;
  trans.rxbuf    = (FAR void *)rx;

  return ioctl(spi->fd, SPIIOC_EXCHANGE, (unsigned long)(uintptr_t)&trans);
}

int am_spi_write(am_spi_t *spi, const uint8_t *tx, size_t len)
{
  return am_spi_transfer(spi, tx, NULL, len);
}

int am_spi_read(am_spi_t *spi, uint8_t *rx, size_t len)
{
  return am_spi_transfer(spi, NULL, rx, len);
}
