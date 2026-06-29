# board/mh22d3mru-evb/src/Makefile
#
# MH22D3MRU EVB Board Source Files
#

include $(TOPDIR)/Make.defs

# Board source files
CSRCS = mh22xx_boot.c mh22xx_bringup.c mh22xx_appinit.c

# LED support
ifeq ($(CONFIG_ARCH_LEDS),y)
CSRCS += mh22xx_autoleds.c
else
CSRCS += mh22xx_userleds.c
endif

# Include NuttX board build rules
include $(TOPDIR)/boards/Board.mk
