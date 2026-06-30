/****************************************************************************
 * components/drivers/am_crypto/am_crypto.c
 *
 * ArtinMicro AM Crypto API Implementation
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
#include <nuttx/crypto/crypto.h>

#include "am_crypto.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_crypto_open(void)
{
  return open("/dev/crypto", O_RDWR);
}

int am_crypto_close(int fd)
{
  if (fd < 0)
    {
      return -1;
    }

  return close(fd);
}

int am_crypto_aes_encrypt(int fd, const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len)
{
  /* TODO: Implement AES encryption using NuttX crypto ioctl */
  return 0;
}

int am_crypto_aes_decrypt(int fd, const uint8_t *key, const uint8_t *in, uint8_t *out, size_t len)
{
  /* TODO: Implement AES decryption using NuttX crypto ioctl */
  return 0;
}

int am_crypto_sha256(int fd, const uint8_t *data, size_t len, uint8_t *hash)
{
  /* TODO: Implement SHA256 using NuttX crypto ioctl */
  return 0;
}
