/****************************************************************************
 * components/drivers/include/am_spi.h
 *
 * ArtinMicro AM SPI API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_SPI_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_SPI_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* SPI mode definitions */

#define AM_SPI_MODE0            0  /* CPOL=0, CPHA=0 */
#define AM_SPI_MODE1            1  /* CPOL=0, CPHA=1 */
#define AM_SPI_MODE2            2  /* CPOL=1, CPHA=0 */
#define AM_SPI_MODE3            3  /* CPOL=1, CPHA=1 */

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int      fd;      /* SPI device file descriptor */
  uint32_t speed;   /* Clock speed in Hz */
  uint8_t  mode;    /* AM_SPI_MODEx */
  uint8_t  bits;    /* Data bits (8 or 16) */
} am_spi_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_spi_open(am_spi_t *spi, int bus, uint32_t speed, int mode, int bits);
int am_spi_close(am_spi_t *spi);
int am_spi_transfer(am_spi_t *spi, const uint8_t *tx, uint8_t *rx, size_t len);
int am_spi_write(am_spi_t *spi, const uint8_t *tx, size_t len);
int am_spi_read(am_spi_t *spi, uint8_t *rx, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_SPI_H */
