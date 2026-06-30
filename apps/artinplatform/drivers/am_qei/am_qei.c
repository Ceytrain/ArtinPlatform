/****************************************************************************
 * components/drivers/am_qei/am_qei.c
 *
 * ArtinMicro AM Quadrature Encoder API Implementation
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
#include <nuttx/sensors/qencoder.h>

#include "am_qei.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_qei_open(am_qei_t *qei, int dev)
{
  char devpath[16];

  if (qei == NULL)
    {
      return -1;
    }

  snprintf(devpath, sizeof(devpath), "/dev/qe%d", dev);
  qei->fd = open(devpath, O_RDWR);
  if (qei->fd < 0)
    {
      return -1;
    }

  return 0;
}

int am_qei_close(am_qei_t *qei)
{
  if (qei == NULL || qei->fd < 0)
    {
      return -1;
    }

  close(qei->fd);
  qei->fd = -1;

  return 0;
}

int am_qei_read(am_qei_t *qei, int32_t *position)
{
  if (qei == NULL || qei->fd < 0 || position == NULL)
    {
      return -1;
    }

  return ioctl(qei->fd, QEIOC_POSITION, (unsigned long)(uintptr_t)position);
}

int am_qei_reset(am_qei_t *qei)
{
  if (qei == NULL || qei->fd < 0)
    {
      return -1;
    }

  return ioctl(qei->fd, QEIOC_RESET, 0);
}
