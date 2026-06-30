/****************************************************************************
 * components/drivers/am_sensor/am_sensor.c
 *
 * ArtinMicro AM Sensor API Implementation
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
#include <string.h>
#include <nuttx/sensors/sensor.h>

#include "am_sensor.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_sensor_open(const char *devpath)
{
  if (devpath == NULL)
    {
      return -1;
    }

  return open(devpath, O_RDONLY | O_NONBLOCK);
}

int am_sensor_close(int fd)
{
  if (fd < 0)
    {
      return -1;
    }

  return close(fd);
}

int am_sensor_read(int fd, am_sensor_data_t *data)
{
  struct sensor_event_s event;
  int ret;

  if (fd < 0 || data == NULL)
    {
      return -1;
    }

  ret = read(fd, &event, sizeof(event));
  if (ret < 0)
    {
      return -1;
    }

  data->timestamp = event.timestamp;
  memcpy(data->value, event.xyz, sizeof(float) * 3);

  return 0;
}

int am_sensor_set_interval(int fd, uint32_t interval_ms)
{
  if (fd < 0)
    {
      return -1;
    }

  return ioctl(fd, SNIOC_SET_INTERVAL, interval_ms);
}
