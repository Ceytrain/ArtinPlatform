# apps/artinplatform/Makefile

include $(APPDIR)/Make.defs

# Export ARTINPLATFORM_DIR for Kconfig includes
export ARTINPLATFORM_DIR = $(APPDIR)/artinplatform

# Include path for AM API headers
CFLAGS += ${INCDIR_PREFIX}$(APPDIR)/artinplatform/include

# Frameworks
include frameworks/am_core/Make.defs
include frameworks/am_shell/Make.defs
include frameworks/am_log/Make.defs

# Drivers
include drivers/am_gpio/Make.defs
include drivers/am_spi/Make.defs
include drivers/am_i2c/Make.defs
include drivers/am_uart/Make.defs
include drivers/am_adc/Make.defs
include drivers/am_dac/Make.defs
include drivers/am_pwm/Make.defs
include drivers/am_timer/Make.defs
include drivers/am_wdt/Make.defs
include drivers/am_rtc/Make.defs
include drivers/am_can/Make.defs
include drivers/am_usb/Make.defs
include drivers/am_qei/Make.defs
include drivers/am_led/Make.defs
include drivers/am_input/Make.defs
include drivers/am_sensor/Make.defs
include drivers/am_audio/Make.defs
include drivers/am_dma/Make.defs
include drivers/am_crypto/Make.defs
include drivers/am_mtd/Make.defs

# Utilities
include utils/am_ringbuf/Make.defs
include utils/am_crc/Make.defs

include $(APPDIR)/Application.mk
