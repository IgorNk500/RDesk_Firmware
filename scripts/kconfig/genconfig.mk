# KConfigLib genconfig configuration

# Includes dir
INCDIR ?= include

# Config header name in includes dir
CONFIG_HEADER ?= config.h

# Assemble path
GENCONFIG_HEADER := $(CURDIR)/$(INCDIR)/$(CONFIG_HEADER)
