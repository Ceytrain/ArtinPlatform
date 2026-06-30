/****************************************************************************
 * components/drivers/include/am_mtd.h
 *
 * ArtinMicro AM MTD (Flash) API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_MTD_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_MTD_H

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
  int       fd;          /* MTD device file descriptor */
  uint32_t  block_size;  /* Erase block size */
  uint32_t  total_size;  /* Total flash size */
} am_mtd_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_mtd_open(am_mtd_t *mtd, const char *devpath);
int am_mtd_close(am_mtd_t *mtd);
int am_mtd_read(am_mtd_t *mtd, uint32_t offset, uint8_t *buf, size_t len);
int am_mtd_write(am_mtd_t *mtd, uint32_t offset, const uint8_t *buf, size_t len);
int am_mtd_erase(am_mtd_t *mtd, uint32_t offset, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_MTD_H */
