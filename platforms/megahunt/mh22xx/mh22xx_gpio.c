/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_gpio.c
 *
 * MH22xx GPIO Driver
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include "chip.h"
#include "hardware/mh22xx_memorymap.h"
#include "hardware/mh22xx_gpio.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Number of GPIO ports */

#define MH22XX_NPORTS  7  /* PA-PG */

/* GPIO base addresses */

static const uint32_t g_gpio_base[MH22XX_NPORTS] =
{
  MH22XX_GPIOA_BASE,
  MH22XX_GPIOB_BASE,
  MH22XX_GPIOC_BASE,
  MH22XX_GPIOD_BASE,
  MH22XX_GPIOE_BASE,
  MH22XX_GPIOF_BASE,
  MH22XX_GPIOG_BASE,
};

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static inline uint32_t gpio_port(int pin)
{
  return (pin >> 4) & 0x0f;
}

static inline uint32_t gpio_bit(int pin)
{
  return pin & 0x0f;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: mh22xx_gpio_config
 *
 * Description:
 *   Configure a GPIO pin
 *
 ****************************************************************************/

void mh22xx_gpio_config(int pin, int mode, int pull)
{
  uint32_t base = g_gpio_base[gpio_port(pin)];
  uint32_t bit = gpio_bit(pin);
  uint32_t reg;
  uint32_t val;

  /* Enable GPIO clock */

  modifyreg32(MH22XX_RCC_APB2ENR, 0, (1 << (2 + gpio_port(pin))));

  /* Configure CRL or CRH */

  if (bit < 8)
    {
      reg = base + MH22XX_GPIO_CRL_OFFSET;
    }
  else
    {
      reg = base + MH22XX_GPIO_CRH_OFFSET;
      bit -= 8;
    }

  val = getreg32(reg);
  val &= ~(0x0f << (bit * 4));
  val |= (mode | (pull << 2)) << (bit * 4);
  putreg32(val, reg);
}

/****************************************************************************
 * Name: mh22xx_gpio_write
 *
 * Description:
 *   Set a GPIO pin high or low
 *
 ****************************************************************************/

void mh22xx_gpio_write(int pin, int value)
{
  uint32_t base = g_gpio_base[gpio_port(pin)];
  uint32_t bit = gpio_bit(pin);

  if (value)
    {
      putreg32(1 << bit, base + MH22XX_GPIO_BSRR_OFFSET);
    }
  else
    {
      putreg32(1 << bit, base + MH22XX_GPIO_BRR_OFFSET);
    }
}

/****************************************************************************
 * Name: mh22xx_gpio_read
 *
 * Description:
 *   Read a GPIO pin value
 *
 ****************************************************************************/

int mh22xx_gpio_read(int pin)
{
  uint32_t base = g_gpio_base[gpio_port(pin)];
  uint32_t bit = gpio_bit(pin);

  return (getreg32(base + MH22XX_GPIO_IDR_OFFSET) >> bit) & 1;
}
