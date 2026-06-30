# components/frameworks/am_log/Makefile

include $(APPDIR)/Make.defs

CSRCS		+= am_log.c

ifdef CONFIG_AM_LOG_RAM_BUFFER
CSRCS		+= am_log_ram.c
endif

CFLAGS		+= ${INCDIR_PREFIX}$(APPDIR)/components/frameworks/am_log/include

include $(APPDIR)/Application.mk
