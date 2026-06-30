/****************************************************************************
 * components/drivers/am_input/am_input.c
 *
 * ArtinMicro AM Input API Implementation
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
#include <poll.h>
#include <nuttx/input/buttons.h>

#include "am_input.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_input_open(const char *devpath)
{
  if (devpath == NULL)
    {
      return -1;
    }

  return open(devpath, O_RDONLY | O_NONBLOCK);
}

int am_input_close(int fd)
{
  if (fd < 0)
    {
      return -1;
    }

  return close(fd);
}

int am_input_read(int fd, uint8_t *btn, uint8_t *state, int timeout_ms)
{
  struct pollfd pfd;
  struct btn_ioctl_report_s report;
  int ret;

  if (fd < 0 || btn == NULL || state == NULL)
    {
      return -1;
    }

  pfd.fd = fd;
  pfd.events = POLLIN;

  ret = poll(&pfd, 1, timeout_ms);
  if (ret <= 0)
    {
      return ret;
    }

  ret = ioctl(fd, BTNIOC_POLLEVENT, (unsigned long)(uintptr_t)&report);
  if (ret < 0)
    {
      return -1;
    }

  *btn = report.id;
  *state = (report.press) ? AM_INPUT_BTN_PRESS : AM_INPUT_BTN_RELEASE;

  return 0;
}

int am_input_register_callback(am_input_callback_t callback, void *arg)
{
  /* TODO: Implement callback registration */
  return 0;
}
