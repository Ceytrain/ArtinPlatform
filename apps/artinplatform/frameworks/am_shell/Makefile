# components/frameworks/am_shell/Makefile

include $(APPDIR)/Make.defs

CSRCS		+= am_shell.c

ifdef CONFIG_AM_SHELL_CMD_GPIO
CSRCS		+= am_cmd_gpio.c
endif

ifdef CONFIG_AM_SHELL_CMD_SPI
CSRCS		+= am_cmd_spi.c
endif

ifdef CONFIG_AM_SHELL_CMD_I2C
CSRCS		+= am_cmd_i2c.c
endif

ifdef CONFIG_AM_SHELL_CMD_SYSTEM
CSRCS		+= am_cmd_system.c
endif

CFLAGS		+= ${INCDIR_PREFIX}$(APPDIR)/components/frameworks/am_shell/include

include $(APPDIR)/Application.mk
