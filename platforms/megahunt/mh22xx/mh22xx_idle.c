/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_idle.c
 *
 * MH22xx Idle Task
 *
 * This file implements the idle task behavior for the MH22xx.
 * When no tasks are ready to run, the CPU enters a low-power wait
 * state until the next interrupt.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/irq.h>
#include <nuttx/arch.h>

#include "arm_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_idle
 *
 * Description:
 *   Idle task loop - called when no tasks are ready to run.
 *   The CPU will enter WFI (Wait For Interrupt) to save power.
 *
 ****************************************************************************/

void up_idle(void)
{
  /* Check if any pending interrupts need to be processed */

#ifdef CONFIG_ARMV7M_WFE
  /* Use WFE for more efficient idle on some implementations */

  __asm__ __volatile__("wfe");
#else
  /* Standard WFI - wait for interrupt */

  __asm__ __volatile__("wfi");
#endif
}
