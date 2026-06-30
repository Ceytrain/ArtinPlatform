/****************************************************************************
 * components/drivers/include/am_crypto.h
 *
 * ArtinMicro AM Crypto API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_CRYPTO_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_CRYPTO_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_CRYPTO_ALGO_AES128   0x01
#define AM_CRYPTO_ALGO_AES256   0x02
#define AM_CRYPTO_ALGO_SHA256   0x03
#define AM_CRYPTO_ALGO_HMAC     0x04

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_crypto_open(void);
int am_crypto_close(int fd);
int am_crypto_aes_encrypt(int fd, const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len);
int am_crypto_aes_decrypt(int fd, const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len);
int am_crypto_sha256(int fd, const uint8_t *data, size_t len, uint8_t *hash);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_CRYPTO_H */
