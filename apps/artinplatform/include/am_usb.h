/****************************************************************************
 * components/drivers/include/am_usb.h
 *
 * ArtinMicro AM USB API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_USB_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_USB_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_usb_cdc_open(void);
int am_usb_cdc_close(int fd);
int am_usb_cdc_write(int fd, const uint8_t *data, size_t len);
int am_usb_cdc_read(int fd, uint8_t *data, size_t len, int timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_USB_H */
