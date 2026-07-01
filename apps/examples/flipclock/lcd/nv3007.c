/****************************************************************************
 * apps/examples/flipclock/lcd/nv3007.c
 *
 * NV3007 LCD Controller Driver (240x280, SPI)
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <unistd.h>

#include "am_gpio.h"
#include "am_spi.h"
#include "nv3007.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define LCD_SPI_BUS     0
#define LCD_CS_PIN      AM_GPIO_PIN(0, 4)   /* PA4 */
#define LCD_DC_PIN      AM_GPIO_PIN(0, 5)   /* PA5 */
#define LCD_RST_PIN     AM_GPIO_PIN(0, 6)   /* PA6 */
#define LCD_BL_PIN      AM_GPIO_PIN(0, 7)   /* PA7 */

#define LCD_SPI_SPEED   40000000             /* 40 MHz */
#define LCD_SPI_MODE    AM_SPI_MODE0
#define LCD_SPI_BITS    8

/****************************************************************************
 * Private Data
 ****************************************************************************/

static am_spi_t g_lcd_spi;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static void nv3007_reset(void)
{
  am_gpio_write(LCD_RST_PIN, 0);
  usleep(20000);   /* 20ms */
  am_gpio_write(LCD_RST_PIN, 1);
  usleep(120000);  /* 120ms */
}

static void nv3007_cs_low(void)
{
  am_gpio_write(LCD_CS_PIN, 0);
}

static void nv3007_cs_high(void)
{
  am_gpio_write(LCD_CS_PIN, 1);
}

static void nv3007_dc_cmd(void)
{
  am_gpio_write(LCD_DC_PIN, 0);
}

static void nv3007_dc_data(void)
{
  am_gpio_write(LCD_DC_PIN, 1);
}

static void nv3007_write_cmd_byte(uint8_t cmd)
{
  nv3007_dc_cmd();
  nv3007_cs_low();
  am_spi_write(&g_lcd_spi, &cmd, 1);
  nv3007_cs_high();
}

static void nv3007_write_data_byte(uint8_t data)
{
  nv3007_dc_data();
  nv3007_cs_low();
  am_spi_write(&g_lcd_spi, &data, 1);
  nv3007_cs_high();
}

static void nv3007_write_cmd_data(uint8_t cmd, const uint8_t *data,
                                  uint8_t len)
{
  nv3007_write_cmd_byte(cmd);
  if (len > 0)
    {
      nv3007_dc_data();
      nv3007_cs_low();
      am_spi_write(&g_lcd_spi, data, len);
      nv3007_cs_high();
    }
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void nv3007_init(void)
{
  /* Configure GPIO pins */

  am_gpio_config(LCD_CS_PIN,  AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_config(LCD_DC_PIN,  AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_config(LCD_RST_PIN, AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);
  am_gpio_config(LCD_BL_PIN,  AM_GPIO_OUTPUT_PP, AM_GPIO_PULL_NONE);

  am_gpio_write(LCD_CS_PIN, 1);
  am_gpio_write(LCD_BL_PIN, 0);   /* Backlight off during init */

  /* Open SPI bus */

  am_spi_open(&g_lcd_spi, LCD_SPI_BUS, LCD_SPI_SPEED,
              LCD_SPI_MODE, LCD_SPI_BITS);

  /* Hardware reset */

  nv3007_reset();

  /* Software reset */

  nv3007_write_cmd_byte(NV3007_SWRESET);
  usleep(150000);  /* 150ms */

  /* Sleep out */

  nv3007_write_cmd_byte(NV3007_SLPOUT);
  usleep(120000);  /* 120ms */

  /* Normal display mode on */

  nv3007_write_cmd_byte(NV3007_NORON);
  usleep(10000);

  /* Pixel format: 16-bit RGB565 */

  {
    uint8_t colmod = NV3007_COLMOD_16BIT;
    nv3007_write_cmd_data(NV3007_COLMOD, &colmod, 1);
  }

  /* Memory access control (portrait, BGR) */

  {
    uint8_t madctl = NV3007_MADCTL_BGR;
    nv3007_write_cmd_data(NV3007_MADCTL, &madctl, 1);
  }

  /* Porch control */

  {
    uint8_t data[] = {0x0c, 0x0c, 0x00, 0x33, 0x33};
    nv3007_write_cmd_data(NV3007_PORCTRL, data, 5);
  }

  /* Gate control */

  {
    uint8_t data = 0x35;
    nv3007_write_cmd_data(NV3007_GCTRL, &data, 1);
  }

  /* VCOMS setting */

  {
    uint8_t data = 0x19;
    nv3007_write_cmd_data(NV3007_VCOMS, &data, 1);
  }

  /* LCM control */

  {
    uint8_t data = 0x2c;
    nv3007_write_cmd_data(NV3007_LCMCTRL, &data, 1);
  }

  /* VDV and VRH command enable */

  {
    uint8_t data[] = {0x01, 0xff};
    nv3007_write_cmd_data(NV3007_VDVVRHEN, data, 2);
  }

  /* VRH set */

  {
    uint8_t data = 0x12;
    nv3007_write_cmd_data(NV3007_VRHS, &data, 1);
  }

  /* VDV set */

  {
    uint8_t data = 0x20;
    nv3007_write_cmd_data(NV3007_VDVS, &data, 1);
  }

  /* Frame rate control: 60Hz */

  {
    uint8_t data = 0x0f;
    nv3007_write_cmd_data(NV3007_FRCTRL2, &data, 1);
  }

  /* Power control 1 */

  {
    uint8_t data[] = {0xa4, 0xa1};
    nv3007_write_cmd_data(NV3007_PWCTRL1, data, 2);
  }

  /* Positive voltage gamma control */

  {
    uint8_t data[] = {
      0xd0, 0x04, 0x0d, 0x11, 0x13,
      0x2b, 0x3f, 0x54, 0x4c, 0x18,
      0x0d, 0x0b, 0x1f, 0x23
    };
    nv3007_write_cmd_data(NV3007_PVGAMCTRL, data, 14);
  }

  /* Negative voltage gamma control */

  {
    uint8_t data[] = {
      0xd0, 0x04, 0x0c, 0x11, 0x13,
      0x2c, 0x3f, 0x44, 0x51, 0x2f,
      0x1f, 0x1f, 0x20, 0x23
    };
    nv3007_write_cmd_data(NV3007_NVGAMCTRL, data, 14);
  }

  /* Display inversion on */

  nv3007_write_cmd_byte(NV3007_INVON);
  usleep(10000);

  /* Display on */

  nv3007_write_cmd_byte(NV3007_DISPON);
  usleep(120000);  /* 120ms */
}

void nv3007_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  uint8_t ca_data[] = {
    (uint8_t)(x0 >> 8), (uint8_t)(x0 & 0xff),
    (uint8_t)(x1 >> 8), (uint8_t)(x1 & 0xff)
  };
  uint8_t ra_data[] = {
    (uint8_t)(y0 >> 8), (uint8_t)(y0 & 0xff),
    (uint8_t)(y1 >> 8), (uint8_t)(y1 & 0xff)
  };

  nv3007_write_cmd_data(NV3007_CASET, ca_data, 4);
  nv3007_write_cmd_data(NV3007_RASET, ra_data, 4);
}

void nv3007_write_pixels(const uint16_t *data, uint32_t count)
{
  nv3007_write_cmd_byte(NV3007_RAMWR);
  nv3007_dc_data();
  nv3007_cs_low();
  am_spi_write(&g_lcd_spi, (const uint8_t *)data, count * 2);
  nv3007_cs_high();
}

void nv3007_write_cmd(uint8_t cmd)
{
  nv3007_write_cmd_byte(cmd);
}

void nv3007_write_data(uint8_t data)
{
  nv3007_write_data_byte(data);
}
