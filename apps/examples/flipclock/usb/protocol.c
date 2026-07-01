#include "protocol.h"
#include "usb_hid.h"
#include <nuttx/clock.h>
#include <string.h>
#include <stdio.h>
#include "segger_rtt.h"

static const char *cmd_name(uint8_t cmd)
{
    switch (cmd) {
    case CMD_DOWNLOAD_START:  return "DL_START";
    case CMD_DOWNLOAD_DATA:   return "DL_DATA";
    case CMD_DOWNLOAD_END:    return "DL_END";
    case CMD_QUERY_STATUS:    return "QUERY";
    case CMD_SET_TIME:        return "SET_TIME";
    case CMD_REBOOT:          return "REBOOT";
    case CMD_ABORT:           return "ABORT";
    case CMD_LIST_DIR:        return "LIST_DIR";
    case CMD_SET_SYSTEM_DATA: return "SYS_DATA";
    default:                  return "???";
    }
}

static uint8_t  ring_buf[PROTO_RING_SIZE];
static volatile uint16_t ring_head;
static volatile uint16_t ring_tail;

#define PROTO_HOST_ACTIVE_MS  5000
static uint32_t g_last_cmd_tick;

static uint8_t  frame_buf[PROTO_FRAME_MAX];
static uint8_t  frame_len;
static enum {
    STATE_SYNC,
    STATE_COLLECT,
} parse_state;

static uint32_t get_tick_ms(void)
{
    struct timespec ts;
    clock_systime_timespec(&ts);
    return (uint32_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

static void protocol_hid_rx(const uint8_t *data, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        uint16_t next = (ring_head + 1) % PROTO_RING_SIZE;
        if (next != ring_tail) {
            ring_buf[ring_head] = data[i];
            ring_head = next;
        }
    }
}

static bool ring_read(uint8_t *out)
{
    if (ring_head == ring_tail)
        return false;
    *out = ring_buf[ring_tail];
    ring_tail = (ring_tail + 1) % PROTO_RING_SIZE;
    return true;
}

static void send_frame(uint8_t cmd_id, uint8_t seq,
                        const uint8_t *payload, uint8_t payload_len)
{
    uint8_t buf[PROTO_FRAME_MAX];
    uint8_t idx = 0;

    if (payload_len > PROTO_MAX_PAYLOAD)
        payload_len = PROTO_MAX_PAYLOAD;

    buf[idx++] = PROTO_SYNC;
    buf[idx++] = cmd_id;
    buf[idx++] = seq;
    buf[idx++] = 0;          /* flags */
    buf[idx++] = payload_len;
    buf[idx++] = 0;          /* rsv */
    buf[idx++] = 0;          /* rsv */

    if (payload && payload_len > 0) {
        memcpy(&buf[idx], payload, payload_len);
        idx += payload_len;
    }

    int ret = usb_hid_send(buf, idx);
    if (ret != 0) {
        Segger_RTT_printf(0, "[PROTO] send failed cmd=0x%02x (%d)\n",
                          cmd_id, ret);
    }
}

static void handle_download_start(const uint8_t *payload, uint8_t len,
                                  uint8_t seq)
{
    if (len < 5) {
        uint8_t err = ERR_INVALID_PARAM;
        send_frame(RSP_ERROR, seq, &err, 1);
        return;
    }

    uint8_t path_len = payload[0];
    if (path_len == 0 || path_len > 60 || 1 + path_len + 4 > len) {
        uint8_t err = ERR_INVALID_PARAM;
        send_frame(RSP_ERROR, seq, &err, 1);
        return;
    }

    char path[64];
    memcpy(path, &payload[1], path_len);
    path[path_len] = '\0';

    uint32_t total_size = (uint32_t)payload[1 + path_len]
                        | ((uint32_t)payload[2 + path_len] << 8)
                        | ((uint32_t)payload[3 + path_len] << 16)
                        | ((uint32_t)payload[4 + path_len] << 24);

    Segger_RTT_printf(0, "[PROTO] DL_START path=%s size=%lu\n",
                      path, (unsigned long)total_size);

    /* TODO: call download_start(path, total_size) */
    send_frame(RSP_OK, seq, NULL, 0);
}

static void handle_download_data(const uint8_t *payload, uint8_t len,
                                 uint8_t seq)
{
    if (len < 1) {
        uint8_t err = ERR_INVALID_PARAM;
        send_frame(RSP_ERROR, seq, &err, 1);
        return;
    }

    uint8_t flags = payload[0];
    (void)flags;

    Segger_RTT_printf(0, "[PROTO] DL_DATA len=%d\n", len);

    /* TODO: call download_feed(offset, data, data_len) */
}

static void handle_download_end(const uint8_t *payload, uint8_t len,
                                uint8_t seq)
{
    if (len < 4) {
        uint8_t err = ERR_INVALID_PARAM;
        send_frame(RSP_ERROR, seq, &err, 1);
        return;
    }

    uint32_t expected_crc32 = (uint32_t)payload[0]
                            | ((uint32_t)payload[1] << 8)
                            | ((uint32_t)payload[2] << 16)
                            | ((uint32_t)payload[3] << 24);

    Segger_RTT_printf(0, "[PROTO] DL_END crc=0x%08lx\n",
                      (unsigned long)expected_crc32);

    /* TODO: call download_finish(expected_crc32) */
    send_frame(RSP_OK, seq, NULL, 0);
}

static void handle_query_status(const uint8_t *payload, uint8_t len,
                                uint8_t seq)
{
    (void)payload;
    (void)len;

    uint8_t status[11];
    memset(status, 0, sizeof(status));

    /* TODO: call download_get_status(status) */
    send_frame(RSP_STATUS, seq, status, sizeof(status));
}

static void handle_set_time(const uint8_t *payload, uint8_t len, uint8_t seq)
{
    if (len < 8) {
        uint8_t err = ERR_INVALID_PARAM;
        send_frame(RSP_ERROR, seq, &err, 1);
        return;
    }

    uint64_t stamp = (uint64_t)payload[0]
                   | ((uint64_t)payload[1] << 8)
                   | ((uint64_t)payload[2] << 16)
                   | ((uint64_t)payload[3] << 24)
                   | ((uint64_t)payload[4] << 32)
                   | ((uint64_t)payload[5] << 40)
                   | ((uint64_t)payload[6] << 48)
                   | ((uint64_t)payload[7] << 56);

    Segger_RTT_printf(0, "[PROTO] SET_TIME stamp=%llu\n",
                      (unsigned long long)stamp);

    /* TODO: call clock_set_time(stamp) */
    send_frame(RSP_OK, seq, NULL, 0);
}

static void handle_reboot(uint8_t seq)
{
    send_frame(RSP_OK, seq, NULL, 0);

    Segger_RTT_printf(0, "[PROTO] REBOOT\n");

    /* TODO: platform reboot */
}

static void handle_abort(uint8_t seq)
{
    Segger_RTT_printf(0, "[PROTO] ABORT\n");

    /* TODO: call download_abort() */
    send_frame(RSP_OK, seq, NULL, 0);
}

static void handle_list_dir(const uint8_t *payload, uint8_t len, uint8_t seq)
{
    if (len < 1) {
        uint8_t err = ERR_INVALID_PARAM;
        send_frame(RSP_ERROR, seq, &err, 1);
        return;
    }

    uint8_t path_len = payload[0];
    char path[64] = "/";
    if (path_len > 0 && path_len < 63) {
        memcpy(path, &payload[1], path_len);
        path[path_len] = '\0';
    }

    Segger_RTT_printf(0, "[PROTO] LIST_DIR path=%s\n", path);

    /* TODO: iterate directory and send RSP_DIR_ENTRY frames */
    send_frame(RSP_DIR_DONE, seq, NULL, 0);
}

static void handle_system_data(const uint8_t *payload, uint8_t len,
                               uint8_t seq)
{
    uint8_t pos = 0;

    while (pos + 2 <= len) {
        uint8_t tag = payload[pos];
        uint8_t tlv_len = payload[pos + 1];
        pos += 2;

        if (pos + tlv_len > len)
            break;

        const uint8_t *val = &payload[pos];
        pos += tlv_len;

        switch (tag) {
        case TLV_TAG_CPU_TEMP:
            if (tlv_len >= 2) {
                int16_t raw = (int16_t)((uint16_t)val[0]
                             | ((uint16_t)val[1] << 8));
                Segger_RTT_printf(0, "[PROTO] CPU temp=%d\n", (int)raw);
            }
            break;
        case TLV_TAG_CPU_USAGE:
            if (tlv_len >= 1) {
                Segger_RTT_printf(0, "[PROTO] CPU usage=%u%%\n", val[0]);
            }
            break;
        case TLV_TAG_GPU_TEMP:
            if (tlv_len >= 2) {
                int16_t raw = (int16_t)((uint16_t)val[0]
                             | ((uint16_t)val[1] << 8));
                Segger_RTT_printf(0, "[PROTO] GPU temp=%d\n", (int)raw);
            }
            break;
        case TLV_TAG_GPU_USAGE:
            if (tlv_len >= 1) {
                Segger_RTT_printf(0, "[PROTO] GPU usage=%u%%\n", val[0]);
            }
            break;
        default:
            break;
        }
    }

    send_frame(RSP_OK, seq, NULL, 0);
}

static void dispatch_frame(const uint8_t *frame, uint8_t total_len)
{
    if (total_len < PROTO_HEADER_SIZE)
        return;

    uint8_t sync = frame[0];
    if (sync != PROTO_SYNC)
        return;

    uint8_t cmd_id = frame[1];
    uint8_t seq    = frame[2];
    uint8_t len    = frame[4];

    if (total_len < PROTO_HEADER_SIZE + len)
        return;

    const uint8_t *payload = &frame[PROTO_HEADER_SIZE];

    g_last_cmd_tick = get_tick_ms();

    Segger_RTT_printf(0, "[PROTO] cmd=0x%02x(%s) seq=%d len=%d\n",
                      cmd_id, cmd_name(cmd_id), seq, len);

    switch (cmd_id) {
    case CMD_DOWNLOAD_START:
        handle_download_start(payload, len, seq);
        break;
    case CMD_DOWNLOAD_DATA:
        handle_download_data(payload, len, seq);
        break;
    case CMD_DOWNLOAD_END:
        handle_download_end(payload, len, seq);
        break;
    case CMD_QUERY_STATUS:
        handle_query_status(payload, len, seq);
        break;
    case CMD_SET_TIME:
        handle_set_time(payload, len, seq);
        break;
    case CMD_REBOOT:
        handle_reboot(seq);
        break;
    case CMD_ABORT:
        handle_abort(seq);
        break;
    case CMD_LIST_DIR:
        handle_list_dir(payload, len, seq);
        break;
    case CMD_SET_SYSTEM_DATA:
        handle_system_data(payload, len, seq);
        break;
    default: {
        uint8_t err = ERR_INVALID_CMD;
        send_frame(RSP_ERROR, seq, &err, 1);
        break;
    }
    }
}

void protocol_init(void)
{
    ring_head = 0;
    ring_tail = 0;
    parse_state = STATE_SYNC;
    frame_len = 0;
    g_last_cmd_tick = 0;

    usb_hid_register_rx_callback(protocol_hid_rx);
    Segger_RTT_printf(0, "[PROTO] init OK, ring=%d bytes\n", PROTO_RING_SIZE);
}

bool protocol_is_host_active(void)
{
    return (get_tick_ms() - g_last_cmd_tick) < PROTO_HOST_ACTIVE_MS;
}

void protocol_process(void)
{
    uint8_t byte;

    while (ring_read(&byte)) {
        switch (parse_state) {
        case STATE_SYNC:
            if (byte == PROTO_SYNC) {
                frame_buf[0] = byte;
                frame_len = 1;
                parse_state = STATE_COLLECT;
            }
            break;

        case STATE_COLLECT:
            frame_buf[frame_len++] = byte;

            if (frame_len >= PROTO_HEADER_SIZE) {
                uint8_t payload_len = frame_buf[4];
                uint8_t expected = PROTO_HEADER_SIZE + payload_len;

                if (frame_len >= expected) {
                    dispatch_frame(frame_buf, expected);
                    parse_state = STATE_SYNC;
                    frame_len = 0;
                } else if (frame_len >= PROTO_FRAME_MAX) {
                    parse_state = STATE_SYNC;
                    frame_len = 0;
                }
            }
            break;
        }
    }
}

void protocol_send_response(uint8_t rsp_id, uint8_t cmd_id,
                            const uint8_t *payload, uint8_t len)
{
    uint8_t buf[PROTO_MAX_PAYLOAD];
    uint8_t idx = 0;

    buf[idx++] = cmd_id;
    if (payload && len > 0 && len < PROTO_MAX_PAYLOAD) {
        memcpy(&buf[idx], payload, len);
        idx += len;
    }
    send_frame(rsp_id, 0, buf, idx);
}
