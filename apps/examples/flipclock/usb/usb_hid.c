#include "usb_hid.h"
#include <string.h>
#include "segger_rtt.h"

#define HID_MAX_MPS  64

static usb_hid_rx_cb_t g_rx_callback;
static volatile bool   g_configured;

void usb_hid_init(void)
{
    g_rx_callback = NULL;
    g_configured = false;

    Segger_RTT_printf(0, "[USB] HID init\n");

    /* TODO: register USB HID device with NuttX USB device stack
     *
     * - Register HID report descriptor (custom vendor page 0xFF00)
     * - Configure endpoints (IN 0x81, OUT 0x02)
     * - Set up OUT endpoint read for incoming data
     * - On USBD_EVENT_CONFIGURED: set g_configured = true
     * - On USBD_EVENT_RESET: set g_configured = false
     */
}

int usb_hid_send(const uint8_t *data, uint32_t len)
{
    if (!g_configured) {
        return -1;
    }

    if (len > HID_MAX_MPS) {
        len = HID_MAX_MPS;
    }

    /* TODO: submit USB IN transfer
     *
     * - Copy data to aligned send buffer
     * - Call usbd_ep_start_write(busid, 0x81, buf, len)
     * - Return 0 on success, -1 on failure
     */

    (void)data;
    return 0;
}

void usb_hid_register_rx_callback(usb_hid_rx_cb_t cb)
{
    g_rx_callback = cb;
}
