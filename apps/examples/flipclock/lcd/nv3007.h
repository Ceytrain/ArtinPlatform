/****************************************************************************
 * apps/examples/flipclock/lcd/nv3007.h
 *
 * NV3007 LCD Controller Driver (240x280, SPI)
 *
 ****************************************************************************/

#ifndef __APPS_EXAMPLES_FLIPCLOCK_LCD_NV3007_H
#define __APPS_EXAMPLES_FLIPCLOCK_LCD_NV3007_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* NV3007 Commands */

#define NV3007_NOP              0x00
#define NV3007_SWRESET          0x01
#define NV3007_SLPOUT           0x11
#define NV3007_NORON            0x13
#define NV3007_INVON            0x21
#define NV3007_DISPOFF          0x28
#define NV3007_DISPON           0x29
#define NV3007_CASET            0x2A
#define NV3007_RASET            0x2B
#define NV3007_RAMWR            0x2C
#define NV3007_MADCTL           0x36
#define NV3007_COLMOD           0x3A
#define NV3007_PORCTRL          0xB2
#define NV3007_GCTRL            0xB7
#define NV3007_VCOMS            0xBB
#define NV3007_LCMCTRL          0xC0
#define NV3007_VDVVRHEN         0xC2
#define NV3007_VRHS             0xC3
#define NV3007_VDVS             0xC4
#define NV3007_FRCTRL2          0xC6
#define NV3007_PWCTRL1          0xD0
#define NV3007_PVGAMCTRL        0xE0
#define NV3007_NVGAMCTRL        0xE1

/* MADCTL bits */

#define NV3007_MADCTL_MY        0x80
#define NV3007_MADCTL_MX        0x40
#define NV3007_MADCTL_MV        0x20
#define NV3007_MADCTL_ML        0x10
#define NV3007_MADCTL_BGR       0x08
#define NV3007_MADCTL_MH        0x04

/* Color format */

#define NV3007_COLMOD_16BIT     0x55  /* RGB565 */
#define NV3007_COLMOD_18BIT     0x66  /* RGB666 */

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
 * Name: nv3007_init
 *
 * Description:
 *   Send the NV3007 initialization sequence over SPI.
 *
 ****************************************************************************/

void nv3007_init(void);

/****************************************************************************
 * Name: nv3007_set_window
 *
 * Description:
 *   Set the drawing window region.
 *
 ****************************************************************************/

void nv3007_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

/****************************************************************************
 * Name: nv3007_write_pixels
 *
 * Description:
 *   Write pixel data to the current window.
 *
 ****************************************************************************/

void nv3007_write_pixels(const uint16_t *data, uint32_t count);

/****************************************************************************
 * Name: nv3007_write_cmd
 *
 * Description:
 *   Send a command byte to the NV3007.
 *
 ****************************************************************************/

void nv3007_write_cmd(uint8_t cmd);

/****************************************************************************
 * Name: nv3007_write_data
 *
 * Description:
 *   Send a data byte to the NV3007.
 *
 ****************************************************************************/

void nv3007_write_data(uint8_t data);

#ifdef __cplusplus
}
#endif

#endif /* __APPS_EXAMPLES_FLIPCLOCK_LCD_NV3007_H */
