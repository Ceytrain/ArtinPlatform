/****************************************************************************
 * components/drivers/include/am_uart.h
 *
 * ArtinMicro AM UART API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_UART_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_UART_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int      fd;       /* UART device file descriptor */
  uint32_t baudrate; /* Baud rate */
} am_uart_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_uart_open(am_uart_t *uart, const char *devpath, uint32_t baudrate);
int am_uart_close(am_uart_t *uart);
int am_uart_write(am_uart_t *uart, const uint8_t *data, size_t len);
int am_uart_read(am_uart_t *uart, uint8_t *data, size_t len, int timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_UART_H */
