/****************************************************************************
 * components/drivers/include/am_can.h
 *
 * ArtinMicro AM CAN API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_CAN_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_CAN_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <stddef.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_CAN_STD_ID           0  /* Standard 11-bit ID */
#define AM_CAN_EXT_ID           1  /* Extended 29-bit ID */

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  uint32_t id;        /* CAN ID */
  uint8_t  id_type;   /* AM_CAN_STD_ID or AM_CAN_EXT_ID */
  uint8_t  dlc;       /* Data length (0-8) */
  uint8_t  data[8];   /* Data bytes */
} am_can_msg_t;

typedef struct
{
  int      fd;         /* CAN device file descriptor */
  uint32_t bitrate;    /* CAN bitrate in bps */
} am_can_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_can_open(am_can_t *can, int dev, uint32_t bitrate);
int am_can_close(am_can_t *can);
int am_can_send(am_can_t *can, const am_can_msg_t *msg);
int am_can_recv(am_can_t *can, am_can_msg_t *msg, int timeout_ms);
int am_can_set_filter(am_can_t *can, uint32_t id, uint32_t mask);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_CAN_H */
