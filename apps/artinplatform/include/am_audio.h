/****************************************************************************
 * components/drivers/include/am_audio.h
 *
 * ArtinMicro AM Audio API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_AUDIO_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_AUDIO_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_AUDIO_RATE_8K        8000
#define AM_AUDIO_RATE_16K       16000
#define AM_AUDIO_RATE_44K       44100
#define AM_AUDIO_RATE_48K       48000

#define AM_AUDIO_FORMAT_PCM16   0x01

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int      fd;         /* Audio device file descriptor */
  uint32_t sample_rate;
  uint8_t  channels;
  uint8_t  format;
} am_audio_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_audio_open(am_audio_t *audio, const char *devpath, uint32_t rate, uint8_t ch);
int am_audio_close(am_audio_t *audio);
int am_audio_write(am_audio_t *audio, const int16_t *data, size_t frames);
int am_audio_read(am_audio_t *audio, int16_t *data, size_t frames);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_AUDIO_H */
