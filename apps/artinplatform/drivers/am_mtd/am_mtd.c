/****************************************************************************
 * components/drivers/am_mtd/am_mtd.c
 *
 * ArtinMicro AM MTD (Flash) API Implementation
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
#include <nuttx/mtd/mtd.h>

#include "am_mtd.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_mtd_open(am_mtd_t *mtd, const char *devpath)
{
  if (mtd == NULL || devpath == NULL)
    {
      return -1;
    }

  mtd->fd = open(devpath, O_RDWR);
  if (mtd->fd < 0)
    {
      return -1;
    }

  /* Get MTD geometry */
  struct mtd_geometry_s geo;
  if (ioctl(mtd->fd, MTDIOC_GEOMETRY, (unsigned long)(uintptr_t)&geo) >= 0)
    {
      mtd->block_size = geo.erasesize;
      mtd->total_size = geo.erasesize * geo.neraseblocks;
    }

  return 0;
}

int am_mtd_close(am_mtd_t *mtd)
{
  if (mtd == NULL || mtd->fd < 0)
    {
      return -1;
    }

  close(mtd->fd);
  mtd->fd = -1;

  return 0;
}

int am_mtd_read(am_mtd_t *mtd, uint32_t offset, uint8_t *buf, size_t len)
{
  if (mtd == NULL || mtd->fd < 0)
    {
      return -1;
    }

  lseek(mtd->fd, offset, SEEK_SET);
  return read(mtd->fd, buf, len);
}

int am_mtd_write(am_mtd_t *mtd, uint32_t offset, const uint8_t *buf, size_t len)
{
  if (mtd == NULL || mtd->fd < 0)
    {
      return -1;
    }

  lseek(mtd->fd, offset, SEEK_SET);
  return write(mtd->fd, buf, len);
}

int am_mtd_erase(am_mtd_t *mtd, uint32_t offset, size_t len)
{
  struct mtd_erase_s erase;

  if (mtd == NULL || mtd->fd < 0)
    {
      return -1;
    }

  erase.startblock = offset / mtd->block_size;
  erase.nblocks = len / mtd->block_size;

  return ioctl(mtd->fd, MTDIOC_ERASE, (unsigned long)(uintptr_t)&erase);
}
