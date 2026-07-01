#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#include <stdint.h>
#include <stdbool.h>

#define PROTO_SYNC          0xA5
#define PROTO_HEADER_SIZE   7
#define PROTO_MAX_PAYLOAD   56
#define PROTO_FRAME_MAX     63

#define CMD_DOWNLOAD_START  0x01
#define CMD_DOWNLOAD_DATA   0x02
#define CMD_DOWNLOAD_END    0x03
#define CMD_QUERY_STATUS    0x04
#define CMD_SET_TIME        0x05
#define CMD_REBOOT          0x06
#define CMD_ABORT           0x07
#define CMD_LIST_DIR        0x08
#define CMD_SET_SYSTEM_DATA 0x09

#define RSP_OK              0x80
#define RSP_ERROR           0x81
#define RSP_STATUS          0x82
#define RSP_DIR_ENTRY       0x83
#define RSP_DIR_DONE        0x84

#define ERR_NONE            0x00
#define ERR_INVALID_CMD     0x01
#define ERR_INVALID_PARAM   0x02
#define ERR_BUSY            0x03
#define ERR_FS              0x04
#define ERR_DOWNLOAD        0x05
#define ERR_CRC             0x06

#define TLV_TAG_CPU_TEMP    0x01
#define TLV_TAG_CPU_USAGE   0x02
#define TLV_TAG_GPU_TEMP    0x03
#define TLV_TAG_GPU_USAGE   0x04

#define PROTO_RING_SIZE     512

void protocol_init(void);

void protocol_process(void);

void protocol_send_response(uint8_t rsp_id, uint8_t cmd_id,
                            const uint8_t *payload, uint8_t len);

bool protocol_is_host_active(void);

#endif /* __PROTOCOL_H__ */
