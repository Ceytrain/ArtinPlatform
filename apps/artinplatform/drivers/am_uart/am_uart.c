/****************************************************************************
 * components/drivers/am_uart/am_uart.c
 *
 * ArtinMicro AM UART API Implementation
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>

#include "am_uart.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int am_uart_open(am_uart_t *uart, const char *devpath, uint32_t baudrate)
{
  struct termios tio;

  if (uart == NULL || devpath == NULL)
    {
      return -1;
    }

  uart->fd = open(devpath, O_RDWR | O_NOCTTY);
  if (uart->fd < 0)
    {
      return -1;
    }

  uart->baudrate = baudrate;

  memset(&tio, 0, sizeof(tio));
  tio.c_cflag = CS8 | CREAD | CLOCAL;
  tio.c_cc[VMIN]  = 1;
  tio.c_cc[VTIME] = 0;

  cfsetspeed(&tio, baudrate);
  tcsetattr(uart->fd, TCSANOW, &tio);

  return 0;
}

int am_uart_close(am_uart_t *uart)
{
  if (uart == NULL || uart->fd < 0)
    {
      return -1;
    }

  close(uart->fd);
  uart->fd = -1;

  return 0;
}

int am_uart_write(am_uart_t *uart, const uint8_t *data, size_t len)
{
  if (uart == NULL || uart->fd < 0)
    {
      return -1;
    }

  return write(uart->fd, data, len);
}

int am_uart_read(am_uart_t *uart, uint8_t *data, size_t len, int timeout_ms)
{
  if (uart == NULL || uart->fd < 0)
    {
      return -1;
    }

  return read(uart->fd, data, len);
}
