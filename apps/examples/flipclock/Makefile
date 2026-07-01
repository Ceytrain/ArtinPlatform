include $(APPDIR)/Make.defs

PROGNAME  = flipclock
PRIORITY  = 100
STACKSIZE = 8192
MODULE    = $(CONFIG_EXAMPLES_FLIPCLOCK)

MAINSRC = flipclock_main.c

CSRCS = lcd/lcd_driver.c lcd/nv3007.c
CSRCS += ui/ui.c ui/ui_MainScreen.c ui/ui_Startup.c

include $(APPDIR)/Application.mk
