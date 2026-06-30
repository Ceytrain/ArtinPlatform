/****************************************************************************
 * components/utils/am_crc/include/am_crc.h
 *
 * ArtinMicro CRC Calculator
 *
 ****************************************************************************/

#ifndef __COMPONENTS_UTILS_AM_CRC_INCLUDE_AM_CRC_H
#define __COMPONENTS_UTILS_AM_CRC_INCLUDE_AM_CRC_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: am_crc8
 *
 * Description:
 *   Calculate CRC-8 checksum.
 *
 ****************************************************************************/

uint8_t am_crc8(const uint8_t *data, size_t len);

/****************************************************************************
 * Name: am_crc16
 *
 * Description:
 *   Calculate CRC-16 (CCITT) checksum.
 *
 ****************************************************************************/

uint16_t am_crc16(const uint8_t *data, size_t len);

/****************************************************************************
 * Name: am_crc32
 *
 * Description:
 *   Calculate CRC-32 checksum.
 *
 ****************************************************************************/

uint32_t am_crc32(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_UTILS_AM_CRC_INCLUDE_AM_CRC_H */
