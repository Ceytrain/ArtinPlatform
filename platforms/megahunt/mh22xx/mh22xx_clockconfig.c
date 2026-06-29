/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_clockconfig.c
 *
 * MH22xx Clock Configuration
 *
 * This file configures the clock tree:
 *   HSI (8MHz) -> PLL (x27) -> SYSCLK (216MHz)
 *   HCLK = 216MHz, PCLK2 = 216MHz, PCLK1 = 108MHz
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include "chip.h"
#include "hardware/mh22xx_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* RCC register addresses (from MEGAHUNT SDK) */

#define MH22XX_RCC_CR        (MH22XX_RCC_BASE + 0x00)
#define MH22XX_RCC_CFGR      (MH22XX_RCC_BASE + 0x04)
#define MH22XX_RCC_CIR       (MH22XX_RCC_BASE + 0x08)
#define MH22XX_RCC_APB2RSTR  (MH22XX_RCC_BASE + 0x0C)
#define MH22XX_RCC_APB1RSTR  (MH22XX_RCC_BASE + 0x10)
#define MH22XX_RCC_AHBENR    (MH22XX_RCC_BASE + 0x14)
#define MH22XX_RCC_APB2ENR   (MH22XX_RCC_BASE + 0x18)
#define MH22XX_RCC_APB1ENR   (MH22XX_RCC_BASE + 0x1C)
#define MH22XX_RCC_BDCR      (MH22XX_RCC_BASE + 0x20)
#define MH22XX_RCC_CSR       (MH22XX_RCC_BASE + 0x24)

/* RCC_CR bits */

#define RCC_CR_HSION         (1 << 0)
#define RCC_CR_HSIRDY        (1 << 1)
#define RCC_CR_HSEON         (1 << 16)
#define RCC_CR_HSERDY        (1 << 17)
#define RCC_CR_PLLON         (1 << 24)
#define RCC_CR_PLLRDY        (1 << 25)

/* RCC_CFGR bits */

#define RCC_CFGR_SW_HSI      0x00000000
#define RCC_CFGR_SW_HSE      0x00000001
#define RCC_CFGR_SW_PLL      0x00000002
#define RCC_CFGR_SWS_HSI     0x00000000
#define RCC_CFGR_SWS_HSE     0x00000004
#define RCC_CFGR_SWS_PLL     0x00000008
#define RCC_CFGR_HPRE_DIV1   0x00000000
#define RCC_CFGR_PPRE2_DIV1  0x00000000
#define RCC_CFGR_PPRE1_DIV2  0x00000400
#define RCC_CFGR_PLLSRC_HSE  0x00010000
#define RCC_CFGR_PLLMUL27    0x001C0000  /* PLL x27 */

/* Flash access time */

#define MH22XX_FLASH_ACR     (MH22XX_FLASH_R_BASE + 0x00)
#define FLASH_ACR_LATENCY_2  0x00000002  /* 2 wait states for 216MHz */

/* Timeout values */

#define HSE_STARTUP_TIMEOUT  0x0F00
#define PLL_STARTUP_TIMEOUT  0x0F00

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static inline void putreg32(uint32_t val, uint32_t addr)
{
  *(volatile uint32_t *)addr = val;
}

static inline uint32_t getreg32(uint32_t addr)
{
  return *(volatile uint32_t *)addr;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: mh22xx_clockconfig
 *
 * Description:
 *   Configure the system clock to 216MHz via PLL
 *
 ****************************************************************************/

void mh22xx_clockconfig(void)
{
  uint32_t timeout;

  /* Enable HSI and wait for it to be ready */

  putreg32(RCC_CR_HSION, MH22XX_RCC_CR);
  timeout = HSE_STARTUP_TIMEOUT;
  while (!(getreg32(MH22XX_RCC_CR) & RCC_CR_HSIRDY) && timeout--)
    {
    }

  /* Select HSI as system clock */

  putreg32(RCC_CFGR_SW_HSI, MH22XX_RCC_CFGR);
  while ((getreg32(MH22XX_RCC_CFGR) & RCC_CFGR_SWS_PLL) != RCC_CFGR_SWS_HSI)
    {
    }

  /* Disable PLL */

  putreg32(getreg32(MH22XX_RCC_CR) & ~RCC_CR_PLLON, MH22XX_RCC_CR);

  /* Enable HSE and wait for it to be ready */

  putreg32(getreg32(MH22XX_RCC_CR) | RCC_CR_HSEON, MH22XX_RCC_CR);
  timeout = HSE_STARTUP_TIMEOUT;
  while (!(getreg32(MH22XX_RCC_CR) & RCC_CR_HSERDY) && timeout--)
    {
    }

  /* Configure PLL: HSE x 27 = 216MHz */

  putreg32(RCC_CFGR_PLLSRC_HSE | RCC_CFGR_PLLMUL27 |
            RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE2_DIV1 |
            RCC_CFGR_PPRE1_DIV2, MH22XX_RCC_CFGR);

  /* Set Flash latency to 2 wait states for 216MHz */

  putreg32(FLASH_ACR_LATENCY_2, MH22XX_FLASH_ACR);

  /* Enable PLL and wait for it to be ready */

  putreg32(getreg32(MH22XX_RCC_CR) | RCC_CR_PLLON, MH22XX_RCC_CR);
  timeout = PLL_STARTUP_TIMEOUT;
  while (!(getreg32(MH22XX_RCC_CR) & RCC_CR_PLLRDY) && timeout--)
    {
    }

  /* Select PLL as system clock */

  putreg32(getreg32(MH22XX_RCC_CFGR) | RCC_CFGR_SW_PLL, MH22XX_RCC_CFGR);
  while ((getreg32(MH22XX_RCC_CFGR) & RCC_CFGR_SWS_PLL) != RCC_CFGR_SWS_PLL)
    {
    }
}
