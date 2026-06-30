/****************************************************************************
 * components/drivers/am_audio/am_audio.c
 *
 * ArtinMicro AM Audio API Implementation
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
#include <nuttx/audio/audio.h>

#include "am_audio.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_audio_open(am_audio_t *audio, const char *devpath, uint32_t rate, uint8_t ch)
{
  if (audio == NULL || devpath == NULL)
    {
      return -1;
    }

  audio->fd = open(devpath, O_RDWR);
  if (audio->fd < 0)
    {
      return -1;
    }

  audio->sample_rate = rate;
  audio->channels = ch;
  audio->format = AM_AUDIO_FORMAT_PCM16;

  /* TODO: Configure audio parameters via ioctl */

  return 0;
}

int am_audio_close(am_audio_t *audio)
{
  if (audio == NULL || audio->fd < 0)
    {
      return -1;
    }

  close(audio->fd);
  audio->fd = -1;

  return 0;
}

int am_audio_write(am_audio_t *audio, const int16_t *data, size_t frames)
{
  if (audio == NULL || audio->fd < 0)
    {
      return -1;
    }

  return write(audio->fd, data, frames * audio->channels * sizeof(int16_t));
}

int am_audio_read(am_audio_t *audio, int16_t *data, size_t frames)
{
  if (audio == NULL || audio->fd < 0)
    {
      return -1;
    }

  return read(audio->fd, data, frames * audio->channels * sizeof(int16_t));
}
