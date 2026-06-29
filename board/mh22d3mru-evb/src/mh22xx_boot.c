/****************************************************************************
 * board/mh22d3mru-evb/src/mh22xx_boot.c
 *
 * MH22D3MRU EVB Board Initialization
 *
 * This file performs board-specific initialization after the chip-level
 * startup is complete.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/board.h>
#include <nuttx/irq.h>

#include "chip.h"
#include "arm_internal.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* LED definitions - adjust pins for your board */

#define LED1  (1 << 0)  /* Example: PA0 */
#define LED2  (1 << 1)  /* Example: PA1 */

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_initialize
 *
 * Description:
 *   Complete boot-time initialization for the MH22D3MRU EVB board.
 *   This is called from the chip startup code before nx_start().
 *
 ****************************************************************************/

void mh22xx_boardinitialize(void)
{
  /* Configure GPIO for LED (output) */

  /* TODO: Configure LED pins using mh22xx GPIO driver */

  /* Configure console UART pins */

  /* TODO: Configure PA9(TX), PA10(RX) for USART1 */

  /* Initialize board-specific hardware */

  /* TODO: Add board-specific initialization here */
}
