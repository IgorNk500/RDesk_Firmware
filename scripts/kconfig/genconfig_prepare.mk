# Default config generator for genconfig (if .config not found)

ifeq ($(wildcard $(CURDIR)/.config),)
_genconfig_prepare: defconfig
else
_genconfig_prepare:
endif

# Non-file targets declaration
.PHONY += _genconfig_prepare
