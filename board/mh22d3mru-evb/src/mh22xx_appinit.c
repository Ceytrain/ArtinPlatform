/****************************************************************************
 * board/mh22d3mru-evb/src/mh22xx_appinit.c
 *
 * MH22D3MRU EVB Application Initialization
 *
 * This file provides the application initialization entry point.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/board.h>

#include "chip.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_app_initialize
 *
 * Description:
 *   Called by NSH during startup to initialize board-specific features.
 *
 ****************************************************************************/

int board_app_initialize(uint32_t arg)
{
  /* Call the bring-up function */

  return board_app_initialize(arg);
}
