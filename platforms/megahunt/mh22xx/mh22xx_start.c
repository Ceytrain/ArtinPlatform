/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_start.c
 *
 * MH22xx Reset Entry Point
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/startup.h>
#include <arch/board/board.h>
#include <nuttx/irq.h>
#include <nuttx/arch.h>

#include "arm_internal.h"
#include "chip.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#ifndef CONFIG_IDLETHREAD_STACKSIZE
#  define CONFIG_IDLETHREAD_STACKSIZE 4096
#endif

/****************************************************************************
 * Public Data
 ****************************************************************************/

const uintptr_t g_idle_topstack;

/****************************************************************************
 * Linker Script Symbols
 ****************************************************************************/

extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _etext;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static void mh22xx_clear_bss(void)
{
  uint32_t *dest;
  for (dest = &_sbss; dest < &_ebss; dest++)
    {
      *dest = 0;
    }
}

static void mh22xx_copy_data(void)
{
  uint32_t *dest;
  const uint32_t *src;
  for (dest = &_sdata, src = &_etext; dest < &_edata; dest++, src++)
    {
      *dest = *src;
    }
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: __start
 ****************************************************************************/

void __start(void)
{
  /* Configure the clock tree (HSI -> PLL -> 216MHz) */

  mh22xx_clockconfig();

  /* Enable the FPU/DSP co-processor */

  mh22xx_dsp_enable();

  /* Early UART setup for debug output */

  mh22xx_lowsetup();

  /* Clear .bss section */

  mh22xx_clear_bss();

  /* Copy .data section from Flash to SRAM */

  mh22xx_copy_data();

  /* Initialize early serial for NuttX console */

  arm_earlyserialinit();

  /* Calculate the idle stack top */

  *(uintptr_t *)&g_idle_topstack =
    (uintptr_t)&_ebss + CONFIG_IDLETHREAD_STACKSIZE;

  /* Board-level initialization */

  mh22xx_boardinitialize();

  /* Start NuttX */

  nx_start();

  /* Should never reach here */

  for (; ; );
}
