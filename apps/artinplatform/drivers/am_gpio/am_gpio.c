/****************************************************************************
 * components/drivers/am_gpio/am_gpio.c
 *
 * ArtinMicro AM GPIO API Implementation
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
#include <nuttx/ioexpander/gpio.h>

#include "am_gpio.h"

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static int gpio_dev_open(int pin)
{
  char devpath[16];
  int port = AM_GPIO_PORT(pin);
  int fd;

  snprintf(devpath, sizeof(devpath), "/dev/gpio%d", port);
  fd = open(devpath, O_RDWR);

  return fd;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_gpio_config(int pin, int mode, int pull)
{
  /* TODO: Implement using NuttX GPIO config ioctl when available */

  return 0;
}

int am_gpio_write(int pin, int value)
{
  int fd;
  int ret;

  fd = gpio_dev_open(pin);
  if (fd < 0)
    {
      return -1;
    }

  ret = ioctl(fd, GPIOC_WRITE, (unsigned long)(uintptr_t)&value);
  close(fd);

  return ret;
}

int am_gpio_read(int pin)
{
  int fd;
  int value = 0;
  int ret;

  fd = gpio_dev_open(pin);
  if (fd < 0)
    {
      return -1;
    }

  ret = ioctl(fd, GPIOC_READ, (unsigned long)(uintptr_t)&value);
  close(fd);

  if (ret < 0)
    {
      return -1;
    }

  return value;
}

int am_gpio_toggle(int pin)
{
  int value;

  value = am_gpio_read(pin);
  if (value < 0)
    {
      return -1;
    }

  return am_gpio_write(pin, !value);
}
