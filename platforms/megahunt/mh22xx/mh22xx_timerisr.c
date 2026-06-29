/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_timerisr.c
 *
 * MH22xx SysTick Timer ISR
 *
 * This file implements the system tick timer for NuttX using the
 * ARM Cortex-M3 SysTick timer.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/irq.h>
#include <nuttx/arch.h>

#include "arm_internal.h"
#include "chip.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* SysTick registers */

#define SYSTICK_CSR     0xE000E010
#define SYSTICK_RVR     0xE000E014
#define SYSTICK_CVR     0xE000E018

/* SysTick_CSR bits */

#define SYSTICK_CSR_ENABLE     (1 << 0)
#define SYSTICK_CSR_TICKINT    (1 << 1)
#define SYSTICK_CSR_CLKSOURCE  (1 << 2)

/* System frequency */

#ifndef CONFIG_SYSTEM_CLOCK
#  define CONFIG_SYSTEM_CLOCK 216000000
#endif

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
 * Name: up_timer_initialize
 *
 * Description:
 *   This function is called during start-up to initialize the timer
 *   interrupt.
 *
 ****************************************************************************/

void up_timer_initialize(void)
{
  /* Configure SysTick for 1ms tick (CONFIG_USEC_PER_TICK) */

#ifndef CONFIG_USEC_PER_TICK
#  define CONFIG_USEC_PER_TICK 10000
#endif

  uint32_t reload = (CONFIG_SYSTEM_CLOCK / (1000000 / CONFIG_USEC_PER_TICK)) - 1;

  putreg32(reload, SYSTICK_RVR);
  putreg32(0, SYSTICK_CVR);
  putreg32(SYSTICK_CSR_ENABLE | SYSTICK_CSR_TICKINT | SYSTICK_CSR_CLKSOURCE,
           SYSTICK_CSR);
}
