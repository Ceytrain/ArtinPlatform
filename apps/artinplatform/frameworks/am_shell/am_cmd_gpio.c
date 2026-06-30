/****************************************************************************
 * components/frameworks/am_shell/am_cmd_gpio.c
 *
 * ArtinMicro Shell - GPIO Diagnostic Command
 *
 * This file uses the chip-independent am_gpio API.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "am_shell.h"
#include "am_gpio.h"

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static int cmd_gpio(int argc, char *argv[])
{
  int pin;
  int value;

  if (argc < 2)
    {
      printf("Usage: gpio <read|write|toggle> [args...]\n");
      printf("  gpio read <pin>           - Read GPIO pin value\n");
      printf("  gpio write <pin> <value>  - Write GPIO pin value\n");
      printf("  gpio toggle <pin>         - Toggle GPIO pin\n");
      printf("\nPin format: PA0=0x00, PB3=0x13, etc.\n");
      return OK;
    }

  if (strcmp(argv[1], "read") == 0)
    {
      if (argc < 3)
        {
          printf("Usage: gpio read <pin>\n");
          return AM_ERR_PARAM;
        }

      pin = strtol(argv[2], NULL, 0);
      value = am_gpio_read(pin);
      printf("GPIO 0x%02X = %d\n", pin, value);
    }
  else if (strcmp(argv[1], "write") == 0)
    {
      if (argc < 4)
        {
          printf("Usage: gpio write <pin> <value>\n");
          return AM_ERR_PARAM;
        }

      pin = strtol(argv[2], NULL, 0);
      value = strtol(argv[3], NULL, 0);
      am_gpio_write(pin, value);
      printf("GPIO 0x%02X = %d\n", pin, value);
    }
  else if (strcmp(argv[1], "toggle") == 0)
    {
      if (argc < 3)
        {
          printf("Usage: gpio toggle <pin>\n");
          return AM_ERR_PARAM;
        }

      pin = strtol(argv[2], NULL, 0);
      am_gpio_toggle(pin);
      printf("GPIO 0x%02X toggled\n", pin);
    }
  else
    {
      printf("Unknown gpio subcommand: %s\n", argv[1]);
      return AM_ERR_PARAM;
    }

  return OK;
}

/****************************************************************************
 * Public Data
 ****************************************************************************/

const am_shell_cmd_entry_t g_gpio_cmd =
{
  .name    = "gpio",
  .help    = "GPIO diagnostic commands",
  .handler = cmd_gpio,
};
