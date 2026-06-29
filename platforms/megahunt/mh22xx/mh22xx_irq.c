/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_irq.c
 *
 * MH22xx Interrupt Controller (NVIC) Initialization
 *
 * This file implements the interrupt controller setup for the MH22xx.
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
#include "hardware/mh22xx_memorymap.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_irqinitialize
 *
 * Description:
 *   Initialize the interrupt controller
 *
 ****************************************************************************/

void up_irqinitialize(void)
{
  int i;

  /* Disable all NVIC interrupts (use vector numbers 16-86) */

  for (i = 0; i < MH22XX_NEXTINT; i++)
    {
      up_disable_irq(i + MH22XX_IRQ_EXTINT(0));
    }

  /* Set the vector table base address to FLASH */

  putreg32(MH22XX_FLASH_BASE, 0xE000ED08);  /* VTOR */

  /* Set default priorities for all interrupts */

  for (i = 0; i < MH22XX_NEXTINT; i++)
    {
      up_prioritize_irq(i + MH22XX_IRQ_EXTINT(0), NVIC_SYSH_PRIORITY_DEFAULT);
    }

  /* Enable interrupts */

  up_irq_save();
}
