#ifndef __USB_HID_H__
#define __USB_HID_H__

#include <stdint.h>
#include <stdbool.h>

typedef void (*usb_hid_rx_cb_t)(const uint8_t *data, uint32_t len);

void usb_hid_init(void);

int usb_hid_send(const uint8_t *data, uint32_t len);

void usb_hid_register_rx_callback(usb_hid_rx_cb_t cb);

#endif /* __USB_HID_H__ */
