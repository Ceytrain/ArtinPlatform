/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_dsp.c
 *
 * MH22xx FPU/DSP Co-processor Driver
 *
 * This file enables the proprietary FPU/DSP hardware co-processor.
 * The MH22xx does NOT have a standard ARM FPU - it uses a custom
 * hardware unit at 0x50061000 with AEABI stubs for float operations.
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

/* RCC AHB peripheral clock enable */

#define MH22XX_RCC_AHBENR   (MH22XX_RCC_BASE + 0x14)

/* DSP peripheral bit - from MEGAHUNT SDK */

#define RCC_AHBENR_DSP      (1 << 28)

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
 * Name: mh22xx_dsp_enable
 *
 * Description:
 *   Enable the FPU/DSP co-processor clock and reset it
 *
 ****************************************************************************/

void mh22xx_dsp_enable(void)
{
  /* Enable DSP peripheral clock */

  putreg32(getreg32(MH22XX_RCC_AHBENR) | RCC_AHBENR_DSP, MH22XX_RCC_AHBENR);

  /* Reset DSP peripheral */

  putreg32(getreg32(MH22XX_RCC_AHBENR) & ~RCC_AHBENR_DSP, MH22XX_RCC_AHBENR);
}
