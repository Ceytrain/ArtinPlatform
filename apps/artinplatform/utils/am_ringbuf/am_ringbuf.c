/****************************************************************************
 * components/utils/am_ringbuf/am_ringbuf.c
 *
 * ArtinMicro Ring Buffer Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <string.h>

#include "am_ringbuf.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: am_ringbuf_init
 ****************************************************************************/

int am_ringbuf_init(am_ringbuf_t *rb, uint8_t *buf, uint32_t size)
{
  if (rb == NULL || buf == NULL || size == 0)
    {
      return -1;
    }

  rb->buffer = buf;
  rb->size   = size;
  rb->head   = 0;
  rb->tail   = 0;
  rb->count  = 0;

  return 0;
}

/****************************************************************************
 * Name: am_ringbuf_reset
 ****************************************************************************/

void am_ringbuf_reset(am_ringbuf_t *rb)
{
  rb->head  = 0;
  rb->tail  = 0;
  rb->count = 0;
}

/****************************************************************************
 * Name: am_ringbuf_put
 ****************************************************************************/

uint32_t am_ringbuf_put(am_ringbuf_t *rb, const uint8_t *data, uint32_t len)
{
  uint32_t written = 0;
  uint32_t space;
  uint32_t to_copy;

  space = rb->size - rb->count;
  if (len > space)
    {
      len = space;
    }

  while (written < len)
    {
      to_copy = rb->size - rb->tail;
      if (to_copy > len - written)
        {
          to_copy = len - written;
        }

      memcpy(&rb->buffer[rb->tail], &data[written], to_copy);
      written += to_copy;
      rb->tail = (rb->tail + to_copy) % rb->size;
    }

  rb->count += written;

  return written;
}

/****************************************************************************
 * Name: am_ringbuf_get
 ****************************************************************************/

uint32_t am_ringbuf_get(am_ringbuf_t *rb, uint8_t *data, uint32_t len)
{
  uint32_t read = 0;
  uint32_t to_copy;

  if (len > rb->count)
    {
      len = rb->count;
    }

  while (read < len)
    {
      to_copy = rb->size - rb->head;
      if (to_copy > len - read)
        {
          to_copy = len - read;
        }

      memcpy(&data[read], &rb->buffer[rb->head], to_copy);
      read += to_copy;
      rb->head = (rb->head + to_copy) % rb->size;
    }

  rb->count -= read;

  return read;
}

/****************************************************************************
 * Name: am_ringbuf_available
 ****************************************************************************/

uint32_t am_ringbuf_available(const am_ringbuf_t *rb)
{
  return rb->count;
}

/****************************************************************************
 * Name: am_ringbuf_space
 ****************************************************************************/

uint32_t am_ringbuf_space(const am_ringbuf_t *rb)
{
  return rb->size - rb->count;
}

/****************************************************************************
 * Name: am_ringbuf_empty
 ****************************************************************************/

bool am_ringbuf_empty(const am_ringbuf_t *rb)
{
  return rb->count == 0;
}

/****************************************************************************
 * Name: am_ringbuf_full
 ****************************************************************************/

bool am_ringbuf_full(const am_ringbuf_t *rb)
{
  return rb->count >= rb->size;
}
