/****************************************************************************
 * components/drivers/am_i2c/am_i2c.c
 *
 * ArtinMicro AM I2C API Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>
#include <stdio.h>
#include <nuttx/i2c/i2c_master.h>

#include "am_i2c.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_i2c_open(am_i2c_t *i2c, int bus, uint32_t speed)
{
  char devpath[16];

  if (i2c == NULL)
    {
      return -1;
    }

  snprintf(devpath, sizeof(devpath), "/dev/i2c%d", bus);
  i2c->fd = open(devpath, O_RDWR);
  if (i2c->fd < 0)
    {
      return -1;
    }

  i2c->speed = speed;
  ioctl(i2c->fd, I2CIOC_SET_FREQUENCY, speed);

  return 0;
}

int am_i2c_close(am_i2c_t *i2c)
{
  if (i2c == NULL || i2c->fd < 0)
    {
      return -1;
    }

  close(i2c->fd);
  i2c->fd = -1;

  return 0;
}

int am_i2c_write(am_i2c_t *i2c, uint8_t addr, const uint8_t *data, size_t len)
{
  struct i2c_msg_s msg;
  struct i2c_transfer_s xfer;

  if (i2c == NULL || i2c->fd < 0)
    {
      return -1;
    }

  msg.addr   = addr;
  msg.flags  = 0;
  msg.buffer = (FAR uint8_t *)data;
  msg.length = len;

  xfer.msgc  = 1;
  xfer.msgv  = &msg;

  return ioctl(i2c->fd, I2CIOC_TRANSFER, (unsigned long)(uintptr_t)&xfer);
}

int am_i2c_read(am_i2c_t *i2c, uint8_t addr, uint8_t *data, size_t len)
{
  struct i2c_msg_s msg;
  struct i2c_transfer_s xfer;

  if (i2c == NULL || i2c->fd < 0)
    {
      return -1;
    }

  msg.addr   = addr;
  msg.flags  = I2C_M_READ;
  msg.buffer = data;
  msg.length = len;

  xfer.msgc  = 1;
  xfer.msgv  = &msg;

  return ioctl(i2c->fd, I2CIOC_TRANSFER, (unsigned long)(uintptr_t)&xfer);
}

int am_i2c_write_reg(am_i2c_t *i2c, uint8_t addr, uint8_t reg, const uint8_t *data, size_t len)
{
  struct i2c_msg_s msg[2];
  struct i2c_transfer_s xfer;

  if (i2c == NULL || i2c->fd < 0)
    {
      return -1;
    }

  msg[0].addr   = addr;
  msg[0].flags  = 0;
  msg[0].buffer = &reg;
  msg[0].length = 1;

  msg[1].addr   = addr;
  msg[1].flags  = 0;
  msg[1].buffer = (FAR uint8_t *)data;
  msg[1].length = len;

  xfer.msgc = 2;
  xfer.msgv = msg;

  return ioctl(i2c->fd, I2CIOC_TRANSFER, (unsigned long)(uintptr_t)&xfer);
}

int am_i2c_read_reg(am_i2c_t *i2c, uint8_t addr, uint8_t reg, uint8_t *data, size_t len)
{
  struct i2c_msg_s msg[2];
  struct i2c_transfer_s xfer;

  if (i2c == NULL || i2c->fd < 0)
    {
      return -1;
    }

  msg[0].addr   = addr;
  msg[0].flags  = 0;
  msg[0].buffer = &reg;
  msg[0].length = 1;

  msg[1].addr   = addr;
  msg[1].flags  = I2C_M_READ;
  msg[1].buffer = data;
  msg[1].length = len;

  xfer.msgc = 2;
  xfer.msgv = msg;

  return ioctl(i2c->fd, I2CIOC_TRANSFER, (unsigned long)(uintptr_t)&xfer);
}
