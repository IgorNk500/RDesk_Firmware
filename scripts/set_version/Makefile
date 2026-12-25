# Makefile target for set_version.py
# Simple version changer for platformio.ini file

# Path to current Makefile dir
SCRIPT_SET_VERSION := $(dir $(lastword $(MAKEFILE_LIST)))

ifeq ($(CURDIR),$(SCRIPT_SET_VERSION))
ROOT                    ?= ../..
else
ROOT                    ?= $(CURDIR)
endif

PLATFORMIO_INI          ?= platformio.ini
PLATFORMIO_INI_ENCODING ?= utf-8

ifndef DEBUG
D ?= @
else
D ?=
endif

ifndef VERSION
VERSION := $(shell python -c "import sys; print('Enter version: ', end='', file=sys.stderr); print(input())")
endif


# Change version from platformio.ini file
set_version:
	$(D)python $(SCRIPT_SET_VERSION)/set_version.py -r $(ROOT) -i $(PLATFORMIO_INI) -e $(PLATFORMIO_INI_ENCODING) $(VERSION)

# Alias
change_version: set_version


# Non-file targets declaration
.PHONY += set_version change_version
