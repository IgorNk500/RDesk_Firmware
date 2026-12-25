# PlatformIO addon for logutils.mk

# $(1) - target
define log_pio # PlatformIO project build
	$(call logsolo,PIO,$(1))
endef
