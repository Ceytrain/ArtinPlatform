/****************************************************************************
 * components/drivers/include/am_input.h
 *
 * ArtinMicro AM Input API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_INPUT_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_INPUT_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_INPUT_BTN_PRESS      1
#define AM_INPUT_BTN_RELEASE    0

/****************************************************************************
 * Public Types ****************************************************************************/

typedef void (*am_input_callback_t)(uint8_t btn, uint8_t state, void *arg);

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_input_open(const char *devpath);
int am_input_close(int fd);
int am_input_read(int fd, uint8_t *btn, uint8_t *state, int timeout_ms);
int am_input_register_callback(am_input_callback_t callback, void *arg);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_INPUT_H */
