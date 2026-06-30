/****************************************************************************
 * components/drivers/am_led/am_led.c
 *
 * ArtinMicro AM LED API Implementation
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
#include <nuttx/leds/userled.h>

#include "am_led.h"

/****************************************************************************
 * Private Data ****************************************************************************/

static int g_led_fd = -1;

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_led_set(uint8_t led, bool on)
{
  struct ledioctl_arg_s arg;

  if (g_led_fd < 0)
    {
      g_led_fd = open("/dev/userleds", O_RDWR);
      if (g_led_fd < 0)
        {
          return -1;
        }
    }

  arg.led = led;
  arg.on = on;

  return ioctl(g_led_fd, ULEDIOC_SETLED, (unsigned long)(uintptr_t)&arg);
}

int am_led_toggle(uint8_t led)
{
  struct ledioctl_arg_s arg;

  if (g_led_fd < 0)
    {
      g_led_fd = open("/dev/userleds", O_RDWR);
      if (g_led_fd < 0)
        {
          return -1;
        }
    }

  arg.led = led;
  arg.on = !arg.on;

  return ioctl(g_led_fd, ULEDIOC_SETLED, (unsigned long)(uintptr_t)&arg);
}
